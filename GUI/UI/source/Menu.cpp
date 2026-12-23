/*
 * Copyright 2026 NXP
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "Menu.hpp"

#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtx/transform.hpp>

Menu::Menu(std::shared_ptr<ProgramGain> program, std::string file, int32_t x, int32_t y, int32_t width, int32_t height)
    : Image { program, file, x, y, width, height }
    , mSelector { program, "Selector.png", x, y - 76, 302, 76 }
    , mLastItemY { y }
{
}

void Menu::Render(const glm::mat4& transform)
{
    Image::Render(transform);

    if (mIsOpened) {
        for (auto item : mItems) {
            item->Render(transform);
        }
        mSelector.Render(transform * glm::translate(glm::vec3(0.0f, -mSelected * mSelector.GetSize().y, 0.0f)));
    }
}

bool Menu::ProcessEvent(std::shared_ptr<Events> events, const Event& event)
{
    if (IsClicked(event)) {
        mIsOpened = !mIsOpened;
        return true;
    }
    if (mIsOpened) {
        int32_t i = 0;
        for (auto item : mItems) {
            bool consumed = item->ProcessEvent(events, event);
            if (consumed) {
                mIsOpened = false;
                return true;
            }
        }
    }
    return false;
}

void Menu::AddItem(std::string file, int32_t width, int32_t height, EventType eventType)
{
    mLastItemY -= height;
    mItems.push_back(std::make_shared<Button>(mProgramTexture, file, mPosition.x, mLastItemY, width, height, eventType));
}

void Menu::Select(int32_t row)
{
    mSelected = row;
}
