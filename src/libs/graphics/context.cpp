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

#include "reone/graphics/context.h"

#include <algorithm>
#include <cmath>

#include "reone/system/threadutil.h"

namespace reone {

namespace graphics {

void Context::init() {
    if (_inited) {
        return;
    }
    checkMainThread();
    _viewports.push(initBackend());

    setDepthTestMode(DepthTestMode::LessOrEqual);
    _depthTestModes.push(DepthTestMode::LessOrEqual);

    setDepthMask(true);
    _depthMasks.push(true);

    setPolygonMode(PolygonMode::Fill);
    _polygonModes.push(PolygonMode::Fill);

    setFaceCullMode(FaceCullMode::None);
    _faceCullModes.push(FaceCullMode::None);

    setBlendMode(BlendMode::None);
    _blendModes.push(BlendMode::None);

    _inited = true;
}

void Context::pushViewport(glm::ivec4 viewport) {
    setViewport(viewport);
    _viewports.push(std::move(viewport));
}

void Context::pushDepthTestMode(DepthTestMode mode) {
    setDepthTestMode(mode);
    _depthTestModes.push(mode);
}

void Context::pushDepthMask(bool enabled) {
    setDepthMask(enabled);
    _depthMasks.push(enabled);
}

void Context::pushPolygonMode(PolygonMode mode) {
    setPolygonMode(mode);
    _polygonModes.push(mode);
}

void Context::pushFaceCullMode(FaceCullMode mode) {
    setFaceCullMode(mode);
    _faceCullModes.push(mode);
}

void Context::pushBlendMode(BlendMode mode) {
    setBlendMode(mode);
    _blendModes.push(mode);
}

void Context::popViewport() {
    _viewports.pop();
    setViewport(_viewports.top());
}

void Context::popDepthTestMode() {
    _depthTestModes.pop();
    setDepthTestMode(_depthTestModes.top());
}

void Context::popDepthMask() {
    _depthMasks.pop();
    setDepthMask(_depthMasks.top());
}

void Context::popPolygonMode() {
    _polygonModes.pop();
    setPolygonMode(_polygonModes.top());
}

void Context::popFaceCullMode() {
    _faceCullModes.pop();
    setFaceCullMode(_faceCullModes.top());
}

void Context::popBlendMode() {
    _blendModes.pop();
    setBlendMode(_blendModes.top());
}

void Context::withViewport(glm::ivec4 viewport, const std::function<void()> &block) {
    if (_viewports.top() == viewport) {
        block();
        return;
    }
    pushViewport(std::move(viewport));
    block();
    popViewport();
}

void Context::withScissorTest(const glm::ivec4 &bounds, const std::function<void()> &block) {
    withScissor(bounds, true, block);
}

void Context::withScissorTestNoClear(
    const glm::ivec4 &bounds,
    const std::function<void()> &block) {

    withScissor(bounds, false, block);
}

void Context::withDepthTestMode(DepthTestMode mode, const std::function<void()> &block) {
    if (_depthTestModes.top() == mode) {
        block();
        return;
    }
    setDepthTestMode(mode);
    _depthTestModes.push(mode);

    block();

    _depthTestModes.pop();
    setDepthTestMode(_depthTestModes.top());
}

void Context::withDepthMask(bool enabled, const std::function<void()> &block) {
    if (_depthMasks.top() == enabled) {
        block();
        return;
    }
    setDepthMask(enabled);
    _depthMasks.push(enabled);

    block();

    _depthMasks.pop();
    setDepthMask(_depthMasks.top());
}

void Context::withPolygonMode(PolygonMode mode, const std::function<void()> &block) {
    if (_polygonModes.top() == mode) {
        block();
        return;
    }
    pushPolygonMode(mode);
    block();
    popPolygonMode();
}

void Context::withFaceCullMode(FaceCullMode mode, const std::function<void()> &block) {
    if (_faceCullModes.top() == mode) {
        block();
        return;
    }
    pushFaceCullMode(mode);
    block();
    popFaceCullMode();
}

void Context::withBlendMode(BlendMode mode, const std::function<void()> &block) {
    if (_blendModes.top() == mode) {
        block();
        return;
    }
    pushBlendMode(mode);
    block();
    popBlendMode();
}

void Context::setScreenPixelSize(glm::ivec2 pixelSize) {
    if (_viewports.size() != 1 || pixelSize.x <= 0 || pixelSize.y <= 0) {
        return;
    }
    glm::ivec4 viewport {0, 0, pixelSize.x, pixelSize.y};
    // Unless stretched, the screen keeps its shape: as large as fits,
    // centred, with black bars beside it or above and below.
    if (!_options.stretch && _options.width > 0 && _options.height > 0) {
        const float scale = std::min(
            pixelSize.x / static_cast<float>(_options.width),
            pixelSize.y / static_cast<float>(_options.height));
        const int width = std::min(pixelSize.x, static_cast<int>(std::lround(_options.width * scale)));
        const int height = std::min(pixelSize.y, static_cast<int>(std::lround(_options.height * scale)));
        viewport = {(pixelSize.x - width) / 2, (pixelSize.y - height) / 2, width, height};
    }
    _viewports.top() = viewport;
    setViewport(viewport);
}

glm::vec2 screenPixelScale(const IContext &context, const glm::ivec2 &screenSize) {
    const glm::ivec4 &viewport = context.viewport();
    return {
        screenSize.x > 0 && viewport.z > 0 ? viewport.z / static_cast<float>(screenSize.x) : 1.0f,
        screenSize.y > 0 && viewport.w > 0 ? viewport.w / static_cast<float>(screenSize.y) : 1.0f};
}

void withScissorRect(IContext &context, const glm::ivec2 &screenSize, const glm::ivec4 &rect, const std::function<void()> &block, bool clear) {
    const glm::ivec4 &viewport = context.viewport();
    const glm::vec2 scale = screenPixelScale(context, screenSize);
    const int left = viewport.x + static_cast<int>(std::floor(rect.x * scale.x));
    const int right = viewport.x + static_cast<int>(std::ceil((rect.x + rect.z) * scale.x));
    const int bottom = viewport.y + static_cast<int>(std::floor((screenSize.y - (rect.y + rect.w)) * scale.y));
    const int top = viewport.y + static_cast<int>(std::ceil((screenSize.y - rect.y) * scale.y));
    const glm::ivec4 bounds {left, bottom, std::max(0, right - left), std::max(0, top - bottom)};
    if (clear) {
        context.withScissorTest(bounds, block);
    } else {
        context.withScissorTestNoClear(bounds, block);
    }
}

} // namespace graphics

} // namespace reone
