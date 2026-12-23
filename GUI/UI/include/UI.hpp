/*
 * Copyright 2026 NXP
 * SPDX-License-Identifier: BSD-3-Clause
 */

#pragma once

#include "Events.hpp"
#include "Item2D.hpp"
#include "Programs.hpp"

#include <memory>
#include <vector>

class Menu;
class ProgressBar;
class UI
{
public:
    UI();
    virtual ~UI() = default;

    void AddItem(std::shared_ptr<Item2D> item);
    void AddImage(std::string file, int32_t x, int32_t y, int32_t width, int32_t height);
    void AddButton(std::string file, int32_t x, int32_t y, int32_t width, int32_t height, EventType eventType);
    std::shared_ptr<ProgressBar> AddProgressBar(std::string file, int32_t x, int32_t y, int32_t width, int32_t height);
    std::shared_ptr<Menu> AddMenu(std::string file, int32_t x, int32_t y, int32_t width, int32_t height);

    void Render(const glm::mat4& transform);
    bool ProcessEvent(std::shared_ptr<Events> events, const Event& event);

protected:
    std::vector<std::shared_ptr<Item2D>> mItems;
    std::shared_ptr<ProgramGain> mProgramTexture;
    std::shared_ptr<ProgramTextureColorX> mProgramTextureX;
};
