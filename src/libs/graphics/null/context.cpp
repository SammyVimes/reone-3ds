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

#include "reone/graphics/context.h"

#include "reone/graphics/texture.h"

namespace reone::graphics {

// context.cpp keeps the viewport and render state stacks for both backends.
glm::ivec4 Context::initBackend() {
    return {0, 0, _options.width, _options.height};
}

std::vector<uint8_t> Context::readCursorPixels(Texture &) {
    return {};
}

void Context::clearColor(glm::vec4) {}
void Context::clearDepth() {}
void Context::clearColorDepth(glm::vec4) {}
void Context::resetProgram() {}
void Context::useProgram(ShaderProgram &) {}
void Context::resetDrawFramebuffer() {}
void Context::resetReadFramebuffer() {}
void Context::bindDrawFramebuffer(Framebuffer &, std::vector<int>) {}
void Context::bindReadFramebuffer(Framebuffer &, std::optional<int>) {}
void Context::blitFramebuffer(Framebuffer &, Framebuffer &, const glm::ivec4 &, const glm::ivec4 &,
                              int, int, int, FramebufferBlitFilter) {}

std::shared_ptr<Texture> Context::captureScreen(int width, int height) {
    // Save games expect an RGB image even when no frames are drawn.
    auto texture = std::make_shared<Texture>("screenshot", TextureType::TwoDim, Texture::Properties {});
    auto pixels = std::make_shared<ByteBuffer>(static_cast<size_t>(width) * height * 3);
    texture->setPixels(width, height, PixelFormat::RGB8, Texture::Layer {pixels});
    return texture;
}

void Context::copyBackBuffer(Texture &) {}
void Context::bindUniformBuffer(UniformBuffer &, int) {}
void Context::bindTexture(Texture &, int) {}

void Context::withScissor(const glm::ivec4 &, bool, const std::function<void()> &block) {
    block();
}

void Context::setViewport(glm::ivec4) {}
void Context::setDepthTestMode(DepthTestMode) {}
void Context::setDepthMask(bool) {}
void Context::setPolygonMode(PolygonMode) {}
void Context::setFaceCullMode(FaceCullMode) {}
void Context::setBlendMode(BlendMode) {}

} // namespace reone::graphics
