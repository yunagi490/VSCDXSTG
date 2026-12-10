#include <windows.h>
#include <tchar.h>
#include <stdlib.h>
#include <time.h>
#include "DxLib.h"

#include "[0] control.h"

#include "performance/performance_monitor.h"
#include "performance/performance_logger.h"

// キー取得配列
char key[256];

// ウェーブ開始からのフレーム数 (charだと127で溢れるのでint)
int g_count = 0;

// プログラムは WinMain から始まります
int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
    srand((unsigned int)time(NULL));

    SetOutApplicationLogValidFlag(FALSE); // Log.txt を作らない
    ChangeWindowMode(TRUE);
    SetGraphMode(WINDOW_W, WINDOW_H, 32);
    SetMainWindowText("VSCDXSTG");
    SetWaitVSyncFlag(TRUE);

    // DXライブラリ初期化処理
    if (DxLib_Init() == -1)
    {
        // エラーが起きたら直ちに終了
        return -1;
    }

    // 裏画面に描画して ScreenFlip で表示する (ちらつき防止)
    SetDrawScreen(DX_SCREEN_BACK);
    SetDrawMode(DX_DRAWMODE_BILINEAR); // 縮小描画をなめらかに

    CONTROL &control = CONTROL::GetInstance();
    PerformanceMonitor performance;
    PerformanceLogger logger;
    const bool loggingEnabled = logger.open();
    bool showPerformance = true;
    bool prevF4 = false;
    double previousUpdateTime = 0.0;
    while (true)
    {
        performance.beginFrame();
        // Windowsメッセージ・入力処理
        if (ProcessMessage() != 0 ||
            GetHitKeyStateAll(key) != 0 ||
            key[KEY_INPUT_ESCAPE] != 0)
        {
            break;
        }

        // F4でパフォーマンス表示切り替え
        const bool currentF4 = key[KEY_INPUT_F4] != 0;
        if (currentF4 && !prevF4)
        {
            showPerformance = !showPerformance;
        }
        prevF4 = currentF4;

        // ゲームロジック更新
        performance.beginSection();
        control.Update();
        performance.endUpdate();

        // 描画処理
        performance.beginSection();
        if (ClearDrawScreen() != 0)
        {
            break;
        }
        control.Draw();
        // パフォーマンス情報表示
        if (showPerformance)
        {
            const unsigned int color = GetColor(100, 255, 100);
            DrawFormatString(
                406, 270, color,
                "FPS    : %6.2f", performance.getFPS());
            DrawFormatString(
                406, 290, color,
                "FRAME  : %6.3f ms", performance.getFrameTime());
            DrawFormatString(
                406, 310, color,
                "UPDATE : %6.3f ms", previousUpdateTime);
            DrawFormatString(
                406, 330, color,
                "DRAW   : %6.3f ms", performance.getDrawTime());
            DrawFormatString(
                406, 350, color,
                "FLIP   : %6.3f ms", performance.getFlipTime());
        }

        performance.endDraw();

        // 画面転送・VSync
        performance.beginSection();

        const int flipResult = ScreenFlip();

        performance.endFlip();
        performance.endFrame();

        // 次回のHUD描画用に計測結果を保持
        previousUpdateTime = performance.getUpdateTime();

        if (flipResult != 0)
        {
            break;
        }

        if (loggingEnabled)
        {
            logger.record(performance);
        }
    }
    // ログファイルを閉じる
    logger.close();

    // Dxライブラリ使用の終了処理
    DxLib_End();

    // ソフトの終了
    return 0;
}