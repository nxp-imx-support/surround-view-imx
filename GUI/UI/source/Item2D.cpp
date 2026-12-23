/*
 * Copyright 2026 NXP
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "Item2D.hpp"

#include <glm/gtx/transform.hpp>

Item2D::Item2D(int32_t x, int32_t y, int32_t width, int32_t height)
    : mPosition { x, y }
    , mSize { width, height }
{
    mMesh.LoadQuad();
    // Consider coordinate centered on bottom-left corner
    mTransform = glm::translate(glm::vec3(x, y, 0.0f)) * glm::scale(glm::vec3(width / 2.0f, height / 2.0f, 1.0f)) * glm::translate(glm::vec3(1.0f, 1.0f, 0.0f));
}

void Item2D::Render(const glm::mat4& transform)
{
    mMesh.Render();
}

bool Item2D::IsClicked(const Event& event)
{
    return (event.Type == EventType::MousePress
        && event.MousePos.x >= mPosition.x
        && event.MousePos.x < (mPosition.x + mSize.x)
        && event.MousePos.y >= mPosition.y
        && event.MousePos.y < (mPosition.y + mSize.y));
}

bool Item2D::ProcessEvent(std::shared_ptr<Events> events, const Event& event)
{
    return false;
}

Point Item2D::GetPosition()
{
    return mPosition;
}

Point Item2D::GetSize()
{
    return mSize;
}

void Item2D::SetROI(float left, float top, float right, float bottom)
{
    // Set Quad texture coordinates
    float2 texAttribs[] = { { left, top }, { left, bottom }, { right, top }, { right, bottom } };
    mMesh.LoadTexCoord(texAttribs, 4);
}
