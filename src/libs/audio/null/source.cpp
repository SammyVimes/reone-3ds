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

namespace reone::audio {

// Playback finishes immediately. Keep a source created paused alive
// until it is resumed or stopped, as the mixer expects.
void AudioSource::init() {
    _pending.reset();
}

void AudioSource::deinit() {}
void AudioSource::render() {}
void AudioSource::play() {
    _playing = false;
    _paused = false;
}

void AudioSource::stop() {
    _playing = false;
    _pending.reset();
}

void AudioSource::pause() {
    _paused = true;
}

void AudioSource::resume() {
    play();
}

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

} // namespace reone::audio
