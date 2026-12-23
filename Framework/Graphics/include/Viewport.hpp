/*
 * Copyright 2026 NXP
 * SPDX-License-Identifier: BSD-3-Clause
 */

#pragma once

#include <cinttypes>
#include <glm/gtc/type_ptr.hpp>

class Viewport
{
public:
    Viewport(uint32_t x, uint32_t y, uint32_t width, uint32_t height);
    virtual ~Viewport() = default;

    void SetFull();
    void SetCorner(uint32_t id);
    void SetCustom(uint32_t x, uint32_t y, uint32_t width, uint32_t height);

    uint32_t GetX();
    uint32_t GetY();
    uint32_t GetWidth();
    uint32_t GetHeight();
    glm::mat4& GetTransform();

protected:
    uint32_t mX;
    uint32_t mY;
    uint32_t mWidth;
    uint32_t mHeight;

    glm::mat4 mTransform;
};
