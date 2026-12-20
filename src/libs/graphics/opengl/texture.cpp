/*
 * Copyright (c) 2020-2023 The reone project contributors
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

#include "glad/gl.h"

#include "reone/graphics/texture.h"

#include "pixelutil.h"
#include "reone/graphics/textureutil.h"
#include "reone/system/exception/notimplemented.h"
#include "reone/system/threadutil.h"

namespace reone {

namespace graphics {

static bool isMipmapFilter(Texture::Filtering filter) {
    switch (filter) {
    case Texture::Filtering::NearestMipmapNearest:
    case Texture::Filtering::LinearMipmapNearest:
    case Texture::Filtering::NearestMipmapLinear:
    case Texture::Filtering::LinearMipmapLinear:
        return true;
    default:
        return false;
    }
}

static uint32_t getPixelFormatGL(PixelFormat format) {
    switch (format) {
    case PixelFormat::R8:
    case PixelFormat::R16F:
        return GL_RED;
    case PixelFormat::RG8:
    case PixelFormat::RG16F:
        return GL_RG;
    case PixelFormat::RGB8:
    case PixelFormat::RGB16F:
        return GL_RGB;
    case PixelFormat::RGBA8:
    case PixelFormat::RGBA16F:
    case PixelFormat::DXT1:
    case PixelFormat::DXT5:
        return GL_RGBA;
    case PixelFormat::BGR8:
        return GL_BGR;
    case PixelFormat::BGRA8:
        return GL_BGRA;
    case PixelFormat::Depth24:
    case PixelFormat::Depth32F:
        return GL_DEPTH_COMPONENT;
    case PixelFormat::Depth32FStencil8:
        return GL_DEPTH_STENCIL;
    default:
        throw std::invalid_argument("Invalid pixel format: " + std::to_string(static_cast<int>(format)));
    }
}

static uint32_t getPixelTypeGL(PixelFormat format) {
    switch (format) {
    case PixelFormat::R8:
    case PixelFormat::RG8:
    case PixelFormat::RGB8:
    case PixelFormat::RGBA8:
    case PixelFormat::BGR8:
    case PixelFormat::BGRA8:
        return GL_UNSIGNED_BYTE;
    case PixelFormat::Depth24:
        return GL_UNSIGNED_INT;
    case PixelFormat::R16F:
    case PixelFormat::RG16F:
    case PixelFormat::RGB16F:
    case PixelFormat::RGBA16F:
    case PixelFormat::Depth32F:
        return GL_FLOAT;
    case PixelFormat::Depth32FStencil8:
        return GL_FLOAT_32_UNSIGNED_INT_24_8_REV;
    default:
        throw std::invalid_argument("Invalid pixel format: " + std::to_string(static_cast<int>(format)));
    }
}

static uint32_t getFilterGL(Texture::Filtering filter) {
    switch (filter) {
    case Texture::Filtering::Nearest:
        return GL_NEAREST;
    case Texture::Filtering::NearestMipmapNearest:
        return GL_NEAREST_MIPMAP_NEAREST;
    case Texture::Filtering::LinearMipmapNearest:
        return GL_LINEAR_MIPMAP_NEAREST;
    case Texture::Filtering::NearestMipmapLinear:
        return GL_NEAREST_MIPMAP_LINEAR;
    case Texture::Filtering::LinearMipmapLinear:
        return GL_LINEAR_MIPMAP_LINEAR;
    case Texture::Filtering::Linear:
    default:
        return GL_LINEAR;
    }
}

static GLenum getTargetGL(const Texture &texture) {
    if (texture.isCubeMapArray()) {
        return GL_TEXTURE_CUBE_MAP_ARRAY;
    } else if (texture.isCubeMap()) {
        return GL_TEXTURE_CUBE_MAP;
    } else if (texture.is2DArray()) {
        return GL_TEXTURE_2D_ARRAY;
    } else {
        return GL_TEXTURE_2D;
    }
}

struct Texture::Upload {
    const Texture &texture;

    void configure();
    void configure2D();
    void configureCubeMap();
    void refresh();
    int refresh2D();
    void refresh2DArray();
    int refreshCubeMap();
    void refreshCubeMapArray();
    int uploadLayer(uint32_t target, const Layer *layer);
    void uploadLevel(uint32_t target, int level, int width, int height, const ByteBuffer *pixels);
};

void Texture::initStorage() {
    glGenTextures(1, &_nameGL);
    glBindTexture(getTargetGL(*this), _nameGL);
    Upload upload {*this};
    upload.configure();
    upload.refresh();
}

void Texture::deinit() {
    if (!_inited) {
        return;
    }
    checkMainThread();
    glDeleteTextures(1, &_nameGL);
    _inited = false;
}

void Texture::bind() {
    glBindTexture(getTargetGL(*this), _nameGL);
}

void Texture::unbind() {
    glBindTexture(getTargetGL(*this), 0);
}

void Texture::refresh() {
    Upload {*this}.refresh();
}

void Texture::Upload::configure() {
    if (texture.isCubeMap() || texture.isCubeMapArray()) {
        configureCubeMap();
    } else if (texture.is2D() || texture.is2DArray()) {
        configure2D();
    } else {
        throw NotImplementedException("Unsupported texture type: " + std::to_string(static_cast<int>(texture._type)));
    }
}

void Texture::Upload::configure2D() {
    auto target = getTargetGL(texture);
    glTexParameteri(target, GL_TEXTURE_MIN_FILTER, getFilterGL(texture._properties.minFilter));
    glTexParameteri(target, GL_TEXTURE_MAG_FILTER, getFilterGL(texture._properties.magFilter));

    switch (texture._properties.wrap) {
    case Wrapping::ClampToBorder:
        glTexParameteri(target, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
        glTexParameteri(target, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
        glTexParameterfv(target, GL_TEXTURE_BORDER_COLOR, &texture._properties.borderColor[0]);
        break;
    case Wrapping::ClampToEdge:
        glTexParameteri(target, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(target, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        break;
    case Wrapping::Repeat:
    default:
        // Wrap is GL_REPEAT by default in OpenGL
        break;
    }
}

void Texture::Upload::configureCubeMap() {
    auto target = getTargetGL(texture);
    glTexParameteri(target, GL_TEXTURE_MIN_FILTER, getFilterGL(texture._properties.minFilter));
    glTexParameteri(target, GL_TEXTURE_MAG_FILTER, getFilterGL(texture._properties.magFilter));

    switch (texture._properties.wrap) {
    case Wrapping::ClampToBorder:
        glTexParameteri(target, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
        glTexParameteri(target, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
        glTexParameteri(target, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_BORDER);
        glTexParameterfv(target, GL_TEXTURE_BORDER_COLOR, &texture._properties.borderColor[0]);
        break;
    case Wrapping::ClampToEdge:
        glTexParameteri(target, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(target, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexParameteri(target, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
        break;
    case Wrapping::Repeat:
    default:
        // Wrap is GL_REPEAT by default in OpenGL
        break;
    }
}

void Texture::Upload::refresh() {
    int levels = 1;
    if (texture.isCubeMapArray()) {
        refreshCubeMapArray();
    } else if (texture.isCubeMap()) {
        levels = refreshCubeMap();
    } else if (texture.is2DArray()) {
        refresh2DArray();
    } else if (texture.is2D()) {
        levels = refresh2D();
    } else {
        throw NotImplementedException("Unsupported texture type: " + std::to_string(static_cast<int>(texture._type)));
    }
    if (isMipmapFilter(texture._properties.minFilter)) {
        auto target = getTargetGL(texture);
        if (levels > 1) {
            // Sampling stops at the last level the file shipped, so a chain
            // that ends before 1x1 still leaves the texture complete.
            glTexParameteri(target, GL_TEXTURE_MAX_LEVEL, levels - 1);
        } else {
            glGenerateMipmap(target);
        }
        if (texture._properties.anisotropy > 1.0f) {
            glTexParameterf(target, GL_TEXTURE_MAX_ANISOTROPY_EXT, texture._properties.anisotropy);
        }
    }
}

int Texture::Upload::refresh2D() {
    return uploadLayer(GL_TEXTURE_2D, texture._layers.empty() ? nullptr : &texture._layers.front());
}

void Texture::Upload::refresh2DArray() {
    int numLayers = static_cast<int>(texture._layers.size());
    glTexImage3D(
        GL_TEXTURE_2D_ARRAY,
        0,
        getInternalPixelFormatGL(texture._pixelFormat),
        texture._width, texture._height, numLayers,
        0,
        getPixelFormatGL(texture._pixelFormat),
        getPixelTypeGL(texture._pixelFormat),
        nullptr);
    for (size_t i = 0; i < numLayers; ++i) {
        const auto &layer = texture._layers[i];
        if (!layer.pixels || layer.pixels->empty()) {
            continue;
        }
        glTexSubImage3D(
            GL_TEXTURE_2D_ARRAY,
            0,
            0, 0, i,
            texture._width, texture._height, 1,
            getPixelFormatGL(texture._pixelFormat),
            getPixelTypeGL(texture._pixelFormat),
            layer.pixels->data());
    }
}

int Texture::Upload::refreshCubeMap() {
    int levels = 0;
    for (int i = 0; i < kNumCubeFaces; ++i) {
        const Layer *layer = texture._layers.size() > i ? &texture._layers[i] : nullptr;
        int faceLevels = uploadLayer(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, layer);
        levels = i == 0 ? faceLevels : std::min(levels, faceLevels);
    }
    return levels;
}

int Texture::Upload::uploadLayer(uint32_t target, const Layer *layer) {
    const ByteBuffer *base = layer ? layer->pixels.get() : nullptr;
    uploadLevel(target, 0, texture._width, texture._height, base);
    int level = 1;
    if (layer) {
        for (const auto &mip : layer->mips) {
            uploadLevel(target, level, std::max(1, texture._width >> level), std::max(1, texture._height >> level), mip.get());
            ++level;
        }
    }
    return level;
}

void Texture::Upload::uploadLevel(uint32_t target, int level, int width, int height, const ByteBuffer *pixels) {
    const void *pixelsData = pixels ? pixels->data() : nullptr;
    size_t pixelsSize = pixels ? pixels->size() : 0;
    switch (texture._pixelFormat) {
    case PixelFormat::DXT1:
    case PixelFormat::DXT5:
        glCompressedTexImage2D(
            target,
            level,
            getInternalPixelFormatGL(texture._pixelFormat),
            width, height,
            0,
            pixelsSize, pixelsData);
        break;
    default:
        glTexImage2D(
            target,
            level,
            getInternalPixelFormatGL(texture._pixelFormat),
            width, height,
            0,
            getPixelFormatGL(texture._pixelFormat),
            getPixelTypeGL(texture._pixelFormat),
            pixelsData);
        break;
    }
}

void Texture::Upload::refreshCubeMapArray() {
    // TODO: fill with pixel data
    int numLayers = static_cast<int>(texture._layers.size());
    glTexImage3D(
        GL_TEXTURE_CUBE_MAP_ARRAY,
        0,
        getInternalPixelFormatGL(texture._pixelFormat),
        texture._width, texture._height, numLayers,
        0,
        getPixelFormatGL(texture._pixelFormat),
        getPixelTypeGL(texture._pixelFormat),
        nullptr);
}

void Texture::readPixels(void *pixels) const {
    glGetTexImage(GL_TEXTURE_2D, 0, getPixelFormatGL(_pixelFormat), getPixelTypeGL(_pixelFormat), pixels);
}

} // namespace graphics

} // namespace reone
