/*
 * Copyright 2017, 2022, 2026 NXP
 * SPDX-License-Identifier: BSD-3-Clause
 */

#pragma once

#include "Programs.hpp"

#include <memory>
#include <string>

// Font parameters
#define FONT_SPACING 25
#define FONT_TEX_GLYPH_COUNT 16
#define FONT_TEX_GLYPH_TOTAL_COUNT FONT_TEX_GLYPH_COUNT* FONT_TEX_GLYPH_COUNT
#define FONT_TEX_SIZE 512
#define FONT_TEX_GLYPH_SIZE FONT_TEX_SIZE / FONT_TEX_GLYPH_COUNT

class Image;
class Viewport;

class FontRenderer
{
public:
    FontRenderer(std::shared_ptr<Viewport> viewport, std::string atlas);
    virtual ~FontRenderer() = default;

    void RenderText(const char* text, int32_t x, int32_t y);

protected:
    void SetGlyph(int glyphId);

    std::shared_ptr<Viewport> mViewport;
    std::shared_ptr<ProgramGain> mProgram;
    std::shared_ptr<Image> mFontImage;
};
