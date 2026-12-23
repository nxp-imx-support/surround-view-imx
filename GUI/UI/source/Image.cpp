/*
 * Copyright 2026 NXP
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "Image.hpp"

#include "AssetManager.hpp"
#include "FilesName.hpp"
#include "Log.hpp"
#include "Programs.hpp"
#include "Texture.hpp"

#include <opencv2/opencv.hpp>

Image::Image(std::shared_ptr<ProgramGain> program, std::string file, int32_t x, int32_t y, int32_t width, int32_t height, Format format)
    : Item2D(x, y, width, height)
    , mProgramTexture(program)
    , mColorMultiply(color::White)
{
    std::string filePath = AssetManager::GetPath(UI_DIR + file);

    cv::Mat image;
    switch (format) {
    case Format::GREY8:
        image = cv::imread(filePath, cv::IMREAD_GRAYSCALE);
        break;
    case Format::RGB8:
        image = cv::imread(filePath, cv::IMREAD_COLOR);
        cv::cvtColor(image, image, cv::COLOR_RGB2BGR);
        break;
    case Format::RGBA8:
        image = cv::imread(filePath, cv::IMREAD_UNCHANGED);
        cv::cvtColor(image, image, cv::COLOR_RGBA2BGRA);
        break;
    default:
        LogError("Unknown Image format");
        break;
    }

    mTexture = std::make_shared<Texture>(image.cols, image.rows);
    mTexture->SetData(format, image.data);
}

void Image::Render(const glm::mat4& transform)
{
    mProgramTexture->Use();
    mProgramTexture->SetGain(glm::value_ptr(mColorMultiply));
    mProgramTexture->SetTexture(mTexture);
    mProgramTexture->SetTransform(glm::value_ptr(transform * mTransform));
    Item2D::Render(transform);
}

void Image::SetColor(const glm::vec4& color)
{
    mColorMultiply = color;
}
