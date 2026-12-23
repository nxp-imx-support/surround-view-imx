/*
 * Copyright 2026 NXP
 * SPDX-License-Identifier: BSD-3-Clause
 */

#pragma once

#include "Events.hpp"
#include "Performances.hpp"
#include "Settings.hpp"
#include "Texture.hpp"
#include "UI.hpp"
#include "Viewport.hpp"

#include <cinttypes>

class Application : public NotifiableOnEvent
{
public:
    Application(std::shared_ptr<Settings> settings,
        std::shared_ptr<Events> localEvents,
        std::shared_ptr<Events> globalEvents,
        std::shared_ptr<Performances> performances,
        std::shared_ptr<Viewport> viewport);
    virtual ~Application() = default;

    virtual void OnEvent(const Event& event) override { };

    virtual void Update(std::vector<std::shared_ptr<Texture>> videoTextures) = 0;
    void RequestQuit();
    bool QuitRequested();
    std::shared_ptr<UI> GetUI();

protected:
    std::shared_ptr<Settings> mSettings;
    std::shared_ptr<Events> mEvents;
    std::shared_ptr<Viewport> mViewport;
    std::shared_ptr<Performances> mPerformances;

    uint32_t mWidth;
    uint32_t mHeight;
    bool mQuit = false;
    uint32_t mCameraCount = 0;
    std::shared_ptr<UI> mUI;
    Mesh mQuad;
};
