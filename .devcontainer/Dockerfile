# Copyright (c) 2026 The reone project contributors
# From the repository root on Apple silicon (Apple container, BuildKit):
#   container system start
#   container build --platform linux/arm64 --memory 6G -t reone-3ds:dev .devcontainer
#   container run --rm --cpus 4 --memory 8G -v "$PWD:/src" reone-3ds:dev
# Append "bash" to the run command and use -it for an interactive shell.
# Output: build/n3ds/bin/engine.3dsx (null graphics and audio).

FROM scratch AS sources
ADD --checksum=sha256:13388fabb361de768ecdf2b65e52bb27d1054cae6ccb6942ba926e378e00db03 https://github.com/libsdl-org/SDL/releases/download/release-3.2.8/SDL3-3.2.8.tar.gz /sdl.tar.gz
ADD --checksum=sha256:2c5ec5edcdff47ff55e27ed9560b0a0b94b07bd07ed9928b476150e16b0efc57 https://github.com/boostorg/boost/releases/download/boost-1.86.0/boost-1.86.0-cmake.tar.xz /boost.tar.xz

# The pinned multi-arch image includes host tools, libctru, libmad and devkitARM.
FROM docker.io/devkitpro/devkitarm@sha256:116afba8df8453961de2936ffab20dd441edf4d682856c1ec8b0e53d7ed0bbf5
ENV PATH="${DEVKITARM}/bin:${PATH}" \
    CMAKE_TOOLCHAIN_FILE="${DEVKITPRO}/cmake/3DS.cmake"
ARG JOBS=4
RUN --mount=from=sources,target=/archives set -eu; \
    mkdir /tmp/sdl; \
    tar -xf /archives/sdl.tar.gz -C /tmp/sdl --strip-components=1; \
    cmake -S /tmp/sdl -B /tmp/sdl/build -G Ninja -DCMAKE_BUILD_TYPE=Release \
        -DSDL_SHARED=OFF -DSDL_STATIC=ON -DSDL_TEST_LIBRARY=OFF -DSDL_TESTS=OFF; \
    cmake --build /tmp/sdl/build -j "$JOBS"; \
    cmake --install /tmp/sdl/build; \
    rm -rf /tmp/sdl

# Newlib has no mmap. Avoid Boost.Container's optional dlmalloc allocator on 3DS.
RUN --mount=from=sources,target=/archives set -eu; \
    mkdir /tmp/boost; \
    tar -xf /archives/boost.tar.xz -C /tmp/boost --strip-components=1; \
    CFLAGS="-DHAVE_MMAP=0 -DHAVE_MREMAP=0" CXXFLAGS="-DBOOST_HAS_THREADS= -DBOOST_HAS_PTHREADS=" \
    cmake -S /tmp/boost -B /tmp/boost/build -G Ninja -DCMAKE_BUILD_TYPE=Release \
        -DBUILD_SHARED_LIBS=OFF -DBUILD_TESTING=OFF -DBOOST_INCLUDE_LIBRARIES="program_options;json;exception;endian;algorithm;format;functional" \
        -DCMAKE_CXX_STANDARD=17; \
    cmake --build /tmp/boost/build -j "$JOBS"; \
    cmake --install /tmp/boost/build; \
    rm -rf /tmp/boost

WORKDIR /src
ENV BUILD_DIR=build/n3ds
CMD ["sh", "-ec", "cmake -S . -B \"$BUILD_DIR\" -G Ninja -DCMAKE_BUILD_TYPE=MinSizeRel && cmake --build \"$BUILD_DIR\" --parallel \"${JOBS:-4}\""]
