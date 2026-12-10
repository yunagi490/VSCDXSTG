#pragma once

#include <fstream>
#include <array>
#include <cstdint>
#include <cstddef>
#include <iomanip>
#include <ctime>
#include <cstdio>
#include <windows.h>

#include "performance_monitor.h"

class PerformanceLogger
{
private:
    struct LogEntry
    {
        std::uint64_t frame;
        double fps;
        double frameTime;
        double updateTime;
        double drawTime;
        double flipTime;
    };

    static constexpr std::size_t BUFFER_SIZE = 600;

    std::array<LogEntry, BUFFER_SIZE> buffer;
    std::ofstream file;

    std::size_t bufferCount = 0;
    std::uint64_t frameCount = 0;

public:
    PerformanceLogger() = default;

    PerformanceLogger(const PerformanceLogger&) = delete;
    PerformanceLogger& operator=(const PerformanceLogger&) = delete;

    ~PerformanceLogger()
    {
        close();
    }

    bool open()
    {
        if (file.is_open())
            return false;

        if (!CreateDirectoryA("logs", nullptr) &&
            GetLastError() != ERROR_ALREADY_EXISTS)
        {
            return false;
        }

        const std::time_t now = std::time(nullptr);
        const std::tm* timeInfo = std::localtime(&now);

        if (timeInfo == nullptr)
            return false;

        char filename[128];

        if (std::strftime(
                filename,
                sizeof(filename),
                "logs/performance_%Y%m%d_%H%M%S.log",
                timeInfo) == 0)
        {
            return false;
        }

        file.open(filename, std::ios::out | std::ios::app);

        if (!file.is_open())
            return false;

        bufferCount = 0;
        frameCount = 0;

        file << "# VSCDXSTG Performance Log\n";
        file << "# Time unit: milliseconds\n";
        file << "frame,fps,frame_ms,update_ms,draw_ms,flip_ms\n";

        file << std::fixed << std::setprecision(3);

        return file.good();
    }

    void record(const PerformanceMonitor& monitor)
    {
        if (!file.is_open() || !file.good())
            return;

        buffer[bufferCount++] = {
            ++frameCount,
            monitor.getFPS(),
            monitor.getFrameTime(),
            monitor.getUpdateTime(),
            monitor.getDrawTime(),
            monitor.getFlipTime()
        };

        if (bufferCount >= BUFFER_SIZE)
        {
            flush();
        }
    }

    void flush()
    {
        if (!file.is_open())
            return;

        for (std::size_t i = 0; i < bufferCount; ++i)
        {
            const LogEntry& entry = buffer[i];

            file << entry.frame << ','
                 << entry.fps << ','
                 << entry.frameTime << ','
                 << entry.updateTime << ','
                 << entry.drawTime << ','
                 << entry.flipTime << '\n';
        }

        file.flush();

        bufferCount = 0;
    }

    void close()
    {
        if (file.is_open())
        {
            flush();
            file.close();
        }
    }

    bool isOpen() const noexcept
    {
        return file.is_open();
    }
};