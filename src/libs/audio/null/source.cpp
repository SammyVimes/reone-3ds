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

#include "reone/audio/source.h"

#include "reone/audio/clip.h"

namespace reone::audio {

// Treat silent playback as already finished. The mixer can release its
// slots, and conversations never wait for a nonexistent device to finish.
void AudioSource::init() {
    _pending.reset();
}

void AudioSource::deinit() {}
void AudioSource::render() {}
void AudioSource::play() {}
void AudioSource::stop() {
    _pending.reset();
}
void AudioSource::pause() {}
void AudioSource::resume() {}
void AudioSource::startPaused() {}

void AudioSource::setPosition(glm::vec3 position) {
    _position = position;
}

void AudioSource::setLooping(bool loop) {
    _loop = loop;
}

void AudioSource::setDistances(float, float cutoffDistance) {
    _cutoffDistance = cutoffDistance;
}

void AudioSource::setPitch(float) {}
void AudioSource::setGainScale(float) {}
void AudioSource::setGain(float) {}

float AudioSource::duration() const {
    return _stream ? _stream->duration() : 0.0f;
}

} // namespace reone::audio
