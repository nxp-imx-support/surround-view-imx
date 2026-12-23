/*
 * Copyright 2026 NXP
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "View.hpp"

#include "CalibrationApp.hpp"
#include "CapturingApp.hpp"
#include "Graphics.hpp"
#include "Log.hpp"
#include "RenderApp.hpp"

#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtx/transform.hpp>

uint32_t View::mViewCount = 0;

View::View(uint32_t x, uint32_t y, uint32_t width, uint32_t height, std::shared_ptr<Settings> settings, std::shared_ptr<Events> events, std::shared_ptr<Performances> performances)
    : NotifiableOnEvent(events)
    , mSettings(settings)
    , mPerformances(performances)
{
    // Set focus on first view created
    mIsActive = (mViewCount++ == 0);

    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    mViewEvents = std::make_shared<Events>();
    mViewport = std::make_shared<Viewport>(x, y, width, height);

    mMenu = mUI.AddMenu("Menu.png", 20, height - 44 - 20, 150, 44);
    mAppMenuIndex[typeid(CapturingApp)] = 0;
    mMenu->AddItem("Capture.png", 302, 76, EventType::OpenCapture);
    mAppMenuIndex[typeid(CalibrationApp)] = 1;
    mMenu->AddItem("Calibrate.png", 302, 76, EventType::OpenCalib);
    mAppMenuIndex[typeid(RenderApp)] = 2;
    mMenu->AddItem("Render.png", 302, 76, EventType::OpenRender);
}

View::~View()
{
    --mViewCount;
}

void View::OnEvent(const Event& event)
{
    // Forward mouse/key events if view is clicked on
    if (Events::IsMouseOrKey(event)) {
        mIsActive = (event.MousePos.x >= mViewport->GetX()
            && event.MousePos.x < (mViewport->GetX() + mViewport->GetWidth())
            && event.MousePos.y >= mViewport->GetY()
            && event.MousePos.y < (mViewport->GetY() + mViewport->GetHeight()));
        if (mIsActive) {
            bool consumed = false;
            // Convert event coordinate from Window to View
            Event uiEvent = event;
            uiEvent.MousePos.x = uiEvent.MousePos.x - mViewport->GetX();
            uiEvent.MousePos.y = uiEvent.MousePos.y - mViewport->GetY();
            if (consumed = mUI.ProcessEvent(mEvents, uiEvent), !consumed) {
                consumed = mApplication->GetUI()->ProcessEvent(mEvents, uiEvent);
            }
            if (!consumed) {
                mViewEvents->PostEvent(event);
            }
        }
    } else {
        switch (event.Type) {
        // Handle OpenApplication Events
        case EventType::OpenCapture:
            if (mIsActive) {
                CreateApplication<CapturingApp>();
            }
            break;
        case EventType::OpenCalib:
            if (mIsActive) {
                CreateApplication<CalibrationApp>();
            }
            break;
        case EventType::OpenRender:
            if (mIsActive) {
                CreateApplication<RenderApp>();
            }
            break;
        case EventType::Next:
            if (mIsActive) {
                mViewEvents->PostEvent(event);
            }
            break;
        case EventType::Previous:
            if (mIsActive) {
                mViewEvents->PostEvent(event);
            }
            break;
        case EventType::CaptureFrame:
            if (mIsActive) {
                mViewEvents->PostEvent(event);
            }
            break;
        // Forward other global events
        default:
            mViewEvents->PostEvent(event);
            break;
        }
    }
}

std::shared_ptr<Events> View::GetEvents()
{
    return mViewEvents;
}

void View::UpdateApplication(std::vector<std::shared_ptr<Texture>> videoTextures)
{
    if (mApplication) {
        mApplication->Update(videoTextures);
    }
}

void View::UpdateUI()
{
    Graphics::BindFramebufferDefault();
    mViewport->SetFull();
    mUI.Render(mViewport->GetTransform());
    mApplication->GetUI()->Render(mViewport->GetTransform());
}

bool View::QuitRequested()
{
    return mApplication->QuitRequested();
}
