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

#include "reone/audio/context.h"

namespace reone::audio {

bool Context::rendersObstruction() const { return false; }

void Context::init() {}
void Context::deinit() {}

// The mixer also uses these for range checks and prioritization.
void Context::setListenerPosition(glm::vec3 position) {
    _listenerPosition = position;
}

void Context::setListenerOrientation(glm::vec3 forward, glm::vec3 up) {
    _listenerForward = forward;
    _listenerUp = up;
}

void Context::setListenerGain(float) {}
void Context::setEnvironment(Environment) {}
void Context::setReverbOn(bool) {}
void Context::setReverbSend(AudioSource &, float) {}
void Context::stopDistanceAttenuation(AudioSource &) {}
void Context::setObstruction(AudioSource &, float) {}
void Context::setAirAbsorption(AudioSource &, float) {}

} // namespace reone::audio
