namespace
{
    constexpr DifficultyProfile PROFILES[] =
        {
            // Enemy       Bullet             Boss        Special
            // SPD  HP     SPD  NUM  INT      HP   PHASE   SPR  INT  LAYER

            {0.87, 0.87, 0.80, 0.60, 1.40, 0.80, 1.00, 1.00, 1.40, 0}, // EGG
            {0.90, 0.90, 0.90, 0.80, 1.20, 0.90, 1.00, 1.00, 1.20, 0}, // EASY
            {1.00, 1.00, 1.00, 1.00, 1.00, 1.00, 1.00, 1.00, 1.00, 0}, // NORMAL
            {1.10, 1.10, 1.10, 1.20, 0.90, 1.10, 1.00, 1.00, 0.90, 0}, // HARD
            {1.20, 1.20, 1.20, 1.50, 0.80, 1.20, 1.00, 1.00, 0.80, 1}, // LUNATIC
            {1.40, 1.40, 1.40, 1.80, 0.70, 1.40, 1.00, 1.00, 0.70, 1}, // RAGNAROK
            {1.60, 1.60, 1.60, 2.00, 0.60, 1.60, 1.00, 1.00, 0.60, 2}  // APOTHEOSIS
    };
}

const DifficultyProfile &profile = difficultyManager.getProfile();

hp = baseHp * profile.enemyHpMultiplier;
speed = baseSpeed * profile.enemySpeedMultiplier;
const int bulletCount = static_cast<int>(
    baseBulletCount * profile.bulletCountMultiplier);

const double bulletSpeed =
    baseBulletSpeed * profile.bulletSpeedMultiplier;