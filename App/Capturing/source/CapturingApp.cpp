/*
 * Copyright 2017, 2022, 2026 NXP
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "CapturingApp.hpp"

#include "AssetManager.hpp"
#include "FilesName.hpp"
#include "Log.hpp"
#include "Texture.hpp"

CapturingApp::CapturingApp(std::shared_ptr<Settings> settings,
    std::shared_ptr<Events> localEvents,
    std::shared_ptr<Events> globalEvents,
    std::shared_ptr<Performances> performances,
    std::shared_ptr<Viewport> viewport)
    : Application(settings, localEvents, globalEvents, performances, viewport)
{
    // Initialize all cameras
    mCameraCount = mSettings->camerasCount;
    mCurrentCamera = mSettings->defaultCamera;

    for (int i = 0; i < mCameraCount; ++i) {
        // Camera indices for frame capture
        CameraIndices camInd;
        camInd.CurrentFrame = 0;
        camInd.ParamIndex = i;
        mCameraIndices.push_back(camInd);
    }

    // Create directory for outputs
    AssetManager::MakeDirectory(GENERATED_DIR);
    AssetManager::MakeDirectory(CHESSBOARDS_DIR);
    for (int i = 0; i < mCameraCount; ++i) {
        AssetManager::MakeDirectory(CHESSBOARDS_DIR);
    }

    // UI
    static const int32_t BarPosY = 90;
    mUI->AddButton("Take.png", (mWidth - 62) / 2, BarPosY, 62, 62, EventType::CaptureFrame);
    mUI->AddButton("Next.png", mWidth - 30 - 62, BarPosY, 62, 62, EventType::Next);
    mUI->AddButton("Previous.png", 30, BarPosY, 62, 62, EventType::Previous);
}

void CapturingApp::Update(std::vector<std::shared_ptr<Texture>> videoTextures)
{
    if (mCaptureRequested) {
        std::string camI = std::to_string(mCameraIndices[mCurrentCamera].ParamIndex + 1);
        std::string frameI = std::to_string(mCameraIndices[mCurrentCamera].CurrentFrame);
        std::string frameFile = AssetManager::GetPath(
            CHESSBOARDS_DIR CHESSBOARD_PREFIX + camI + "/" + FRAME_PREFIX + camI + "_" + frameI + ".jpg");
        if (cv::imwrite(frameFile.c_str(), videoTextures[mCurrentCamera]->GetData()) == false) {
            LogError("Failed to save the image %s", frameFile.c_str());
        } else {
            LogInfo("Saved image at %s", frameFile.c_str());
            ++mCameraIndices[mCurrentCamera].CurrentFrame;
        }
        mCaptureRequested = false;
    }

    Graphics::BindFramebuffer(0);
    mViewport->SetFull();

    if (auto texture = videoTextures[mCurrentCamera]; texture != nullptr) {
        ProgramTexturedQuad& program = texture->IsExternalOES() ? mProgramExt : mProgram;
        program.Use();
        program.SetGain(1.0f);
        program.SetTexture(texture);
        mQuad.Render();
    }
}

void CapturingApp::OnEvent(const Event& event)
{
    switch (event.Type) {
    case EventType::KeyPress:
        switch (event.KeyValue) {
        case Key::Esc:
            LogInfo("The exit key was pressed");
            RequestQuit();
            break;
        case Key::P: {
            mCaptureRequested = true;
            break;
        }
        case Key::Right:
            if (mCurrentCamera < 3) {
                ++mCurrentCamera;
            }
            break;
        case Key::Left:
            if (mCurrentCamera > 0) {
                --mCurrentCamera;
            }
            break;
        default:
            break;
        }
    // Global events
    case EventType::CaptureFrame:
        mCaptureRequested = true;
        break;
    case EventType::Next:
        if (mCurrentCamera < 3) {
            ++mCurrentCamera;
        }
        break;
    case EventType::Previous:
        if (mCurrentCamera > 0) {
            --mCurrentCamera;
        }
        break;
    case EventType::CloseView:
        RequestQuit();
        break;
    default:
        break;
    }
}
