/*
 * Copyright 2026 NXP
 * SPDX-License-Identifier: BSD-3-Clause
 */

#pragma once

#include "Item2D.hpp"

class Texture;
class ProgramGain;

class Image : public Item2D
{
public:
    Image(std::shared_ptr<ProgramGain> program, std::string file, int32_t x, int32_t y, int32_t width, int32_t height, Format format = Format::RGBA8);
    virtual ~Image() = default;

    virtual void Render(const glm::mat4& transform) override;
    void SetColor(const glm::vec4& color);

protected:
    std::shared_ptr<Texture> mTexture;
    std::shared_ptr<ProgramGain> mProgramTexture;
    glm::vec4 mColorMultiply;
};
