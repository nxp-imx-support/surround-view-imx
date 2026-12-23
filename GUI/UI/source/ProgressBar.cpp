/*
 * Copyright 2026 NXP
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "ProgressBar.hpp"

#include "AssetManager.hpp"
#include "FilesName.hpp"
#include "Log.hpp"
#include "Programs.hpp"
#include "Texture.hpp"

#include <glm/gtx/transform.hpp>
#include <opencv2/opencv.hpp>

static const float KeyRes = 100.0f;

ProgressBar::ProgressBar(std::shared_ptr<ProgramTextureColorX> program,
    std::string file, int32_t x, int32_t y, int32_t width, int32_t height)
    : Item2D(x, y, width, height)
    , mProgramTextureX(program)
{
    std::string filePath = AssetManager::GetPath(UI_DIR + file);
    cv::Mat image = cv::imread(filePath, cv::IMREAD_UNCHANGED);
    cv::cvtColor(image, image, cv::COLOR_RGBA2BGRA);
    mTexture = std::make_shared<Texture>(image.cols, image.rows);
    mTexture->SetData(Format::RGBA8, image.data);

    AddKey(0.0f, 0);
    AddKey(1.0f, width);
}

void ProgressBar::Render(const glm::mat4& transform)
{
    auto s0 = mKeys.upper_bound(Key(mT));
    auto s1 = s0--;

    float t = (mT - PerRes(s0->first)) / (float)(PerRes(s1->first) - PerRes(s0->first));
    float x = (1.0f - t) * s0->second + t * s1->second;

    mProgramTextureX->Use();
    mProgramTextureX->SetTexture(mTexture);
    mProgramTextureX->SetGain(mColor.r, mColor.g, mColor.b, x / mSize.x);
    mProgramTextureX->SetTransform(glm::value_ptr(transform * mTransform));
    Item2D::Render(transform);
}

void ProgressBar::SetColor(glm::vec4 color)
{
    mColor = color;
}

void ProgressBar::SetProgress(float percent)
{
    mT = percent;
}

void ProgressBar::AddKey(float percent, int32_t x)
{
    mKeys[Key(percent)] = x;
}

int32_t ProgressBar::Key(float percent)
{
    return static_cast<int32_t>(percent * KeyRes + 0.5f);
}

float ProgressBar::PerRes(int32_t key)
{
    return key / KeyRes;
}
