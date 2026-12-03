#pragma once

#include "Level3DRender/LevelRender.h"

class Enemy
{
public:
    void Init(const Vector3& pos, bool isMidBoss = false);
    void Update(const Vector3& playerPos, const Vector3& playerForward);
    void Render(RenderContext& rc);

    void Damage(int damage);

    Vector3 GetPosition() const;
    bool IsDead() const;

    // 中ボスかどうか取得
    bool IsMidBoss() const;

    void SetPosition(const Vector3& pos);

    // 突進を開始した瞬間か確認する
    bool IsChargeStarted() const;

    // 攻撃予告中か確認
    bool IsWarning() const;

    // 攻撃対象として保存した座標を取得
    Vector3 GetSavedPlayerPos() const;

    // この突進ですでにダメージを与えたか確認・変更する
    bool HasDamaged() const;
    void SetHasDamaged(bool hasDamaged);

    // ビームでダメージを与えたか確認
    bool HasBeamDamaged() const;

    // ビームのダメージ判定を変更
    void SetBeamHasDamaged(bool hasDamaged);

    // 突進中か確認
    bool IsCharging() const;

    // ビーム発射中か確認
    bool IsFiringBeam() const;

    // ビームの発射方向を取得
    Vector3 GetBeamDirection() const;

    // 敵の回転を取得
    Quaternion GetRotation() const;

    // 敵が出現中か
    bool IsActive() const;

    // 敵の出現状態を変更
    void SetActive(bool active);

private:
    // 小敵用モデル
    ModelRender m_smallModelRender;

    // 中ボス用モデル
    ModelRender m_midBossModelRender;

    // モデルを初期化済みか
    bool m_isSmallModelInitialized = false;
    bool m_isMidBossModelInitialized = false;

    Vector3 m_pos;

    // 敵が最初に出現した位置（帰還先）
    Vector3 m_homePos;

    // 突進終了後、初期位置へ戻っているか
    bool m_isReturning = false;

    //プレイヤーと距離を保ちつつ追従
    float m_moveSpeed = 7.0f;
    float m_keepDistance = 200.0f;

    // 突進攻撃
    bool m_isCharging = false;
    int m_attackTimer = 0;
    int m_chargeTimer = 0;

    // 攻撃予告
    bool m_isWarning = false;          // 赤ライン表示中か
    int m_warningTimer = 0;            // 予告時間
    Vector3 m_savedPlayerPos;          // 予告開始時のプレイヤー座標
    Vector3 m_chargeDirection;        // 突進方向


    // 突進開始時のダメージ判定を管理
    bool m_hasDamaged = false;

    // 突進開始を知らせるフラグ
    bool m_chargeStarted = false;

    //小敵のHP
    int m_maxHP = 90;
    int m_hp = 90;

    // 敵が出現中か
    bool m_isActive = false;

    // 中ボスかどうか
    bool m_isMidBoss = false;

    // 中ボスのビーム攻撃
    bool m_isFiringBeam = false;  // ビーム発射中か
    int m_beamTimer = 0;          // ビームの表示時間

    // ビームの発射方向
    Vector3 m_beamDirection;

    // ビーム攻撃ですでにダメージを与えたか
    bool m_beamHasDamaged = false;
};

