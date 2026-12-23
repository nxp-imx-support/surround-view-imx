/*
 * Copyright 2026 NXP
 * SPDX-License-Identifier: BSD-3-Clause
 */

#pragma once

#include "Application.hpp"
#include "Events.hpp"
#include "Menu.hpp"
#include "Mesh.hpp"
#include "UI.hpp"
#include "Viewport.hpp"

#include <cinttypes>
#include <map>
#include <typeindex>

class View : public NotifiableOnEvent
{
public:
    View(uint32_t x, uint32_t y, uint32_t width, uint32_t height, std::shared_ptr<Settings> settings, std::shared_ptr<Events> events, std::shared_ptr<Performances> performances);
    virtual ~View();

    virtual void OnEvent(const Event& event) override;
    std::shared_ptr<Events> GetEvents();

    template <typename T>
    void CreateApplication()
    {
        mMenu->Select(mAppMenuIndex[typeid(T)]);
        mApplication = std::make_unique<T>(mSettings, mViewEvents, mEvents, mPerformances, mViewport);
    }
    void UpdateApplication(std::vector<std::shared_ptr<Texture>> videoTextures);
    void UpdateUI();
    bool QuitRequested();

protected:
    bool mIsActive = false;
    static uint32_t mViewCount;

    UI mUI;
    std::shared_ptr<Events> mViewEvents;
    std::shared_ptr<Settings> mSettings;
    std::shared_ptr<Viewport> mViewport;
    std::shared_ptr<Performances> mPerformances;
    std::unique_ptr<Application> mApplication = nullptr;
    std::shared_ptr<Menu> mMenu;
    std::map<std::type_index, int32_t> mAppMenuIndex;
};
