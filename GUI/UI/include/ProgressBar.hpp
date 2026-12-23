/*
 * Copyright 2026 NXP
 * SPDX-License-Identifier: BSD-3-Clause
 */

#pragma once

#include "Item2D.hpp"

#include <map>

class Texture;
class ProgramTextureColorX;
class ProgressBar : public Item2D
{
public:
    ProgressBar(std::shared_ptr<ProgramTextureColorX> program,
        std::string file, int32_t x, int32_t y, int32_t width, int32_t height);
    virtual ~ProgressBar() = default;

    virtual void Render(const glm::mat4& transform) override;

    void SetColor(glm::vec4 color);
    // Set normalized progress [0.0f, 1.0f]
    void SetProgress(float percent);
    void AddKey(float percent, int32_t x);

protected:
    float mT = 0.0f;
    std::map<int32_t, int32_t> mKeys;
    glm::vec4 mColor = color::Green;
    std::shared_ptr<Texture> mTexture;
    std::shared_ptr<ProgramTextureColorX> mProgramTextureX;

    int32_t Key(float percent);
    float PerRes(int32_t key);
};
