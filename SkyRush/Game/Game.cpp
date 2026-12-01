#include "stdafx.h"
#include "Windows.h"
#include "Game.h"
#include "sound/SoundEngine.h"
#include "sound/SoundSource.h"

using namespace nsK2EngineLow;

// 指定した範囲のランダムな数値を取得
static float RandomRange(float min, float max)
{
    float rate = (float)rand() / (float)RAND_MAX;
    return min + (max - min) * rate;
}

// 敵のランダムな出現位置を作る
static Vector3 MakeRandomEnemyPosition(float z)
{
    return Vector3(
        RandomRange(-180.0f, 180.0f),  // 左右
        RandomRange(30.0f, 120.0f),    // 上下
        z                              // 奥行き固定
    );
}

bool Game::Start()


{
    g_renderingEngine->SetDirectionLight(0, Vector3(0.0f, -1.0f, 0.0f), Vector3(1.0f, 0.3f, 0.3f));


    // エンジン噴射エフェクトを登録
     EffectEngine::GetInstance()->ResistEffect(0, u"Assets/effect/Engine160.efkefc");

    // 敵撃破エフェクトを登録
    EffectEngine::GetInstance()->ResistEffect(1, u"Assets/effect/Explo160.efkefc");

    // 射撃音
    g_soundEngine->ResistWaveFileBank(0, "Assets/Shader/sound/Shot.wav");
    // 敵撃破音
    g_soundEngine->ResistWaveFileBank(1, "Assets/Shader/Sound/Gekiha.wav");

    // 自機のエンジン音
    g_soundEngine->ResistWaveFileBank(3, "Assets/Shader/Sound/Engine.wav");
    // 敵の突進音
    g_soundEngine->ResistWaveFileBank(4, "Assets/Shader/Sound/EneAtta.wav");

    //戦闘機
    m_modelRender.Init("Assets/modelData/fighter.tkm");
    // 自機を少し小さくする
    m_modelRender.SetScale(Vector3(0.5f, 0.5f, 0.5f));

    // 海面モデルを初期化
    m_seaRender.Init("Assets/modelData/Kaimen.tkm");
    m_seaRender2.Init("Assets/modelData/Kaimen.tkm");

    // 海面スクロール位置を初期化
    m_seaScrollZ = 0.0f;

    // 海面1枚分の長さ
    const float SEA_LENGTH = 10275.225f;

    // 1枚目
    m_seaRender.SetScale(Vector3(75.0f, 1.0f, 75.0f));
    m_seaRender.SetPosition(0.0f, -60.0f, 0.0f);

    // 2枚目を1枚目の前方に配置
    m_seaRender2.SetScale(Vector3(75.0f, 1.0f, 75.0f));
    m_seaRender2.SetPosition(0.0f, -60.0f, SEA_LENGTH);

    // レティクル
    m_reticle.Init("Assets/modelData/rtkr_green.DDS", 110.0f, 90.0f);

    // エイムボックス
    m_ab.Init("Assets/modelData/ab_green.DDS", 350.0f, 300.0f);

    // 画面
    m_titleUI.Init("Assets/modelData/Title.DDS", 1920.0f, 1080.0f);
    m_clearUI.Init("Assets/modelData/GameClear.DDS", 1920.0f, 1080.0f);
    m_gameOverUI.Init("Assets/modelData/GameOver.DDS", 1920.0f, 1080.0f);

    // 小敵の攻撃予告ラインを初期化
    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        m_warningLines[i].Init("Assets/modelData/RedLine.DDS", 400.0f, 400.0f);

        // 画像の中心を回転の基準にする
        m_warningLines[i].SetPivot(Vector2(0.5f, 0.5f));
    }

    // HPバーの背景（中央基準）
    m_hpBase.Init("Assets/modelData/HP.DDS", 400.0f, 32.0f);
    m_hpBase.SetPosition(Vector3(-700.0f, -450.0f, 0.0f));

    // HPのラベル
    m_hpLabel.SetText(L"HP");
    m_hpLabel.SetPosition(-900.0f, -390.0f, 0.0f);
    m_hpLabel.SetScale(1.2f);
    m_hpLabel.SetColor(1.0f, 1.0f, 1.0f, 1.0f);

    // HPの数値
    m_hpNumber.SetText(L"350 / 350");
    m_hpNumber.SetPosition(-500.0f, -430.0f, 0.0f);
    m_hpNumber.SetScale(1.0f);
    m_hpNumber.SetColor(1.0f, 1.0f, 1.0f, 1.0f);

    // HPゲージ
    m_hpGauge.Init("Assets/modelData/HPgauge.DDS", 400.0f, 32.0f);

    // 左端を基準にする
    m_hpGauge.SetPivot(Vector2(0.0f, 0.5f));

    // 背景の左端に合わせる
    m_hpGauge.SetPosition(Vector3(-900.0f, -450.0f, 0.0f));

    // HEATバーの背景
    m_heatBase.Init("Assets/modelData/HP.DDS", 400.0f, 32.0f);
    m_heatBase.SetPosition(Vector3(550.0f, -450.0f, 0.0f));

    // HEATのラベル
    m_heatLabel.SetText(L"HEAT");
    m_heatLabel.SetPosition(350.0f, -390.0f, 0.0f);
    m_heatLabel.SetScale(1.2f);
    m_heatLabel.SetColor(1.0f, 1.0f, 1.0f, 1.0f);

    // HEATの数値
    m_heatNumber.SetText(L"0 / 100");
    m_heatNumber.SetPosition(750.0f, -430.0f, 0.0f);
    m_heatNumber.SetScale(1.0f);
    m_heatNumber.SetColor(1.0f, 1.0f, 1.0f, 1.0f);

    // HEATゲージ本体
    m_heatGauge.Init("Assets/modelData/HPgauge.DDS", 400.0f, 32.0f);

    // 右端を基準にする
    m_heatGauge.SetPivot(Vector2(1.0f, 0.5f));

    // 背景の右端に合わせる
    m_heatGauge.SetPosition(Vector3(750.0f, -450.0f, 0.0f));


    // 自機の移動初期化
    m_playerMove.Init();

    // 自機の初期位置と向きを取得
    Vector3 initialPlayerPos = m_playerMove.GetPosition();
    Vector3 initialForward = m_playerMove.GetForward();

    // カメラの初期位置を決める
    Vector3 cameraPos = initialPlayerPos - initialForward * 75.0f;
    cameraPos.y += 38.0f;

    // カメラの注視位置を決める
    Vector3 cameraTarget = initialPlayerPos + initialForward * 20.0f;
    cameraTarget.y += 30.0f;

    // カメラを初期位置に固定
    g_camera3D->SetPosition(cameraPos);
    g_camera3D->SetTarget(cameraTarget);
    g_camera3D->GetViewProjectionMatrix();

    // 前回分が残っていたら消す
    if (m_engineEffect != nullptr)
    {
        m_engineEffect->Stop();
        DeleteGO(m_engineEffect);
        m_engineEffect = nullptr;
    }
    m_engineEffect = NewGO<EffectEmitter>(0);
    m_engineEffect->Init(0);
    m_engineEffect->SetScale(Vector3(12.0f, 12.0f, 12.0f));   // 仮
    m_engineEffect->SetPosition(m_playerMove.GetPosition());
    m_engineEffect->Play();

    m_modelRender.SetPosition(m_playerMove.GetPosition());

    // 弾の初期化
    m_bullets.Init();

    // 海面スクロール位置を初期化
    m_seaScrollZ = 0.0f;
    // 海面の位置
    m_seaRender.SetPosition(0.0f, -5.0f, 0.0f);
    // 海面の大きさ
    m_seaRender.SetScale(Vector3(75.0f, 1.0f, 75.0f));
    //PlayerHPの初期化
    m_playerHP.Init();

    // 敵の初期化
    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        m_enemies[i].Init(Vector3(0.0f, -10000.0f, 0.0f));
        m_enemies[i].SetActive(false);
    }

    m_currentWave = 1;
    m_waveWaitTimer = 0;
    m_isWaveWaiting = false;
    m_defeatedEnemyCount = 0;

    // Wave1：小敵1体
    m_enemies[0].Init(MakeRandomEnemyPosition(150.0f));



    // 自機のエンジン音源を作成
    m_engineSound = NewGO<SoundSource>(0);
    m_engineSound->Init(3);

    // エンジン音の音量
    m_engineSound->SetVolume(1.6f);



    return true;
}

void Game::Update()


{
    // タイトル画面
    if (m_gameState == GameState::Title)
    {
        bool startGame = false;

        if (GetAsyncKeyState(VK_RETURN) & 0x8000)
            startGame = true;

        if (g_pad[0] != nullptr)
        {
            if (g_pad[0]->IsPress(enButtonA))
                startGame = true;
        }

        if (startGame)
        {
            m_playerMove.Init();
            m_playerHP.Init();
            m_bullets.Init();

            // 敵を全員非出現にする
            for (int i = 0; i < MAX_ENEMIES; i++)
            {
                m_enemies[i].Init(Vector3(0.0f, -10000.0f, 0.0f));
                m_enemies[i].SetActive(false);
            }

            // Wave1開始
            m_currentWave = 1;
            m_waveWaitTimer = 0;
            m_isWaveWaiting = false;
            m_defeatedEnemyCount = 0;

            m_enemies[0].Init(MakeRandomEnemyPosition(150.0f));

            m_defeatedEnemyCount = 0;
            m_shotCoolTime = 0;

            // オーバーヒート状態をリセット
            m_heat = 0.0f;
            m_isOverheated = false;
            m_overheatTimer = 0;

            // エンジン音をループ再生
            m_engineSound->Play(true);
            m_gameState = GameState::Playing;
        }

        return;
    }


    // クリア・ゲームオーバー画面
    if (m_gameState == GameState::Clear ||
        m_gameState == GameState::GameOver)
    {
        if (m_engineEffect != nullptr)
        {
            m_engineEffect->Stop();
            DeleteGO(m_engineEffect);
            m_engineEffect = nullptr;
        }

        // タイトルに戻る入力
        bool returnToTitle = false;

        // Spaceキー
        if (GetAsyncKeyState(VK_SPACE) & 0x8000)
        {
            returnToTitle = true;
        }

        // Enterキー
        if (GetAsyncKeyState(VK_RETURN) & 0x8000)
        {
            returnToTitle = true;
        }

        // XboxコントローラーのAボタン
        if (g_pad[0] != nullptr)
        {
            if (g_pad[0]->IsPress(enButtonA))
            {
                returnToTitle = true;
            }
        }

        // タイトル画面へ戻る
        if (returnToTitle)
        {
            m_gameState = GameState::Title;
        }

        return;
    }


    // ゲーム終了後は更新しない
    if (m_gameState != GameState::Playing)
    {
        return;
    }

    // 自機が撃墜されたらゲームオーバー
    if (m_playerHP.IsDead())
    {
        m_engineSound->Stop();
        m_gameState = GameState::GameOver;
        return;
    }

    // HP残量の割合を計算
    float hpRate = (float)m_playerHP.GetHP() / 350.0f;

    // HP残量に合わせてゲージの横幅を変更
    m_hpGauge.SetScale(Vector3(hpRate, 1.0f, 1.0f));

    // HP30%以下なら赤、それ以外は緑
    if (hpRate <= 0.3f)
    {
        m_hpGauge.SetMulColor(Vector4(1.0f, 0.0f, 0.0f, 1.0f));
    }
    else
    {
        m_hpGauge.SetMulColor(Vector4(0.0f, 1.0f, 0.0f, 1.0f));
    }
    // HPゲージの更新
    m_hpBase.Update();
    m_hpGauge.Update();

    // 現在のHPを取得
    int currentHP = m_playerHP.GetHP();

    // HPの数値を文字列に変換
    wchar_t hpText[64];
    swprintf_s(hpText, L"%d / 350", currentHP);

    // HP表示を更新
    m_hpNumber.SetText(hpText);


    // 現在の熱量の割合を計算
    float heatRate = m_heat / MAX_HEAT;

    // 熱量に合わせてゲージの横幅を変更
    m_heatGauge.SetScale(Vector3(heatRate, 1.0f, 1.0f));

    // 通常はオレンジ、オーバーヒート中は赤
    if (m_isOverheated)
    {
        m_heatGauge.SetMulColor(Vector4(1.0f, 0.0f, 0.0f, 1.0f));
    }
    else
    {
        m_heatGauge.SetMulColor(Vector4(1.0f, 0.5f, 0.0f, 1.0f));
    }

    // HEATゲージの更新
    m_heatBase.Update();
    m_heatGauge.Update();

    // 現在の熱量を整数にする
    int currentHeat = (int)m_heat;

    // HEAT数値を文字列に変換
    wchar_t heatText[64];
    swprintf_s(heatText, L"%d / 100", currentHeat);

    // HEAT表示を更新
    m_heatNumber.SetText(heatText);

    // 自機が撃墜されていない場合だけ移動
    if (!m_playerHP.IsDead())
    {
        m_playerMove.Update();
    }


    // 出現中の敵を更新
    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        if (!m_enemies[i].IsActive())
            continue;

        m_enemies[i].Update(
            m_playerMove.GetPosition(),
            m_playerMove.GetForward()
        );
    }

    // Wave間の待機処理
    if (m_isWaveWaiting)
    {
        m_waveWaitTimer--;

        // 5秒経過したら次のWaveへ
        if (m_waveWaitTimer <= 0)
        {
            m_isWaveWaiting = false;
            m_currentWave++;
            m_defeatedEnemyCount = 0;

            // 前のWaveの敵を全員非出現にする
            for (int i = 0; i < MAX_ENEMIES; i++)
            {
                m_enemies[i].SetActive(false);
            }

            // 次のWaveの敵を出現させる
            switch (m_currentWave)
            {
            case 2:
                // Wave2：小敵6体
                for (int i = 0; i < 6; i++)
                {
                    m_enemies[i].Init(
                        MakeRandomEnemyPosition(150.0f),
                        false
                    );
                }
                break;

            case 3:
                // Wave3：小敵4体
                for (int i = 0; i < 4; i++)
                {
                    m_enemies[i].Init(
                        MakeRandomEnemyPosition(150.0f),
                        false
                    );
                }

                // 中ボス2体
                for (int i = 4; i < 6; i++)
                {
                    m_enemies[i].Init(
                        MakeRandomEnemyPosition(150.0f),
                        true
                    );
                }
                break;

            case 4:
                // Wave4：中ボス6体
                for (int i = 0; i < 6; i++)
                {
                    m_enemies[i].Init(
                        MakeRandomEnemyPosition(150.0f),
                        true
                    );
                }
                break;

            case 5:
                // Wave5：大ボス
                // ※大ボス実装時に追加
                break;
            }
        }
    }


    // 出現中の敵と自機の接触判定
    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        if (!m_enemies[i].IsActive() ||
            m_enemies[i].IsDead() ||
            m_playerHP.IsDead() ||
            !m_enemies[i].IsCharging() ||
            m_enemies[i].HasDamaged())
        {
            continue;
        }

        Vector3 playerPos = m_playerMove.GetPosition();
        Vector3 enemyPos = m_enemies[i].GetPosition();

        Vector3 playerRight = m_playerMove.GetRight();

        Vector3 playerHit[3];
        playerHit[0] = playerPos;
        playerHit[1] = playerPos + playerRight * 18.0f;
        playerHit[2] = playerPos - playerRight * 18.0f;

        Vector3 enemyHit[3];
        enemyHit[0] = enemyPos;
        enemyHit[1] = enemyPos + Vector3(18.0f, 0.0f, 0.0f);
        enemyHit[2] = enemyPos - Vector3(18.0f, 0.0f, 0.0f);

        const float PLAYER_RADIUS = 12.0f;
        const float ENEMY_RADIUS = 12.0f;

        bool isHit = false;

        for (int j = 0; j < 3; j++)
        {
            for (int k = 0; k < 3; k++)
            {
                Vector3 diff = playerHit[j] - enemyHit[k];

                if (diff.Length() < PLAYER_RADIUS + ENEMY_RADIUS)
                {
                    isHit = true;
                    break;
                }
            }

            if (isHit)
                break;
        }

        if (isHit)
        {
            m_playerHP.Damage(50);

            auto soundSource = NewGO<SoundSource>(0);
            soundSource->Init(4);
            soundSource->Play(false);

            m_enemies[i].SetHasDamaged(true);
        }
    }

    m_modelRender.SetPosition(m_playerMove.GetPosition());
    m_modelRender.SetRotation(m_playerMove.GetRotation());

    if (m_engineEffect != nullptr)
    {
        const float BACK = -10.0f;   // 機体の後ろへ(大きいほど後ろ)
        const float UP = 0.0f;    // 上下の位置

        Vector3 enginePos = m_playerMove.GetPosition()
            - m_playerMove.GetForward() * BACK;
        enginePos.y += UP;
        m_engineEffect->SetPosition(enginePos);
        m_engineEffect->SetRotation(m_playerMove.GetRotation());
    }

    m_modelRender.Update();


    // カメラの行列を最新状態にする
    g_camera3D->GetViewProjectionMatrix();
    Vector2 enemyScreenPos;

    // 出現中の敵の攻撃予告ラインを更新
    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        if (!m_enemies[i].IsActive() ||
            !m_enemies[i].IsWarning() ||
            m_enemies[i].IsDead())
        {
            continue;
        }

        Vector2 enemyLinePos;
        Vector2 targetLinePos;

        // ラインの始点：敵の位置
        Vector3 enemyWorldPos = m_enemies[i].GetPosition();
        enemyWorldPos.y += 5.0f;

        // ラインの終点：予告開始時に保存したプレイヤー位置
        Vector3 targetWorldPos = m_enemies[i].GetSavedPlayerPos();

        // 3D座標を画面座標に変換
        g_camera3D->CalcScreenPositionFromWorldPosition(
            enemyLinePos, enemyWorldPos
        );

        g_camera3D->CalcScreenPositionFromWorldPosition(
            targetLinePos, targetWorldPos
        );

        // 2点の中間をラインの表示位置にする
        Vector3 lineCenter(
            (enemyLinePos.x + targetLinePos.x) * 0.5f,
            (enemyLinePos.y + targetLinePos.y) * 0.5f,
            0.0f
        );

        // 画面上でのラインの長さと角度
        float dx = targetLinePos.x - enemyLinePos.x;
        float dy = targetLinePos.y - enemyLinePos.y;

        float lineLength = sqrtf(dx * dx + dy * dy);
        float lineAngle = atan2f(dy, dx);

        m_warningLines[i].SetPosition(lineCenter);

        // 赤ラインの大きさ
        m_warningLines[i].SetScale(Vector3(lineLength / 312.0f, 2.0f, 1.0f));

        // 赤ラインを敵から保存したプレイヤー位置の方向へ回転
        Quaternion lineRotation;
        lineRotation.SetRotationZ(lineAngle);
        m_warningLines[i].SetRotation(lineRotation);

        m_warningLines[i].Update();
    }

    // ロックオン対象の敵番号
    int targetEnemyIndex = -1;

    // レティクルに最も近い敵までの距離
    float nearestDistance = FLT_MAX;

    // 出現中の敵からロックオン対象を探す
    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        if (!m_enemies[i].IsActive() || m_enemies[i].IsDead())
            continue;

        Vector3 enemyAimPos = m_enemies[i].GetPosition();
        enemyAimPos.y += 5.0f;

        Vector2 screenPos;

        g_camera3D->CalcScreenPositionFromWorldPosition(
            screenPos,
            enemyAimPos
        );

        float dx = screenPos.x - m_aimX;
        float dy = screenPos.y - m_aimY;

        float distance = sqrtf(dx * dx + dy * dy);

        // ABの範囲内にいる敵だけ対象
        if (fabsf(dx) <= 110.0f &&
            fabsf(dy) <= 100.0f &&
            distance < nearestDistance)
        {
            nearestDistance = distance;
            targetEnemyIndex = i;
            enemyScreenPos = screenPos;
        }
    }

    // 固定カメラの向きを取得
    Vector3 cameraForward = g_camera3D->GetForward();

    // 右スティックで照準を移動
    if (g_pad[0] != nullptr)
    {
        float aimMoveX = g_pad[0]->GetRStickXF();
        float aimMoveY = g_pad[0]->GetRStickYF();

        // スティックの微小な入力を無視
        if (fabsf(aimMoveX) < 0.2f)
            aimMoveX = 0.0f;

        if (fabsf(aimMoveY) < 0.2f)
            aimMoveY = 0.0f;

        // 照準を移動
        m_aimX += aimMoveX * 18.0f;
        m_aimY += aimMoveY * 18.0f;
    }

    // 画面外には出さない
    if (m_aimX > 785.0f) m_aimX = 785.0f;
    if (m_aimX < -785.0f) m_aimX = -785.0f;

    if (m_aimY > 390.0f) m_aimY = 390.0f;
    if (m_aimY < -390.0f) m_aimY = -390.0f;

    // ロックオン対象が見つかっているか
    bool isLockedOn = (targetEnemyIndex != -1);

    // レティクルの位置を決める
    float reticleX = m_aimX;
    float reticleY = m_aimY;

    if (isLockedOn)
    {
        // AB内に敵がいれば敵を追従
        reticleX = enemyScreenPos.x;
        reticleY = enemyScreenPos.y;
    }

    // レティクルを更新
    m_reticle.SetPosition(Vector3(reticleX, reticleY, 0.0f));


    // オーバーヒート中の処理
    if (m_isOverheated)
    {
        m_overheatTimer--;

        // 停止時間が終わったら射撃可能にする
        if (m_overheatTimer <= 0)
        {
            m_isOverheated = false;
            m_heat = 0.0f;

            // 射撃間隔もリセットする
            m_shotCoolTime = 0;
        }
    }

    //プレイヤーが生きている場合だけ射撃
    if (!m_playerHP.IsDead())
    {
        // 射撃入力
        bool isAttack = false;

        if (GetAsyncKeyState(VK_SPACE) & 0x8000)
            isAttack = true;

        if (g_pad[0] != nullptr)
        {
            if (g_pad[0]->IsPress(enButtonRB2))
                isAttack = true;
        }

        // 射撃していない間は熱量を冷却
        if (!isAttack && !m_isOverheated)
        {
            m_heat -= COOL_SPEED;

            // 熱量がマイナスにならないようにする
            if (m_heat < 0.0f)
            {
                m_heat = 0.0f;
            }
        }

        // 射撃間隔
        if (m_shotCoolTime > 0)
        {
            m_shotCoolTime--;
        }

        // オーバーヒートしていない場合だけ射撃可能
        if (isAttack && m_shotCoolTime <= 0 && !m_isOverheated)
        {
            // 弾の発射位置
            Vector3 shotPos = m_playerMove.GetPosition();

            // 左右の砲門の位置関係
            Vector3 right = m_playerMove.GetRight();

            // レティクルの画面座標を取得
            float halfW = g_graphicsEngine->GetFrameBufferWidth() * 0.5f;
            float halfH = g_graphicsEngine->GetFrameBufferHeight() * 0.5f;

            // 画面座標を正規化座標に変換
            float screenX = reticleX / halfW;
            float screenY = reticleY / halfH;

            // 画面の手前側と奥側の座標を作る
            Vector4 nearPos;
            nearPos.Set(screenX, screenY, 0.0f, 1.0f);

            Vector4 farPos;
            farPos.Set(screenX, screenY, 1.0f, 1.0f);

            // 逆行列でワールド座標に変換
            const Matrix& invMatrix =
                g_camera3D->GetViewProjectionMatrixInv();

            invMatrix.Apply(nearPos);
            invMatrix.Apply(farPos);

            // 透視除算
            nearPos.x /= nearPos.w;
            nearPos.y /= nearPos.w;
            nearPos.z /= nearPos.w;

            farPos.x /= farPos.w;
            farPos.y /= farPos.w;
            farPos.z /= farPos.w;

            // 3D空間での照準方向を計算
            Vector3 aimDirection(
                farPos.x - nearPos.x,
                farPos.y - nearPos.y,
                farPos.z - nearPos.z
            );

            aimDirection.Normalize();

            // カメラ位置を取得
            Vector3 cameraPos = g_camera3D->GetPosition();
            // 照準計算に使う奥行き位置
            Vector3 enemyAimPos = cameraPos + cameraForward * 300.0f;

            // ロックオン中なら対象の敵の位置を使う
            if (isLockedOn)
            {
                enemyAimPos = m_enemies[targetEnemyIndex].GetPosition();
                enemyAimPos.y += 5.0f;
            }

            // カメラから敵までの距離を取得
            Vector3 toEnemy = enemyAimPos - cameraPos;

            // カメラの前方向に対する敵の距離
            float aimDepth =
                toEnemy.x * cameraForward.x +
                toEnemy.y * cameraForward.y +
                toEnemy.z * cameraForward.z;

            // 照準方向とカメラ前方向の内積
            float forwardDot =
                aimDirection.x * cameraForward.x +
                aimDirection.y * cameraForward.y +
                aimDirection.z * cameraForward.z;

            // 敵と同じ奥行きに照準地点を設定
            float aimDistance = aimDepth / forwardDot;

            Vector3 aimTarget(
                cameraPos.x + aimDirection.x * aimDistance,
                cameraPos.y + aimDirection.y * aimDistance,
                cameraPos.z + aimDirection.z * aimDistance
            );

            // 弾を発射
            m_bullets.Shot(
                shotPos,
                aimTarget,
                right,
                m_playerMove.GetForward(),
                m_playerMove.GetVelocity(),
                m_playerMove.GetYawAngle()
            );

            // 射撃音を再生（左右の砲門で1回だけ）
            auto soundSource = NewGO<SoundSource>(0);
            soundSource->Init(0);
            soundSource->Play(false);


            // 射撃した分だけ熱量を増やす
            m_heat += HEAT_PER_SHOT;

            // 最大熱量に達したらオーバーヒート
            if (m_heat >= MAX_HEAT)
            {
                m_heat = MAX_HEAT;
                m_isOverheated = true;
                m_overheatTimer = OVERHEAT_TIME;
            }

            // 次の射撃までの時間
            m_shotCoolTime = 12;
        }


        // エイムボックスを照準位置に合わせる
        m_ab.SetPosition(Vector3(m_aimX, m_aimY, 0.0f));
        m_ab.Update();

        // UIの更新
        m_reticle.Update();
    }
    // 弾の更新
    m_bullets.Update();

        // 出現中の敵と弾の当たり判定
        for (int enemyIndex = 0; enemyIndex < MAX_ENEMIES; enemyIndex++)
        {
            if (!m_enemies[enemyIndex].IsActive() ||
                m_enemies[enemyIndex].IsDead())
            {
                continue;
            }

            for (int i = 0; i < Bullets::MAX_BULLETS; i++)
            {
                if (!m_bullets.IsActive(i))
                    continue;

                Vector3 bulletPos = m_bullets.GetPosition(i);
                Vector3 enemyPos = m_enemies[enemyIndex].GetPosition();

                Vector3 diff = bulletPos - enemyPos;

                if (diff.Length() < 20.0f)
                {
                    m_enemies[enemyIndex].Damage(10);
                    m_bullets.Hit(i);

                    // 敵を撃破した場合
                    if (m_enemies[enemyIndex].IsDead())
                    {
                        m_defeatedEnemyCount++;

                        // 爆発エフェクトを生成
                        auto explosionEffect = NewGO<EffectEmitter>(0);
                        explosionEffect->Init(1);
                        explosionEffect->SetPosition(enemyPos);
                        explosionEffect->SetScale(Vector3(20.0f, 20.0f, 20.0f));
                        explosionEffect->Play();

                        break;
                    }
                }
            }
        }

    // 出現中の敵が残っているか確認
    bool isAnyEnemyAlive = false;

    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        if (m_enemies[i].IsActive() && !m_enemies[i].IsDead())
        {
            isAnyEnemyAlive = true;
            break;
        }
    }

    // 全ての敵を倒したら次のWaveまで5秒待機
    if (!isAnyEnemyAlive && !m_isWaveWaiting)
    {
        m_isWaveWaiting = true;
        m_waveWaitTimer = 150; 
    }



    // 海面モデルの更新
// 海面を後方へスクロール
    m_seaScrollZ -= 10.0f;

    // 1枚分進んだら位置をリセット
    if (m_seaScrollZ <= -10275.225f)
    {
        m_seaScrollZ += 10275.225f;
    }

    // 1枚目の位置
    m_seaRender.SetPosition(
        0.0f, -30.0f, m_seaScrollZ
    );

    // 2枚目の位置
    m_seaRender2.SetPosition(
        0.0f, -30.0f, m_seaScrollZ + 10275.225f
    );

    // 海面を更新
    m_seaRender.Update();
    m_seaRender2.Update();

}

void Game::Render(RenderContext& rc)
{
    // タイトル画面
    if (m_gameState == GameState::Title)
    {
        m_titleUI.Draw(rc);
        return;
    }

    // クリア画面
    if (m_gameState == GameState::Clear)
    {
        m_clearUI.Draw(rc);
        return;
    }

    // ゲームオーバー画面
    if (m_gameState == GameState::GameOver)
    {
        m_gameOverUI.Draw(rc);
        return;
    }

    // ゲームプレイ中
    if (!m_playerHP.IsDead())
    {
        m_modelRender.Draw(rc);
    }
    // 海面を描画
// 海面を描画
    m_seaRender.Draw(rc);
    m_seaRender2.Draw(rc);

    m_bullets.Render(rc);

    // 出現中の敵を描画
    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        if (!m_enemies[i].IsActive())
            continue;

        m_enemies[i].Render(rc);

        // 攻撃予告中なら赤ラインを描画
        if (m_enemies[i].IsWarning() && !m_enemies[i].IsDead())
        {
            m_warningLines[i].Draw(rc);
        }
    }

    m_reticle.Draw(rc);
    m_ab.Draw(rc);

    // HPバーを描画
    m_hpBase.Draw(rc);
    m_hpGauge.Draw(rc);

    // HPの文字と数値を描画
    m_hpLabel.Draw(rc);
    m_hpNumber.Draw(rc);

    // HEATバーを描画
    m_heatBase.Draw(rc);
    m_heatGauge.Draw(rc);

    // HEATの文字と数値を描画
    m_heatLabel.Draw(rc);
    m_heatNumber.Draw(rc);

}