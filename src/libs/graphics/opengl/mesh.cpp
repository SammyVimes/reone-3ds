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

#include "glad/gl.h"

#include "reone/graphics/mesh.h"

#include "reone/graphics/statistic.h"
#include "reone/system/threadutil.h"

namespace reone {

namespace graphics {

void Mesh::initBuffers() {
    std::vector<uint16_t> indices;
    indices.reserve(3 * _faces.size());
    for (auto &face : _faces) {
        indices.push_back(face.vertices[0]);
        indices.push_back(face.vertices[1]);
        indices.push_back(face.vertices[2]);
    }

    glGenBuffers(1, &_vboId);
    glGenBuffers(1, &_iboId);

    glGenVertexArrays(1, &_vaoId);
    glBindVertexArray(_vaoId);
    if (!_vertexData.empty()) {
        glBindBuffer(GL_ARRAY_BUFFER, _vboId);
        glBufferData(GL_ARRAY_BUFFER, _vertexData.size() * sizeof(float), &_vertexData[0], GL_STATIC_DRAW);
    }
    if (!indices.empty()) {
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, _iboId);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(uint16_t), &indices[0], GL_STATIC_DRAW);
    }

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, _vertexLayout.stride, reinterpret_cast<void *>(0));
    if (_vertexLayout.offNormals != -1) {
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, _vertexLayout.stride, reinterpret_cast<void *>(static_cast<size_t>(_vertexLayout.offNormals)));
    }
    if (_vertexLayout.offUV1 != -1) {
        glEnableVertexAttribArray(2);
        glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, _vertexLayout.stride, reinterpret_cast<void *>(static_cast<size_t>(_vertexLayout.offUV1)));
    }
    if (_vertexLayout.offUV2 != -1) {
        glEnableVertexAttribArray(3);
        glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, _vertexLayout.stride, reinterpret_cast<void *>(static_cast<size_t>(_vertexLayout.offUV2)));
    }
    if (_vertexLayout.offTanSpace != -1) {
        // Bitangents
        glEnableVertexAttribArray(4);
        glVertexAttribPointer(4, 3, GL_FLOAT, GL_FALSE, _vertexLayout.stride, reinterpret_cast<void *>(static_cast<size_t>(_vertexLayout.offTanSpace)));
        // Tangents
        glEnableVertexAttribArray(5);
        glVertexAttribPointer(5, 3, GL_FLOAT, GL_FALSE, _vertexLayout.stride, reinterpret_cast<void *>(static_cast<size_t>(_vertexLayout.offTanSpace + 3 * sizeof(float))));
        // Normals
        glEnableVertexAttribArray(6);
        glVertexAttribPointer(6, 3, GL_FLOAT, GL_FALSE, _vertexLayout.stride, reinterpret_cast<void *>(static_cast<size_t>(_vertexLayout.offTanSpace + 6 * sizeof(float))));
    }
    if (_vertexLayout.offBoneIndices != -1) {
        glEnableVertexAttribArray(7);
        glVertexAttribPointer(7, 4, GL_FLOAT, GL_FALSE, _vertexLayout.stride, reinterpret_cast<void *>(static_cast<size_t>(_vertexLayout.offBoneIndices)));
    }
    if (_vertexLayout.offBoneWeights != -1) {
        glEnableVertexAttribArray(8);
        glVertexAttribPointer(8, 4, GL_FLOAT, GL_FALSE, _vertexLayout.stride, reinterpret_cast<void *>(static_cast<size_t>(_vertexLayout.offBoneWeights)));
    }
    if (_vertexLayout.offMaterial != -1) {
        glEnableVertexAttribArray(9);
        glVertexAttribPointer(9, 1, GL_FLOAT, GL_FALSE, _vertexLayout.stride, reinterpret_cast<void *>(static_cast<size_t>(_vertexLayout.offMaterial)));
    }

    glBindVertexArray(0);
}

void Mesh::updateBuffers() {
    glBindVertexArray(_vaoId);
    glBindBuffer(GL_ARRAY_BUFFER, _vboId);
    glBufferData(GL_ARRAY_BUFFER, _vertexData.size() * sizeof(float), _vertexData.data(), GL_DYNAMIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, _iboId);
    auto indexBytes = static_cast<GLsizeiptr>(3 * _faces.size() * sizeof(uint16_t));
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indexBytes, nullptr, GL_DYNAMIC_DRAW);
    if (indexBytes > 0) {
        auto indices = static_cast<uint16_t *>(glMapBufferRange(GL_ELEMENT_ARRAY_BUFFER, 0, indexBytes, GL_MAP_WRITE_BIT | GL_MAP_INVALIDATE_BUFFER_BIT));
        for (const auto &face : _faces) {
            *indices++ = face.vertices[0];
            *indices++ = face.vertices[1];
            *indices++ = face.vertices[2];
        }
        glUnmapBuffer(GL_ELEMENT_ARRAY_BUFFER);
    }
    glBindVertexArray(0);
}

void Mesh::streamVertexData(const std::vector<float> &data) {
    checkMainThread();
    if (data.empty()) {
        return;
    }
    glBindBuffer(GL_ARRAY_BUFFER, _vboId);
    glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(data.size() * sizeof(float)), data.data(), GL_STREAM_DRAW);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void Mesh::deinit() {
    if (!_inited) {
        return;
    }
    checkMainThread();
    glDeleteVertexArrays(1, &_vaoId);
    glDeleteBuffers(1, &_iboId);
    glDeleteBuffers(1, &_vboId);
    _inited = false;
}

void Mesh::draw(IStatistic &statistic) {
    glBindVertexArray(_vaoId);
    glDrawElements(
        GL_TRIANGLES,
        static_cast<GLsizei>(3 * _faces.size()),
        GL_UNSIGNED_SHORT,
        nullptr);
    statistic.incrementDrawCalls();
}

void Mesh::drawFaces(int count, IStatistic &statistic) {
    glBindVertexArray(_vaoId);
    glDrawElements(
        GL_TRIANGLES,
        static_cast<GLsizei>(3 * std::clamp(count, 0, static_cast<int>(_faces.size()))),
        GL_UNSIGNED_SHORT,
        nullptr);
    statistic.incrementDrawCalls();
}

void Mesh::drawInstanced(int count, IStatistic &statistic) {
    glBindVertexArray(_vaoId);
    glDrawElementsInstanced(
        GL_TRIANGLES,
        static_cast<GLsizei>(3 * _faces.size()),
        GL_UNSIGNED_SHORT,
        nullptr,
        count);
    statistic.incrementDrawCalls();
}

} // namespace graphics

} // namespace reone
