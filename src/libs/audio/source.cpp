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

#include "reone/audio/source.h"

#include "reone/audio/clip.h"

namespace reone::audio {

bool AudioSource::isWithinRange(const glm::vec3 &listener) const {
    return !_position || !_cutoffDistance || isWithinRange(*_position, *_cutoffDistance, listener);
}

bool AudioSource::isWithinRange(const glm::vec3 &position, float cutoffDistance, const glm::vec3 &listener) {
    return glm::length(listener - position) <= cutoffDistance;
}

void AudioSource::startPaused() {
    _playing = true;
    _paused = true;
}

float AudioSource::duration() const {
    return _stream ? _stream->duration() : 0.0f;
}

} // namespace reone::audio
