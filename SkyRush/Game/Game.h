#pragma once

#include "Level3DRender/LevelRender.h"
#include "Bullets.h"
#include "PlayerMove.h"
#include "PlayerHP.h"
#include "Enemy.h"
#include "graphics/SpriteRender.h"
#include "graphics/FontRender.h"
#include "graphics/effect/EffectEmitter.h"
#include "graphics/effect/EffectEngine.h"

class Game : public IGameObject
{
public:
    Game() {}
    ~Game() {}

    bool Start();
    void Update();
    void Render(RenderContext& rc);

    enum class GameState
    {
        Title,
        Playing,
        Clear,
        GameOver
    };

private:
    ModelRender m_modelRender;

    // 海面モデル
    ModelRender m_seaRender;
    ModelRender m_seaRender2;

    // 海面をスクロールさせるための移動量
    float m_seaScrollZ = 0.0f;

    // 自機の移動
    PlayerMove m_playerMove;

    // 自機のエンジン音
    SoundSource* m_engineSound = nullptr;

    // 弾の管理
    Bullets m_bullets;
    int m_shotCoolTime = 0;

    // オーバーヒート管理
    float m_heat = 0.0f;             // 現在の熱量
    const float MAX_HEAT = 100.0f;   // 最大熱量
    const float HEAT_PER_SHOT = 5.0f; // 1発ごとの熱量
    const float COOL_SPEED = 0.8f;   // 冷却速度

    bool m_isOverheated = false;     // オーバーヒート中か
    int m_overheatTimer = 0;         // 射撃禁止時間
    const int OVERHEAT_TIME = 180;   // 約3秒

    // 自機のエンジン噴射エフェクト
    EffectEmitter* m_engineEffect = nullptr;

    // 爆発エフェクト
    EffectEmitter* m_explosionEffect = nullptr;

    // 敵の最大管理数
    static const int MAX_ENEMIES = 10;

    // 中ボスのビームエフェクト
    EffectEmitter* m_midBossBeamEffects[MAX_ENEMIES] = {};

    // ビーム発射状態を前フレームと比較する
    bool m_wasFiringBeam[MAX_ENEMIES] = {};

    //PlayerのHP
    PlayerHP m_playerHP;

    // 敵の管理
    Enemy m_enemies[MAX_ENEMIES];

    // 現在のWave（1～5）
    int m_currentWave = 1;

    // Wave演出の状態
    enum class WaveState
    {
        GameStartWait,  // ゲーム開始後の待機
        Battle,         // 戦闘中
        ClearDisplay,   // WAVE CLEAR表示中
        Waiting,        // 次Waveまで待機
        StartDisplay    // 次Wave開始表示中
    };

    WaveState m_waveState = WaveState::GameStartWait;

    // Wave演出用タイマー
    int m_waveDisplayTimer = 0;

    // ゲーム開始後の待機タイマー
    int m_gameStartTimer = 0;

    // Wave表示用フォント
    nsK2Engine::FontRender m_waveText;

    // 次のWaveまでの待機時間
    int m_waveWaitTimer = 0;

    // Wave間の待機中か
    bool m_isWaveWaiting = false;

    // UI表示
    nsK2Engine::SpriteRender m_reticle;
    nsK2Engine::SpriteRender m_ab;

    // 照準の画面上の位置
    float m_aimX = -10.0f;
    float m_aimY = 0.0f;

    // HP表示
    nsK2Engine::SpriteRender m_hpBase;
    nsK2Engine::SpriteRender m_hpGauge;

    // HP文字表示
    nsK2Engine::FontRender m_hpLabel;
    nsK2Engine::FontRender m_hpNumber;

    // オーバーヒート表示
    nsK2Engine::SpriteRender m_heatBase;
    nsK2Engine::SpriteRender m_heatGauge;

    // オーバーヒート文字表示
    nsK2Engine::FontRender m_heatLabel;
    nsK2Engine::FontRender m_heatNumber;

    // 画面UI
    nsK2Engine::SpriteRender m_titleUI;
    nsK2Engine::SpriteRender m_clearUI;
    nsK2Engine::SpriteRender m_gameOverUI;

    // クリア画面のスコア表示
    nsK2Engine::FontRender m_scoreText;
    nsK2Engine::FontRender m_timeBonusText;

    // クリア画面の経過時間表示
    nsK2Engine::FontRender m_elapsedTimeText;

    // 攻撃予告ライン
    nsK2Engine::SpriteRender m_warningLines[MAX_ENEMIES];

    // ゲームの進行状態
    GameState m_gameState = GameState::Title;

    // フェード演出
    enum class FadeState
    {
        None,       // フェードなし
        FadeIn,     // フェードイン
        FadeOut     // フェードアウト
    };

    FadeState m_fadeState = FadeState::None;

    float m_fadeAlpha = 0.0f;  // 画面の暗さ（0.0～1.0）
    float m_fadeSpeed = 0.02f; // フェード速度

    // フェード用の黒い画面
    nsK2Engine::SpriteRender m_fadeSprite;

    // 撃墜した小敵の数
    int m_defeatedEnemyCount = 0;

    // 小敵の最大出現数(アルファ版)
    const int MAX_ENEMY_COUNT = 5;

    // ゲームオーバー画面への切り替え待ち
    bool m_isGameOverPending = false;

    // 経過時間（秒）
    float m_elapsedTime = 0.0f;

    // 撃破スコア
    int m_killScore = 0;

    // タイムボーナス
    int m_timeBonus = 30000;

    // 最終スコア
    int m_finalScore = 0;
};
