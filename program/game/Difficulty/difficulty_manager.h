#pragma once

#include <array>
#include <cstddef>

#include "difficulty_type.h"
#include "difficulty_profile.h"

class DifficultyManager
{
public:
    bool load(const char* filePath);

    const DifficultyProfile& getProfile(
        DifficultyType type
    ) const;

    bool isLoaded() const noexcept
    {
        return loaded;
    }

private:
    static constexpr std::size_t PROFILE_COUNT = 7;

    std::array<DifficultyProfile, PROFILE_COUNT> profiles{};

    bool loaded = false;
};