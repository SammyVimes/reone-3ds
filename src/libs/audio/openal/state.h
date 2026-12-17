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

#pragma once

namespace reone::audio::backend {

struct ContextState {
    /**
     * OpenAL's device and context. They are held opaque so that this header
     * needs no OpenAL, whose implementations name the two types differently.
     */
    void *_device {nullptr};
    void *_context {nullptr};

    /** See setReverbOn. */
    bool _reverbOn {true};
    /** The reverb effect and the slot that renders it; 0 at ReverbTier::None. */
    uint32_t _reverbEffect {0};
    uint32_t _reverbSlot {0};
    /** The filter a reverb send carries its gain in. */
    uint32_t _reverbSendFilter {0};
    /** The filter an obstructed source's direct path goes through. */
    uint32_t _obstructionFilter {0};
    /** Each source can be given its own distance model. */
    bool _sourceDistanceModels {false};
};

struct AudioSourceState {
    std::vector<uint32_t> _buffers;
    bool _streaming {false};
    uint32_t _source {0};
    int _nextFrame {0};
    int _nextBuffer {0};

    bool _playingDirty {false};
    bool _positionDirty {false};
};

} // namespace reone::audio::backend
