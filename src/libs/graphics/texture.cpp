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

#include "reone/graphics/texture.h"

#include "reone/graphics/uniforms.h"
#include "reone/system/exception/notimplemented.h"
#include "reone/system/threadutil.h"

namespace reone {

namespace graphics {

int Texture::imageFeatureMask() const {
    return _features.blending == Blending::PunchThrough ? UniformsFeatureFlags::punchthrough : 0;
}

void Texture::init() {
    if (_inited) {
        return;
    }
    checkMainThread();

    initStorage();

    _inited = true;
    for (auto &frame : _cubeFrames) {
        frame->init();
    }
}

void Texture::setAnisotropy(float anisotropy) {
    _properties.anisotropy = anisotropy;
    for (auto &frame : _cubeFrames) {
        frame->setAnisotropy(anisotropy);
    }
}

Texture &Texture::cubeFrame(int index) {
    if (index <= 0 || index > static_cast<int>(_cubeFrames.size())) {
        return *this;
    }
    return *_cubeFrames[index - 1];
}

void Texture::clear(int w, int h, PixelFormat format, int numLayers, bool refresh) {
    _width = w;
    _height = h;
    _pixelFormat = format;

    _layers.clear();
    _layers.resize(numLayers);

    if (refresh) {
        this->refresh();
    }
}

void Texture::setPixels(int w, int h, PixelFormat format, Layer layer, bool refresh) {
    setPixels(w, h, format, std::vector<Layer> {std::move(layer)}, refresh);
}

void Texture::setPixels(int w, int h, PixelFormat format, std::vector<Layer> layers, bool refresh) {
    if (layers.empty()) {
        throw std::invalid_argument("layers is empty");
    }
    _width = w;
    _height = h;
    _pixelFormat = format;
    _layers = std::move(layers);

    if (refresh) {
        this->refresh();
    }
}

void Texture::flushGPUToCPU() {
    if (!is2D()) {
        throw NotImplementedException("Flushing is only supported for 2D textures");
    }
    if (_layers.empty()) {
        _layers.push_back(Texture::Layer());
    }
    auto &layer = _layers.front();
    if (!layer.pixels) {
        layer.pixels = std::make_shared<ByteBuffer>();
    }
    int bpp;
    switch (_pixelFormat) {
    case PixelFormat::R8:
        bpp = 1;
        break;
    case PixelFormat::R16F:
        bpp = 1 * 4;
        break;
    case PixelFormat::RG8:
        bpp = 2 * 1;
        break;
    case PixelFormat::RG16F:
        bpp = 2 * 4;
        break;
    case PixelFormat::RGB8:
    case PixelFormat::BGR8:
        bpp = 3 * 1;
        break;
    case PixelFormat::RGB16F:
        bpp = 3 * 4;
        break;
    case PixelFormat::RGBA8:
    case PixelFormat::BGRA8:
        bpp = 4 * 1;
        break;
    case PixelFormat::RGBA16F:
        bpp = 4 * 4;
        break;
    default:
        throw NotImplementedException(str(boost::format("Flushing texture of pixel format %d not implemented") % static_cast<int>(_pixelFormat)));
    }
    layer.pixels->resize(bpp * _width * _height);

    readPixels(layer.pixels->data());
}

} // namespace graphics

} // namespace reone
