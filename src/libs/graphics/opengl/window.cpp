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

#include "reone/graphics/window.h"

namespace reone::graphics {

SDL_WindowFlags Window::configureBackend() {
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 0);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    if (_options.debugOutput) {
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, SDL_GL_CONTEXT_DEBUG_FLAG);
    }
    return SDL_WINDOW_OPENGL | SDL_WINDOW_HIGH_PIXEL_DENSITY;
}

void Window::initBackend() {
    _context = SDL_GL_CreateContext(_window);
    if (!_context) {
        throw std::runtime_error("SDL_GL_CreateContext failed: " + std::string(SDL_GetError()));
    }
    _vsync = _options.vsync;
    SDL_GL_SetSwapInterval(_vsync ? 1 : 0);
}

void Window::deinitBackend() {
    SDL_GL_DestroyContext(_context);
}

void Window::present(bool vsync) {
    if (_vsync != vsync) {
        _vsync = vsync;
        SDL_GL_SetSwapInterval(_vsync ? 1 : 0);
    }
    SDL_GL_SwapWindow(_window);
}

} // namespace reone::graphics
