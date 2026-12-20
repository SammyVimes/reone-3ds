/* Copyright (c) 2026 The reone project contributors */

#include <gtest/gtest.h>

#include "reone/graphics/context.h"
#include "reone/graphics/shaderregistry.h"
#include "reone/graphics/texture.h"
#include "reone/resource/provider/shaders.h"
#include "reone/resource/resources.h"
#include "reone/system/threadutil.h"

using namespace reone;
using namespace reone::graphics;

TEST(NullGraphics, runs_draw_callbacks_and_restores_state_without_a_window) {
    markMainThread();
    GraphicsOptions options;
    options.width = 400;
    options.height = 240;
    Context context(options);
    context.init();
    context.withViewport({0, 0, 64, 64}, [&] {
        EXPECT_EQ(glm::ivec4(0, 0, 64, 64), context.viewport());
    });
    EXPECT_EQ(glm::ivec4(0, 0, 400, 240), context.viewport());
    bool called = false;
    context.withScissorTest({0, 0, 10, 10}, [&] {
        context.withDepthMask(false, [&] {
            EXPECT_FALSE(context.depthMask());
            called = true;
        });
    });
    EXPECT_TRUE(called);
    EXPECT_TRUE(context.depthMask());

    auto image = context.captureScreen(40, 24);
    ASSERT_TRUE(image);
    EXPECT_EQ(ByteBuffer(40 * 24 * 3), *image->layers().at(0).pixels);
}

TEST(NullGraphics, registers_programs_without_shader_assets) {
    GraphicsOptions options;
    ShaderRegistry registry;
    resource::Resources empty;
    resource::Shaders shaders(options, registry, empty);
    shaders.init();
    EXPECT_NO_THROW(registry.get(ShaderProgramId::mvpTexture).use());
    EXPECT_NO_THROW(registry.get(ShaderProgramId::retroOpaqueModel).use());
    EXPECT_NO_THROW(registry.get(ShaderProgramId::postGamma).use());
    EXPECT_THROW(registry.get("missing"), std::runtime_error);
}
