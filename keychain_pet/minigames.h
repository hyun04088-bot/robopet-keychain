#pragma once
// ============================================================
// RoboPet 2단계 모듈: 6-in-1 미니게임 & 무한 뽁뽁이 허브
// 위치: keychain_pet/minigames.h
// ============================================================

enum MgSubApp {
  MG_HUB = 0,
  MG_FLAPPY,
  MG_MAZE,
  MG_2048,
  MG_BRICK,
  MG_TAMA,
  MG_POPIT
};

MgSubApp mgSub = MG_HUB;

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

// 2) 기울기 구슬 미로 (0=바닥, 1=벽, 2=함정구멍, 3=골인)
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

bool mgIsActivePlay() {
  if (appMode != MODE_GAME) return false;
  if (mgSub == MG_FLAPPY && mgFlapState == 1) return true;
  if (mgSub == MG_BRICK && mgBrickState == 1) return true;
  if (mgSub == MG_MAZE) return true;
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
  if (startNow) sfxJump();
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
}

bool mg2048SlideLine(uint16_t line[4]) {
  uint16_t orig[4] = { line[0], line[1], line[2], line[3] };
  uint16_t tmp[4] = { 0, 0, 0, 0 };
  int idx = 0;
  for (int i = 0; i < 4; i++) if (line[i] != 0) tmp[idx++] = line[i];
  for (int i = 0; i < 3; i++) {
    if (tmp[i] != 0 && tmp[i] == tmp[i + 1]) {
      tmp[i] *= 2; mg2048Score += tmp[i]; tmp[i + 1] = 0; i++;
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
  uint16_t line[4];
  for (int i = 0; i < 4; i++) {
    if (dir == 0) {
      for (int c = 0; c < 4; c++) line[c] = mg2048[i][c];
      if (mg2048SlideLine(line)) moved = true;
      for (int c = 0; c < 4; c++) mg2048[i][c] = line[c];
    } else if (dir == 1) {
      for (int c = 0; c < 4; c++) line[c] = mg2048[i][3 - c];
      if (mg2048SlideLine(line)) moved = true;
      for (int c = 0; c < 4; c++) mg2048[i][3 - c] = line[c];
    } else if (dir == 2) {
      for (int r = 0; r < 4; r++) line[r] = mg2048[r][i];
      if (mg2048SlideLine(line)) moved = true;
      for (int r = 0; r < 4; r++) mg2048[r][i] = line[r];
    } else {
      for (int r = 0; r < 4; r++) line[r] = mg2048[3 - r][i];
      if (mg2048SlideLine(line)) moved = true;
      for (int r = 0; r < 4; r++) mg2048[3 - r][i] = line[r];
    }
  }
  if (moved) {
    mg2048Spawn(); sfxClick();
    if (mg2048Score > mg2048Best) { mg2048Best = mg2048Score; prefs.putInt("g_2048", mg2048Best); }
    if (mg2048CheckOver()) { mg2048Over = true; sfxCrash(); }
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
  if (startNow) sfxJump();
}

void mgPopResetSheet() {
  for (int i = 0; i < 20; i++) mgPopped[i] = false;
  mgPopLeft = 20; mgPopRefillAtMs = 0;
}

void mgTryPopAt(int tx, int ty) {
  if (mgPopRefillAtMs > 0) return;
  for (int r = 0; r < 5; r++) {
    for (int c = 0; c < 4; c++) {
      int idx = r * 4 + c;
      if (mgPopped[idx]) continue;
      int cx = 45 + c * 50, cy = 68 + r * 38;
      if (hypotf(tx - cx, ty - cy) <= 21.0f) {
        mgPopped[idx] = true; mgPopLeft--; mgPopTotal++;
        if (mgPopTotal % 10 == 0) prefs.putUInt("g_pop", mgPopTotal);
        queueNote(740 + (idx * 28) % 420, 22);
        if (mgPopLeft <= 0) {
          mgPopRefillAtMs = millis() + 650;
          prefs.putUInt("g_pop", mgPopTotal);
          sfxHappy();
        }
        return;
      }
    }
  }
}

void mgInit() {
  mg2048Best      = prefs.getInt("g_2048", 0);
  mgBrickBest     = prefs.getInt("g_brk", 0);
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

  mgFlapReset(false); mgMazeResetBall(); mg2048Reset(); mgBrickReset(false); mgPopResetSheet();
}

void mgOpenHub() {
  mgSub = MG_HUB; mgTouching = false; mgTamaSyncSteps();
}

void mgUpdate() {
  if (appMode != MODE_GAME) return;

  if (millis() - mgTamaLastDecayMs > 900000UL) {
    mgTamaLastDecayMs = millis();
    if (mgTamaHunger > 10) mgTamaHunger--;
    if (mgTamaHappy > 10) mgTamaHappy--;
    mgSaveTama();
  }

  if (mgSub == MG_FLAPPY && mgFlapState == 1) {
    mgBirdVy = min(mgBirdVy + 0.44f, 7.5f);
    mgBirdY += mgBirdVy;
    float spd = 2.6f + min(mgFlapScore * 0.06f, 1.8f);
    for (int i = 0; i < 2; i++) {
      mgPipeX[i] -= spd;
      if (!mgPipeScored[i] && mgPipeX[i] + 17 < 68) { mgPipeScored[i] = true; mgFlapScore++; sfxScore(); }
      if (mgPipeX[i] < -38) {
        mgPipeX[i] = max(248.0f, mgPipeX[1 - i] + 135.0f);
        mgPipeGap[i] = random(86, 176); mgPipeScored[i] = false;
      }
      if (77 > mgPipeX[i] && 59 < mgPipeX[i] + 34 &&
          (mgBirdY - 8 < mgPipeGap[i] - 42 || mgBirdY + 8 > mgPipeGap[i] + 42)) {
        mgFlapState = 2; mgFlapOverMs = millis(); sfxCrash();
        if (mgFlapScore > gameBest) { gameBest = mgFlapScore; mgFlapNewBest = true; prefs.putInt("g_best", gameBest); }
        return;
      }
    }
    if (mgBirdY < 32) { mgBirdY = 32; mgBirdVy = 0; }
    if (mgBirdY > 236) {
      mgBirdY = 236; mgFlapState = 2; mgFlapOverMs = millis(); sfxCrash();
      if (mgFlapScore > gameBest) { gameBest = mgFlapScore; mgFlapNewBest = true; prefs.putInt("g_best", gameBest); }
    }
  }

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
    if (tile == 2) { sfxCrash(); mgMazeResetBall(); }
    else if (tile == 3) { sfxHappy(); mgTamaCoins += 10; mgSaveTama(); mgMazeClearUntilMs = millis() + 1400; }
  }

  if (mgSub == MG_BRICK && mgBrickState == 1) {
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
          if (mgBrickScore > mgBrickBest) { mgBrickBest = mgBrickScore; prefs.putInt("g_brk", mgBrickBest); }
          queueNote(900 + (4 - r) * 110, 26);
          break;
        }
      }
    }

    if (remain == 0) {
      mgBrickStage++; mgTamaCoins += 15; mgSaveTama(); sfxHappy(); mgBrickSpawnStage();
    } else if (mgBrikBallY > 266) {
      mgBrickLives--; sfxCrash();
      if (mgBrickLives <= 0) mgBrickState = 2;
      else { mgBrikBallX = mgPaddleX; mgBrikBallY = 220; mgBrikVy = -fabsf(mgBrikVy); }
    }
  }

  if (mgSub == MG_POPIT && mgPopRefillAtMs > 0 && millis() >= mgPopRefillAtMs) {
    mgPopResetSheet(); sfxSwipe();
  }
}

void mgHandleTouch(bool nowTouch, int tx, int ty) {
  if (mgSub == MG_BRICK && mgBrickState == 1 && nowTouch) mgPaddleX = constrain((float)tx, 36.0f, 204.0f);
  if (mgSub == MG_POPIT && nowTouch && ty >= 44 && ty <= 240) mgTryPopAt(tx, ty);

  if (nowTouch && !mgTouching) {
    mgTouching = true; mgStartX = mgLastX = tx; mgStartY = mgLastY = ty;
    if (mgSub == MG_FLAPPY && mgFlapState == 1) { mgBirdVy = -6.2f; sfxJump(); }
  } else if (nowTouch && mgTouching) {
    mgLastX = tx; mgLastY = ty;
  } else if (!nowTouch && mgTouching) {
    mgTouching = false;
    int dx = mgLastX - mgStartX, dy = mgLastY - mgStartY;
    bool isTap = (hypotf(dx, dy) < 24);

    if (isTap && mgLastX < 76 && mgLastY < 34) {
      if (mgSub == MG_HUB) { appMode = MODE_LAUNCHER; sfxSwipe(); return; }
      else if (!mgIsActivePlay() || mgSub == MG_MAZE) { mgSub = MG_HUB; sfxSwipe(); return; }
    }

    if (mgSub == MG_HUB && isTap && mgLastX >= 16 && mgLastX <= 224 && mgLastY >= 38 && mgLastY <= 254) {
      int col = (mgLastX >= 120) ? 1 : 0;
      int row = constrain((mgLastY - 38) / 72, 0, 2);
      int idx = row * 2 + col;
      sfxClick();
      if (idx == 0)      { mgSub = MG_FLAPPY; mgFlapReset(false); }
      else if (idx == 1) { mgSub = MG_MAZE;   mgMazeResetBall(); }
      else if (idx == 2) { mgSub = MG_2048;   }
      else if (idx == 3) { mgSub = MG_BRICK;  mgBrickReset(false); }
      else if (idx == 4) { mgSub = MG_TAMA;   mgTamaSyncSteps(); }
      else if (idx == 5) { mgSub = MG_POPIT;  }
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
            mgSaveTama(); sfxHappy();
          } else { mgTamaToast = "코인 부족! 걸어보세요"; mgTamaToastUntilMs = millis() + 1500; sfxGrumpy(); }
        } else if (mgLastX < 156) {
          mgTamaHappy = min(100, mgTamaHappy + 15); mgTamaAddExp(8);
          mgTamaAnimType = 2; mgTamaAnimUntilMs = millis() + 1400;
          mgTamaToast = "신난다! 행복 +15"; mgTamaToastUntilMs = millis() + 1500;
          mgSaveTama(); sfxPoke();
        } else {
          uint8_t nextHat = (mgTamaHat + 1) % 5;
          if (mgTamaHatMask & (1 << nextHat)) {
            mgTamaHat = nextHat; mgTamaAnimType = 3; mgTamaAnimUntilMs = millis() + 1200;
            mgTamaToast = String(MG_HAT_NAME[nextHat]) + " 착용!"; mgTamaToastUntilMs = millis() + 1500;
            mgSaveTama(); sfxClick();
          } else if (mgTamaCoins >= MG_HAT_PRICE[nextHat]) {
            mgTamaCoins -= MG_HAT_PRICE[nextHat]; mgTamaHatMask |= (1 << nextHat);
            mgTamaHat = nextHat; mgTamaAddExp(25); mgTamaAnimType = 3; mgTamaAnimUntilMs = millis() + 1500;
            mgTamaToast = String(MG_HAT_NAME[nextHat]) + " 구매완료!"; mgTamaToastUntilMs = millis() + 1700;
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
  drawStatusBar(true);

  const char* names[6] = { "플래피로보", "구슬 미로", "2048 퍼즐", "벽돌 깨기", "다마고치", "무한뽁뽁이" };
  const char* subs[6]  = { "터치 점프", "기울기센서", "숫자 합치기", "드래그 반사", "걸음 코인", "스트레스해소" };
  const uint32_t cols[6] = { 0x38BDF8U, 0xFB923CU, 0xFACC15U, 0xFB7185U, 0x4ADE80U, 0xC084FCU };

  for (int i = 0; i < 6; i++) {
    int col = i % 2, row = i / 2;
    int bx = 18 + col * 106, by = 38 + row * 72;
    canvas.fillRoundRect(bx, by, 98, 64, 16, 0x151D2EU);
    canvas.drawRoundRect(bx, by, 98, 64, 16, cols[i]);
    canvas.setFont(&lgfx::fonts::efontKR_16); canvas.setTextDatum(MC_DATUM);
    canvas.setTextColor(TFT_WHITE); canvas.drawString(names[i], bx + 49, by + 24);
    canvas.setFont(&lgfx::fonts::efontKR_12); canvas.setTextColor(cols[i]);
    canvas.drawString(subs[i], bx + 49, by + 48);
  }
  canvas.setFont(&lgfx::fonts::efontKR_12); canvas.setTextDatum(MC_DATUM);
  canvas.setTextColor(0x64748BU); canvas.drawString("6-in-1 미니 오락실 & 피젯", 120, 265);
}

void mgDrawFlappy(uint32_t frame) {
  uint32_t roboCol = EYE_COLORS[eyeColorIdx];
  canvas.fillScreen(0x070B18U);
  if (mgFlapState != 0) {
    for (int i = 0; i < 2; i++) {
      int px = (int)mgPipeX[i], topH = mgPipeGap[i] - 42, botY = mgPipeGap[i] + 42;
      if (topH > 26) { canvas.fillRect(px, 26, 34, topH - 26, 0x16A34AU); canvas.fillRoundRect(px - 3, topH - 12, 40, 12, 3, 0x4ADE80U); }
      if (botY < 246) { canvas.fillRect(px, botY, 34, 246 - botY, 0x16A34AU); canvas.fillRoundRect(px - 3, botY, 40, 12, 3, 0x4ADE80U); }
    }
  }
  canvas.fillRect(0, 246, 240, 34, 0x1E293BU); canvas.fillRect(0, 246, 240, 5, 0x4ADE80U);
  int by = (mgFlapState == 0) ? (126 + (int)(sinf(frame * 0.14f) * 8)) : (int)mgBirdY;
  canvas.fillRoundRect(55, by - 11, 26, 22, 6, 0x1E293BU); canvas.drawRoundRect(55, by - 11, 26, 22, 6, roboCol);
  canvas.fillRoundRect(61, by - 5, 6, 7, 2, roboCol); canvas.fillRoundRect(70, by - 5, 6, 7, 2, roboCol);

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
  canvas.fillScreen(0x070B14U);
  mgDrawBackChip("<허브");
  char stg[16]; snprintf(stg, sizeof(stg), "STAGE %d", mgMazeStage + 1);
  canvas.setFont(&lgfx::fonts::Font2); canvas.setTextDatum(TC_DATUM); canvas.setTextColor(0xFB923CU); canvas.drawString(stg, 118, 10);

  canvas.fillRoundRect(160, 7, 56, 20, 10, 0x1E293BU);
  canvas.setFont(&lgfx::fonts::efontKR_12); canvas.setTextDatum(MC_DATUM); canvas.setTextColor(0x38BDF8U);
  char axLbl[12]; snprintf(axLbl, sizeof(axLbl), "축:%d", mgMazeAxisMode + 1);
  canvas.drawString(axLbl, 188, 17);

  const int ox = 20, oy = 38;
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
  canvas.fillScreen(0x0B1120U);
  mgDrawBackChip("<허브");
  char scBuf[28]; snprintf(scBuf, sizeof(scBuf), "%d / B:%d", mg2048Score, mg2048Best);
  canvas.setFont(&lgfx::fonts::Font0); canvas.setTextDatum(MC_DATUM); canvas.setTextColor(0xFACC15U); canvas.drawString(scBuf, 118, 44);

  canvas.fillRoundRect(160, 7, 56, 20, 10, 0x334155U);
  canvas.setFont(&lgfx::fonts::efontKR_12); canvas.setTextColor(TFT_WHITE); canvas.drawString("새게임", 188, 17);

  canvas.fillRoundRect(20, 54, 200, 200, 12, 0x111827U);
  for (int r = 0; r < 4; r++) {
    for (int c = 0; c < 4; c++) {
      uint16_t v = mg2048[r][c];
      int bx = 25 + c * 48, by = 59 + r * 48;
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
  canvas.fillScreen(0x070B14U);
  if (mgBrickState != 1) mgDrawBackChip("<허브");
  char hud[32]; snprintf(hud, sizeof(hud), "S%d  %d  ♥%d", mgBrickStage, mgBrickScore, mgBrickLives);
  canvas.setFont(&lgfx::fonts::Font2); canvas.setTextDatum(TC_DATUM); canvas.setTextColor(0xFACC15U); canvas.drawString(hud, 130, 12);

  const uint32_t rowCols[5] = { 0xFB7185U, 0xFB923CU, 0xFACC15U, 0x4ADE80U, 0x38BDF8U };
  for (int r = 0; r < 5; r++)
    for (int c = 0; c < 6; c++)
      if (mgBricks[r][c]) canvas.fillRoundRect(13 + c * 36, 46 + r * 15, 34, 12, 3, rowCols[r]);

  canvas.fillRoundRect((int)mgPaddleX - 28, 234, 56, 10, 5, EYE_COLORS[eyeColorIdx]);
  canvas.fillCircle((int)mgBrikBallX, (int)mgBrikBallY, 5, TFT_WHITE);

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

void mgDraw(uint32_t frame) {
  switch (mgSub) {
    case MG_HUB:    mgDrawHub(); break;
    case MG_FLAPPY: mgDrawFlappy(frame); break;
    case MG_MAZE:   mgDrawMaze(); break;
    case MG_2048:   mgDraw2048(); break;
    case MG_BRICK:  mgDrawBrick(); break;
    case MG_TAMA:   mgDrawTama(frame); break;
    case MG_POPIT:  mgDrawPopIt(); break;
  }
}
