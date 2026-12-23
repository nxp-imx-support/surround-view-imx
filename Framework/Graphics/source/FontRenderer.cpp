/*
 * Copyright 2017, 2026 NXP
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "FontRenderer.hpp"

#include "Image.hpp"
#include "Viewport.hpp"

#include <glm/gtx/transform.hpp>

FontRenderer::FontRenderer(std::shared_ptr<Viewport> viewport, std::string atlas)
    : mViewport(viewport)
{
    mProgram = std::make_shared<ProgramGain>();

    mFontImage = std::make_shared<Image>(mProgram, atlas, 0, 0, FONT_SPACING, FONT_SPACING, Format::GREY8);
    mFontImage->SetColor(color::Green);
}

void FontRenderer::RenderText(const char* text, int32_t x, int32_t y)
{
    glDisable(GL_DEPTH_TEST);

    glm::mat4 transform = glm::translate(glm::vec3(x, y, 0.0f));

    for (const char* p = text; *p != '\0'; p++) {
        SetGlyph(int(*p));
        mFontImage->Render(mViewport->GetTransform() * transform);
        transform = glm::translate(glm::vec3((float)FONT_SPACING, 0.0, 0.0)) * transform;
    }
}

void FontRenderer::SetGlyph(int glyphId)
{
    int i = glyphId / FONT_TEX_GLYPH_COUNT; // i-th row in the font texture
    int j = glyphId % FONT_TEX_GLYPH_COUNT; // j-th column in the font texture

    float normSize = ((float)FONT_TEX_GLYPH_SIZE) / ((float)FONT_TEX_SIZE);

    // Update texture attributes
    float left = (float)j * normSize;
    float right = left + normSize;
    float top = (float)i * normSize;
    float bottom = top + normSize;

    mFontImage->SetROI(left, top, right, bottom);
}
