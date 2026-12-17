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

#include "reone/resource/provider/shaders.h"

#include "reone/graphics/shaderregistry.h"
#include "reone/resource/director.h"

using namespace reone::graphics;

namespace reone::resource {

void ResourceDirector::loadShaderPack() {}

void Shaders::init() {
    if (_inited) {
        return;
    }

    // Keep the registry's lookup and error behavior without reading shader files.
    static constexpr const char *programs[] {
        ShaderProgramId::aabbColor,
        ShaderProgramId::billboard,
        ShaderProgramId::retroOpaqueModel,
        ShaderProgramId::retroGrass,
        ShaderProgramId::retroAABB,
        ShaderProgramId::retroWalkmesh,
        ShaderProgramId::pbrAABB,
        ShaderProgramId::pbrCombine,
        ShaderProgramId::pbrGrass,
        ShaderProgramId::pbrOpaqueModel,
        ShaderProgramId::pbrSSAO,
        ShaderProgramId::pbrSSR,
        ShaderProgramId::pbrWalkmesh,
        ShaderProgramId::dirLightShadows,
        ShaderProgramId::mvpColor,
        ShaderProgramId::mvpIcon,
        ShaderProgramId::mvpTexture,
        ShaderProgramId::mvpTextureArray,
        ShaderProgramId::ndcTexture,
        ShaderProgramId::oitBlend,
        ShaderProgramId::oitModel,
        ShaderProgramId::blendedModelDepth,
        ShaderProgramId::oitParticles,
        ShaderProgramId::oitProjectedBeam,
        ShaderProgramId::pointLightShadows,
        ShaderProgramId::postBoxBlur4,
        ShaderProgramId::postFXAA,
        ShaderProgramId::postGamma,
        ShaderProgramId::postGaussianBlur13,
        ShaderProgramId::postGaussianBlur9,
        ShaderProgramId::postMedianFilter3,
        ShaderProgramId::postMedianFilter5,
        ShaderProgramId::postSharpen,
        ShaderProgramId::postSpeedBlur,
        ShaderProgramId::postVideoEffect,
        ShaderProgramId::postDistortionOverlay,
        ShaderProgramId::text,
        ShaderProgramId::textBillboard,
        ShaderProgramId::pbrIrradiance,
        ShaderProgramId::brdfLUT,
        ShaderProgramId::pbrPrefilter,
        ShaderProgramId::profiler};
    auto program = std::make_shared<ShaderProgram>(std::vector<std::shared_ptr<Shader>> {});
    program->init();
    for (const auto *id : programs) {
        _shaderRegistry.add(id, program);
    }
    _inited = true;
}

} // namespace reone::resource
