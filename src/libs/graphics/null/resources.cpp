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

#include "reone/graphics/framebuffer.h"
#include "reone/graphics/mesh.h"
#include "reone/graphics/renderbuffer.h"
#include "reone/graphics/shader.h"
#include "reone/graphics/shaderprogram.h"
#include "reone/graphics/texture.h"
#include "reone/graphics/uniformbuffer.h"

namespace reone::graphics {

void Framebuffer::init() {}
void Framebuffer::deinit() {}
void Framebuffer::attachTexture(const Texture &, Attachment, int) const {}
void Framebuffer::attachTextureLayer(const Texture &, int, int, Attachment, int) const {}
void Framebuffer::attachRenderbuffer(const Renderbuffer &, Attachment, int) const {}
void Framebuffer::checkCompleteness() {}

void Renderbuffer::init() {}
void Renderbuffer::deinit() {}
void Renderbuffer::bind() {}
void Renderbuffer::unbind() {}
void Renderbuffer::configure(int width, int height, PixelFormat format) {
    _width = width;
    _height = height;
    _pixelFormat = format;
}
void Renderbuffer::refresh() {}

void Mesh::initBuffers() {}
void Mesh::updateBuffers() {}
void Mesh::deinit() {
    _inited = false;
}
void Mesh::streamVertexData(const std::vector<float> &) {}
void Mesh::draw(IStatistic &) {}
void Mesh::drawFaces(int, IStatistic &) {}
void Mesh::drawInstanced(int, IStatistic &) {}

void Texture::initStorage() {}
void Texture::readPixels(void *) const {}
void Texture::deinit() {
    _inited = false;
}
void Texture::bind() {}
void Texture::unbind() {}
void Texture::refresh() {}

void UniformBuffer::init() {}
void UniformBuffer::deinit() {}
void UniformBuffer::bind(int) {}
void UniformBuffer::unbind(int) {}
void UniformBuffer::refresh() {}

void Shader::init() {}
void Shader::deinit() {}
void ShaderProgram::init() {}
void ShaderProgram::deinit() {}
void ShaderProgram::use() {}
void ShaderProgram::bindUniformBlock(const std::string &, int) {}
void ShaderProgram::setUniform(const std::string &, int) {}
void ShaderProgram::setUniform(const std::string &, float) {}
void ShaderProgram::setUniform(const std::string &, const glm::vec2 &) {}
void ShaderProgram::setUniform(const std::string &, const glm::vec3 &) {}
void ShaderProgram::setUniform(const std::string &, const glm::vec4 &) {}
void ShaderProgram::setUniform(const std::string &, const glm::mat4 &) {}
void ShaderProgram::setUniform(const std::string &, const std::vector<glm::vec4> &) {}
void ShaderProgram::setUniform(const std::string &, const std::vector<glm::mat4> &) {}
void ShaderProgram::setUniform(const std::string &, const std::function<void(int)> &) {}

} // namespace reone::graphics
