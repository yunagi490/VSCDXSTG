#include "difficulty_manager.h"

#include <fstream>
#include <sstream>
#include <string>
#include <stdexcept>
#include <cmath>
#include <locale>

namespace
{
    constexpr const char* CSV_HEADER =
        "difficulty,enemy_speed,enemy_hp,"
        "bullet_speed,bullet_count,shot_interval,"
        "boss_hp,boss_phase_duration,bullet_spread,"
        "special_attack_interval,additional_layers";

    // CSV上の難易度名を列挙型に変換
    DifficultyType parseDifficulty(const std::string& name)
    {
        if (name == "EGG")
            return DifficultyType::EGG;

        if (name == "EASY")
            return DifficultyType::EASY;

        if (name == "NORMAL")
            return DifficultyType::NORMAL;

        if (name == "HARD")
            return DifficultyType::HARD;

        if (name == "LUNATIC")
            return DifficultyType::LUNATIC;

        if (name == "RAGNAROK")
            return DifficultyType::RAGNAROK;

        if (name == "APOTHEOSIS")
            return DifficultyType::APOTHEOSIS;

        throw std::invalid_argument(
            "Unknown difficulty: " + name
        );
    }

    // CSVから1項目取得
    std::string readField(std::stringstream& stream)
    {
        std::string value;

        if (!std::getline(stream, value, ',') ||
            value.empty())
        {
            throw std::invalid_argument(
                "Missing CSV field"
            );
        }

        return value;
    }

    // 正の実数を取得
    double readMultiplier(std::stringstream& stream)
    {
        const std::string value = readField(stream);

        std::istringstream parser(value);
        parser.imbue(std::locale::classic());

        double result = 0.0;

        if (!(parser >> result) ||
            !parser.eof() ||
            !std::isfinite(result) ||
            result <= 0.0)
        {
            throw std::invalid_argument(
                "Invalid multiplier: " + value
            );
        }

        return result;
    }

    // 0以上の整数を取得
    int readLayers(std::stringstream& stream)
    {
        const std::string value = readField(stream);

        std::size_t position = 0;

        const int result = std::stoi(value, &position);

        if (position != value.size() || result < 0)
        {
            throw std::invalid_argument(
                "Invalid layer count: " + value
            );
        }

        return result;
    }

    // WindowsのCRLF対策
    void removeCR(std::string& line)
    {
        if (!line.empty() && line.back() == '\r')
        {
            line.pop_back();
        }
    }
}

bool DifficultyManager::load(const char* filePath)
{
    if (filePath == nullptr)
        return false;

    std::ifstream file(filePath);

    if (!file.is_open())
        return false;

    // 読み込み失敗時に既存データを破壊しない
    std::array<DifficultyProfile, PROFILE_COUNT>
        temporaryProfiles{};

    std::array<bool, PROFILE_COUNT> registered{};

    std::string line;

    // ヘッダー取得
    if (!std::getline(file, line))
        return false;

    removeCR(line);

    // UTF-8 BOM対策
    if (line.compare(0, 3, "\xEF\xBB\xBF") == 0)
    {
        line.erase(0, 3);
    }

    // ヘッダー検証
    if (line != CSV_HEADER)
        return false;

    try
    {
        while (std::getline(file, line))
        {
            removeCR(line);

            if (line.empty())
                continue;

            if (line.back() == ',')
                return false;

            std::stringstream stream(line);

            const DifficultyType type =
                parseDifficulty(readField(stream));

            const std::size_t index =
                static_cast<std::size_t>(type);

            if (index >= PROFILE_COUNT)
                return false;

            // 難易度の重複登録を防止
            if (registered[index])
                return false;

            DifficultyProfile profile{};

            profile.enemySpeedMultiplier =
                readMultiplier(stream);

            profile.enemyHpMultiplier =
                readMultiplier(stream);

            profile.bulletSpeedMultiplier =
                readMultiplier(stream);

            profile.bulletCountMultiplier =
                readMultiplier(stream);

            profile.shotIntervalMultiplier =
                readMultiplier(stream);

            profile.bossHpMultiplier =
                readMultiplier(stream);

            profile.bossPhaseDurationMultiplier =
                readMultiplier(stream);

            profile.bulletSpreadMultiplier =
                readMultiplier(stream);

            profile.specialAttackIntervalMultiplier =
                readMultiplier(stream);

            profile.additionalBulletLayers =
                readLayers(stream);

            // 余分なカラムを検出
            if (stream.peek() != std::char_traits<char>::eof())
                return false;

            temporaryProfiles[index] = profile;

            registered[index] = true;
        }
    }
    catch (const std::invalid_argument&)
    {
        return false;
    }
    catch (const std::out_of_range&)
    {
        return false;
    }

    // ファイル読み込みエラー
    if (file.bad() || !file.eof())
        return false;

    // 全難易度が登録されているか確認
    for (bool exists : registered)
    {
        if (!exists)
            return false;
    }

    // 全検証成功後に反映
    profiles = temporaryProfiles;

    loaded = true;

    return true;
}

const DifficultyProfile& DifficultyManager::getProfile(
    DifficultyType type
) const
{
    if (!loaded)
    {
        throw std::logic_error(
            "Difficulty profiles are not loaded"
        );
    }

    return profiles.at(
        static_cast<std::size_t>(type)
    );
}