/*
 * Copyright (c) 2026 The reone project contributors
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#pragma once

#include <SDL3/SDL_video.h>

namespace reone::graphics {
class ShaderProgram;
}

namespace reone::graphics::backend {

struct ContextState {
    ShaderProgram *_program {nullptr};
    std::optional<uint32_t> _readFramebuffer;
    std::optional<uint32_t> _drawFramebuffer;
    int _activeTexUnit {0};

    std::stack<glm::ivec4> _scissors;
};

struct MeshState {
    uint32_t _vboId {0};
    uint32_t _iboId {0};
    uint32_t _vaoId {0};
};

struct TextureState {
    uint32_t _nameGL {0};
};

struct FramebufferState {
    uint32_t _nameGL {0};
};

struct RenderbufferState {
    uint32_t _nameGL {0};
};

struct ShaderState {
    uint32_t _nameGL {0};
};

struct ShaderProgramState {
    uint32_t _nameGL {0};
    std::map<std::string, int> _uniformLocations;
};

struct UniformBufferState {
    uint32_t _nameGL {0};
    /** The size the buffer was made with, which every update keeps. */
    ptrdiff_t _capacity {0};
};

struct WindowState {
    SDL_GLContext _context {nullptr};
    /** Whether presenting waits for the display's refresh, as last set. */
    bool _vsync {false};
};

} // namespace reone::graphics::backend
