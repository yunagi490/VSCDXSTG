#pragma once

#include <cstdint>

enum class DifficultyType : std::uint8_t
{
    EGG         = 0,
    EASY        = 1,
    NORMAL      = 2,
    HARD        = 3,
    LUNATIC     = 4,
    RAGNAROK    = 5,
    APOTHEOSIS  = 6,

    COUNT       = 7
};