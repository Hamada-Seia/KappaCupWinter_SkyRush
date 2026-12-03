#include "stdafx.h"
#include "Enemy.h"
#include "cstdlib"
#include "ctime"
#include "sound/SoundEngine.h"
#include "sound/SoundSource.h"

using namespace nsK2EngineLow;

void Enemy::Init(const Vector3& pos, bool isMidBoss)
{
    // 中ボスか小敵かを設定
    m_isMidBoss = isMidBoss;

    if (m_isMidBoss)
    {
        // 中ボスのモデルを初回だけ初期化
        if (!m_isMidBossModelInitialized)
        {
            m_midBossModelRender.Init("Assets/modelData/ChuBoss.tkm");
            m_isMidBossModelInitialized = true;
        }

        m_midBossModelRender.SetScale(Vector3(1.25f, 1.25f, 1.25f));

        m_maxHP = 180;
    }
    else
    {
        // 小敵のモデルを初回だけ初期化
        if (!m_isSmallModelInitialized)
        {
            m_smallModelRender.Init("Assets/modelData/NormalEnemy.tkm");
            m_isSmallModelInitialized = true;
        }

        m_smallModelRender.SetScale(Vector3(0.75f, 0.75f, 0.75f));

        m_maxHP = 90;
    }
    m_pos = pos;

    // 初期位置を帰還先として保存
    m_homePos = pos;

    m_hp = m_maxHP;

    m_isCharging = false;

    // 突進・帰還状態をリセット
    m_isCharging = false;
    m_isReturning = false;

    static bool randomInitialized = false;
    if (!randomInitialized)
    {
        srand((unsigned int)time(nullptr));
        randomInitialized = true;
    }

    m_attackTimer = rand() % 90 + 60;
    m_chargeTimer = 0;
    Quaternion rot;
    rot.SetRotationDegY(180.0f);

    // 使用するモデルに位置と回転を設定
    if (m_isMidBoss)
    {
        m_midBossModelRender.SetPosition(m_pos);
        m_midBossModelRender.SetRotation(rot);
    }
    else
    {
        m_smallModelRender.SetPosition(m_pos);
        m_smallModelRender.SetRotation(rot);
    }

    m_isCharging = false;
    m_hasDamaged = false;
    m_chargeStarted = false;

    m_isWarning = false;
    m_warningTimer = 0;
    m_savedPlayerPos = Vector3::Zero;
    m_chargeDirection = Vector3::Zero;

    // 中ボスのビーム状態をリセット
    m_isFiringBeam = false;
    m_beamTimer = 0;
    m_beamDirection = Vector3::Zero;
    m_beamHasDamaged = false;

    // 敵を出現状態にする
    m_isActive = true;
}

void Enemy::Update(const Vector3& playerPos, const Vector3& playerForward)
{
    m_chargeStarted = false;

    if (!m_isActive || IsDead())
        return;

    // ① 初期位置へ帰還中
    if (m_isReturning)
    {
        // 初期位置までの方向と距離
        Vector3 toHome = m_homePos - m_pos;
        float distance = toHome.Length();

        // 初期位置に到着したら待機状態へ
        if (distance <= m_moveSpeed * 3.5f)
        {
            m_pos = m_homePos;
            m_isReturning = false;

            // 次の攻撃までの時間を設定
            m_attackTimer = rand() % 90 + 60;
        }
        else
        {
            // 初期位置へ戻る
            toHome.Normalize();
            m_pos += toHome * (m_moveSpeed * 3.5f);
        }
    }

    // ② 中ボスのビーム発射中
    else if (m_isFiringBeam)
    {
        m_beamTimer--;

        // ビーム終了
        if (m_beamTimer <= 0)
        {
            m_isFiringBeam = false;

            // 次の攻撃まで待機
            m_attackTimer = rand() % 90 + 60;
        }
    }

    // ② 突進中
    else if (m_isCharging)
    {
        // 保存したプレイヤー位置へ突進
        m_pos += m_chargeDirection * (m_moveSpeed * 3.5f);

        m_chargeTimer--;

        // 突進終了
        if (m_chargeTimer <= 0)
        {
            m_isCharging = false;
            m_isReturning = true;
        }
    }
    // ③ 攻撃予告中
    else if (m_isWarning)
    {
        m_warningTimer--;

        // 予告終了後、攻撃を開始
        if (m_warningTimer <= 0)
        {
            m_isWarning = false;

            if (m_isMidBoss)
            {
                // 中ボスはビーム攻撃
                m_isFiringBeam = true;
                m_beamTimer = 135;

                // 予告開始時に保存したプレイヤー位置へ向ける
                m_beamDirection = m_savedPlayerPos - m_pos;

                if (m_beamDirection.Length() > 0.001f)
                {
                    m_beamDirection.Normalize();
                }
                else
                {
                    m_beamDirection = Vector3::Front;
                }

                // ビームのダメージ判定をリセット
                m_beamHasDamaged = false;
            }
            else
            {
                // 小敵は今まで通り突進
                m_isCharging = true;
                m_chargeTimer = 30;

                m_chargeDirection = m_savedPlayerPos - m_pos;

                if (m_chargeDirection.Length() > 0.001f)
                {
                    m_chargeDirection.Normalize();
                }
                else
                {
                    m_chargeDirection = Vector3::Front;
                }

                m_chargeStarted = true;
                m_hasDamaged = false;
            }
        }
    }
    // ④ 通常待機中
    else
    {
        m_attackTimer--;

        if (m_attackTimer <= 0)
        {
            // 攻撃開始時のプレイヤー座標を保存
            m_savedPlayerPos = playerPos;

            // 攻撃予告を開始
            m_isWarning = true;
            m_warningTimer = 45;
        }
    }

    // 敵モデルの位置を更新
if (m_isMidBoss)
{
    m_midBossModelRender.SetPosition(m_pos);
    m_midBossModelRender.Update();
}
else
{
    m_smallModelRender.SetPosition(m_pos);
    m_smallModelRender.Update();
}

}

void Enemy::Render(RenderContext& rc)
{
    if (!m_isActive || IsDead())
        return;

    // 中ボスと小敵で描画するモデルを切り替える
    if (m_isMidBoss)
    {
        m_midBossModelRender.Draw(rc);
    }
    else
    {
        m_smallModelRender.Draw(rc);
    }
}

void Enemy::Damage(int damage)
{
    if (IsDead())
        return;

    m_hp -= damage;

    if (m_hp <= 0)
    {
        m_hp = 0;

        // 敵撃破音を再生
        auto soundSource = NewGO<SoundSource>(0);
        soundSource->Init(1);
        soundSource->Play(false);
    }
}

Vector3 Enemy::GetPosition() const
{
    return m_pos;
}

bool Enemy::IsDead() const
{
    return m_hp <= 0;
}

// 中ボスかどうか取得
bool Enemy::IsMidBoss() const
{
    return m_isMidBoss;
}

void Enemy::SetPosition(const Vector3& pos)
{
    m_pos = pos;

    // 使用するモデルの位置を更新
    if (m_isMidBoss)
    {
        m_midBossModelRender.SetPosition(m_pos);
    }
    else
    {
        m_smallModelRender.SetPosition(m_pos);
    }
}

// 突進開始フラグを取得
bool Enemy::IsChargeStarted() const
{
    return m_chargeStarted;
}

// ダメージを与えたか確認
bool Enemy::HasDamaged() const
{
    return m_hasDamaged;
}

// ダメージ判定の状態を変更
void Enemy::SetHasDamaged(bool hasDamaged)
{
    m_hasDamaged = hasDamaged;
}

// ビームでダメージを与えたか確認
bool Enemy::HasBeamDamaged() const
{
    return m_beamHasDamaged;
}

// ビームのダメージ判定を変更
void Enemy::SetBeamHasDamaged(bool hasDamaged)
{
    m_beamHasDamaged = hasDamaged;
}

// 攻撃予告中か取得
bool Enemy::IsWarning() const
{
    return m_isWarning;
}

// 保存したプレイヤー座標を取得
Vector3 Enemy::GetSavedPlayerPos() const
{
    return m_savedPlayerPos;
}

// 突進中か確認
bool Enemy::IsCharging() const
{
    return m_isCharging;
}

// ビーム発射中か確認
bool Enemy::IsFiringBeam() const
{
    return m_isFiringBeam;
}

// ビームの発射方向を取得
Vector3 Enemy::GetBeamDirection() const
{
    return m_beamDirection;
}

// 敵の回転を取得
Quaternion Enemy::GetRotation() const
{
    Quaternion rot;
    rot.SetRotationDegY(180.0f);
    return rot;
}

// 出現状態を取得
bool Enemy::IsActive() const
{
    return m_isActive;
}

// 出現状態を変更
void Enemy::SetActive(bool active)
{
    m_isActive = active;
}