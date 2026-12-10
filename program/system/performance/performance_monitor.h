#pragma once
#include <chrono>
#include <cstdint>

class PerformanceMonitor
{

public:
    double getFrameTime() const noexcept
    {
        return frameTime;
    }
    double getUpdateTime() const noexcept
    {
        return updateTime;
    }

    double getDrawTime() const noexcept
    {
        return drawTime;
    }

    double getFlipTime() const noexcept
    {
        return flipTime;
    }
    void beginFrame() noexcept
    {
        frameStart = Clock::now();
    }

    void beginSection() noexcept
    {
        sectionStart = Clock::now();
    }

    void endUpdate() noexcept
    {
        updateTime = elapsed(sectionStart, Clock::now());
    }

    void endDraw() noexcept
    {
        drawTime = elapsed(sectionStart, Clock::now());
    }

    void endFlip() noexcept
    {
        flipTime = elapsed(sectionStart, Clock::now());
    }

    void endFrame() noexcept
    {
        const auto now = Clock::now();

        frameTime = elapsed(frameStart, now);

        ++frameCount;

        const double duration = elapsed(fpsStart, now);

        if (duration >= 1000.0)
        {
            fps = frameCount * 1000.0 / duration;

            frameCount = 0;
            fpsStart = now;
        }
    }

    double getFPS() const noexcept
    {
        return fps;
    }

private:
    using Clock = std::chrono::steady_clock;
    using TimePoint = Clock::time_point;

    TimePoint frameStart;
    TimePoint sectionStart;
    TimePoint fpsStart = Clock::now();

    double frameTime = 0.0;
    double updateTime = 0.0;
    double drawTime = 0.0;
    double flipTime = 0.0;
    double fps = 0.0;

    std::uint32_t frameCount = 0;

    static double elapsed(
        const TimePoint &start,
        const TimePoint &end) noexcept
    {
        return std::chrono::duration<double, std::milli>(
                   end - start)
            .count();
    }
};