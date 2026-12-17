/* Copyright (c) 2026 The reone project contributors */

#include <gtest/gtest.h>

#include "reone/audio/clip.h"
#include "reone/audio/context.h"
#include "reone/audio/mixer.h"
#include "reone/audio/source.h"
#include "reone/system/threadutil.h"

using namespace reone;
using namespace reone::audio;

TEST(NullAudio, keeps_listener_and_clip_state_without_holding_mixer_slots) {
    markMainThread();
    Context listener;
    listener.init();
    listener.setListenerPosition({1, 2, 3});
    EXPECT_EQ(glm::vec3(1, 2, 3), listener.listenerPosition());
    EXPECT_FALSE(listener.rendersObstruction());
    EXPECT_EQ(ReverbTier::None, listener.reverbTier());

    AudioOptions options;
    AudioMixer mixer(options, listener);
    auto clip = std::make_shared<AudioClip>();
    clip->add({{1, 1000, SampleType::Uint8}, ByteBuffer(1000)});
    auto voice = mixer.play(clip, AudioType::Voice, std::nullopt);
    ASSERT_TRUE(voice);
    EXPECT_FLOAT_EQ(1.0f, voice->duration());
    EXPECT_FALSE(voice->isPlaying());
    voice->setDistances(1, 3);
    voice->setPosition({5, 2, 3});
    EXPECT_FALSE(voice->isWithinRange(listener.listenerPosition()));
    mixer.render();
    EXPECT_EQ(1, voice.use_count());
}

TEST(NullAudio, a_source_created_paused_ends_on_resume_or_stop) {
    AudioSource source(std::make_shared<AudioClip>());
    source.startPaused();
    EXPECT_TRUE(source.isPlaying());
    source.resume();
    EXPECT_FALSE(source.isPlaying());
    source.startPaused();
    source.stop();
    EXPECT_FALSE(source.isPlaying());
}
