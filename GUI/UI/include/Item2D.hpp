/*
 * Copyright 2026 NXP
 * SPDX-License-Identifier: BSD-3-Clause
 */

#pragma once

#include "Events.hpp"
#include "Mesh.hpp"
#include "Point.hpp"

#include <glm/gtc/type_ptr.hpp>

class Item2D
{
public:
    Item2D(int32_t x, int32_t y, int32_t width, int32_t height);
    virtual ~Item2D() = default;

    virtual void Render(const glm::mat4& transform);
    bool IsClicked(const Event& event);
    virtual bool ProcessEvent(std::shared_ptr<Events> events, const Event& event);

    Point GetPosition();
    Point GetSize();
    void SetROI(float left, float top, float right, float bottom);

protected:
    Point mPosition;
    Point mSize;
    Mesh mMesh;
    glm::mat4 mTransform;
};
