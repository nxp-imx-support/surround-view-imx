/*
 * Copyright 2026 NXP
 * SPDX-License-Identifier: BSD-3-Clause
 */

#pragma once

#include "Events.hpp"
#include "Image.hpp"

class Button : public Image
{
public:
    Button(std::shared_ptr<ProgramGain> program, std::string file, int32_t x, int32_t y, int32_t width, int32_t height, EventType eventType);

    virtual void Render(const glm::mat4& transform) override;
    bool ProcessEvent(std::shared_ptr<Events> events, const Event& event) override;

protected:
    EventType mEventType;
};
