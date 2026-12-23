/*
 * Copyright 2026 NXP
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "Application.hpp"
#include "Log.hpp"

Application::Application(std::shared_ptr<Settings> settings,
    std::shared_ptr<Events> localEvents,
    std::shared_ptr<Events> globalEvents,
    std::shared_ptr<Performances> performances,
    std::shared_ptr<Viewport> viewport)
    : NotifiableOnEvent(localEvents)
    , mSettings(settings)
    , mEvents(globalEvents)
    , mPerformances(performances)
    , mViewport(viewport)
{
    mWidth = mViewport->GetWidth();
    mHeight = mViewport->GetHeight();
    mQuad.LoadQuad();

    // Close button on each application
    mUI = std::make_shared<UI>();
    mUI->AddButton("X.png", mWidth - 33 - 20, mHeight - 33 - 20, 33, 33, EventType::CloseView);
}

void Application::RequestQuit()
{
    LogInfo("Quit requested");
    mQuit = true;
}

bool Application::QuitRequested()
{
    return mQuit;
}

std::shared_ptr<UI> Application::GetUI()
{
    return mUI;
}
