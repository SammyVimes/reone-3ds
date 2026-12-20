#!/bin/sh
# Use from the reone-3ds root. Requires Apple Container and reone-3ds:dev.
# Set CONTAINER_CLI=docker for Docker. No host Python installation needed.
set -eu
fail() { printf '%s\n' "$*" >&2; exit 1; }
test -f src/pch.h && test -f CMakeLists.txt || fail 'Run this from the reone-3ds repository root.'
root=$(pwd -P)
dest="$root/build/n3ds-editor"
mkdir -p "$dest"
stage=$(mktemp -d "$root/build/.reone-export.XXXXXXXX")
cleanup() {
    rm -f "$stage/export.py" "$stage/export.tgz" "$stage/complete"
    rmdir "$stage" 2>/dev/null || true
}
trap cleanup EXIT
trap 'exit 1' HUP INT TERM
cat > "$stage/export.py" <<'PYTHON'
import os, sys, json, shlex, subprocess, tarfile
from pathlib import Path
root = Path(sys.argv[1])
out = Path('/tmp/reone-output')
out.mkdir()
host = root/'build/n3ds-editor'
sdk = Path(os.environ['DEVKITPRO'])
build = Path('/tmp/reone-index')
subprocess.run(['cmake', '-S', '/src', '-B', str(build), '-G', 'Ninja',
                '-DCMAKE_BUILD_TYPE=MinSizeRel','-DCMAKE_EXPORT_COMPILE_COMMANDS=ON'],check=True)
gcc = Path(os.environ['DEVKITARM'])/'bin/arm-none-eabi-g++'
version = subprocess.check_output([gcc, '-dumpfullversion'], text=True).strip()
arch = ['-march=armv6k','-mtune=mpcore','-mfloat-abi=hard']
multilib = subprocess.check_output([gcc,*arch,'-print-multi-directory'], text=True).strip()
std = host/'sdk/devkitARM/arm-none-eabi/include'
cpp = std/'c++'/version
extras = ['--target=arm-none-eabi','-mfpu=vfp','-nostdlibinc','-nostdinc++',
          '-D__DEVKITARM__=1','-D__DEVKITPRO__=1']
for inc in (cpp, cpp/'arm-none-eabi'/multilib, cpp/'backward', std):
    extras.extend(['-isystem',str(inc)])

def local(arg):
    # The source tree can itself contain a directory named src.
    for prefix in ('-I', ''):
        for directory, mapped in ((str(build),host), (str(sdk),host/'sdk'), ('/src',root)):
            if arg.startswith(prefix+directory+'/'):
                return prefix+str(mapped)+arg[len(prefix+directory):]
    return arg

db = []
for command in json.loads((build/'compile_commands.json').read_text()):
    if not command['file'].startswith('/src/'):
        continue
    args = ['clang++',*extras]
    flags = iter(shlex.split(command['command'])[1:])
    for arg in flags:
        if arg == '-o':
            next(flags)
        elif arg in ('-mword-relocations','-mtp=soft','-Winvalid-pch','-mtune=mpcore'):
            continue
        elif arg.endswith('/cmake_pch.hxx'):
            args.append(str(root/'src/pch.h'))
        else:
            args.append(local(arg))
    db.append(dict(directory=str(root),file=local(command['file']),arguments=args))
if not db:
    raise SystemExit('CMake generated no reone compile commands')
(out/'compile_commands.json').write_text(json.dumps(db, indent=2))
workspace = dict(folders=[dict(path='../..')], settings={
    'clangd.arguments': ['--compile-commands-dir='+str(host)],
    'C_Cpp.intelliSenseEngine': 'disabled'
}, extensions={'recommendations': ['llvm-vs-code-extensions.vscode-clangd']})
(out/'reone-3ds.code-workspace').write_text(json.dumps(workspace,indent=2))

print(f'Generated the workspace and {len(db)} compile commands.')
print('Packing SDK headers and generated files…')
archive = Path('/export/export.tgz')
with tarfile.open(archive, 'w:gz', compresslevel=1) as tar:
    for path in ('libctru/include', 'portlibs/3ds/include', 'devkitARM/arm-none-eabi/include'):
        tar.add(sdk/path, arcname='sdk/'+path)
    tar.add(build/'generated', arcname='generated')
    for name in ('compile_commands.json', 'reone-3ds.code-workspace'):
        json.loads((out/name).read_text())
        tar.add(out/name, arcname=name)
Path('/export/complete').write_text(str(archive.stat().st_size) + '\n')
PYTHON
printf '%s\n' 'Configuring the 3DS editor workspace…'
"${CONTAINER_CLI:-container}" run --rm --memory 2G \
    -v "$root:/src:ro" -v "$stage:/export" \
    "${REONE_IMAGE:-reone-3ds:dev}" python3 -u /export/export.py "$root" || {
    status=$?
    fail "Editor export failed with container exit code $status. See the messages above."
}
test -s "$stage/complete" && test -s "$stage/export.tgz" ||
    fail 'The container ended before completing the export. No project files were replaced.'
test "$(wc -c < "$stage/export.tgz")" -eq "$(cat "$stage/complete")" &&
    gzip -t "$stage/export.tgz" || fail 'The header archive is incomplete. Run the script again.'
printf '%s\n' 'Extracting headers and editor files locally…'
tar -xzf "$stage/export.tgz" -C "$dest" || fail "Could not extract the archive into $dest."
for file in compile_commands.json reone-3ds.code-workspace \
    sdk/libctru/include/citro2d.h sdk/libctru/include/citro3d.h \
    sdk/portlibs/3ds/include/SDL3/SDL.h sdk/portlibs/3ds/include/boost/version.hpp \
    generated/compilerversion.h generated/reone/graphics/backend.h generated/reone/audio/backend.h
do
    test -s "$dest/$file" || fail "Missing or empty file after extraction: $file"
done
printf 'Ready. Open %s\n' "$dest/reone-3ds.code-workspace"
