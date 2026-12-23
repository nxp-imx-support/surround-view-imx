/*
 * Copyright 2026 NXP
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "Graphics.hpp"

#include "Log.hpp"

GLuint Graphics::GetGLFormat(Format format)
{
    GLenum glFormat;
    switch (format) {
    case Format::GREY8:
        glFormat = GL_LUMINANCE;
        break;
    case Format::RGB8:
        glFormat = GL_RGB;
        break;
    case Format::RGBA8:
        glFormat = GL_RGBA;
        break;
    default:
        glFormat = GL_RGB;
        break;
    }
    return glFormat;
}

GLenum Graphics::GetGLInternalFormat(Format format)
{
    // Assume always using uint_8 data type
    GLenum glInternalFormat;
    switch (format) {
    case Format::GREY8:
        glInternalFormat = GL_LUMINANCE;
        break;
    case Format::RGB8:
        glInternalFormat = GL_RGB8;
        break;
    case Format::RGBA8:
        glInternalFormat = GL_RGBA8;
        break;
    default:
        glInternalFormat = GL_RGB8;
        break;
    }
    return glInternalFormat;
}

void Graphics::Clear(float r, float g, float b, float a)
{
    glClearColor(r, g, b, a);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Graphics::BindFramebuffer(uint32_t id)
{
    glBindFramebuffer(GL_FRAMEBUFFER, id);
}

void Graphics::BindFramebufferDefault()
{
    BindFramebuffer(0);
}

void Graphics::Finish(void)
{
    glFinish();
}
