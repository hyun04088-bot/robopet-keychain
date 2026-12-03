```cpp
#pragma once
// ============================================================
// RoboPet / DUO RING 2단계 모듈 (PixelFX + 8비트 BGM 통합판)
//   - 10-in-1 미니 오락실 전체에 PixelFX 폭발·스파크·화염·마법진·화면흔들림 적용
//   - 게임별 4종 8비트 칩튠 BGM 자동 전환 + 허브 우상단 [BGM ON/OFF] 토글
// 위치: keychain_pet/minigames.h
// ============================================================

enum MgSubApp {
  MG_HUB = 0,
  MG_FLAPPY,
  MG_MAZE,
  MG_2048,
  MG_BRICK,
  MG_TAMA,
  MG_POPIT,
  MG_RUNNER,
  MG_SHOOTER,
  MG_SLOT,
  MG_DICE
};

MgSubApp mgSub = MG_HUB;
static int mgHubPage = 0;

static bool mgTouching = false;
static int mgStartX = 0, mgStartY = 0, mgLastX = 0, mgLastY = 0;

// 1) 플래피 로보
static int mgFlapState = 0;
static float mgBirdY = 128.0f, mgBirdVy = 0.0f;
static float mgPipeX[2] = { 250.0f, 385.0f };
static int mgPipeGap[2] = { 125, 145 };
static bool mgPipeScored[2] = { false, false };
static int mgFlapScore = 0;
static bool mgFlapNewBest = false;
static unsigned long mgFlapOverMs = 0;

// 2) 기울기 구슬 미로
static const uint8_t MG_MAZE_MAPS[3][10][10] = {
  {
    {1,1,1,1,1,1,1,1,1,1},
    {1,0,0,0,1,0,0,0,0,1},
    {1,0,1,0,1,0,1,1,0,1},
    {1,0,1,0,0,0,0,1,0,1},
    {1,0,1,1,1,2,0,1,0,1},
    {1,0,0,0,0,0,0,1,0,1},
    {1,1,1,0,1,1,0,1,0,1},
    {1,0,0,0,2,1,0,0,0,1},
    {1,0,1,1,0,0,0,1,3,1},
    {1,1,1,1,1,1,1,1,1,1}
  },
  {
    {1,1,1,1,1,1,1,1,1,1},
    {1,0,0,0,0,0,2,0,0,1},
    {1,1,1,1,1,0,1,1,0,1},
    {1,0,0,0,0,0,0,0,0,1},
    {1,0,1,1,2,1,1,1,0,1},
    {1,0,1,0,0,0,0,0,0,1},
    {1,0,1,0,1,1,1,2,1,1},
    {1,2,0,0,0,0,0,0,0,1},
    {1,1,1,0,1,1,0,1,3,1},
    {1,1,1,1,1,1,1,1,1,1}
  },
  {
    {1,1,1,1,1,1,1,1,1,1},
    {1,0,0,2,0,0,0,0,0,1},
    {1,0,1,1,1,1,0,1,0,1},
    {1,0,0,0,0,1,0,1,0,1},
    {1,1,1,2,0,1,0,1,2,1},
    {1,0,0,0,0,0,0,1,0,1},
    {1,0,1,1,1,1,2,0,0,1},
    {1,0,0,2,0,0,0,1,0,1},
    {1,1,0,0,0,1,0,0,3,1},
    {1,1,1,1,1,1,1,1,1,1}
  }
};
static int mgMazeStage = 0;
static float mgBallX = 30.0f, mgBallY = 30.0f, mgBallVx = 0.0f, mgBallVy = 0.0f;
static uint8_t mgMazeAxisMode = 0;
static unsigned long mgMazeClearUntilMs = 0;

// 3) 2048 퍼즐
static uint16_t mg2048[4][4];
static int mg2048Score = 0, mg2048Best = 0;
static bool mg2048Over = false;

// 4) 벽돌 깨기
static uint8_t mgBricks[5][6];
static float mgPaddleX = 120.0f;
static float mgBrikBallX = 120.0f, mgBrikBallY = 210.0f, mgBrikVx = 2.6f, mgBrikVy = -3.1f;
static int mgBrickScore = 0, mgBrickBest = 0, mgBrickLives = 3, mgBrickStage = 1;
static int mgBrickState = 0;

// 5) 만보기 연동 다마고치
static uint32_t mgTamaCoins = 100;
static uint32_t mgTamaLastSteps = 0;
static int mgTamaHunger = 80, mgTamaHappy = 85, mgTamaExp = 0, mgTamaLevel = 1;
static uint8_t mgTamaHat = 0;
static uint8_t mgTamaHatMask = 0x01;
static const uint16_t MG_HAT_PRICE[5] = { 0, 40, 60, 80, 120 };
static const char* MG_HAT_NAME[5] = { "기본", "왕관", "선글라스", "리본", "마법모자" };
static unsigned long mgTamaAnimUntilMs = 0;
static int mgTamaAnimType = 0;
static unsigned long mgTamaLastDecayMs = 0;
static String mgTamaToast = "";
static unsigned long mgTamaToastUntilMs = 0;

// 6) 무한 뽁뽁이
static bool mgPopped[20];
static int mgPopLeft = 20;
static uint32_t mgPopTotal = 0;
static unsigned long mgPopRefillAtMs = 0;

// 7) 로보 러너
static int mgRunState = 0;
static float mgRunY = 216.0f, mgRunVy = 0.0f;
static bool mgRunDuck = false;
static float mgObsX[2] = { 260.0f, 410.0f };
static uint8_t mgObsType[2] = { 0, 1 };
static int mgRunScore = 0, mgRunBest = 0;
static unsigned long mgRunOverMs = 0;

// 8) 기울기 우주 슈팅
struct MgBullet { float x, y; bool active; };
struct MgEnemy  { float x, y, vx; uint8_t hp; bool active; };
static int mgShtState = 0;
static float mgShipX = 120.0f;
static MgBullet mgBullets[8];
static MgEnemy  mgEnemies[6];
static int mgShtScore = 0, mgShtBest = 0, mgShtLives = 3;
static unsigned long mgShtLastFireMs = 0, mgShtSpawnMs = 0, mgShtOverMs = 0;

// 9) 만보기 코인 3릴 네온 슬롯머신
static uint8_t mgSlotReel[3] = { 4, 4, 4 };
static bool mgSlotSpinning = false;
static unsigned long mgSlotStopMs[3] = { 0, 0, 0 };
static String mgSlotMsg = "5C 베팅! 당겨보세요";
static uint32_t mgSlotMsgCol = 0xFACC15U;

// 10) 다면체 주사위(D4~D20) & 4인 점수판
static uint8_t mgDiceTab = 0;
static const uint8_t MG_DICE_SIDES[6] = { 4, 6, 8, 10, 12, 20 };
static uint8_t mgDiceTypeIdx = 1;
static int mgDiceVal = 6;
static int mgDiceRollFrames = 0;
static unsigned long mgDiceLastShakeMs = 0;
static int mgPartyScores[4] = { 0, 0, 0, 0 };

// ============================================================
// 게임별 BGM 자동 매핑
// ============================================================
static void mgSyncBgm() {
  if (appMode != MODE_GAME) {
    bgmSetTrack(BGM_NONE);
    return;
  }
  switch (mgSub) {
    case MG_FLAPPY:
      bgmSetTrack(mgFlapState == 1 ? BGM_ARCADE_RUN : BGM_NONE);
      break;
    case MG_RUNNER:
      bgmSetTrack(mgRunState == 1 ? BGM_ARCADE_RUN : BGM_NONE);
      break;
    case MG_BRICK:
      bgmSetTrack(mgBrickState == 1 ? BGM_SPACE_ACTION : BGM_NONE);
      break;
    case MG_SHOOTER:
      bgmSetTrack(mgShtState == 1 ? BGM_SPACE_ACTION : BGM_NONE);
      break;
    case MG_MAZE:
    case MG_2048:
    case MG_TAMA:
      bgmSetTrack(BGM_COZY_PUZZLE);
      break;
    case MG_SLOT:
      bgmSetTrack(BGM_CASINO_PARTY);
      break;
    default:
      bgmSetTrack(BGM_NONE);
      break;
  }
}

bool mgIsActivePlay() {
  if (appMode != MODE_GAME) return false;
  if (mgSub == MG_FLAPPY && mgFlapState == 1) return true;
  if (mgSub == MG_BRICK && mgBrickState == 1) return true;
  if (mgSub == MG_MAZE) return true;
  if (mgSub == MG_RUNNER && mgRunState == 1) return true;
  if (mgSub == MG_SHOOTER && mgShtState == 1) return true;
  return false;
}

void mgSaveTama() {
  prefs.putUInt("t_coin", mgTamaCoins);
  prefs.putUInt("t_lstep", mgTamaLastSteps);
  prefs.putInt("t_hun", mgTamaHunger);
  prefs.putInt("t_hap", mgTamaHappy);
  prefs.putInt("t_exp", mgTamaExp);
  prefs.putInt("t_lvl", mgTamaLevel);
  prefs.putUChar("t_hat", mgTamaHat);
  prefs.putUChar("t_hmsk", mgTamaHatMask);
}

void mgTamaSyncSteps() {
  if (stepCount < mgTamaLastSteps) mgTamaLastSteps = 0;
  uint32_t diff = stepCount - mgTamaLastSteps;
  if (diff >= 20) {
    uint32_t earned = diff / 20;
    mgTamaCoins += earned;
    mgTamaLastSteps += earned * 20;
    mgSaveTama();
  }
}

void mgTamaAddExp(int pts) {
  mgTamaExp += pts;
  int need = mgTamaLevel * 50;
  while (mgTamaExp >= need && mgTamaLevel < 99) {
    mgTamaExp -= need;
    mgTamaLevel++;
    mgTamaCoins += 20;
    need = mgTamaLevel * 50;
    pfxMagicBurst(120, 132, 0xFACC15U);
    pfxFlash(0xFACC15U, 2);
    sfxHappy();
  }
}

void mgFlapReset(bool startNow) {
  mgBirdY = 128.0f; mgBirdVy = startNow ? -6.2f : 0.0f;
  mgPipeX[0] = 250.0f; mgPipeX[1] = 385.0f;
  mgPipeGap[0] = random(88, 178); mgPipeGap[1] = random(88, 178);
  mgPipeScored[0] = mgPipeScored[1] = false;
  mgFlapScore = 0; mgFlapNewBest = false;
  mgFlapState = startNow ? 1 : 0;
  pfxClear();
  if (startNow) { pfxFireBurst(64, mgBirdY + 8); sfxJump(); }
  mgSyncBgm();
}

void mgMazeResetBall() {
  mgBallX = 30.0f; mgBallY = 30.0f;
  mgBallVx = 0.0f; mgBallVy = 0.0f;
}

void mg2048Spawn() {
  int emptyR[16], emptyC[16], cnt = 0;
  for (int r = 0; r < 4; r++)
    for (int c = 0; c < 4; c++)
      if (mg2048[r][c] == 0) { emptyR[cnt] = r; emptyC[cnt] = c; cnt++; }
  if (cnt == 0) return;
  int pick = random(0, cnt);
  mg2048[emptyR[pick]][emptyC[pick]] = (random(0, 10) == 0) ? 4 : 2;
}

bool mg2048CheckOver() {
  for (int r = 0; r < 4; r++)
    for (int c = 0; c < 4; c++) {
      if (mg2048[r][c] == 0) return false;
      if (c < 3 && mg2048[r][c] == mg2048[r][c + 1]) return false;
      if (r < 3 && mg2048[r][c] == mg2048[r + 1][c]) return false;
    }
  return true;
}

void mg2048Reset() {
  memset(mg2048, 0, sizeof(mg2048));
  mg2048Score = 0; mg2048Over = false;
  mg2048Spawn(); mg2048Spawn();
  pfxClear();
}

bool mg2048SlideLine(uint16_t line[4], uint16_t &maxMerged) {
  uint16_t orig[4] = { line[0], line[1], line[2], line[3] };
  uint16_t tmp[4] = { 0, 0, 0, 0 };
  int idx = 0;
  for (int i = 0; i < 4; i++) if (line[i] != 0) tmp[idx++] = line[i];
  for (int i = 0; i < 3; i++) {
    if (tmp[i] != 0 && tmp[i] == tmp[i + 1]) {
      tmp[i] *= 2;
      mg2048Score += tmp[i];
      if (tmp[i] > maxMerged) maxMerged = tmp[i];
      tmp[i + 1] = 0;
      i++;
    }
  }
  idx = 0;
  for (int i = 0; i < 4; i++) line[i] = 0;
  for (int i = 0; i < 4; i++) if (tmp[i] != 0) line[idx++] = tmp[i];
  for (int i = 0; i < 4; i++) if (orig[i] != line[i]) return true;
  return false;
}

void mg2048Move(int dir) {
  if (mg2048Over) return;
  bool moved = false;
  uint16_t maxMerged = 0;
  uint16_t line[4];
  for (int i = 0; i < 4; i++) {
    if (dir == 0) {
      for (int c = 0; c < 4; c++) line[c] = mg2048[i][c];
      if (mg2048SlideLine(line, maxMerged)) moved = true;
      for (int c = 0; c < 4; c++) mg2048[i][c] = line[c];
    } else if (dir == 1) {
      for (int c = 0; c < 4; c++) line[c] = mg2048[i][3 - c];
      if (mg2048SlideLine(line, maxMerged)) moved = true;
      for (int c = 0; c < 4; c++) mg2048[i][3 - c] = line[c];
    } else if (dir == 2) {
      for (int r = 0; r < 4; r++) line[r] = mg2048[r][i];
      if (mg2048SlideLine(line, maxMerged)) moved = true;
      for (int r = 0; r < 4; r++) mg2048[r][i] = line[r];
    } else {
      for (int r = 0; r < 4; r++) line[r] = mg2048[3 - r][i];
      if (mg2048SlideLine(line, maxMerged)) moved = true;
      for (int r = 0; r < 4; r++) mg2048[3 - r][i] = line[r];
    }
  }
  if (moved) {
    mg2048Spawn();
    if (maxMerged >= 64) {
      pfxMagicBurst(120, 154, 0xFACC15U);
      pfxShake(4, 3);
      sfxScore();
    } else if (maxMerged > 0) {
      pfxSpark(120, 154, 0x38BDF8U);
      sfxClick();
    } else {
      sfxClick();
    }
    if (mg2048Score > mg2048Best) { mg2048Best = mg2048Score; prefs.putInt("g_2048", mg2048Best); }
    if (mg2048CheckOver()) {
      mg2048Over = true;
      pfxExplosion(120, 154);
      pfxFlash(0xFB7185U, 3);
      sfxCrash();
    }
  }
}

void mgBrickSpawnStage() {
  for (int r = 0; r < 5; r++)
    for (int c = 0; c < 6; c++) mgBricks[r][c] = 1;
  mgPaddleX = 120.0f; mgBrikBallX = 120.0f; mgBrikBallY = 220.0f;
  float spd = min(4.2f, 2.5f + mgBrickStage * 0.25f);
  mgBrikVx = (random(0, 2) == 0 ? 1.0f : -1.0f) * (spd * 0.85f);
  mgBrikVy = -spd;
}

void mgBrickReset(bool startNow) {
  mgBrickScore = 0; mgBrickLives = 3; mgBrickStage = 1;
  mgBrickSpawnStage();
  mgBrickState = startNow ? 1 : 0;
  pfxClear();
  if (startNow) sfxJump();
  mgSyncBgm();
}

void mgPopResetSheet() {
  for (int i = 0; i < 20; i++) mgPopped[i] = false;
  mgPopLeft = 20; mgPopRefillAtMs = 0;
}

void mgTryPopAt(int tx, int ty) {
  if (mgPopRefillAtMs > 0) return;
  const uint32_t rowCols[5] = { 0x22E8FFU, 0xFB7185U, 0xFACC15U, 0x4ADE80U, 0xC084FCU };
  for (int r = 0; r < 5; r++) {
    for (int c = 0; c < 4; c++) {
      int idx = r * 4 + c;
      if (mgPopped[idx]) continue;
      int cx = 45 + c * 50, cy = 68 + r * 38;
      if (hypotf(tx - cx, ty - cy) <= 21.0f) {
        mgPopped[idx] = true; mgPopLeft--; mgPopTotal++;
        pfxSpark(cx, cy, rowCols[r]);
        if (mgPopTotal % 10 == 0) prefs.putUInt("g_pop", mgPopTotal);
        queueNote(740 + (idx * 28) % 420, 22);
        if (mgPopLeft <= 0) {
          mgPopRefillAtMs = millis() + 650;
          prefs.putUInt("g_pop", mgPopTotal);
          pfxMagicBurst(120, 140, 0xC084FCU);
          sfxHappy();
        }
        return;
      }
    }
  }
}

void mgRunnerReset(bool startNow) {
  mgRunY = 216.0f; mgRunVy = 0.0f; mgRunDuck = false;
  mgObsX[0] = 260.0f; mgObsX[1] = 415.0f;
  mgObsType[0] = 0; mgObsType[1] = 1;
  mgRunScore = 0;
  mgRunState = startNow ? 1 : 0;
  pfxClear();
  if (startNow) { pfxSmokePuff(56, 214); sfxJump(); }
  mgSyncBgm();
}

void mgShooterFire() {
  if (millis() - mgShtLastFireMs < 180UL) return;
  for (int i = 0; i < 8; i++) {
    if (!mgBullets[i].active) {
      mgBullets[i] = { mgShipX, 226.0f, true };
      mgShtLastFireMs = millis();
      pfxFireBurst(mgShipX, 222.0f);
      queueNote(1180, 18);
      return;
    }
  }
}

void mgShooterReset(bool startNow) {
  mgShipX = 120.0f;
  mgShtScore = 0; mgShtLives = 3;
  for (int i = 0; i < 8; i++) mgBullets[i].active = false;
  for (int i = 0; i < 6; i++) mgEnemies[i].active = false;
  mgShtSpawnMs = millis();
  mgShtState = startNow ? 1 : 0;
  pfxClear();
  if (startNow) mgShooterFire();
  mgSyncBgm();
}

void mgRollDice() {
  mgDiceRollFrames = 14;
  pfxSpark(120, 164, 0x38BDF8U);
  sfxPoke();
}

void mgInit() {
  mg2048Best      = prefs.getInt("g_2048", 0);
  mgBrickBest     = prefs.getInt("g_brk", 0);
  mgRunBest       = prefs.getInt("g_run", 0);
  mgShtBest       = prefs.getInt("g_sht", 0);
  mgTamaCoins     = prefs.getUInt("t_coin", 100);
  mgTamaLastSteps = prefs.getUInt("t_lstep", stepCount);
  mgTamaHunger    = prefs.getInt("t_hun", 80);
  mgTamaHappy     = prefs.getInt("t_hap", 85);
  mgTamaExp       = prefs.getInt("t_exp", 0);
  mgTamaLevel     = prefs.getInt("t_lvl", 1);
  mgTamaHat       = prefs.getUChar("t_hat", 0);
  mgTamaHatMask   = prefs.getUChar("t_hmsk", 0x01);
  mgPopTotal      = prefs.getUInt("g_pop", 0);
  mgTamaLastDecayMs = millis();

  mgFlapReset(false); mgMazeResetBall(); mg2048Reset(); mgBrickReset(false);
  mgPopResetSheet(); mgRunnerReset(false); mgShooterReset(false);
}

void mgOpenHub() {
  mgSub = MG_HUB;
  mgTouching = false;
  pfxClear();
  mgTamaSyncSteps();
  mgSyncBgm();
}

void mgUpdate() {
  if (appMode != MODE_GAME) {
    bgmSetTrack(BGM_NONE);
    return;
  }

  pfxUpdate();

  if (millis() - mgTamaLastDecayMs > 900000UL) {
    mgTamaLastDecayMs = millis();
    if (mgTamaHunger > 10) mgTamaHunger--;
    if (mgTamaHappy > 10) mgTamaHappy--;
    mgSaveTama();
  }

  // 1) 플래피 로보
  if (mgSub == MG_FLAPPY && mgFlapState == 1) {
    mgBirdVy = min(mgBirdVy + 0.44f, 7.5f);
    mgBirdY += mgBirdVy;
    float spd = 2.6f + min(mgFlapScore * 0.06f, 1.8f);
    for (int i = 0; i < 2; i++) {
      mgPipeX[i] -= spd;
      if (!mgPipeScored[i] && mgPipeX[i] + 17 < 68) {
        mgPipeScored[i] = true; mgFlapScore++;
        pfxSpark(68, mgBirdY, 0xFACC15U);
        sfxScore();
      }
      if (mgPipeX[i] < -38) {
        mgPipeX[i] = max(248.0f, mgPipeX[1 - i] + 135.0f);
        mgPipeGap[i] = random(86, 176); mgPipeScored[i] = false;
      }
      if (77 > mgPipeX[i] && 59 < mgPipeX[i] + 34 &&
          (mgBirdY - 8 < mgPipeGap[i] - 42 || mgBirdY + 8 > mgPipeGap[i] + 42)) {
        mgFlapState = 2; mgFlapOverMs = millis();
        pfxExplosion(68, mgBirdY); pfxFlash(0xFB7185U, 3);
        sfxCrash();
        if (mgFlapScore > gameBest) {
          gameBest = mgFlapScore; mgFlapNewBest = true; prefs.putInt("g_best", gameBest);
          pfxMagicBurst(120, 120, 0xFACC15U);
        }
        mgSyncBgm();
        return;
      }
    }
    if (mgBirdY < 32) { mgBirdY = 32; mgBirdVy = 0; }
    if (mgBirdY > 236) {
      mgBirdY = 236; mgFlapState = 2; mgFlapOverMs = millis();
      pfxExplosion(68, 236); pfxFlash(0xFB7185U, 3);
      sfxCrash();
      if (mgFlapScore > gameBest) { gameBest = mgFlapScore; mgFlapNewBest = true; prefs.putInt("g_best", gameBest); }
      mgSyncBgm();
    }
  }

  // 2) 기울기 구슬 미로
  if (mgSub == MG_MAZE) {
    if (mgMazeClearUntilMs > 0) {
      if (millis() >= mgMazeClearUntilMs) {
        mgMazeClearUntilMs = 0; mgMazeStage = (mgMazeStage + 1) % 3; mgMazeResetBall();
      }
      return;
    }
    float gx = 0, gy = 0;
    if (mgMazeAxisMode == 0)      { gx = -imuAx; gy =  imuAy; }
    else if (mgMazeAxisMode == 1) { gx =  imuAx; gy = -imuAy; }
    else if (mgMazeAxisMode == 2) { gx =  imuAy; gy =  imuAx; }
    else                          { gx = -imuAy; gy = -imuAx; }

    mgBallVx = constrain((mgBallVx + gx * 0.72f) * 0.88f, -3.8f, 3.8f);
    mgBallVy = constrain((mgBallVy + gy * 0.72f) * 0.88f, -3.8f, 3.8f);

    const float R = 6.0f;
    auto isWall = [](float px, float py) {
      int c = constrain((int)(px / 20.0f), 0, 9);
      int r = constrain((int)(py / 20.0f), 0, 9);
      return MG_MAZE_MAPS[mgMazeStage][r][c] == 1;
    };

    float nx = mgBallX + mgBallVx;
    if (!isWall(nx - R, mgBallY - R + 1) && !isWall(nx + R, mgBallY - R + 1) &&
        !isWall(nx - R, mgBallY + R - 1) && !isWall(nx + R, mgBallY + R - 1)) mgBallX = nx;
    else mgBallVx *= -0.35f;

    float ny = mgBallY + mgBallVy;
    if (!isWall(mgBallX - R + 1, ny - R) && !isWall(mgBallX + R - 1, ny - R) &&
        !isWall(mgBallX - R + 1, ny + R) && !isWall(mgBallX + R - 1, ny + R)) mgBallY = ny;
    else mgBallVy *= -0.35f;

    int cr = constrain((int)(mgBallY / 20.0f), 0, 9);
    int cc = constrain((int)(mgBallX / 20.0f), 0, 9);
    uint8_t tile = MG_MAZE_MAPS[mgMazeStage][cr][cc];
    if (tile == 2) {
      pfxExplosion(20 + mgBallX, 38 + mgBallY, 0xFB7185U, 0xEF4444U);
      sfxCrash(); mgMazeResetBall();
    } else if (tile == 3) {
      pfxMagicBurst(20 + mgBallX, 38 + mgBallY, 0xFACC15U);
      pfxFlash(0x4ADE80U, 2);
      sfxHappy(); mgTamaCoins += 10; mgSaveTama(); mgMazeClearUntilMs = millis() + 1400;
    }
  }

  // 4) 벽돌 깨기
  if (mgSub == MG_BRICK && mgBrickState == 1) {
    const uint32_t rowCols[5] = { 0xFB7185U, 0xFB923CU, 0xFACC15U, 0x4ADE80U, 0x38BDF8U };
    mgBrikBallX += mgBrikVx; mgBrikBallY += mgBrikVy;
    if (mgBrikBallX < 14) { mgBrikBallX = 14; mgBrikVx = fabsf(mgBrikVx); sfxClick(); }
    if (mgBrikBallX > 226) { mgBrikBallX = 226; mgBrikVx = -fabsf(mgBrikVx); sfxClick(); }
    if (mgBrikBallY < 38) { mgBrikBallY = 38; mgBrikVy = fabsf(mgBrikVy); sfxClick(); }

    if (mgBrikVy > 0 && mgBrikBallY >= 230 && mgBrikBallY <= 244 && fabsf(mgBrikBallX - mgPaddleX) <= 32.0f) {
      mgBrikBallY = 229;
      float hit = (mgBrikBallX - mgPaddleX) / 28.0f;
      mgBrikVx = constrain(hit * 3.8f, -4.2f, 4.2f);
      if (fabsf(mgBrikVx) < 0.7f) mgBrikVx = (mgBrikVx < 0 ? -0.9f : 0.9f);
      mgBrikVy = -fabsf(mgBrikVy);
      pfxSpark(mgBrikBallX, 234, EYE_COLORS[eyeColorIdx]);
      queueNote(660, 22);
    }

    int remain = 0;
    for (int r = 0; r < 5; r++) {
      for (int c = 0; c < 6; c++) {
        if (!mgBricks[r][c]) continue;
        remain++;
        int bx = 13 + c * 36, by = 46 + r * 15;
        if (mgBrikBallX + 5 > bx && mgBrikBallX - 5 < bx + 34 &&
            mgBrikBallY + 5 > by && mgBrikBallY - 5 < by + 12) {
          mgBricks[r][c] = 0; remain--;
          mgBrikVy = -mgBrikVy; mgBrickScore += 10;
          pfxSpark(bx + 17, by + 6, rowCols[r]);
          pfxShake(2, 2);
          if (mgBrickScore > mgBrickBest) { mgBrickBest = mgBrickScore; prefs.putInt("g_brk", mgBrickBest); }
          queueNote(900 + (4 - r) * 110, 26);
          break;
        }
      }
    }

    if (remain == 0) {
      mgBrickStage++; mgTamaCoins += 15; mgSaveTama();
      pfxMagicBurst(120, 120, 0xFACC15U); pfxFlash(0x4ADE80U, 2);
      sfxHappy(); mgBrickSpawnStage();
    } else if (mgBrikBallY > 266) {
      mgBrickLives--;
      pfxExplosion(mgBrikBallX, 256); pfxFlash(0xFB7185U, 2);
      sfxCrash();
      if (mgBrickLives <= 0) { mgBrickState = 2; mgSyncBgm(); }
      else { mgBrikBallX = mgPaddleX; mgBrikBallY = 220; mgBrikVy = -fabsf(mgBrikVy); }
    }
  }

  // 6) 뽁뽁이 자동 리필
  if (mgSub == MG_POPIT && mgPopRefillAtMs > 0 && millis() >= mgPopRefillAtMs) {
    mgPopResetSheet(); sfxSwipe();
  }

  // 7) 로보 러너
  if (mgSub == MG_RUNNER && mgRunState == 1) {
    mgRunScore++;
    if (mgRunScore % 100 == 0) {
      pfxSpark(56, mgRunY - 16, 0xFACC15U);
      sfxScore();
    }
    float spd = 3.5f + min(3.2f, mgRunScore * 0.0025f);

    bool wasAir = (mgRunY < 215.0f);
    if (mgRunY < 216.0f || mgRunVy < 0.0f) {
      mgRunVy += 0.62f;
      mgRunY += mgRunVy;
      if (mgRunY >= 216.0f) {
        mgRunY = 216.0f; mgRunVy = 0.0f;
        if (wasAir) pfxSmokePuff(56, 216);
      }
    }

    int pTop = (int)mgRunY - (mgRunDuck && mgRunY >= 215.0f ? 14 : 26);
    int pBot = (int)mgRunY;
    for (int i = 0; i < 2; i++) {
      mgObsX[i] -= spd;
      if (mgObsX[i] < -26.0f) {
        mgObsX[i] = max(255.0f, mgObsX[1 - i] + (float)random(130, 195));
        mgObsType[i] = (mgRunScore > 120 && random(0, 3) == 0) ? 1 : 0;
      }
      int ox = (int)mgObsX[i];
      if (ox < 68 && ox + 16 > 46) {
        bool hit = (mgObsType[i] == 0) ? (pBot > 196) : (pTop < 198 && pBot > 176);
        if (hit) {
          mgRunState = 2; mgRunOverMs = millis();
          pfxExplosion(56, mgRunY - 12); pfxFlash(0xFB7185U, 3);
          sfxCrash();
          if (mgRunScore > mgRunBest) {
            mgRunBest = mgRunScore; prefs.putInt("g_run", mgRunBest);
            pfxMagicBurst(120, 110, 0xFACC15U);
          }
          mgSyncBgm();
          return;
        }
      }
    }
  }

  // 8) 기울기 우주 슈팅
  if (mgSub == MG_SHOOTER && mgShtState == 1) {
    mgShipX = constrain(mgShipX - imuAx * 8.5f, 24.0f, 216.0f);
    if (mgTouching) mgShooterFire();

    for (int i = 0; i < 8; i++) {
      if (!mgBullets[i].active) continue;
      mgBullets[i].y -= 6.5f;
      if (mgBullets[i].y < 30.0f) mgBullets[i].active = false;
    }

    unsigned long spawnGap = (unsigned long)max(480L, 1150L - (long)(mgShtScore * 2));
    if (millis() - mgShtSpawnMs >= spawnGap) {
      mgShtSpawnMs = millis();
      for (int i = 0; i < 6; i++) {
        if (!mgEnemies[i].active) {
          bool ufo = (random(0, 3) == 0);
          mgEnemies[i] = {
            (float)random(30, 210), 34.0f,
            ufo ? ((random(0, 2) == 0 ? 1.0f : -1.0f) * 1.6f) : 0.0f,
            (uint8_t)(ufo ? 2 : 1), true
          };
          break;
        }
      }
    }

    float fallSpd = 1.6f + min(1.8f, mgShtScore * 0.004f);
    for (int e = 0; e < 6; e++) {
      if (!mgEnemies[e].active) continue;
      mgEnemies[e].y += fallSpd;
      mgEnemies[e].x += mgEnemies[e].vx;
      if (mgEnemies[e].x < 24.0f || mgEnemies[e].x > 216.0f) mgEnemies[e].vx = -mgEnemies[e].vx;

      for (int b = 0; b < 8; b++) {
        if (!mgBullets[b].active) continue;
        if (fabsf(mgBullets[b].x - mgEnemies[e].x) < 14.0f && fabsf(mgBullets[b].y - mgEnemies[e].y) < 14.0f) {
          mgBullets[b].active = false;
          mgEnemies[e].hp--;
          if (mgEnemies[e].hp == 0) {
            pfxExplosion(mgEnemies[e].x, mgEnemies[e].y, 0xFEF08AU, 0xC084FCU);
            mgEnemies[e].active = false;
            mgShtScore += 10;
            if (mgShtScore > mgShtBest) { mgShtBest = mgShtScore; prefs.putInt("g_sht", mgShtBest); }
            sfxScore();
          } else {
            pfxSpark(mgEnemies[e].x, mgEnemies[e].y, 0x38BDF8U);
            queueNote(520, 20);
          }
          break;
        }
      }

      if (!mgEnemies[e].active) continue;
      bool hitShip = (fabsf(mgEnemies[e].x - mgShipX) < 18.0f && mgEnemies[e].y > 224.0f);
      if (hitShip || mgEnemies[e].y > 264.0f) {
        pfxExplosion(mgEnemies[e].x, min(246.0f, mgEnemies[e].y), 0xFFFFFFU, 0xFB7185U);
        pfxFlash(0xEF4444U, 3);
        mgEnemies[e].active = false;
        mgShtLives--;
        sfxCrash();
        if (mgShtLives <= 0) {
          mgShtState = 2; mgShtOverMs = millis();
          mgSyncBgm();
          return;
        }
      }
    }
  }

  // 9) 네온 슬롯머신
  if (mgSub == MG_SLOT && mgSlotSpinning) {
    bool anySpinning = false;
    for (int i = 0; i < 3; i++) {
      if (millis() < mgSlotStopMs[i]) {
        mgSlotReel[i] = (mgSlotReel[i] + 1) % 5;
        anySpinning = true;
      }
    }
    static unsigned long lastReelTick = 0;
    if (anySpinning && millis() - lastReelTick > 90UL) {
      lastReelTick = millis();
      queueNote(680, 14);
    }
    if (!anySpinning) {
      mgSlotSpinning = false;
      if (mgSlotReel[0] == mgSlotReel[1] && mgSlotReel[1] == mgSlotReel[2]) {
        uint32_t prize = (mgSlotReel[0] == 4) ? 150 : (mgSlotReel[0] == 3 ? 80 : 40);
        mgTamaCoins += prize;
        mgSaveTama();
        mgSlotMsg = (mgSlotReel[0] == 4) ? "777 잭팟!! +150C" : ("트리플 당첨! +" + String(prize) + "C");
        mgSlotMsgCol = 0xFACC15U;
        pfxMagicBurst(120, 113, 0xFACC15U);
        pfxFlash(0xFACC15U, 3);
        pfxShake(5, 3);
        sfxCoupleAlert();
      } else if (mgSlotReel[0] == mgSlotReel[1] || mgSlotReel[1] == mgSlotReel[2] || mgSlotReel[0] == mgSlotReel[2]) {
        mgTamaCoins += 12;
        mgSaveTama();
        mgSlotMsg = "투페어 보너스! +12C";
        mgSlotMsgCol = 0x4ADE80U;
        pfxSpark(120, 113, 0x4ADE80U);
        sfxHappy();
      } else {
        mgSlotMsg = "아쉽다! 한 번 더?";
        mgSlotMsgCol = 0x94A3B8U;
        sfxGrumpy();
      }
    }
  }

  // 10) 다면체 주사위
  if (mgSub == MG_DICE) {
    if (mgDiceRollFrames > 0) {
      mgDiceRollFrames--;
      uint8_t sides = MG_DICE_SIDES[mgDiceTypeIdx];
      mgDiceVal = (int)random(1, sides + 1);
      if (mgDiceRollFrames % 3 == 0) queueNote(600 + mgDiceVal * 25, 16);
      if (mgDiceRollFrames == 0) {
        pfxMagicBurst(120, 164, 0x38BDF8U);
        pfxShake(3, 2);
        sfxScore();
      }
    } else if (mgDiceTab == 0 && (fabsf(imuAx) > 1.45f || fabsf(imuAy) > 1.45f) && millis() - mgDiceLastShakeMs > 900UL) {
      mgDiceLastShakeMs = millis();
      mgRollDice();
    }
  }
}

void mgHandleTouch(bool nowTouch, int tx, int ty) {
  if (mgSub == MG_BRICK && mgBrickState == 1 && nowTouch) mgPaddleX = constrain((float)tx, 36.0f, 204.0f);
  if (mgSub == MG_POPIT && nowTouch && ty >= 44 && ty <= 240) mgTryPopAt(tx, ty);
  if (mgSub == MG_RUNNER && mgRunState == 1) mgRunDuck = nowTouch;

  if (nowTouch && !mgTouching) {
    mgTouching = true; mgStartX = mgLastX = tx; mgStartY = mgLastY = ty;
    if (mgSub == MG_FLAPPY && mgFlapState == 1) {
      mgBirdVy = -6.2f;
      pfxFireBurst(64, mgBirdY + 8);
      sfxJump();
    }
    if (mgSub == MG_RUNNER && mgRunState == 1 && mgRunY >= 215.0f) {
      mgRunVy = -9.6f; mgRunDuck = false;
      pfxSmokePuff(56, 214);
      pfxFireBurst(52, 214);
      sfxJump();
    }
    if (mgSub == MG_SHOOTER && mgShtState == 1) { mgShooterFire(); }
  } else if (nowTouch && mgTouching) {
    mgLastX = tx; mgLastY = ty;
  } else if (!nowTouch && mgTouching) {
    mgTouching = false;
    mgRunDuck = false;
    int dx = mgLastX - mgStartX, dy = mgLastY - mgStartY;
    bool isTap = (hypotf(dx, dy) < 24);

    // 좌상단 뒤로가기 (<메뉴 / <허브)
    if (isTap && mgLastX < 76 && mgLastY < 34) {
      if (mgSub == MG_HUB) {
        bgmSetTrack(BGM_NONE);
        appMode = MODE_LAUNCHER;
        sfxSwipe();
        return;
      } else if (!mgIsActivePlay() || mgSub == MG_MAZE) {
        mgSub = MG_HUB;
        pfxClear();
        mgSyncBgm();
        sfxSwipe();
        return;
      }
    }

    // 허브 화면 처리 (+ 우상단 BGM ON/OFF 토글)
    if (mgSub == MG_HUB) {
      if (isTap && mgLastX >= 146 && mgLastY <= 34) {
        bgmToggle();
        sfxClick();
        return;
      }
      if (!isTap && abs(dx) > 45 && abs(dx) > abs(dy)) {
        mgHubPage = 1 - mgHubPage;
        sfxSwipe();
        return;
      }
      if (isTap && mgLastX >= 16 && mgLastX <= 224 && mgLastY >= 38 && mgLastY <= 254) {
        int col = (mgLastX >= 120) ? 1 : 0;
        int row = constrain((mgLastY - 38) / 72, 0, 2);
        int idx = mgHubPage * 6 + row * 2 + col;
        if (idx < 10) {
          sfxClick();
          pfxClear();
          if (idx == 0)      { mgSub = MG_FLAPPY;  mgFlapReset(false); }
          else if (idx == 1) { mgSub = MG_MAZE;    mgMazeResetBall(); }
          else if (idx == 2) { mgSub = MG_2048;    }
          else if (idx == 3) { mgSub = MG_BRICK;   mgBrickReset(false); }
          else if (idx == 4) { mgSub = MG_TAMA;    mgTamaSyncSteps(); }
          else if (idx == 5) { mgSub = MG_POPIT;   }
          else if (idx == 6) { mgSub = MG_RUNNER;  mgRunnerReset(false); }
          else if (idx == 7) { mgSub = MG_SHOOTER; mgShooterReset(false); }
          else if (idx == 8) { mgSub = MG_SLOT;    mgTamaSyncSteps(); }
          else if (idx == 9) { mgSub = MG_DICE;    }
          mgSyncBgm();
        }
      }
      return;
    }

    if (mgSub == MG_FLAPPY && isTap) {
      if (mgFlapState == 0 || (mgFlapState == 2 && millis() - mgFlapOverMs > 450)) mgFlapReset(true);
    } else if (mgSub == MG_MAZE && isTap) {
      if (mgLastX > 152 && mgLastY < 38) { mgMazeAxisMode = (mgMazeAxisMode + 1) % 4; sfxClick(); }
      else if (mgLastY > 246) { mgMazeStage = (mgMazeStage + 1) % 3; mgMazeResetBall(); sfxSwipe(); }
    } else if (mgSub == MG_2048) {
      if (isTap) {
        if (mgLastX > 154 && mgLastY < 56) { mg2048Reset(); sfxClick(); }
        else if (mg2048Over) { mg2048Reset(); sfxClick(); }
      } else if (hypotf(dx, dy) >= 26) {
        if (abs(dx) > abs(dy)) mg2048Move(dx < 0 ? 0 : 1);
        else mg2048Move(dy < 0 ? 2 : 3);
      }
    } else if (mgSub == MG_BRICK && isTap) {
      if (mgBrickState == 0 || mgBrickState == 2) mgBrickReset(true);
    } else if (mgSub == MG_TAMA && isTap) {
      if (mgLastY >= 216 && mgLastY <= 262) {
        if (mgLastX < 84) {
          if (mgTamaCoins >= 15) {
            mgTamaCoins -= 15; mgTamaHunger = min(100, mgTamaHunger + 25); mgTamaAddExp(15);
            mgTamaAnimType = 1; mgTamaAnimUntilMs = millis() + 1400;
            mgTamaToast = "냠냠! 배고픔 +25"; mgTamaToastUntilMs = millis() + 1500;
            pfxSpark(120, 138, 0xFB923CU);
            mgSaveTama(); sfxHappy();
          } else { mgTamaToast = "코인 부족! 걸어보세요"; mgTamaToastUntilMs = millis() + 1500; sfxGrumpy(); }
        } else if (mgLastX < 156) {
          mgTamaHappy = min(100, mgTamaHappy + 15); mgTamaAddExp(8);
          mgTamaAnimType = 2; mgTamaAnimUntilMs = millis() + 1400;
          mgTamaToast = "신난다! 행복 +15"; mgTamaToastUntilMs = millis() + 1500;
          pfxPixelHeartBurst(120, 128);
          mgSaveTama(); sfxPoke();
        } else {
          uint8_t nextHat = (mgTamaHat + 1) % 5;
          if (mgTamaHatMask & (1 << nextHat)) {
            mgTamaHat = nextHat; mgTamaAnimType = 3; mgTamaAnimUntilMs = millis() + 1200;
            mgTamaToast = String(MG_HAT_NAME[nextHat]) + " 착용!"; mgTamaToastUntilMs = millis() + 1500;
            pfxMagicBurst(120, 126, 0xC084FCU);
            mgSaveTama(); sfxClick();
          } else if (mgTamaCoins >= MG_HAT_PRICE[nextHat]) {
            mgTamaCoins -= MG_HAT_PRICE[nextHat]; mgTamaHatMask |= (1 << nextHat);
            mgTamaHat = nextHat; mgTamaAddExp(25); mgTamaAnimType = 3; mgTamaAnimUntilMs = millis() + 1500;
            mgTamaToast = String(MG_HAT_NAME[nextHat]) + " 구매완료!"; mgTamaToastUntilMs = millis() + 1700;
            pfxMagicBurst(120, 126, 0xFACC15U);
            mgSaveTama(); sfxHappy();
          } else {
            mgTamaHat = 0;
            mgTamaToast = String(MG_HAT_NAME[nextHat]) + " " + String(MG_HAT_PRICE[nextHat]) + "C 필요";
            mgTamaToastUntilMs = millis() + 1700; mgSaveTama(); sfxGrumpy();
          }
        }
      }
    } else if (mgSub == MG_POPIT && isTap) {
      if (mgLastY >= 244) { mgPopResetSheet(); sfxSwipe(); }
    } else if (mgSub == MG_RUNNER && isTap) {
      if (mgRunState == 0 || (mgRunState == 2 && millis() - mgRunOverMs > 450)) mgRunnerReset(true);
    } else if (mgSub == MG_SHOOTER && isTap) {
      if (mgShtState == 0 || (mgShtState == 2 && millis() - mgShtOverMs > 450)) mgShooterReset(true);
    } else if (mgSub == MG_SLOT && isTap) {
      if (!mgSlotSpinning && mgLastY >= 204 && mgLastY <= 262) {
        if (mgTamaCoins >= 5) {
          mgTamaCoins -= 5;
          mgSaveTama();
          mgSlotSpinning = true;
          mgSlotStopMs[0] = millis() + 650UL;
          mgSlotStopMs[1] = millis() + 1150UL;
          mgSlotStopMs[2] = millis() + 1650UL;
          mgSlotMsg = "행운을 빕니다!!";
          mgSlotMsgCol = 0x38BDF8U;
          pfxSpark(120, 228, 0xFACC15U);
          sfxJump();
        } else {
          mgSlotMsg = "코인 부족! (20걸음=1C)";
          mgSlotMsgCol = 0xFB7185U;
          sfxGrumpy();
        }
      }
    } else if (mgSub == MG_DICE && isTap) {
      if (mgLastY >= 34 && mgLastY <= 64) {
        mgDiceTab = (mgLastX < 120) ? 0 : 1;
        sfxClick();
        return;
      }
      if (mgDiceTab == 0) {
        if (mgLastY >= 68 && mgLastY <= 104) {
          mgDiceTypeIdx = (uint8_t)constrain((mgLastX - 12) / 36, 0, 5);
          mgDiceVal = MG_DICE_SIDES[mgDiceTypeIdx];
          sfxClick();
        } else if (mgLastY >= 110) {
          mgRollDice();
        }
      } else {
        if (mgLastY >= 72 && mgLastY <= 220) {
          int col = (mgLastX >= 120) ? 1 : 0;
          int row = (mgLastY >= 146) ? 1 : 0;
          int pIdx = row * 2 + col;
          mgPartyScores[pIdx]++;
          pfxSpark(67 + col * 106, 105 + row * 74, 0x38BDF8U);
          sfxClick();
        } else if (mgLastY >= 226) {
          for (int i = 0; i < 4; i++) mgPartyScores[i] = 0;
          sfxSwipe();
        }
      }
    }
  }
}

void mgDrawBackChip(const char* label) {
  canvas.fillRoundRect(22, 7, 50, 20, 10, 0x1E293BU);
  canvas.setFont(&lgfx::fonts::efontKR_12); canvas.setTextDatum(MC_DATUM);
  canvas.setTextColor(0xE2E8F0U); canvas.drawString(label, 47, 17);
}

void mgDrawHub() {
  canvas.fillScreen(0x070B14U);
  mgDrawBackChip("<메뉴");

  // 우상단 8비트 BGM ON/OFF 토글 칩
  bool bgmOn = bgmIsEnabled();
  canvas.fillRoundRect(150, 7, 68, 20, 10, bgmOn ? 0x059669U : 0x334155U);
  canvas.setFont(&lgfx::fonts::Font0);
  canvas.setTextDatum(MC_DATUM);
  canvas.setTextColor(TFT_WHITE);
  canvas.drawString(bgmOn ? "BGM ON" : "BGM OFF", 184, 17);

  const char* names[10] = {
    "플래피로보", "구슬 미로", "2048 퍼즐", "벽돌 깨기", "다마고치", "무한뽁뽁이",
    "로보 러너",  "우주 슈팅", "슬롯머신",  "주사위·점수"
  };
  const char* subs[10] = {
    "터치 점프", "기울기센서", "숫자 합치기", "드래그 반사", "걸음 코인", "스트레스해소",
    "점프·숙이기", "기울기레이저", "5C 잭팟", "D4~D20·4인"
  };
  const uint32_t cols[10] = {
    0x38BDF8U, 0xFB923CU, 0xFACC15U, 0xFB7185U, 0x4ADE80U, 0xC084FCU,
    0x22E8FFU, 0xF43F5EU, 0xFACC15U, 0x34D399U
  };

  for (int i = 0; i < 6; i++) {
    int idx = mgHubPage * 6 + i;
    if (idx >= 10) continue;
    int col = i % 2, row = i / 2;
    int bx = 18 + col * 106, by = 38 + row * 72;
    canvas.fillRoundRect(bx, by, 98, 64, 16, 0x151D2EU);
    canvas.drawRoundRect(bx, by, 98, 64, 16, cols[idx]);
    canvas.setFont(&lgfx::fonts::efontKR_16); canvas.setTextDatum(MC_DATUM);
    canvas.setTextColor(TFT_WHITE); canvas.drawString(names[idx], bx + 49, by + 24);
    canvas.setFont(&lgfx::fonts::efontKR_12); canvas.setTextColor(cols[idx]);
    canvas.drawString(subs[idx], bx + 49, by + 48);
  }

  canvas.fillCircle(112, 266, mgHubPage == 0 ? 4 : 2, mgHubPage == 0 ? 0x38BDF8U : 0x475569U);
  canvas.fillCircle(128, 266, mgHubPage == 1 ? 4 : 2, mgHubPage == 1 ? 0x38BDF8U : 0x475569U);
}

void mgDrawFlappy(uint32_t frame) {
  int sx = pfxGetShakeX(), sy = pfxGetShakeY();
  uint32_t roboCol = EYE_COLORS[eyeColorIdx];
  canvas.fillScreen(0x070B18U);
  if (mgFlapState != 0) {
    for (int i = 0; i < 2; i++) {
      int px = (int)mgPipeX[i] + sx, topH = mgPipeGap[i] - 42, botY = mgPipeGap[i] + 42;
      if (topH > 26) { canvas.fillRect(px, 26 + sy, 34, topH - 26, 0x16A34AU); canvas.fillRoundRect(px - 3, topH - 12 + sy, 40, 12, 3, 0x4ADE80U); }
      if (botY < 246) { canvas.fillRect(px, botY + sy, 34, 246 - botY, 0x16A34AU); canvas.fillRoundRect(px - 3, botY + sy, 40, 12, 3, 0x4ADE80U); }
    }
  }
  canvas.fillRect(0, 246 + sy, 240, 34, 0x1E293BU); canvas.fillRect(0, 246 + sy, 240, 5, 0x4ADE80U);
  int by = ((mgFlapState == 0) ? (126 + (int)(sinf(frame * 0.14f) * 8)) : (int)mgBirdY) + sy;
  canvas.fillRoundRect(55 + sx, by - 11, 26, 22, 6, 0x1E293BU); canvas.drawRoundRect(55 + sx, by - 11, 26, 22, 6, roboCol);
  canvas.fillRoundRect(61 + sx, by - 5, 6, 7, 2, roboCol); canvas.fillRoundRect(70 + sx, by - 5, 6, 7, 2, roboCol);

  if (mgFlapState == 1) {
    char sc[12]; snprintf(sc, sizeof(sc), "%d", mgFlapScore);
    canvas.setFont(&lgfx::fonts::Font4); canvas.setTextDatum(TC_DATUM); canvas.setTextColor(TFT_WHITE); canvas.drawString(sc, 120, 32);
  } else if (mgFlapState == 0) {
    mgDrawBackChip("<허브");
    canvas.setFont(&lgfx::fonts::efontKR_16); canvas.setTextDatum(TC_DATUM); canvas.setTextColor(roboCol); canvas.drawString("플래피 로보", 120, 48);
    char bStr[24]; snprintf(bStr, sizeof(bStr), "최고 기록: %d", gameBest);
    canvas.setTextColor(0xFACC15U); canvas.drawString(bStr, 120, 74);
    canvas.fillRoundRect(46, 178, 148, 36, 18, 0x0284C7U); canvas.setTextColor(TFT_WHITE); canvas.drawString("터치해서 시작!", 120, 188);
  } else {
    mgDrawBackChip("<허브");
    canvas.fillRoundRect(30, 62, 180, 142, 18, 0x0F172AU); canvas.drawRoundRect(30, 62, 180, 142, 18, 0xFB7185U);
    canvas.setFont(&lgfx::fonts::Font4); canvas.setTextDatum(TC_DATUM); canvas.setTextColor(0xFB7185U); canvas.drawString("GAME OVER", 120, 74);
    char scL[32], bsL[32]; snprintf(scL, sizeof(scL), "점수: %d", mgFlapScore); snprintf(bsL, sizeof(bsL), mgFlapNewBest ? "신기록! %d" : "최고: %d", gameBest);
    canvas.setFont(&lgfx::fonts::efontKR_16); canvas.setTextColor(TFT_WHITE); canvas.drawString(scL, 120, 114);
    canvas.setTextColor(mgFlapNewBest ? 0xFACC15U : 0x94A3B8U); canvas.drawString(bsL, 120, 138);
    canvas.fillRoundRect(54, 164, 132, 28, 14, 0x16A34AU); canvas.setTextColor(TFT_WHITE); canvas.drawString("터치로 재도전", 120, 170);
  }
}

void mgDrawMaze() {
  int sx = pfxGetShakeX(), sy = pfxGetShakeY();
  canvas.fillScreen(0x070B14U);
  mgDrawBackChip("<허브");
  char stg[16]; snprintf(stg, sizeof(stg), "STAGE %d", mgMazeStage + 1);
  canvas.setFont(&lgfx::fonts::Font2); canvas.setTextDatum(TC_DATUM); canvas.setTextColor(0xFB923CU); canvas.drawString(stg, 118, 10);

  canvas.fillRoundRect(160, 7, 56, 20, 10, 0x1E293BU);
  canvas.setFont(&lgfx::fonts::efontKR_12); canvas.setTextDatum(MC_DATUM); canvas.setTextColor(0x38BDF8U);
  char axLbl[12]; snprintf(axLbl, sizeof(axLbl), "축:%d", mgMazeAxisMode + 1);
  canvas.drawString(axLbl, 188, 17);

  const int ox = 20 + sx, oy = 38 + sy;
  for (int r = 0; r < 10; r++) {
    for (int c = 0; c < 10; c++) {
      uint8_t t = MG_MAZE_MAPS[mgMazeStage][r][c];
      int x = ox + c * 20, y = oy + r * 20;
      if (t == 1) canvas.fillRoundRect(x + 1, y + 1, 18, 18, 4, 0x2563EBU);
      else if (t == 2) { canvas.fillCircle(x + 10, y + 10, 7, 0x05070CU); canvas.drawCircle(x + 10, y + 10, 7, 0xEF4444U); }
      else if (t == 3) { canvas.fillCircle(x + 10, y + 10, 8, 0xFACC15U); canvas.drawCircle(x + 10, y + 10, 5, TFT_WHITE); }
    }
  }
  canvas.fillCircle(ox + (int)mgBallX, oy + (int)mgBallY, 6, EYE_COLORS[eyeColorIdx]);
  canvas.fillCircle(ox + (int)mgBallX - 2, oy + (int)mgBallY - 2, 2, TFT_WHITE);

  if (mgMazeClearUntilMs > 0) {
    canvas.fillRoundRect(36, 112, 168, 52, 16, 0x16A34AU);
    canvas.setFont(&lgfx::fonts::efontKR_16); canvas.setTextDatum(MC_DATUM); canvas.setTextColor(TFT_WHITE);
    canvas.drawString("클리어! +10 코인", 120, 138);
  }
  canvas.setFont(&lgfx::fonts::efontKR_12); canvas.setTextDatum(MC_DATUM); canvas.setTextColor(0x94A3B8U);
  canvas.drawString("기울여서 골인! (하단 탭: 다음맵)", 120, 257);
}

uint32_t mg2048Color(uint16_t v) {
  switch (v) {
    case 0: return 0x1E293BU; case 2: return 0x334155U; case 4: return 0x475569U;
    case 8: return 0xEA580CU; case 16: return 0xDC2626U; case 32: return 0xDB2777U;
    case 64: return 0x9333EAU; case 128: return 0x2563EBU; case 256: return 0x0284C7U;
    case 512: return 0x059669U; case 1024: return 0xCA8A04U; default: return 0xFACC15U;
  }
}

void mgDraw2048() {
  int sx = pfxGetShakeX(), sy = pfxGetShakeY();
  canvas.fillScreen(0x0B1120U);
  mgDrawBackChip("<허브");
  char scBuf[28]; snprintf(scBuf, sizeof(scBuf), "%d / B:%d", mg2048Score, mg2048Best);
  canvas.setFont(&lgfx::fonts::Font0); canvas.setTextDatum(MC_DATUM); canvas.setTextColor(0xFACC15U); canvas.drawString(scBuf, 118, 44);

  canvas.fillRoundRect(160, 7, 56, 20, 10, 0x334155U);
  canvas.setFont(&lgfx::fonts::efontKR_12); canvas.setTextColor(TFT_WHITE); canvas.drawString("새게임", 188, 17);

  canvas.fillRoundRect(20 + sx, 54 + sy, 200, 200, 12, 0x111827U);
  for (int r = 0; r < 4; r++) {
    for (int c = 0; c < 4; c++) {
      uint16_t v = mg2048[r][c];
      int bx = 25 + c * 48 + sx, by = 59 + r * 48 + sy;
      canvas.fillRoundRect(bx, by, 44, 44, 8, mg2048Color(v));
      if (v > 0) {
        char num[8]; snprintf(num, sizeof(num), "%u", v);
        canvas.setFont(v >= 1000 ? (const lgfx::IFont*)&lgfx::fonts::Font0 : (const lgfx::IFont*)&lgfx::fonts::Font2);
        canvas.setTextDatum(MC_DATUM); canvas.setTextColor(v >= 2048 ? TFT_BLACK : TFT_WHITE);
        canvas.drawString(num, bx + 22, by + 22);
      }
    }
  }
  if (mg2048Over) {
    canvas.fillRoundRect(38, 116, 164, 62, 16, 0x0F172AU); canvas.drawRoundRect(38, 116, 164, 62, 16, 0xFB7185U);
    canvas.setFont(&lgfx::fonts::efontKR_16); canvas.setTextColor(0xFB7185U); canvas.drawString("게임 오버! 탭:재시작", 120, 147);
  }
}

void mgDrawBrick() {
  int sx = pfxGetShakeX(), sy = pfxGetShakeY();
  canvas.fillScreen(0x070B14U);
  if (mgBrickState != 1) mgDrawBackChip("<허브");
  char hud[32]; snprintf(hud, sizeof(hud), "S%d  %d  ♥%d", mgBrickStage, mgBrickScore, mgBrickLives);
  canvas.setFont(&lgfx::fonts::Font2); canvas.setTextDatum(TC_DATUM); canvas.setTextColor(0xFACC15U); canvas.drawString(hud, 130, 12);

  const uint32_t rowCols[5] = { 0xFB7185U, 0xFB923CU, 0xFACC15U, 0x4ADE80U, 0x38BDF8U };
  for (int r = 0; r < 5; r++)
    for (int c = 0; c < 6; c++)
      if (mgBricks[r][c]) canvas.fillRoundRect(13 + c * 36 + sx, 46 + r * 15 + sy, 34, 12, 3, rowCols[r]);

  canvas.fillRoundRect((int)mgPaddleX - 28 + sx, 234 + sy, 56, 10, 5, EYE_COLORS[eyeColorIdx]);
  canvas.fillCircle((int)mgBrikBallX + sx, (int)mgBrikBallY + sy, 5, TFT_WHITE);

  if (mgBrickState == 0) {
    canvas.fillRoundRect(42, 152, 156, 56, 16, 0x151D2EU); canvas.drawRoundRect(42, 152, 156, 56, 16, 0xFB7185U);
    canvas.setFont(&lgfx::fonts::efontKR_16); canvas.setTextDatum(MC_DATUM); canvas.setTextColor(TFT_WHITE); canvas.drawString("터치해서 시작!", 120, 172);
    char bStr[24]; snprintf(bStr, sizeof(bStr), "최고: %d", mgBrickBest);
    canvas.setFont(&lgfx::fonts::efontKR_12); canvas.setTextColor(0xFACC15U); canvas.drawString(bStr, 120, 194);
  } else if (mgBrickState == 2) {
    canvas.fillRoundRect(34, 130, 172, 74, 16, 0x0F172AU); canvas.drawRoundRect(34, 130, 172, 74, 16, 0xFB7185U);
    canvas.setFont(&lgfx::fonts::Font4); canvas.setTextDatum(MC_DATUM); canvas.setTextColor(0xFB7185U); canvas.drawString("GAME OVER", 120, 154);
    canvas.setFont(&lgfx::fonts::efontKR_16); canvas.setTextColor(TFT_WHITE); canvas.drawString("터치로 다시 도전", 120, 184);
  }
}

void mgDrawTama(uint32_t frame) {
  mgTamaSyncSteps();
  canvas.fillScreen(0x0A101EU);
  mgDrawBackChip("<허브");

  char topStr[32]; snprintf(topStr, sizeof(topStr), "Lv.%d  %lu C", mgTamaLevel, (unsigned long)mgTamaCoins);
  canvas.setFont(&lgfx::fonts::Font2); canvas.setTextDatum(TR_DATUM); canvas.setTextColor(0xFACC15U); canvas.drawString(topStr, 214, 10);

  canvas.setFont(&lgfx::fonts::efontKR_12); canvas.setTextDatum(TL_DATUM);
  canvas.setTextColor(0xFB923CU); canvas.drawString("배고픔", 24, 38);
  canvas.fillRoundRect(68, 41, 146, 9, 4, 0x1E293BU);
  canvas.fillRoundRect(68, 41, map(mgTamaHunger, 0, 100, 4, 146), 9, 4, 0xFB923CU);

  canvas.setTextColor(0xFB7185U); canvas.drawString("행복도", 24, 55);
  canvas.fillRoundRect(68, 58, 146, 9, 4, 0x1E293BU);
  canvas.fillRoundRect(68, 58, map(mgTamaHappy, 0, 100, 4, 146), 9, 4, 0xFB7185U);

  int bob = (int)(sinf(frame * 0.12f) * 4);
  int cx = 120, cy = 138 + bob;
  uint32_t col = EYE_COLORS[eyeColorIdx];
  canvas.fillRoundRect(cx - 46, cy - 34, 92, 68, 20, 0x1E293BU);
  canvas.drawRoundRect(cx - 46, cy - 34, 92, 68, 20, col);

  bool happyAnim = (millis() < mgTamaAnimUntilMs);
  if (happyAnim) {
    canvas.fillArc(cx - 20, cy + 2, 12, 8, 200, 340, col);
    canvas.fillArc(cx + 20, cy + 2, 12, 8, 200, 340, col);
    canvas.fillArc(cx, cy + 12, 9, 6, 20, 160, col);
  } else {
    canvas.fillRoundRect(cx - 28, cy - 12, 18, 20, 5, col);
    canvas.fillRoundRect(cx + 10, cy - 12, 18, 20, 5, col);
    canvas.fillArc(cx, cy + 12, 8, 5, 25, 155, col);
  }

  if (mgTamaHat == 1) {
    canvas.fillTriangle(cx - 20, cy - 34, cx - 14, cy - 52, cx - 4, cy - 34, 0xFACC15U);
    canvas.fillTriangle(cx - 8,  cy - 34, cx,      cy - 56, cx + 8, cy - 34, 0xFACC15U);
    canvas.fillTriangle(cx + 4,  cy - 34, cx + 14, cy - 52, cx + 20, cy - 34, 0xFACC15U);
  } else if (mgTamaHat == 2) {
    canvas.fillRoundRect(cx - 32, cy - 14, 26, 16, 4, 0x05070CU);
    canvas.fillRoundRect(cx + 6,  cy - 14, 26, 16, 4, 0x05070CU);
    canvas.drawFastHLine(cx - 6, cy - 8, 12, TFT_WHITE);
    canvas.drawLine(cx - 28, cy - 10, cx - 18, cy - 2, 0x38BDF8U);
    canvas.drawLine(cx + 10, cy - 10, cx + 20, cy - 2, 0x38BDF8U);
  } else if (mgTamaHat == 3) {
    canvas.fillTriangle(cx, cy - 38, cx - 18, cy - 48, cx - 18, cy - 28, 0xFB7185U);
    canvas.fillTriangle(cx, cy - 38, cx + 18, cy - 48, cx + 18, cy - 28, 0xFB7185U);
    canvas.fillCircle(cx, cy - 38, 5, 0xFECDD3U);
  } else if (mgTamaHat == 4) {
    canvas.fillEllipse(cx, cy - 34, 34, 6, 0x9333EAU);
    canvas.fillTriangle(cx - 20, cy - 35, cx + 20, cy - 35, cx + 4, cy - 64, 0xA855F7U);
    canvas.fillCircle(cx + 4, cy - 64, 4, 0xFACC15U);
  }

  canvas.setFont(&lgfx::fonts::efontKR_12); canvas.setTextDatum(MC_DATUM);
  if (millis() < mgTamaToastUntilMs) { canvas.setTextColor(0xFACC15U); canvas.drawString(mgTamaToast, 120, 198); }
  else { canvas.setTextColor(0x94A3B8U); canvas.drawString("20걸음 = 1코인 자동 적립!", 120, 198); }

  canvas.fillRoundRect(16,  218, 66, 38, 12, 0xEA580CU);
  canvas.fillRoundRect(87,  218, 66, 38, 12, 0xDB2777U);
  canvas.fillRoundRect(158, 218, 66, 38, 12, 0x7C3AEDU);
  canvas.setFont(&lgfx::fonts::efontKR_12); canvas.setTextColor(TFT_WHITE);
  canvas.drawString("밥(15C)", 49, 237); canvas.drawString("놀기", 120, 237); canvas.drawString("꾸미기", 191, 237);
}

void mgDrawPopIt() {
  canvas.fillScreen(0x0B0F1CU);
  mgDrawBackChip("<허브");
  char cntStr[24]; snprintf(cntStr, sizeof(cntStr), "누적 %lu 뽁!", (unsigned long)mgPopTotal);
  canvas.setFont(&lgfx::fonts::efontKR_12); canvas.setTextDatum(TR_DATUM); canvas.setTextColor(0xC084FCU); canvas.drawString(cntStr, 216, 12);

  const uint32_t rowCols[5] = { 0x22E8FFU, 0xFB7185U, 0xFACC15U, 0x4ADE80U, 0xC084FCU };
  for (int r = 0; r < 5; r++) {
    for (int c = 0; c < 4; c++) {
      int idx = r * 4 + c;
      int cx = 45 + c * 50, cy = 68 + r * 38;
      if (!mgPopped[idx]) {
        canvas.fillCircle(cx, cy, 17, rowCols[r]);
        canvas.drawCircle(cx, cy, 17, TFT_WHITE);
        canvas.fillCircle(cx - 5, cy - 5, 4, 0xFFFFFFU);
      } else {
        canvas.fillCircle(cx, cy, 16, 0x161E31U);
        canvas.drawCircle(cx, cy, 15, rowCols[r]);
        canvas.drawCircle(cx, cy, 8, 0x334155U);
      }
    }
  }
  canvas.fillRoundRect(68, 246, 104, 24, 12, 0x334155U);
  canvas.setFont(&lgfx::fonts::efontKR_12); canvas.setTextDatum(MC_DATUM); canvas.setTextColor(TFT_WHITE);
  canvas.drawString(mgPopLeft == 0 ? "리필 중..." : "새 시트 펼치기", 120, 258);
}

void mgDrawRunner(uint32_t frame) {
  int sx = pfxGetShakeX(), sy = pfxGetShakeY();
  uint32_t col = EYE_COLORS[eyeColorIdx];
  canvas.fillScreen(0x070B14U);

  canvas.fillRect(0, 216 + sy, 240, 64, 0x111827U);
  canvas.drawFastHLine(0, 216 + sy, 240, col);

  int py = (int)mgRunY + sy;
  if (mgRunDuck && mgRunY >= 215.0f) {
    canvas.fillRoundRect(42 + sx, py - 14, 30, 14, 5, 0x1E293BU);
    canvas.drawRoundRect(42 + sx, py - 14, 30, 14, 5, col);
    canvas.fillRect(58 + sx, py - 10, 8, 4, col);
  } else {
    canvas.fillRoundRect(44 + sx, py - 26, 24, 26, 6, 0x1E293BU);
    canvas.drawRoundRect(44 + sx, py - 26, 24, 26, 6, col);
    canvas.fillRect(54 + sx, py - 20, 5, 6, col);
    canvas.fillRect(61 + sx, py - 20, 5, 6, col);
    if (mgRunState == 1 && mgRunY >= 215.0f) {
      int leg = ((frame / 4) % 2 == 0) ? 0 : 4;
      canvas.fillRect(48 + leg + sx, py - 2, 4, 4, col);
      canvas.fillRect(58 - leg + sx, py - 2, 4, 4, col);
    }
  }

  for (int i = 0; i < 2; i++) {
    int ox = (int)mgObsX[i] + sx;
    if (mgObsType[i] == 0) {
      canvas.fillRoundRect(ox, 194 + sy, 14, 22, 4, 0x4ADE80U);
      canvas.fillRect(ox - 4, 200 + sy, 4, 8, 0x4ADE80U);
      canvas.fillRect(ox + 14, 198 + sy, 4, 8, 0x4ADE80U);
    } else {
      int flap = ((frame / 4) % 2 == 0) ? -4 : 4;
      canvas.fillRoundRect(ox - 2, 180 + sy, 20, 12, 5, 0xFB7185U);
      canvas.drawLine(ox - 6, 182 + flap + sy, ox + 22, 182 - flap + sy, 0xFACC15U);
    }
  }

  if (mgRunState == 1) {
    char sc[16]; snprintf(sc, sizeof(sc), "%d", mgRunScore / 5);
    canvas.setFont(&lgfx::fonts::Font4); canvas.setTextDatum(TR_DATUM); canvas.setTextColor(TFT_WHITE);
    canvas.drawString(sc, 214, 14);
  } else if (mgRunState == 0) {
    mgDrawBackChip("<허브");
    canvas.setFont(&lgfx::fonts::efontKR_16); canvas.setTextDatum(TC_DATUM); canvas.setTextColor(col);
    canvas.drawString("로보 러너", 120, 46);
    char bStr[24]; snprintf(bStr, sizeof(bStr), "최고: %d", mgRunBest / 5);
    canvas.setTextColor(0xFACC15U); canvas.drawString(bStr, 120, 70);
    canvas.setFont(&lgfx::fonts::efontKR_12); canvas.setTextColor(0x94A3B8U);
    canvas.drawString("짧게 탭: 점프 / 꾹 누르기: 숙이기", 120, 102);
    canvas.fillRoundRect(46, 134, 148, 34, 17, 0x0284C7U);
    canvas.setFont(&lgfx::fonts::efontKR_16); canvas.setTextColor(TFT_WHITE);
    canvas.drawString("터치해서 달리기!", 120, 151);
  } else {
    mgDrawBackChip("<허브");
    canvas.fillRoundRect(34, 58, 172, 118, 16, 0x0F172AU); canvas.drawRoundRect(34, 58, 172, 118, 16, 0xFB7185U);
    canvas.setFont(&lgfx::fonts::Font4); canvas.setTextDatum(TC_DATUM); canvas.setTextColor(0xFB7185U);
    canvas.drawString("GAME OVER", 120, 70);
    char sStr[24]; snprintf(sStr, sizeof(sStr), "점수 %d / 최고 %d", mgRunScore / 5, mgRunBest / 5);
    canvas.setFont(&lgfx::fonts::efontKR_12); canvas.setTextColor(TFT_WHITE);
    canvas.drawString(sStr, 120, 110);
    canvas.fillRoundRect(56, 134, 128, 28, 14, 0x16A34AU);
    canvas.setFont(&lgfx::fonts::efontKR_16); canvas.drawString("터치로 재도전", 120, 148);
  }
}

void mgDrawShooter(uint32_t frame) {
  int shx = pfxGetShakeX(), shy = pfxGetShakeY();
  uint32_t col = EYE_COLORS[eyeColorIdx];
  canvas.fillScreen(0x040712U);

  for (int i = 0; i < 10; i++) {
    int sx = (i * 37 + 19) % 240;
    int sy = (frame * 2 + i * 31) % 280;
    canvas.fillRect(sx, sy, 2, 2, 0x334155U);
  }

  for (int i = 0; i < 8; i++) {
    if (mgBullets[i].active) {
      canvas.fillRoundRect((int)mgBullets[i].x - 2 + shx, (int)mgBullets[i].y - 6 + shy, 4, 12, 2, 0xFACC15U);
    }
  }

  for (int i = 0; i < 6; i++) {
    if (!mgEnemies[i].active) continue;
    int ex = (int)mgEnemies[i].x + shx, ey = (int)mgEnemies[i].y + shy;
    if (mgEnemies[i].hp >= 2) {
      canvas.fillEllipse(ex, ey, 14, 7, 0xC084FCU);
      canvas.fillCircle(ex, ey - 3, 6, 0x38BDF8U);
    } else {
      canvas.fillCircle(ex, ey, 10, 0xFB7185U);
      canvas.drawCircle(ex, ey, 10, 0xFACC15U);
    }
  }

  int sx = (int)mgShipX + shx;
  canvas.fillTriangle(sx, 224 + shy, sx - 16, 250 + shy, sx + 16, 250 + shy, col);
  canvas.fillTriangle(sx, 232 + shy, sx - 6, 248 + shy, sx + 6, 248 + shy, TFT_WHITE);

  if (mgShtState == 1) {
    char hud[28]; snprintf(hud, sizeof(hud), "%d   ♥%d", mgShtScore, mgShtLives);
    canvas.setFont(&lgfx::fonts::Font2); canvas.setTextDatum(TC_DATUM); canvas.setTextColor(0xFACC15U);
    canvas.drawString(hud, 120, 12);
  } else if (mgShtState == 0) {
    mgDrawBackChip("<허브");
    canvas.setFont(&lgfx::fonts::efontKR_16); canvas.setTextDatum(TC_DATUM); canvas.setTextColor(0xF43F5EU);
    canvas.drawString("기울기 우주 슈팅", 120, 48);
    char bStr[24]; snprintf(bStr, sizeof(bStr), "최고 기록: %d", mgShtBest);
    canvas.setTextColor(0xFACC15U); canvas.drawString(bStr, 120, 72);
    canvas.setFont(&lgfx::fonts::efontKR_12); canvas.setTextColor(0x94A3B8U);
    canvas.drawString("좌우 기울기 이동 · 터치 레이저!", 120, 104);
    canvas.fillRoundRect(46, 142, 148, 36, 18, 0xE11D48U);
    canvas.setFont(&lgfx::fonts::efontKR_16); canvas.setTextColor(TFT_WHITE);
    canvas.drawString("터치해서 출격!", 120, 160);
  } else {
    mgDrawBackChip("<허브");
    canvas.fillRoundRect(34, 68, 172, 124, 16, 0x0F172AU); canvas.drawRoundRect(34, 68, 172, 124, 16, 0xFB7185U);
    canvas.setFont(&lgfx::fonts::Font4); canvas.setTextDatum(TC_DATUM); canvas.setTextColor(0xFB7185U);
    canvas.drawString("GAME OVER", 120, 80);
    char sStr[28]; snprintf(sStr, sizeof(sStr), "점수 %d / 최고 %d", mgShtScore, mgShtBest);
    canvas.setFont(&lgfx::fonts::efontKR_12); canvas.setTextColor(TFT_WHITE);
    canvas.drawString(sStr, 120, 120);
    canvas.fillRoundRect(56, 148, 128, 28, 14, 0x16A34AU);
    canvas.setFont(&lgfx::fonts::efontKR_16); canvas.drawString("터치로 재도전", 120, 162);
  }
}

void mgDrawSlotSymbol(int cx, int cy, uint8_t sym) {
  if (sym == 0) {
    canvas.fillCircle(cx - 7, cy + 7, 7, 0xFB7185U);
    canvas.fillCircle(cx + 7, cy + 9, 7, 0xE11D48U);
    canvas.drawLine(cx - 7, cy, cx + 2, cy - 12, 0x4ADE80U);
    canvas.drawLine(cx + 7, cy + 2, cx + 2, cy - 12, 0x4ADE80U);
  } else if (sym == 1) {
    canvas.fillEllipse(cx, cy, 14, 10, 0xFACC15U);
    canvas.fillCircle(cx - 14, cy, 3, 0xFACC15U);
    canvas.fillCircle(cx + 14, cy, 3, 0xFACC15U);
  } else if (sym == 2) {
    canvas.fillTriangle(cx, cy - 13, cx - 13, cy + 9, cx + 13, cy + 9, 0xFB923CU);
    canvas.fillCircle(cx, cy + 11, 4, 0xFACC15U);
  } else if (sym == 3) {
    canvas.fillTriangle(cx, cy - 14, cx - 14, cy - 2, cx + 14, cy - 2, 0x38BDF8U);
    canvas.fillTriangle(cx, cy + 14, cx - 14, cy - 2, cx + 14, cy - 2, 0x0284C7U);
  } else {
    canvas.setFont(&lgfx::fonts::Font4);
    canvas.setTextDatum(MC_DATUM);
    canvas.setTextColor(0xFACC15U);
    canvas.drawString("7", cx, cy);
  }
}

void mgDrawSlot() {
  int sx = pfxGetShakeX(), sy = pfxGetShakeY();
  mgTamaSyncSteps();
  canvas.fillScreen(0x090D18U);
  mgDrawBackChip("<허브");

  char cStr[24]; snprintf(cStr, sizeof(cStr), "%lu C", (unsigned long)mgTamaCoins);
  canvas.setFont(&lgfx::fonts::Font2); canvas.setTextDatum(TR_DATUM); canvas.setTextColor(0xFACC15U);
  canvas.drawString(cStr, 214, 10);

  canvas.setFont(&lgfx::fonts::efontKR_16); canvas.setTextDatum(MC_DATUM); canvas.setTextColor(0xFACC15U);
  canvas.drawString("NEON SLOT 777", 120, 48);

  canvas.fillRoundRect(16 + sx, 70 + sy, 208, 86, 16, 0x151D2EU);
  canvas.drawRoundRect(16 + sx, 70 + sy, 208, 86, 16, 0xFACC15U);
  for (int i = 0; i < 3; i++) {
    int rx = 24 + i * 66 + sx;
    canvas.fillRoundRect(rx, 80 + sy, 60, 66, 10, 0x070B14U);
    canvas.drawRoundRect(rx, 80 + sy, 60, 66, 10, 0x334155U);
    mgDrawSlotSymbol(rx + 30, 113 + sy, mgSlotReel[i]);
  }

  canvas.setFont(&lgfx::fonts::efontKR_16); canvas.setTextDatum(MC_DATUM); canvas.setTextColor(mgSlotMsgCol);
  canvas.drawString(mgSlotMsg, 120, 180);

  canvas.fillRoundRect(42, 208, 156, 46, 18, mgSlotSpinning ? 0x334155U : 0xE11D48U);
  canvas.setTextColor(TFT_WHITE);
  canvas.drawString(mgSlotSpinning ? "회전 중..." : "당기기 (-5C)", 120, 231);
}

void mgDrawDice() {
  int sx = pfxGetShakeX(), sy = pfxGetShakeY();
  canvas.fillScreen(0x090D18U);
  mgDrawBackChip("<허브");

  canvas.fillRoundRect(16,  35, 100, 26, 10, mgDiceTab == 0 ? 0x0284C7U : 0x1E293BU);
  canvas.fillRoundRect(124, 35, 100, 26, 10, mgDiceTab == 1 ? 0x0284C7U : 0x1E293BU);
  canvas.setFont(&lgfx::fonts::efontKR_12); canvas.setTextDatum(MC_DATUM);
  canvas.setTextColor(mgDiceTab == 0 ? TFT_WHITE : 0x94A3B8U); canvas.drawString("다면체 주사위", 66, 48);
  canvas.setTextColor(mgDiceTab == 1 ? TFT_WHITE : 0x94A3B8U); canvas.drawString("4인 점수판", 174, 48);

  if (mgDiceTab == 0) {
    for (int i = 0; i < 6; i++) {
      int bx = 12 + i * 36;
      bool on = (mgDiceTypeIdx == i);
      canvas.fillRoundRect(bx, 70, 34, 26, 7, on ? 0x16A34AU : 0x1E293BU);
      char dLbl[8]; snprintf(dLbl, sizeof(dLbl), "D%u", MG_DICE_SIDES[i]);
      canvas.setFont(&lgfx::fonts::Font0); canvas.setTextColor(on ? TFT_WHITE : 0x94A3B8U);
      canvas.drawString(dLbl, bx + 17, 83);
    }

    int shakeOff = ((mgDiceRollFrames > 0) ? ((mgDiceRollFrames % 2 == 0) ? -5 : 5) : 0) + sx;
    canvas.fillRoundRect(62 + shakeOff, 112 + sy, 116, 104, 22, 0x151D2EU);
    canvas.drawRoundRect(62 + shakeOff, 112 + sy, 116, 104, 22, mgDiceRollFrames > 0 ? 0xFACC15U : 0x38BDF8U);

    char vStr[8]; snprintf(vStr, sizeof(vStr), "%d", mgDiceVal);
    canvas.setFont(&lgfx::fonts::Font6); canvas.setTextDatum(MC_DATUM);
    canvas.setTextColor(mgDiceRollFrames > 0 ? 0xFACC15U : TFT_WHITE);
    canvas.drawString(vStr, 120 + shakeOff, 166 + sy);

    canvas.setFont(&lgfx::fonts::efontKR_12); canvas.setTextColor(0x94A3B8U);
    canvas.drawString("터치하거나 흔들어서 굴리기!", 120, 242);
  } else {
    const char* pNames[4] = { "P1", "P2", "P3", "P4" };
    const uint32_t pCols[4] = { 0x38BDF8U, 0xFB7185U, 0x4ADE80U, 0xFACC15U };
    for (int i = 0; i < 4; i++) {
      int col = i % 2, row = i / 2;
      int bx = 18 + col * 106, by = 72 + row * 74;
      canvas.fillRoundRect(bx, by, 98, 66, 14, 0x151D2EU);
      canvas.drawRoundRect(bx, by, 98, 66, 14, pCols[i]);
      canvas.setFont(&lgfx::fonts::Font2); canvas.setTextDatum(TC_DATUM); canvas.setTextColor(pCols[i]);
      canvas.drawString(pNames[i], bx + 49, by + 8);

      char scStr[12]; snprintf(scStr, sizeof(scStr), "%d", mgPartyScores[i]);
      canvas.setFont(&lgfx::fonts::Font4); canvas.setTextDatum(MC_DATUM); canvas.setTextColor(TFT_WHITE);
      canvas.drawString(scStr, bx + 49, by + 42);
    }

    canvas.fillRoundRect(58, 228, 124, 28, 14, 0x334155U);
    canvas.setFont(&lgfx::fonts::efontKR_12); canvas.setTextDatum(MC_DATUM); canvas.setTextColor(TFT_WHITE);
    canvas.drawString("점수 전체 초기화", 120, 242);
  }
}

void mgDraw(uint32_t frame) {
  switch (mgSub) {
    case MG_HUB:     mgDrawHub(); break;
    case MG_FLAPPY:  mgDrawFlappy(frame); break;
    case MG_MAZE:    mgDrawMaze(); break;
    case MG_2048:    mgDraw2048(); break;
    case MG_BRICK:   mgDrawBrick(); break;
    case MG_TAMA:    mgDrawTama(frame); break;
    case MG_POPIT:   mgDrawPopIt(); break;
    case MG_RUNNER:  mgDrawRunner(frame); break;
    case MG_SHOOTER: mgDrawShooter(frame); break;
    case MG_SLOT:    mgDrawSlot(); break;
    case MG_DICE:    mgDrawDice(); break;
  }
  // 모든 게임 화면 최상단에 PixelFX 이펙트(폭발·스파크·링·플래시) 오버레이
  pfxDraw();
}
