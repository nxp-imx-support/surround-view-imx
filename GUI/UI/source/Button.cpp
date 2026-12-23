/*
 * Copyright 2026 NXP
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "Button.hpp"

Button::Button(std::shared_ptr<ProgramGain> program, std::string file, int32_t x, int32_t y, int32_t width, int32_t height, EventType eventType)
    : Image(program, file, x, y, width, height)
    , mEventType(eventType)
{
}

void Button::Render(const glm::mat4& transform)
{
    Image::Render(transform);
}

bool Button::ProcessEvent(std::shared_ptr<Events> events, const Event& event)
{
    if (IsClicked(event)) {
        Event postEvent;
        postEvent.Type = mEventType;
        events->PostEvent(postEvent);
        return true;
    }
    return false;
}
