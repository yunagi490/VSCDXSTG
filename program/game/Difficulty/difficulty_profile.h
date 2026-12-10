#pragma once

struct DifficultyProfile
{
    double enemySpeedMultiplier;
    double enemyHpMultiplier;

    double bulletSpeedMultiplier;
    double bulletCountMultiplier;
    double shotIntervalMultiplier;

    double bossHpMultiplier;
    double bossPhaseDurationMultiplier;

    double bulletSpreadMultiplier;
    double specialAttackIntervalMultiplier;

    int additionalBulletLayers;
};