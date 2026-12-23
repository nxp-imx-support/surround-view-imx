/*
 * Copyright 2026 NXP
 * SPDX-License-Identifier: BSD-3-Clause
 */

#pragma once

#include "Button.hpp"
#include "Events.hpp"
#include "Image.hpp"

class Menu : public Image
{
public:
    Menu(std::shared_ptr<ProgramGain> program, std::string file, int32_t x, int32_t y, int32_t width, int32_t height);

    virtual void Render(const glm::mat4& transform) override;
    bool ProcessEvent(std::shared_ptr<Events> events, const Event& event) override;
    void AddItem(std::string file, int32_t width, int32_t height, EventType eventType);
    void Select(int32_t row);

protected:
    Image mSelector;
    std::vector<std::shared_ptr<Button>> mItems;
    bool mIsOpened = false;
    int32_t mSelected = 0;
    int32_t mLastItemY = 0;
};
