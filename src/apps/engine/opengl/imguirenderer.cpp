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

#include "../imguirenderer.h"

#include "backends/imgui_impl_sdl3.h"
#include "imgui.h"
#include "SDL3/SDL_video.h"
#include "backends/imgui_impl_opengl3.h"

namespace reone::imguirenderer {

void init(SDL_Window *window) {
    ImGui_ImplSDL3_InitForOpenGL(window, SDL_GL_GetCurrentContext());
    ImGui_ImplOpenGL3_Init();
}

void newFrame() {
    ImGui_ImplOpenGL3_NewFrame();
}

void render() {
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

void shutdown() {
    ImGui_ImplOpenGL3_Shutdown();
}

} // namespace reone::imguirenderer
