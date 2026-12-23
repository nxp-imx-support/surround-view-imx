/*
 * Copyright 2026 NXP
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "Time.hpp"

Time::Time()
    : mDuration(std::chrono::microseconds::zero())
{
}

Time Time::Get()
{
    Time t;
    auto now = std::chrono::steady_clock::now().time_since_epoch();
    t.mDuration = std::chrono::duration_cast<std::chrono::microseconds>(now);
    return t;
}

double Time::GetMs() const
{
    return mDuration.count() / 1000.0;
}

double Time::GetUs() const
{
    return static_cast<double>(mDuration.count());
}

Time Time::operator+(const Time& time) const
{
    Time result;
    result.mDuration = mDuration + time.mDuration;
    return result;
}

Time Time::operator-(const Time& time) const
{
    Time result;
    result.mDuration = mDuration - time.mDuration;
    return result;
}
