/*
 * Copyright 2026 NXP
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "Viewport.hpp"

#include "Graphics.hpp"
#include "Log.hpp"

#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtx/transform.hpp>

Viewport::Viewport(uint32_t x, uint32_t y, uint32_t width, uint32_t height)
    : mX(x)
    , mY(y)
    , mWidth(width)
    , mHeight(height)
{
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDisable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glEnable(GL_CULL_FACE);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    SetFull();

    mTransform = glm::translate(glm::vec3(-1.0f, -1.0f, 0.0f)) * glm::scale(glm::vec3(2.0f / mWidth, 2.0f / mHeight, 1.0f));
}

void Viewport::SetFull()
{
    SetCustom(mX, mY, mWidth, mHeight);
}

void Viewport::SetCorner(uint32_t id)
{
    SetCustom(mX + (id & 1U) * mWidth / 2, mY + ((id >> 1U) & 1U) * mHeight / 2, mWidth / 2, mHeight / 2);
}

void Viewport::SetCustom(uint32_t x, uint32_t y, uint32_t width, uint32_t height)
{
    glViewport(x, y, width, height);
}

uint32_t Viewport::GetX()
{
    return mX;
}

uint32_t Viewport::GetY()
{
    return mY;
}

uint32_t Viewport::GetWidth()
{
    return mWidth;
}

uint32_t Viewport::GetHeight()
{
    return mHeight;
}

glm::mat4& Viewport::GetTransform()
{
    return mTransform;
}
