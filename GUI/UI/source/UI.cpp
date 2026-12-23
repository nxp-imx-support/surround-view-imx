/*
 * Copyright 2026 NXP
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "UI.hpp"

#include "Button.hpp"
#include "Image.hpp"
#include "Menu.hpp"
#include "ProgressBar.hpp"

UI::UI()
{
    mProgramTexture = std::make_shared<ProgramGain>();
    mProgramTextureX = std::make_shared<ProgramTextureColorX>();
}

void UI::AddItem(std::shared_ptr<Item2D> item)
{
    mItems.push_back(item);
}

void UI::AddImage(std::string file, int32_t x, int32_t y, int32_t width, int32_t height)
{
    AddItem(std::make_shared<Image>(mProgramTexture, file, x, y, width, height));
}

void UI::AddButton(std::string file, int32_t x, int32_t y, int32_t width, int32_t height, EventType eventType)
{
    AddItem(std::make_shared<Button>(mProgramTexture, file, x, y, width, height, eventType));
}

std::shared_ptr<ProgressBar> UI::AddProgressBar(std::string file, int32_t x, int32_t y, int32_t width, int32_t height)
{
    auto progressBar = std::make_shared<ProgressBar>(mProgramTextureX, file, x, y, width, height);
    AddItem(progressBar);
    return progressBar;
}

std::shared_ptr<Menu> UI::AddMenu(std::string file, int32_t x, int32_t y, int32_t width, int32_t height)
{
    auto menu = std::make_shared<Menu>(mProgramTexture, file, x, y, width, height);
    AddItem(menu);
    return menu;
}

void UI::Render(const glm::mat4& transform)
{
    glDisable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    for (auto item : mItems) {
        item->Render(transform);
    }
}

bool UI::ProcessEvent(std::shared_ptr<Events> events, const Event& event)
{
    bool consumed = false;
    for (auto item : mItems) {
        consumed = item->ProcessEvent(events, event);
        if (consumed) {
            break;
        }
    }
    return consumed;
}
