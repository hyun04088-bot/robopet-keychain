#pragma once
// ============================================================
// RoboPet / DUO RING 2단계 모듈: 14-in-1 미니 오락실 & 피젯 허브
//   - 기존 12종 게임 + ⑬ 클래식 타워 디펜스 + ⑭ 캐슬 디펜스(defense_games.h)
//   - PixelFX 타격 이펙트 & 8비트 칩튠 BGM(pixelfx_bgm.h) 완비
// 위치: keychain_pet/minigames.h (생략 0% 전체 완성본)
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
  MG_DICE,
  MG_BOSS,
  MG_SURVIVOR,
  MG_TOWER_DEF,
  MG_CASTLE_DEF
};

MgSubApp mgSub = MG_HUB;
static int mgHubPage = 0; // 0: 1~6번, 1: 7~12번, 2: 13~14번(디펜스)

// 터치 내부 상태
static bool mgTouching = false;
static int mgStartX = 0, mgStartY = 0, mgLastX = 0, mgLastY = 0;

// ------------------------------------------------------------
// 1) 플래피 로보
// ------------------------------------------------------------
static int mgFlapState = 0; // 0:READY, 1:PLAY, 2:OVER
static float mgBirdY = 128.0f, mgBirdVy = 0.0f;
static float mgPipeX[2] = { 250.0f, 385.0f };
static int mgPipeGap[2] = { 125, 145 };
static bool mgPipeScored[2] = { false, false };
static int mgFlapScore = 0;
static bool mgFlapNewBest = false;
static unsigned long mgFlapOverMs = 0;

// ------------------------------------------------------------
// 2) 기울기 구슬 미로 (10x10 맵, 0=바닥, 1=벽, 2=함정, 3=골인)
// ------------------------------------------------------------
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

// ------------------------------------------------------------
// 3) 2048 퍼즐
// ------------------------------------------------------------
static uint16_t mg2048[4][4];
static int mg2048Score = 0, mg2048Best = 0;
static bool mg2048Over = false;

// ------------------------------------------------------------
// 4) 벽돌 깨기
// ------------------------------------------------------------
static uint8_t mgBricks[5][6];
static float mgPaddleX = 120.0f;
static float mgBrikBallX = 120.0f, mgBrikBallY = 210.0f, mgBrikVx = 2.6f, mgBrikVy = -3.1f;
static int mgBrickScore = 0, mgBrickBest = 0, mgBrickLives = 3, mgBrickStage = 1;
static int mgBrickState = 0;

// ------------------------------------------------------------
// 5) 만보기 연동 다마고치 (공용 코인 지갑)
// ------------------------------------------------------------
static uint32_t mgTamaCoins = 100;
static uint32_t mgTamaLastSteps = 0;
static int mgTamaHunger = 80, mgTamaHappy = 85, mgTamaExp = 0, mgTamaLevel = 1;
static uint8_t mgTamaHat = 0;
static uint8_t mgTamaHatMask = 0x01;
static const uint16_t MG_HAT_PRICE[5] = { 0, 40, 60, 80, 120 };
static const char* MG_HAT_NAME[5] = { "기본", "왕관", "선글라스", "리본", "마법모자" };
static unsigned long mgTamaAnimUntilMs = 0;
static unsigned long mgTamaLastDecayMs = 0;
static String mgTamaToast = "";
static unsigned long mgTamaToastUntilMs = 0;

// ------------------------------------------------------------
// 6) 무한 뽁뽁이
// ------------------------------------------------------------
static bool mgPopped[20];
static int mgPopLeft = 20;
static uint32_t mgPopTotal = 0;
static unsigned long mgPopRefillAtMs = 0;

// ------------------------------------------------------------
// 7) 로보 러너 (점프 & 숙이기 아케이드)
// ------------------------------------------------------------
static int mgRunState = 0; // 0:READY, 1:PLAY, 2:OVER
static float mgRunY = 218.0f, mgRunVy = 0.0f;
static bool mgRunDuck = false;
static unsigned long mgRunDuckUntilMs = 0;
static float mgObsX[2] = { 260.0f, 410.0f };
static uint8_t mgObsType[2] = { 0, 1 }; // 0:선인장(점프), 1:저공드론(숙이기)
static int mgRunScore = 0, mgRunBest = 0;
static unsigned long mgRunOverMs = 0;

// ------------------------------------------------------------
// 8) 기울기 우주 슈팅
// ------------------------------------------------------------
struct MgLaser { float x, y; bool active; };
struct MgAsteroid { float x, y, vy; uint8_t r; bool isUfo; bool active; };
static int mgShtState = 0;
static float mgShipX = 120.0f;
static MgLaser mgLasers[6];
static MgAsteroid mgRocks[6];
static int mgShtScore = 0, mgShtBest = 0;
static unsigned long mgShtLastShotMs = 0, mgShtOverMs = 0;

// ------------------------------------------------------------
// 9) 3릴 네온 슬롯머신
// ------------------------------------------------------------
static uint8_t mgSlotReel[3] = { 0, 1, 2 }; // 0:체리, 1:벨, 2:다이아, 3:777
static uint8_t mgSlotSpinLeft[3] = { 0, 0, 0 };
static bool mgSlotSpinning = false;
static int mgSlotLastWin = 0;
static String mgSlotMsg = "5C 넣고 레버 당기기!";

// ------------------------------------------------------------
// 10) 다면체 주사위 & 4인 점수판
// ------------------------------------------------------------
static const uint8_t MG_DICE_SIDES[4] = { 6, 10, 12, 20 };
static uint8_t mgDiceTypeIdx = 0;
static int mgDiceVal = 6;
static int mgDiceRollFrames = 0;
static int mgPartyScores[4] = { 0, 0, 0, 0 };
static unsigned long mgDiceLastShakeMs = 0;

// ------------------------------------------------------------
// 11) 픽셀 마법 보스전
// ------------------------------------------------------------
struct MgSpellShot { float x, y, vx, vy; uint8_t kind; bool active; }; // 0:화염구
struct MgBossOrb   { float x, y, vx, vy; bool active; };
static int mgBossState = 0; // 0:READY, 1:PLAY, 2:OVER
static float mgHeroX = 120.0f;
static int mgHeroHp = 5, mgBossHp = 120, mgBossMaxHp = 120, mgBossLv = 1;
static float mgBossX = 120.0f, mgBossVx = 1.4f;
static uint16_t mgBossStunTicks = 0;
static uint16_t mgBossAtkCd = 45;
static unsigned long mgCdSlashMs = 0, mgCdFireMs = 0, mgCdBoltMs = 0;
static unsigned long mgBossOverMs = 0;
static MgSpellShot mgHeroShots[6];
static MgBossOrb   mgBossOrbs[10];

// ------------------------------------------------------------
// 12) 360° 픽셀 서바이버
// ------------------------------------------------------------
struct MgSurvEnemy { float x, y, spd; int hp; bool active; };
struct MgSurvBolt  { float x, y, vx, vy; bool active; };
static int mgSurvState = 0;
static float mgSurvX = 120.0f, mgSurvY = 150.0f;
static int mgSurvHp = 100, mgSurvKills = 0, mgSurvBest = 0, mgSurvLv = 1;
static float mgOrbAngle = 0.0f;
static uint16_t mgSurvAutoCd = 0, mgSurvBoltCd = 0, mgSurvSpawnCd = 0;
static unsigned long mgNovaCdMs = 0, mgSurvOverMs = 0;
static MgSurvEnemy mgSurvEnemies[14];
static MgSurvBolt  mgSurvBolts[10];

// ============================================================
// 공용 저장 · BGM 동기화 · 디펜스 모듈 연결
// ============================================================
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

void mgDrawBackChip(const char* label) {
  canvas.fillRoundRect(22, 7, 50, 20, 10, 0x1E293BU);
  canvas.setFont(&lgfx::fonts::efontKR_12);
  canvas.setTextDatum(MC_DATUM);
  canvas.setTextColor(0xE2E8F0U);
  canvas.drawString(label, 47, 17);
}

// ⑬ 타워 디펜스 & ⑭ 캐슬 디펜스 전용 모듈 포함
#include "defense_games.h"

bool mgIsActivePlay() {
  if (appMode != MODE_GAME) return false;
  if (mgSub == MG_FLAPPY && mgFlapState == 1) return true;
  if (mgSub == MG_BRICK && mgBrickState == 1) return true;
  if (mgSub == MG_MAZE) return true;
  if (mgSub == MG_RUNNER && mgRunState == 1) return true;
  if (mgSub == MG_SHOOTER && mgShtState == 1) return true;
  if (mgSub == MG_BOSS && mgBossState == 1) return true;
  if (mgSub == MG_SURVIVOR && mgSurvState == 1) return true;
  if (dgIsActivePlay()) return true;
  return false;
}

void mgSyncBgm() {
  if (appMode != MODE_GAME) {
    bgmSetTrack(BGM_NONE);
    return;
  }
  switch (mgSub) {
    case MG_FLAPPY:
    case MG_RUNNER:
      bgmSetTrack(BGM_ARCADE_RUN);
      break;
    case MG_SHOOTER:
    case MG_BRICK:
    case MG_SURVIVOR:
    case MG_TOWER_DEF:
      bgmSetTrack(BGM_SPACE_ACTION);
      break;
    case MG_MAZE:
    case MG_2048:
    case MG_TAMA:
    case MG_POPIT:
      bgmSetTrack(BGM_COZY_PUZZLE);
      break;
    case MG_SLOT:
    case MG_DICE:
      bgmSetTrack(BGM_CASINO_PARTY);
      break;
    case MG_BOSS:
    case MG_CASTLE_DEF:
      bgmSetTrack(BGM_BOSS_BATTLE);
      break;
    default:
      bgmSetTrack(BGM_NONE);
      break;
  }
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
    pfxMagicBurst(120, 138, 0xFACC15U);
    sfxHappy();
  }
}

// ============================================================
// 개별 게임 초기화 함수들
// ============================================================
void mgFlapReset(bool startNow) {
  mgBirdY = 128.0f; mgBirdVy = startNow ? -6.2f : 0.0f;
  mgPipeX[0] = 250.0f; mgPipeX[1] = 385.0f;
  mgPipeGap[0] = random(88, 178); mgPipeGap[1] = random(88, 178);
  mgPipeScored[0] = mgPipeScored[1] = false;
  mgFlapScore = 0; mgFlapNewBest = false;
  mgFlapState = startNow ? 1 : 0;
  pfxClear();
  if (startNow) {
    pfxFireBurst(66, mgBirdY + 8);
    sfxJump();
  }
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
    sfxClick();
    if (maxMerged >= 128) pfxMagicBurst(120, 154, 0xFACC15U);
    else if (maxMerged >= 16) pfxSpark(120, 154, 0xFB923CU);
    if (mg2048Score > mg2048Best) { mg2048Best = mg2048Score; prefs.putInt("g_2048", mg2048Best); }
    if (mg2048CheckOver()) { mg2048Over = true; pfxExplosion(120, 154); sfxCrash(); }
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
      if (hypotf((float)(tx - cx), (float)(ty - cy)) <= 21.0f) {
        mgPopped[idx] = true; mgPopLeft--; mgPopTotal++;
        if (mgPopTotal % 10 == 0) prefs.putUInt("g_pop", mgPopTotal);
        pfxSpark((float)cx, (float)cy, rowCols[r]);
        queueNote(740 + (idx * 28) % 420, 22);
        if (mgPopLeft <= 0) {
          mgPopRefillAtMs = millis() + 650;
          prefs.putUInt("g_pop", mgPopTotal);
          pfxMagicBurst(120, 144, 0xC084FCU);
          sfxHappy();
        }
        return;
      }
    }
  }
}

void mgRunnerReset(bool startNow) {
  mgRunY = 218.0f; mgRunVy = 0.0f;
  mgRunDuck = false; mgRunDuckUntilMs = 0;
  mgObsX[0] = 260.0f; mgObsX[1] = 415.0f;
  mgObsType[0] = 0; mgObsType[1] = 1;
  mgRunScore = 0;
  mgRunState = startNow ? 1 : 0;
  pfxClear();
  if (startNow) sfxJump();
}

void mgShooterReset(bool startNow) {
  mgShipX = 120.0f;
  for (int i = 0; i < 6; i++) mgLasers[i].active = false;
  for (int i = 0; i < 6; i++) {
    mgRocks[i] = {
      (float)random(24, 216),
      (float)(-20 - i * 44),
      1.3f + (i % 3) * 0.4f,
      (uint8_t)(8 + (i % 3) * 3),
      (i % 4 == 0),
      true
    };
  }
  mgShtScore = 0;
  mgShtState = startNow ? 1 : 0;
  pfxClear();
  if (startNow) sfxJump();
}

void mgBossReset(bool startNow) {
  mgHeroX = 120.0f;
  mgHeroHp = 5;
  mgBossLv = 1;
  mgBossMaxHp = 120;
  mgBossHp = mgBossMaxHp;
  mgBossX = 120.0f;
  mgBossVx = 1.4f;
  mgBossStunTicks = 0;
  mgBossAtkCd = 45;
  for (int i = 0; i < 6; i++) mgHeroShots[i].active = false;
  for (int i = 0; i < 10; i++) mgBossOrbs[i].active = false;
  mgBossState = startNow ? 1 : 0;
  pfxClear();
  if (startNow) sfxJump();
}

void mgSurvReset(bool startNow) {
  mgSurvX = 120.0f; mgSurvY = 156.0f;
  mgSurvHp = 100; mgSurvKills = 0; mgSurvLv = 1;
  mgOrbAngle = 0.0f;
  mgSurvAutoCd = 12; mgSurvBoltCd = 70; mgSurvSpawnCd = 20;
  for (int i = 0; i < 14; i++) mgSurvEnemies[i].active = false;
  for (int i = 0; i < 10; i++) mgSurvBolts[i].active = false;
  mgSurvState = startNow ? 1 : 0;
  pfxClear();
  if (startNow) sfxJump();
}

void mgInit() {
  mg2048Best      = prefs.getInt("g_2048", 0);
  mgBrickBest     = prefs.getInt("g_brk", 0);
  mgRunBest       = prefs.getInt("g_run", 0);
  mgShtBest       = prefs.getInt("g_sht", 0);
  mgSurvBest      = prefs.getInt("g_srv", 0);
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

  mgFlapReset(false);
  mgMazeResetBall();
  mg2048Reset();
  mgBrickReset(false);
  mgPopResetSheet();
  mgRunnerReset(false);
  mgShooterReset(false);
  mgBossReset(false);
  mgSurvReset(false);
  dgInit();
}

void mgOpenHub() {
  mgSub = MG_HUB;
  mgTouching = false;
  mgTamaSyncSteps();
  pfxClear();
  bgmSetTrack(BGM_NONE);
}

// ============================================================
// 메인 업데이트 루프 (14종 게임 물리 + PixelFX)
// ============================================================
void mgUpdate() {
  if (appMode != MODE_GAME) {
    bgmSetTrack(BGM_NONE);
    return;
  }

  pfxUpdate();
  dgUpdate();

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
        pfxSpark(72, mgBirdY, 0xFACC15U);
        sfxScore();
      }
      if (mgPipeX[i] < -38) {
        mgPipeX[i] = max(248.0f, mgPipeX[1 - i] + 135.0f);
        mgPipeGap[i] = random(86, 176); mgPipeScored[i] = false;
      }
      if (77 > mgPipeX[i] && 59 < mgPipeX[i] + 34 &&
          (mgBirdY - 8 < mgPipeGap[i] - 42 || mgBirdY + 8 > mgPipeGap[i] + 42)) {
        mgFlapState = 2; mgFlapOverMs = millis();
        pfxExplosion(68, mgBirdY); pfxFlash(0xEF4444U, 3); sfxCrash();
        if (mgFlapScore > gameBest) { gameBest = mgFlapScore; mgFlapNewBest = true; prefs.putInt("g_best", gameBest); }
        return;
      }
    }
    if (mgBirdY < 32) { mgBirdY = 32; mgBirdVy = 0; }
    if (mgBirdY > 236) {
      mgBirdY = 236; mgFlapState = 2; mgFlapOverMs = millis();
      pfxExplosion(68, mgBirdY); pfxFlash(0xEF4444U, 3); sfxCrash();
      if (mgFlapScore > gameBest) { gameBest = mgFlapScore; mgFlapNewBest = true; prefs.putInt("g_best", gameBest); }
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
      sfxHappy(); mgTamaCoins += 10; mgSaveTama(); mgMazeClearUntilMs = millis() + 1400;
    }
  }

  // 4) 벽돌 깨기
  if (mgSub == MG_BRICK && mgBrickState == 1) {
    mgBrikBallX += mgBrikVx; mgBrikBallY += mgBrikVy;
    if (mgBrikBallX < 14) { mgBrikBallX = 14; mgBrikVx = fabsf(mgBrikVx); pfxSpark(14, mgBrikBallY, 0x38BDF8U); sfxClick(); }
    if (mgBrikBallX > 226) { mgBrikBallX = 226; mgBrikVx = -fabsf(mgBrikVx); pfxSpark(226, mgBrikBallY, 0x38BDF8U); sfxClick(); }
    if (mgBrikBallY < 38) { mgBrikBallY = 38; mgBrikVy = fabsf(mgBrikVy); pfxSpark(mgBrikBallX, 38, 0x38BDF8U); sfxClick(); }

    if (mgBrikVy > 0 && mgBrikBallY >= 230 && mgBrikBallY <= 244 && fabsf(mgBrikBallX - mgPaddleX) <= 32.0f) {
      mgBrikBallY = 229;
      float hit = (mgBrikBallX - mgPaddleX) / 28.0f;
      mgBrikVx = constrain(hit * 3.8f, -4.2f, 4.2f);
      if (fabsf(mgBrikVx) < 0.7f) mgBrikVx = (mgBrikVx < 0 ? -0.9f : 0.9f);
      mgBrikVy = -fabsf(mgBrikVy);
      pfxSpark(mgBrikBallX, 234, EYE_COLORS[eyeColorIdx]);
      queueNote(660, 22);
    }

    const uint32_t rowCols[5] = { 0xFB7185U, 0xFB923CU, 0xFACC15U, 0x4ADE80U, 0x38BDF8U };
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
          pfxSpark((float)(bx + 17), (float)(by + 6), rowCols[r]);
          if (mgBrickScore > mgBrickBest) { mgBrickBest = mgBrickScore; prefs.putInt("g_brk", mgBrickBest); }
          queueNote(900 + (4 - r) * 110, 26);
          break;
        }
      }
    }

    if (remain == 0) {
      mgBrickStage++; mgTamaCoins += 15; mgSaveTama();
      pfxMagicBurst(120, 120, 0xFACC15U); sfxHappy(); mgBrickSpawnStage();
    } else if (mgBrikBallY > 266) {
      mgBrickLives--;
      pfxExplosion(mgBrikBallX, 260); pfxFlash(0xEF4444U, 3); sfxCrash();
      if (mgBrickLives <= 0) mgBrickState = 2;
      else { mgBrikBallX = mgPaddleX; mgBrikBallY = 220; mgBrikVy = -fabsf(mgBrikVy); }
    }
  }

  // 6) 뽁뽁이 자동 리필
  if (mgSub == MG_POPIT && mgPopRefillAtMs > 0 && millis() >= mgPopRefillAtMs) {
    mgPopResetSheet(); sfxSwipe();
  }

  // 7) 로보 러너 물리
  if (mgSub == MG_RUNNER && mgRunState == 1) {
    if (mgRunDuck && millis() >= mgRunDuckUntilMs) mgRunDuck = false;
    bool wasAir = (mgRunY < 217.5f);
    if (mgRunY < 218.0f || mgRunVy < 0.0f) {
      mgRunVy += 0.56f;
      mgRunY += mgRunVy;
      if (mgRunY >= 218.0f) {
        mgRunY = 218.0f; mgRunVy = 0.0f;
        if (wasAir) pfxSmokePuff(58, 224);
      }
    }
    float spd = 3.2f + min(2.4f, mgRunScore * 0.04f);
    for (int i = 0; i < 2; i++) {
      mgObsX[i] -= spd;
      if (mgObsX[i] < -26.0f) {
        mgObsX[i] = max(254.0f, mgObsX[1 - i] + (float)random(130, 195));
        mgObsType[i] = (uint8_t)random(0, 2);
        mgRunScore++;
        if (mgRunScore > mgRunBest) { mgRunBest = mgRunScore; prefs.putInt("g_run", mgRunBest); }
        if (mgRunScore % 5 == 0) {
          mgTamaCoins++; mgSaveTama();
          pfxSpark(58, mgRunY - 12, 0xFACC15U);
          sfxScore();
        }
      }
      float pTop = mgRunDuck ? (mgRunY - 11.0f) : (mgRunY - 22.0f);
      float oLeft = mgObsX[i], oRight = mgObsX[i] + 18.0f;
      float oTop = (mgObsType[i] == 0) ? 196.0f : 182.0f;
      float oBot = (mgObsType[i] == 0) ? 222.0f : 204.0f;
      if (68.0f > oLeft && 48.0f < oRight && mgRunY > oTop && pTop < oBot) {
        mgRunState = 2; mgRunOverMs = millis();
        pfxExplosion(58, mgRunY - 10); pfxFlash(0xEF4444U, 3); sfxCrash();
        return;
      }
    }
  }

  // 8) 기울기 우주 슈팅 물리
  if (mgSub == MG_SHOOTER && mgShtState == 1) {
    mgShipX = constrain(mgShipX + (-imuAx * 6.5f), 22.0f, 218.0f);
    for (int i = 0; i < 6; i++) {
      if (!mgLasers[i].active) continue;
      mgLasers[i].y -= 7.2f;
      if (mgLasers[i].y < 32.0f) mgLasers[i].active = false;
    }
    for (int i = 0; i < 6; i++) {
      if (!mgRocks[i].active) continue;
      mgRocks[i].y += mgRocks[i].vy + min(1.5f, mgShtScore * 0.02f);
      if (mgRocks[i].isUfo) mgRocks[i].x += sinf(mgRocks[i].y * 0.06f) * 1.4f;

      for (int j = 0; j < 6; j++) {
        if (!mgLasers[j].active) continue;
        if (hypotf(mgLasers[j].x - mgRocks[i].x, mgLasers[j].y - mgRocks[i].y) <= (float)(mgRocks[i].r + 5)) {
          mgLasers[j].active = false;
          pfxExplosion(mgRocks[i].x, mgRocks[i].y,
                       mgRocks[i].isUfo ? 0x38BDF8U : 0xFEF08AU,
                       mgRocks[i].isUfo ? 0xC084FCU : 0xFB923CU);
          mgRocks[i].y = (float)(-random(24, 90));
          mgRocks[i].x = (float)random(24, 216);
          mgShtScore += mgRocks[i].isUfo ? 20 : 10;
          if (mgShtScore > mgShtBest) { mgShtBest = mgShtScore; prefs.putInt("g_sht", mgShtBest); }
          queueNote(980, 22);
          break;
        }
      }

      if (hypotf(mgShipX - mgRocks[i].x, 232.0f - mgRocks[i].y) <= (float)(mgRocks[i].r + 9)) {
        mgShtState = 2; mgShtOverMs = millis();
        pfxExplosion(mgShipX, 232, 0xFFFFFFU, 0xF43F5EU); pfxFlash(0xEF4444U, 4); sfxCrash();
        return;
      }
      if (mgRocks[i].y > 274.0f) {
        mgRocks[i].y = (float)(-random(20, 75));
        mgRocks[i].x = (float)random(24, 216);
      }
    }
  }

  // 9) 슬롯머신 릴 감속 정지
  if (mgSub == MG_SLOT && mgSlotSpinning) {
    bool anyLeft = false;
    for (int i = 0; i < 3; i++) {
      if (mgSlotSpinLeft[i] > 0) {
        anyLeft = true;
        mgSlotSpinLeft[i]--;
        mgSlotReel[i] = (uint8_t)((mgSlotReel[i] + 1) % 4);
        if (mgSlotSpinLeft[i] == 0) queueNote(700 + i * 180, 35);
      }
    }
    if (!anyLeft) {
      mgSlotSpinning = false;
      if (mgSlotReel[0] == mgSlotReel[1] && mgSlotReel[1] == mgSlotReel[2]) {
        int prize = (mgSlotReel[0] == 3) ? 100 : ((mgSlotReel[0] == 2) ? 40 : 25);
        mgTamaCoins += (uint32_t)prize;
        mgSlotLastWin = prize;
        mgSlotMsg = "JACKPOT! +" + String(prize) + "C";
        mgSaveTama();
        pfxMagicBurst(120, 146, 0xFACC15U);
        sfxHappy();
      } else if (mgSlotReel[0] == mgSlotReel[1] || mgSlotReel[1] == mgSlotReel[2] || mgSlotReel[0] == mgSlotReel[2]) {
        mgTamaCoins += 8;
        mgSlotLastWin = 8;
        mgSlotMsg = "2개 일치! +8C";
        mgSaveTama();
        pfxSpark(120, 146, 0x4ADE80U);
        sfxScore();
      } else {
        mgSlotLastWin = 0;
        mgSlotMsg = "아쉽! 다시 당겨보세요";
        sfxClick();
      }
    }
  }

  // 10) 다면체 주사위 흔들기 & 회전 연출
  if (mgSub == MG_DICE) {
    if ((fabsf(imuAx) > 1.40f || fabsf(imuAy) > 1.40f) && millis() - mgDiceLastShakeMs > 1200UL) {
      mgDiceLastShakeMs = millis();
      mgDiceRollFrames = 14;
      sfxJump();
    }
    if (mgDiceRollFrames > 0) {
      mgDiceRollFrames--;
      mgDiceVal = (int)random(1, MG_DICE_SIDES[mgDiceTypeIdx] + 1);
      if (mgDiceRollFrames == 0) {
        if (mgDiceVal == MG_DICE_SIDES[mgDiceTypeIdx]) pfxMagicBurst(120, 96, 0xFACC15U);
        else pfxSpark(120, 96, 0x34D399U);
        sfxScore();
      }
    }
  }

  // 11) 픽셀 마법 보스전 물리
  if (mgSub == MG_BOSS && mgBossState == 1) {
    mgHeroX = constrain(mgHeroX + (-imuAx * 4.5f), 24.0f, 216.0f);

    if (mgBossStunTicks > 0) {
      mgBossStunTicks--;
    } else {
      mgBossX += mgBossVx;
      if (mgBossX < 46.0f)  { mgBossX = 46.0f;  mgBossVx =  fabsf(mgBossVx); }
      if (mgBossX > 194.0f) { mgBossX = 194.0f; mgBossVx = -fabsf(mgBossVx); }

      if (mgBossAtkCd > 0) {
        mgBossAtkCd--;
      } else {
        mgBossAtkCd = (uint16_t)max(24, 52 - mgBossLv * 4);
        int pat = random(0, 3);
        int shots = (pat == 0) ? 3 : 2;
        for (int s = 0; s < shots; s++) {
          for (int k = 0; k < 10; k++) {
            if (!mgBossOrbs[k].active) {
              float ang = (pat == 0) ? (1.25f + s * 0.32f) : atan2f(212.0f - 84.0f, (mgHeroX + (s == 0 ? -18.0f : 18.0f)) - mgBossX);
              float spd = 2.5f + min(1.5f, mgBossLv * 0.2f);
              mgBossOrbs[k] = { mgBossX, 94.0f, cosf(ang) * spd, sinf(ang) * spd, true };
              break;
            }
          }
        }
      }
    }

    // 아군 마법탄 이동
    for (int i = 0; i < 6; i++) {
      if (!mgHeroShots[i].active) continue;
      mgHeroShots[i].x += mgHeroShots[i].vx;
      mgHeroShots[i].y += mgHeroShots[i].vy;
      if (mgHeroShots[i].y < 40.0f) { mgHeroShots[i].active = false; continue; }
      if (hypotf(mgHeroShots[i].x - mgBossX, mgHeroShots[i].y - 82.0f) < 26.0f) {
        mgHeroShots[i].active = false;
        mgBossHp -= 24;
        pfxExplosion(mgHeroShots[i].x, mgHeroShots[i].y, 0xFEF08AU, 0xFB923CU);
        queueNote(880, 24);
      }
    }

    // 보스 탄막 이동 & 피격
    for (int i = 0; i < 10; i++) {
      if (!mgBossOrbs[i].active) continue;
      mgBossOrbs[i].x += mgBossOrbs[i].vx;
      mgBossOrbs[i].y += mgBossOrbs[i].vy;
      if (mgBossOrbs[i].y > 234.0f || mgBossOrbs[i].x < 8.0f || mgBossOrbs[i].x > 232.0f) {
        mgBossOrbs[i].active = false; continue;
      }
      if (hypotf(mgBossOrbs[i].x - mgHeroX, mgBossOrbs[i].y - 210.0f) < 12.0f) {
        mgBossOrbs[i].active = false;
        mgHeroHp--;
        pfxExplosion(mgHeroX, 210, 0xFFFFFFU, 0xEF4444U);
        pfxFlash(0xEF4444U, 3);
        sfxCrash();
        if (mgHeroHp <= 0) {
          mgBossState = 2; mgBossOverMs = millis();
          bgmSetTrack(BGM_NONE);
          return;
        }
      }
    }

    // 보스 격파 시 다음 레벨로 진화 + 코인 보상
    if (mgBossHp <= 0) {
      mgBossLv++;
      mgBossMaxHp = 120 + (mgBossLv - 1) * 45;
      mgBossHp = mgBossMaxHp;
      mgHeroHp = min(5, mgHeroHp + 1);
      mgTamaCoins += 25;
      mgSaveTama();
      for (int i = 0; i < 10; i++) mgBossOrbs[i].active = false;
      pfxMagicBurst(mgBossX, 82, 0xFACC15U);
      pfxExplosion(mgBossX, 82, 0xFFFFFFU, 0xF97316U);
      sfxHappy();
    }
  }

  // 12) 360° 픽셀 서바이버 물리
  if (mgSub == MG_SURVIVOR && mgSurvState == 1) {
    mgOrbAngle += 0.11f;

    // 스폰
    if (mgSurvSpawnCd > 0) {
      mgSurvSpawnCd--;
    } else {
      for (int i = 0; i < 14; i++) {
        if (!mgSurvEnemies[i].active) {
          int side = random(0, 4);
          float ex = (side == 0) ? 14.0f : ((side == 1) ? 226.0f : (float)random(20, 220));
          float ey = (side == 2) ? 38.0f : ((side == 3) ? 264.0f : (float)random(44, 256));
          mgSurvEnemies[i] = { ex, ey, 0.85f + min(0.9f, mgSurvLv * 0.08f), 12 + mgSurvLv * 4, true };
          mgSurvSpawnCd = (uint16_t)max(12, 34 - mgSurvLv * 2);
          break;
        }
      }
    }

    // 가장 가까운 적 찾기
    int nearIdx = -1;
    float nearDist = 999.0f;
    for (int i = 0; i < 14; i++) {
      if (!mgSurvEnemies[i].active) continue;
      float d = hypotf(mgSurvEnemies[i].x - mgSurvX, mgSurvEnemies[i].y - mgSurvY);
      if (d < nearDist) { nearDist = d; nearIdx = i; }
    }

    // 자동 마법탄 발사
    if (mgSurvAutoCd > 0) {
      mgSurvAutoCd--;
    } else if (nearIdx >= 0) {
      mgSurvAutoCd = (uint16_t)max(8, 18 - mgSurvLv);
      for (int b = 0; b < 10; b++) {
        if (!mgSurvBolts[b].active) {
          float dx = mgSurvEnemies[nearIdx].x - mgSurvX;
          float dy = mgSurvEnemies[nearIdx].y - mgSurvY;
          float d = max(1.0f, hypotf(dx, dy));
          mgSurvBolts[b] = { mgSurvX, mgSurvY, (dx / d) * 5.2f, (dy / d) * 5.2f, true };
          break;
        }
      }
    }

    // 주기적 자동 번개 낙뢰
    if (mgSurvBoltCd > 0) {
      mgSurvBoltCd--;
    } else if (nearIdx >= 0) {
      mgSurvBoltCd = (uint16_t)max(34, 72 - mgSurvLv * 4);
      pfxLightning((int)mgSurvX, (int)mgSurvY, (int)mgSurvEnemies[nearIdx].x, (int)mgSurvEnemies[nearIdx].y, 0x38BDF8U);
      mgSurvEnemies[nearIdx].hp -= 35;
      queueNote(1380, 18);
    }

    // 마법탄 이동
    for (int b = 0; b < 10; b++) {
      if (!mgSurvBolts[b].active) continue;
      mgSurvBolts[b].x += mgSurvBolts[b].vx;
      mgSurvBolts[b].y += mgSurvBolts[b].vy;
      if (mgSurvBolts[b].x < 4 || mgSurvBolts[b].x > 236 || mgSurvBolts[b].y < 30 || mgSurvBolts[b].y > 276) {
        mgSurvBolts[b].active = false; continue;
      }
      for (int e = 0; e < 14; e++) {
        if (!mgSurvEnemies[e].active) continue;
        if (hypotf(mgSurvBolts[b].x - mgSurvEnemies[e].x, mgSurvBolts[b].y - mgSurvEnemies[e].y) < 11.0f) {
          mgSurvBolts[b].active = false;
          mgSurvEnemies[e].hp -= 14;
          pfxSpark(mgSurvEnemies[e].x, mgSurvEnemies[e].y, 0x38BDF8U);
          break;
        }
      }
    }

    // 회전 화염 오브 개수 (레벨업마다 최대 4개)
    int orbCnt = min(4, 1 + mgSurvLv / 2);

    // 적 이동 · 오브 충돌 · 격파 판정
    for (int e = 0; e < 14; e++) {
      if (!mgSurvEnemies[e].active) continue;

      for (int o = 0; o < orbCnt; o++) {
        float oa = mgOrbAngle + (o * 6.28318f / orbCnt);
        float ox = mgSurvX + cosf(oa) * 26.0f;
        float oy = mgSurvY + sinf(oa) * 26.0f;
        if (hypotf(ox - mgSurvEnemies[e].x, oy - mgSurvEnemies[e].y) < 12.0f) {
          mgSurvEnemies[e].hp -= 6;
          pfxSpark(ox, oy, 0xFB923CU);
        }
      }

      if (mgSurvEnemies[e].hp <= 0) {
        pfxExplosion(mgSurvEnemies[e].x, mgSurvEnemies[e].y, 0xFEF08AU, 0x38BDF8U);
        mgSurvEnemies[e].active = false;
        mgSurvKills++;
        if (mgSurvKills > mgSurvBest) { mgSurvBest = mgSurvKills; prefs.putInt("g_srv", mgSurvBest); }
        if (mgSurvKills % 8 == 0) {
          mgSurvLv++;
          mgSurvHp = min(100, mgSurvHp + 15);
          mgTamaCoins += 5;
          mgSaveTama();
          pfxMagicBurst(mgSurvX, mgSurvY, 0xFACC15U);
          sfxHappy();
        } else {
          queueNote(920, 16);
        }
        continue;
      }

      float dx = mgSurvX - mgSurvEnemies[e].x;
      float dy = mgSurvY - mgSurvEnemies[e].y;
      float d = max(1.0f, hypotf(dx, dy));
      mgSurvEnemies[e].x += (dx / d) * mgSurvEnemies[e].spd;
      mgSurvEnemies[e].y += (dy / d) * mgSurvEnemies[e].spd;

      if (d < 13.0f) {
        mgSurvHp -= 2;
        pfxSpark(mgSurvX, mgSurvY, 0xEF4444U);
        if (mgSurvHp <= 0) {
          mgSurvHp = 0;
          mgSurvState = 2; mgSurvOverMs = millis();
          pfxExplosion(mgSurvX, mgSurvY, 0xFFFFFFU, 0xEF4444U);
          pfxFlash(0xEF4444U, 4);
          sfxCrash();
          bgmSetTrack(BGM_NONE);
          return;
        }
      }
    }
  }
}

// ============================================================
// 터치 처리 (14-in-1 허브 + 각 게임)
// ============================================================
void mgHandleTouch(bool nowTouch, int tx, int ty) {
  if (mgSub == MG_TOWER_DEF || mgSub == MG_CASTLE_DEF) {
    dgHandleTouch(nowTouch, tx, ty);
    return;
  }

  if (mgSub == MG_BRICK && mgBrickState == 1 && nowTouch) {
    mgPaddleX = constrain((float)tx, 36.0f, 204.0f);
  }
  if (mgSub == MG_POPIT && nowTouch && ty >= 44 && ty <= 240) {
    mgTryPopAt(tx, ty);
  }
  if (mgSub == MG_BOSS && mgBossState == 1 && nowTouch && ty < 224) {
    mgHeroX = constrain((float)tx, 24.0f, 216.0f);
  }
  if (mgSub == MG_SURVIVOR && mgSurvState == 1 && nowTouch && ty >= 34 && ty <= 228) {
    mgSurvX = constrain((float)tx, 22.0f, 218.0f);
    mgSurvY = constrain((float)ty, 46.0f, 220.0f);
  }

  if (nowTouch && !mgTouching) {
    mgTouching = true; mgStartX = mgLastX = tx; mgStartY = mgLastY = ty;
    if (mgSub == MG_FLAPPY && mgFlapState == 1) {
      mgBirdVy = -6.2f; pfxFireBurst(66, mgBirdY + 8); sfxJump();
    } else if (mgSub == MG_RUNNER && mgRunState == 1) {
      if (ty < 168) {
        if (mgRunY >= 217.0f) { mgRunVy = -9.4f; mgRunDuck = false; pfxSmokePuff(58, 222); sfxJump(); }
      } else {
        mgRunDuck = true; mgRunDuckUntilMs = millis() + 650UL; sfxClick();
      }
    } else if (mgSub == MG_SHOOTER && mgShtState == 1) {
      if (millis() - mgShtLastShotMs > 170UL) {
        mgShtLastShotMs = millis();
        for (int i = 0; i < 6; i++) {
          if (!mgLasers[i].active) {
            mgLasers[i] = { mgShipX, 216.0f, true };
            pfxFireBurst(mgShipX, 244); queueNote(1220, 18); break;
          }
        }
      }
    }
  } else if (nowTouch && mgTouching) {
    mgLastX = tx; mgLastY = ty;
  } else if (!nowTouch && mgTouching) {
    mgTouching = false;
    int dx = mgLastX - mgStartX, dy = mgLastY - mgStartY;
    bool isTap = (hypotf((float)dx, (float)dy) < 24.0f);

    // 좌상단 뒤로가기 (<메뉴 또는 <허브)
    if (isTap && mgLastX < 76 && mgLastY < 34) {
      if (mgSub == MG_HUB) {
        bgmSetTrack(BGM_NONE); appMode = MODE_LAUNCHER; sfxSwipe(); return;
      } else if (!mgIsActivePlay() || mgSub == MG_MAZE || mgSub == MG_BOSS || mgSub == MG_SURVIVOR) {
        mgSub = MG_HUB; pfxClear(); bgmSetTrack(BGM_NONE); sfxSwipe(); return;
      }
    }

    // 14-in-1 허브 화면 (3페이지)
    if (mgSub == MG_HUB) {
      // 우상단 BGM ON/OFF 토글 버튼
      if (isTap && mgLastX >= 156 && mgLastY <= 34) {
        bgmToggle();
        sfxClick();
        return;
      }
      if (!isTap && abs(dx) > 45 && abs(dx) > abs(dy)) {
        mgHubPage = (mgHubPage + (dx < 0 ? 1 : 2)) % 3;
        sfxSwipe();
        return;
      }
      if (isTap && mgLastX >= 16 && mgLastX <= 224 && mgLastY >= 38 && mgLastY <= 254) {
        int col = (mgLastX >= 120) ? 1 : 0;
        int row = constrain((mgLastY - 38) / 72, 0, 2);
        int idx = mgHubPage * 6 + row * 2 + col;
        if (idx < 14) {
          sfxClick();
          pfxClear();
          if (idx == 0)      { mgSub = MG_FLAPPY;     mgFlapReset(false); }
          else if (idx == 1) { mgSub = MG_MAZE;       mgMazeResetBall(); }
          else if (idx == 2) { mgSub = MG_2048;       }
          else if (idx == 3) { mgSub = MG_BRICK;      mgBrickReset(false); }
          else if (idx == 4) { mgSub = MG_TAMA;       mgTamaSyncSteps(); }
          else if (idx == 5) { mgSub = MG_POPIT;      }
          else if (idx == 6) { mgSub = MG_RUNNER;     mgRunnerReset(false); }
          else if (idx == 7) { mgSub = MG_SHOOTER;    mgShooterReset(false); }
          else if (idx == 8) { mgSub = MG_SLOT;       mgTamaSyncSteps(); }
          else if (idx == 9) { mgSub = MG_DICE;       }
          else if (idx == 10){ mgSub = MG_BOSS;       mgBossReset(false); }
          else if (idx == 11){ mgSub = MG_SURVIVOR;   mgSurvReset(false); }
          else if (idx == 12){ mgSub = MG_TOWER_DEF;  tdReset(false); }
          else if (idx == 13){ mgSub = MG_CASTLE_DEF; cdReset(false); }
          mgSyncBgm();
        }
      }
      return;
    }

    // 각 게임별 탭/스와이프 처리
    if (mgSub == MG_FLAPPY && isTap) {
      if (mgFlapState == 0 || (mgFlapState == 2 && millis() - mgFlapOverMs > 450UL)) mgFlapReset(true);
    } else if (mgSub == MG_MAZE && isTap) {
      if (mgLastX > 152 && mgLastY < 38) { mgMazeAxisMode = (mgMazeAxisMode + 1) % 4; sfxClick(); }
      else if (mgLastY > 246) { mgMazeStage = (mgMazeStage + 1) % 3; mgMazeResetBall(); sfxSwipe(); }
    } else if (mgSub == MG_2048) {
      if (isTap) {
        if (mgLastX > 154 && mgLastY < 56) { mg2048Reset(); pfxClear(); sfxClick(); }
        else if (mg2048Over) { mg2048Reset(); pfxClear(); sfxClick(); }
      } else if (hypotf((float)dx, (float)dy) >= 26.0f) {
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
            mgTamaAnimUntilMs = millis() + 1400UL;
            mgTamaToast = "냠냠! 배고픔 +25"; mgTamaToastUntilMs = millis() + 1500UL;
            mgSaveTama(); pfxFireBurst(120, 148); pfxPixelHeartBurst(120, 122); sfxHappy();
          } else { mgTamaToast = "코인 부족! 걸어보세요"; mgTamaToastUntilMs = millis() + 1500UL; sfxGrumpy(); }
        } else if (mgLastX < 156) {
          mgTamaHappy = min(100, mgTamaHappy + 15); mgTamaAddExp(8);
          mgTamaAnimUntilMs = millis() + 1400UL;
          mgTamaToast = "신난다! 행복 +15"; mgTamaToastUntilMs = millis() + 1500UL;
          mgSaveTama(); pfxPixelHeartBurst(120, 120); sfxPoke();
        } else {
          uint8_t nextHat = (mgTamaHat + 1) % 5;
          if (mgTamaHatMask & (1 << nextHat)) {
            mgTamaHat = nextHat; mgTamaAnimUntilMs = millis() + 1200UL;
            mgTamaToast = String(MG_HAT_NAME[nextHat]) + " 착용!"; mgTamaToastUntilMs = millis() + 1500UL;
            mgSaveTama(); pfxSpark(120, 96, 0xC084FCU); sfxClick();
          } else if (mgTamaCoins >= MG_HAT_PRICE[nextHat]) {
            mgTamaCoins -= MG_HAT_PRICE[nextHat]; mgTamaHatMask |= (1 << nextHat);
            mgTamaHat = nextHat; mgTamaAddExp(25); mgTamaAnimUntilMs = millis() + 1500UL;
            mgTamaToast = String(MG_HAT_NAME[nextHat]) + " 구매완료!"; mgTamaToastUntilMs = millis() + 1700UL;
            mgSaveTama(); pfxMagicBurst(120, 118, 0xFACC15U); sfxHappy();
          } else {
            mgTamaHat = 0;
            mgTamaToast = String(MG_HAT_NAME[nextHat]) + " " + String(MG_HAT_PRICE[nextHat]) + "C 필요";
            mgTamaToastUntilMs = millis() + 1700UL; mgSaveTama(); sfxGrumpy();
          }
        }
      }
    } else if (mgSub == MG_POPIT && isTap) {
      if (mgLastY >= 244) { mgPopResetSheet(); pfxSpark(120, 140, 0xC084FCU); sfxSwipe(); }
    } else if (mgSub == MG_RUNNER && isTap) {
      if (mgRunState == 0 || (mgRunState == 2 && millis() - mgRunOverMs > 450UL)) mgRunnerReset(true);
    } else if (mgSub == MG_SHOOTER && isTap) {
      if (mgShtState == 0 || (mgShtState == 2 && millis() - mgShtOverMs > 450UL)) mgShooterReset(true);
    } else if (mgSub == MG_SLOT && isTap) {
      if (!mgSlotSpinning && mgLastY >= 200 && mgLastY <= 258) {
        if (mgTamaCoins >= 5) {
          mgTamaCoins -= 5; mgSaveTama();
          mgSlotSpinning = true;
          mgSlotSpinLeft[0] = 14; mgSlotSpinLeft[1] = 22; mgSlotSpinLeft[2] = 30;
          mgSlotMsg = "두근두근 회전 중...";
          sfxJump();
        } else {
          mgSlotMsg = "코인 부족! 만보기로 모으기";
          sfxGrumpy();
        }
      }
    } else if (mgSub == MG_DICE && isTap) {
      if (mgLastY >= 36 && mgLastY <= 152) {
        if (mgLastX > 168 && mgLastY < 74) {
          mgDiceTypeIdx = (mgDiceTypeIdx + 1) % 4;
          mgDiceVal = MG_DICE_SIDES[mgDiceTypeIdx];
          sfxClick();
        } else {
          mgDiceRollFrames = 14;
          sfxJump();
        }
      } else if (mgLastY >= 164 && mgLastY <= 258) {
        int col = (mgLastX >= 120) ? 1 : 0;
        int row = (mgLastY >= 210) ? 1 : 0;
        int pIdx = row * 2 + col;
        int cellX = mgLastX - (col * 120);
        if (cellX > 88) mgPartyScores[pIdx] = max(0, mgPartyScores[pIdx] - 1);
        else mgPartyScores[pIdx]++;
        pfxSpark((float)(col * 120 + 60), (float)(184 + row * 46), 0x34D399U);
        sfxClick();
      }
    } else if (mgSub == MG_BOSS && isTap) {
      if (mgBossState == 0 || (mgBossState == 2 && millis() - mgBossOverMs > 450UL)) {
        mgBossReset(true);
        mgSyncBgm();
      } else if (mgBossState == 1 && mgLastY >= 224) {
        unsigned long now = millis();
        if (mgLastX < 84) {
          // ⚔️ 초승달 참격 (주변 탄막 소거 + 근접 타격)
          if (now >= mgCdSlashMs) {
            mgCdSlashMs = now + 700UL;
            pfxSlash((int)mgHeroX, 198, 42, 0x22E8FFU);
            queueNote(680, 24); queueNote(920, 28);
            for (int i = 0; i < 10; i++) {
              if (mgBossOrbs[i].active && hypotf(mgBossOrbs[i].x - mgHeroX, mgBossOrbs[i].y - 205.0f) < 62.0f) {
                mgBossOrbs[i].active = false;
                pfxSpark(mgBossOrbs[i].x, mgBossOrbs[i].y, 0x22E8FFU);
              }
            }
            if (fabsf(mgBossX - mgHeroX) < 55.0f) mgBossHp -= 18;
          }
        } else if (mgLastX < 156) {
          // 🔥 파이어볼 발사
          if (now >= mgCdFireMs) {
            mgCdFireMs = now + 450UL;
            for (int i = 0; i < 6; i++) {
              if (!mgHeroShots[i].active) {
                mgHeroShots[i] = { mgHeroX, 194.0f, 0.0f, -6.2f, 0, true };
                pfxFireBurst(mgHeroX, 206);
                queueNote(520, 22);
                break;
              }
            }
          }
        } else {
          // ⚡ 번개 낙뢰 (즉발 + 스턴)
          if (now >= mgCdBoltMs) {
            mgCdBoltMs = now + 1800UL;
            pfxLightning((int)mgHeroX, 196, (int)mgBossX, 82, 0x38BDF8U);
            mgBossHp -= 32;
            mgBossStunTicks = 34;
            queueNote(1420, 22); queueNote(1080, 30);
          }
        }
      }
    } else if (mgSub == MG_SURVIVOR && isTap) {
      if (mgSurvState == 0 || (mgSurvState == 2 && millis() - mgSurvOverMs > 450UL)) {
        mgSurvReset(true);
        mgSyncBgm();
      } else if (mgSurvState == 1 && mgLastY >= 230) {
        // 💥 노바 대폭발 스킬
        unsigned long now = millis();
        if (now >= mgNovaCdMs) {
          mgNovaCdMs = now + 2600UL;
          pfxMagicBurst(mgSurvX, mgSurvY, 0x38BDF8U);
          pfxExplosion(mgSurvX, mgSurvY, 0xFFFFFFU, 0x38BDF8U);
          sfxCoupleAlert();
          for (int e = 0; e < 14; e++) {
            if (mgSurvEnemies[e].active && hypotf(mgSurvEnemies[e].x - mgSurvX, mgSurvEnemies[e].y - mgSurvY) < 78.0f) {
              mgSurvEnemies[e].hp -= 45;
            }
          }
        }
      }
    }
  }
}

// ============================================================
// 화면 렌더링 (14-in-1 허브 + 각 게임 + PixelFX 최상단 오버레이)
// ============================================================
void mgDrawHub() {
  canvas.fillScreen(0x070B14U);
  drawStatusBar(true);

  // 우상단 8비트 BGM 토글 칩
  bool bgmOn = bgmIsEnabled();
  canvas.fillRoundRect(156, 7, 62, 20, 10, bgmOn ? 0x0284C7U : 0x1E293BU);
  canvas.setFont(&lgfx::fonts::Font0);
  canvas.setTextDatum(MC_DATUM);
  canvas.setTextColor(bgmOn ? TFT_WHITE : 0x94A3B8U);
  canvas.drawString(bgmOn ? "BGM ON" : "BGM OFF", 187, 17);

  const char* names[14] = {
    "플래피로보", "구슬 미로", "2048 퍼즐", "벽돌 깨기", "다마고치", "무한뽁뽁이",
    "로보 러너",  "우주 슈팅", "슬롯머신",  "주사위·점수", "마법 보스전", "서바이버",
    "타워디펜스", "캐슬디펜스"
  };
  const char* subs[14] = {
    "터치 점프", "기울기센서", "숫자 합치기", "드래그 반사", "걸음 코인", "스트레스해소",
    "점프·숙이기", "기울기레이저", "5C 잭팟", "D4~D20·4인", "번개·화염콤보", "360도 생존",
    "타워건설·강화", "터치마법방어"
  };
  const uint32_t cols[14] = {
    0x38BDF8U, 0xFB923CU, 0xFACC15U, 0xFB7185U, 0x4ADE80U, 0xC084FCU,
    0x22E8FFU, 0xF43F5EU, 0xFACC15U, 0x34D399U, 0xF97316U, 0x38BDF8U,
    0x4ADE80U, 0xFB923CU
  };

  for (int i = 0; i < 6; i++) {
    int idx = mgHubPage * 6 + i;
    if (idx >= 14) continue;
    int col = i % 2, row = i / 2;
    int bx = 18 + col * 106, by = 38 + row * 72;
    canvas.fillRoundRect(bx, by, 98, 64, 16, 0x151D2EU);
    canvas.drawRoundRect(bx, by, 98, 64, 16, cols[idx]);
    canvas.setFont(&lgfx::fonts::efontKR_16); canvas.setTextDatum(MC_DATUM);
    canvas.setTextColor(TFT_WHITE); canvas.drawString(names[idx], bx + 49, by + 24);
    canvas.setFont(&lgfx::fonts::efontKR_12); canvas.setTextColor(cols[idx]);
    canvas.drawString(subs[idx], bx + 49, by + 48);
  }

  for (int p = 0; p < 3; p++) {
    canvas.fillCircle(104 + p * 16, 266, mgHubPage == p ? 4 : 2, mgHubPage == p ? 0x38BDF8U : 0x475569U);
  }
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
  int sx = pfxGetShakeX(), sy = pfxGetShakeY();
  canvas.fillScreen(0x070B14U);
  if (mgBrickState != 1) mgDrawBackChip("<허브");
  char hud[32]; snprintf(hud, sizeof(hud), "S%d  %d  HP:%d", mgBrickStage, mgBrickScore, mgBrickLives);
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
  canvas.fillScreen(0x070B16U);

  // 바닥 & 스피드 라인
  canvas.fillRect(0, 222 + sy, 240, 58, 0x1E293BU);
  canvas.drawFastHLine(0, 222 + sy, 240, 0x22E8FFU);
  for (int i = 0; i < 6; i++) {
    int lx = 240 - ((frame * 5 + i * 44) % 240);
    canvas.drawFastHLine(lx, 232 + (i % 3) * 10 + sy, 14, 0x334155U);
  }

  // 플레이어 로봇
  int py = (int)mgRunY + sy;
  if (mgRunDuck) {
    canvas.fillRoundRect(46 + sx, py - 12, 26, 12, 4, col);
    canvas.fillRect(62 + sx, py - 9, 6, 4, TFT_BLACK);
  } else {
    canvas.fillRoundRect(48 + sx, py - 24, 20, 24, 6, col);
    canvas.fillRect(54 + sx, py - 18, 4, 5, TFT_BLACK);
    canvas.fillRect(61 + sx, py - 18, 4, 5, TFT_BLACK);
  }

  // 장애물
  for (int i = 0; i < 2; i++) {
    int ox = (int)mgObsX[i] + sx;
    if (mgObsType[i] == 0) {
      canvas.fillRoundRect(ox, 196 + sy, 16, 26, 4, 0x4ADE80U);
      canvas.fillRect(ox - 3, 204 + sy, 4, 8, 0x4ADE80U);
      canvas.fillRect(ox + 15, 202 + sy, 4, 8, 0x4ADE80U);
    } else {
      canvas.fillRoundRect(ox, 182 + sy, 20, 14, 5, 0xFB7185U);
      canvas.drawFastHLine(ox - 3, 180 + sy, 26, 0xFACC15U);
    }
  }

  if (mgRunState == 1) {
    char sc[20]; snprintf(sc, sizeof(sc), "%d", mgRunScore);
    canvas.setFont(&lgfx::fonts::Font4); canvas.setTextDatum(TC_DATUM); canvas.setTextColor(TFT_WHITE);
    canvas.drawString(sc, 120, 32);
    canvas.setFont(&lgfx::fonts::efontKR_12); canvas.setTextColor(0x64748BU);
    canvas.drawString("위 탭: 점프  |  아래 탭: 숙이기", 120, 252);
  } else if (mgRunState == 0) {
    mgDrawBackChip("<허브");
    canvas.setFont(&lgfx::fonts::efontKR_16); canvas.setTextDatum(TC_DATUM); canvas.setTextColor(0x22E8FFU);
    canvas.drawString("로보 러너", 120, 48);
    char bStr[24]; snprintf(bStr, sizeof(bStr), "최고 기록: %d", mgRunBest);
    canvas.setTextColor(0xFACC15U); canvas.drawString(bStr, 120, 74);
    canvas.fillRoundRect(46, 130, 148, 36, 18, 0x0284C7U);
    canvas.setTextColor(TFT_WHITE); canvas.drawString("터치해서 달리기!", 120, 148);
  } else {
    mgDrawBackChip("<허브");
    canvas.fillRoundRect(30, 62, 180, 136, 18, 0x0F172AU); canvas.drawRoundRect(30, 62, 180, 136, 18, 0xFB7185U);
    canvas.setFont(&lgfx::fonts::Font4); canvas.setTextDatum(TC_DATUM); canvas.setTextColor(0xFB7185U);
    canvas.drawString("GAME OVER", 120, 74);
    char scL[28]; snprintf(scL, sizeof(scL), "점수: %d / 최고: %d", mgRunScore, mgRunBest);
    canvas.setFont(&lgfx::fonts::efontKR_12); canvas.setTextColor(TFT_WHITE); canvas.drawString(scL, 120, 118);
    canvas.fillRoundRect(54, 152, 132, 30, 15, 0x16A34AU);
    canvas.setFont(&lgfx::fonts::efontKR_16); canvas.drawString("터치로 재도전", 120, 167);
  }
}

void mgDrawShooter(uint32_t frame) {
  int sx = pfxGetShakeX(), sy = pfxGetShakeY();
  canvas.fillScreen(0x040712U);

  // 우주 별빛
  for (int i = 0; i < 16; i++) {
    int bx = (i * 37) % 240;
    int by = (frame * 2 + i * 29) % 280;
    canvas.fillRect(bx, by, 2, 2, (i % 2 == 0) ? 0x64748BU : 0x38BDF8U);
  }

  // 레이저
  for (int i = 0; i < 6; i++) {
    if (mgLasers[i].active) {
      canvas.fillRect((int)mgLasers[i].x - 1 + sx, (int)mgLasers[i].y + sy, 3, 12, 0x22E8FFU);
    }
  }

  // 운석 & UFO
  for (int i = 0; i < 6; i++) {
    if (!mgRocks[i].active) continue;
    int rx = (int)mgRocks[i].x + sx, ry = (int)mgRocks[i].y + sy;
    if (mgRocks[i].isUfo) {
      canvas.fillEllipse(rx, ry, mgRocks[i].r + 3, 5, 0xC084FCU);
      canvas.fillCircle(rx, ry - 3, 4, 0x38BDF8U);
    } else {
      canvas.fillCircle(rx, ry, mgRocks[i].r, 0x64748BU);
      canvas.drawCircle(rx, ry, mgRocks[i].r, 0x94A3B8U);
    }
  }

  // 아군 우주선
  int px = (int)mgShipX + sx, py = 232 + sy;
  canvas.fillTriangle(px, py - 14, px - 12, py + 10, px + 12, py + 10, EYE_COLORS[eyeColorIdx]);
  canvas.fillRect(px - 2, py - 6, 4, 8, TFT_WHITE);

  if (mgShtState == 1) {
    char sc[16]; snprintf(sc, sizeof(sc), "%d", mgShtScore);
    canvas.setFont(&lgfx::fonts::Font4); canvas.setTextDatum(TC_DATUM); canvas.setTextColor(TFT_WHITE);
    canvas.drawString(sc, 120, 14);
  } else if (mgShtState == 0) {
    mgDrawBackChip("<허브");
    canvas.setFont(&lgfx::fonts::efontKR_16); canvas.setTextDatum(TC_DATUM); canvas.setTextColor(0xF43F5EU);
    canvas.drawString("기울기 우주 슈팅", 120, 52);
    char bStr[24]; snprintf(bStr, sizeof(bStr), "최고: %d", mgShtBest);
    canvas.setTextColor(0xFACC15U); canvas.drawString(bStr, 120, 78);
    canvas.fillRoundRect(46, 140, 148, 36, 18, 0xE11D48U);
    canvas.setTextColor(TFT_WHITE); canvas.drawString("터치해서 출격!", 120, 158);
  } else {
    mgDrawBackChip("<허브");
    canvas.fillRoundRect(30, 62, 180, 136, 18, 0x0F172AU); canvas.drawRoundRect(30, 62, 180, 136, 18, 0xFB7185U);
    canvas.setFont(&lgfx::fonts::Font4); canvas.setTextDatum(TC_DATUM); canvas.setTextColor(0xFB7185U);
    canvas.drawString("GAME OVER", 120, 74);
    char scL[28]; snprintf(scL, sizeof(scL), "점수: %d / 최고: %d", mgShtScore, mgShtBest);
    canvas.setFont(&lgfx::fonts::efontKR_12); canvas.setTextColor(TFT_WHITE); canvas.drawString(scL, 120, 118);
    canvas.fillRoundRect(54, 152, 132, 30, 15, 0x16A34AU);
    canvas.setFont(&lgfx::fonts::efontKR_16); canvas.drawString("터치로 재도전", 120, 167);
  }
}

void mgDrawSlot() {
  mgTamaSyncSteps();
  canvas.fillScreen(0x110B22U);
  mgDrawBackChip("<허브");

  char cStr[24]; snprintf(cStr, sizeof(cStr), "%lu C", (unsigned long)mgTamaCoins);
  canvas.setFont(&lgfx::fonts::Font2); canvas.setTextDatum(TR_DATUM); canvas.setTextColor(0xFACC15U);
  canvas.drawString(cStr, 216, 10);

  canvas.fillRoundRect(16, 52, 208, 106, 18, 0x1E1B38U);
  canvas.drawRoundRect(16, 52, 208, 106, 18, 0xFACC15U);

  const char* sym[4] = { "CHRY", "BELL", "DIAM", "777" };
  const uint32_t sCol[4] = { 0xFB7185U, 0xFACC15U, 0x38BDF8U, 0x4ADE80U };
  for (int i = 0; i < 3; i++) {
    int rx = 26 + i * 64;
    uint8_t v = mgSlotReel[i] % 4;
    canvas.fillRoundRect(rx, 66, 58, 78, 12, 0x090D18U);
    canvas.drawRoundRect(rx, 66, 58, 78, 12, sCol[v]);
    canvas.setFont(&lgfx::fonts::Font2); canvas.setTextDatum(MC_DATUM); canvas.setTextColor(sCol[v]);
    canvas.drawString(sym[v], rx + 29, 105);
  }

  canvas.setFont(&lgfx::fonts::efontKR_12); canvas.setTextDatum(MC_DATUM);
  canvas.setTextColor(mgSlotLastWin > 0 ? 0xFACC15U : 0xCBD5E1U);
  canvas.drawString(mgSlotMsg, 120, 178);

  canvas.fillRoundRect(42, 204, 156, 46, 18, mgSlotSpinning ? 0x334155U : 0xE11D48U);
  canvas.setFont(&lgfx::fonts::efontKR_16); canvas.setTextColor(TFT_WHITE);
  canvas.drawString(mgSlotSpinning ? "회전 중..." : "레버 당기기 (5C)", 120, 227);
}

void mgDrawDice() {
  canvas.fillScreen(0x09101CU);
  mgDrawBackChip("<허브");

  char dLbl[12]; snprintf(dLbl, sizeof(dLbl), "D%u", MG_DICE_SIDES[mgDiceTypeIdx]);
  canvas.fillRoundRect(166, 7, 50, 20, 10, 0x059669U);
  canvas.setFont(&lgfx::fonts::Font2); canvas.setTextDatum(MC_DATUM); canvas.setTextColor(TFT_WHITE);
  canvas.drawString(dLbl, 191, 17);

  // 중앙 다면체 주사위 카드
  canvas.fillRoundRect(68, 40, 104, 104, 22, 0x151D2EU);
  canvas.drawRoundRect(68, 40, 104, 104, 22, 0x34D399U);
  char vStr[12]; snprintf(vStr, sizeof(vStr), "%d", mgDiceVal);
  canvas.setFont(&lgfx::fonts::Font6); canvas.setTextDatum(MC_DATUM);
  canvas.setTextColor(mgDiceRollFrames > 0 ? 0xFACC15U : TFT_WHITE);
  canvas.drawString(vStr, 120, 92);

  // 4인 보드게임 점수판
  const char* pNames[4] = { "P1", "P2", "P3", "P4" };
  const uint32_t pCols[4] = { 0x38BDF8U, 0xFB7185U, 0xFACC15U, 0x4ADE80U };
  for (int i = 0; i < 4; i++) {
    int col = i % 2, row = i / 2;
    int bx = 14 + col * 108, by = 166 + row * 48;
    canvas.fillRoundRect(bx, by, 102, 42, 11, 0x151D2EU);
    canvas.drawRoundRect(bx, by, 102, 42, 11, pCols[i]);
    canvas.setFont(&lgfx::fonts::Font2); canvas.setTextDatum(ML_DATUM); canvas.setTextColor(pCols[i]);
    canvas.drawString(pNames[i], bx + 10, by + 21);
    char sc[12]; snprintf(sc, sizeof(sc), "%d", mgPartyScores[i]);
    canvas.setTextDatum(MC_DATUM); canvas.setTextColor(TFT_WHITE);
    canvas.drawString(sc, bx + 56, by + 21);
    canvas.setTextColor(0x94A3B8U); canvas.drawString("-", bx + 88, by + 21);
  }
}

void mgDrawBoss(uint32_t frame) {
  int sx = pfxGetShakeX(), sy = pfxGetShakeY();
  canvas.fillScreen(0x0B0714U);

  // 보스 체력 바 (상단)
  if (mgBossState == 1) {
    char lvStr[20]; snprintf(lvStr, sizeof(lvStr), "BOSS Lv.%d", mgBossLv);
    canvas.setFont(&lgfx::fonts::Font0); canvas.setTextDatum(TR_DATUM); canvas.setTextColor(0xFB923CU);
    canvas.drawString(lvStr, 218, 10);
    canvas.fillRoundRect(76, 22, 142, 8, 4, 0x1E293BU);
    int bw = max(2, (mgBossHp * 142) / max(1, mgBossMaxHp));
    canvas.fillRoundRect(76, 22, bw, 8, 4, 0xEF4444U);
  }

  // 드래곤 보스 본체
  int bx = (int)mgBossX + sx, by = 82 + sy + (int)(sinf(frame * 0.12f) * 3);
  uint32_t bCol = (mgBossStunTicks > 0) ? 0x38BDF8U : 0xE11D48U;
  canvas.fillTriangle(bx - 30, by, bx - 14, by - 16, bx - 14, by + 12, 0x9F1239U);
  canvas.fillTriangle(bx + 30, by, bx + 14, by - 16, bx + 14, by + 12, 0x9F1239U);
  canvas.fillRoundRect(bx - 18, by - 18, 36, 36, 8, bCol);
  canvas.fillRect(bx - 10, by - 6, 6, 6, 0xFEF08AU);
  canvas.fillRect(bx + 4,  by - 6, 6, 6, 0xFEF08AU);

  // 보스 탄막
  for (int i = 0; i < 10; i++) {
    if (mgBossOrbs[i].active) {
      canvas.fillCircle((int)mgBossOrbs[i].x + sx, (int)mgBossOrbs[i].y + sy, 4, 0xF43F5EU);
      canvas.fillCircle((int)mgBossOrbs[i].x + sx, (int)mgBossOrbs[i].y + sy, 2, 0xFEF08AU);
    }
  }

  // 아군 파이어볼
  for (int i = 0; i < 6; i++) {
    if (mgHeroShots[i].active) {
      canvas.fillCircle((int)mgHeroShots[i].x + sx, (int)mgHeroShots[i].y + sy, 5, 0xFB923CU);
      canvas.fillCircle((int)mgHeroShots[i].x + sx, (int)mgHeroShots[i].y + sy, 2, TFT_WHITE);
    }
  }

  // 아군 마법사
  int hx = (int)mgHeroX + sx, hy = 210 + sy;
  canvas.fillTriangle(hx, hy - 13, hx - 11, hy + 9, hx + 11, hy + 9, EYE_COLORS[eyeColorIdx]);

  mgDrawBackChip("<허브");
  if (mgBossState == 1) {
    // 체력 하트 표시
    for (int h = 0; h < mgHeroHp; h++) {
      canvas.fillCircle(20 + h * 11, 42, 4, 0xFB7185U);
    }

    // 하단 3종 마법 스킬 버튼 (참격 / 파이어 / 번개)
    unsigned long now = millis();
    bool rSlash = (now >= mgCdSlashMs);
    bool rFire  = (now >= mgCdFireMs);
    bool rBolt  = (now >= mgCdBoltMs);

    canvas.fillRoundRect(16,  228, 66, 34, 10, rSlash ? 0x0891B2U : 0x1E293BU);
    canvas.fillRoundRect(87,  228, 66, 34, 10, rFire  ? 0xEA580CU : 0x1E293BU);
    canvas.fillRoundRect(158, 228, 66, 34, 10, rBolt  ? 0x2563EBU : 0x1E293BU);
    canvas.setFont(&lgfx::fonts::efontKR_12); canvas.setTextDatum(MC_DATUM); canvas.setTextColor(TFT_WHITE);
    canvas.drawString("참격", 49, 245);
    canvas.drawString("파이어", 120, 245);
    canvas.drawString("번개", 191, 245);
  } else if (mgBossState == 0) {
    canvas.fillRoundRect(26, 118, 188, 114, 18, 0x0F172AU); canvas.drawRoundRect(26, 118, 188, 114, 18, 0xF97316U);
    canvas.setFont(&lgfx::fonts::efontKR_16); canvas.setTextDatum(TC_DATUM); canvas.setTextColor(0xF97316U);
    canvas.drawString("픽셀 마법 보스전", 120, 130);
    canvas.setFont(&lgfx::fonts::efontKR_12); canvas.setTextColor(0x94A3B8U);
    canvas.drawString("참격·화염·번개 콤보 (+25C)", 120, 156);
    canvas.fillRoundRect(52, 184, 136, 32, 16, 0xEA580CU);
    canvas.setFont(&lgfx::fonts::efontKR_16); canvas.setTextColor(TFT_WHITE);
    canvas.drawString("보스 도전!", 120, 200);
  } else {
    canvas.fillRoundRect(30, 88, 180, 116, 18, 0x0F172AU); canvas.drawRoundRect(30, 88, 180, 116, 18, 0xFB7185U);
    canvas.setFont(&lgfx::fonts::Font4); canvas.setTextDatum(TC_DATUM); canvas.setTextColor(0xFB7185U);
    canvas.drawString("DEFEATED", 120, 102);
    canvas.fillRoundRect(54, 154, 132, 30, 15, 0x16A34AU);
    canvas.setFont(&lgfx::fonts::efontKR_16); canvas.setTextColor(TFT_WHITE);
    canvas.drawString("터치로 재도전", 120, 169);
  }
}

void mgDrawSurvivor(uint32_t frame) {
  int sx = pfxGetShakeX(), sy = pfxGetShakeY();
  canvas.fillScreen(0x070B14U);

  // 격자 바닥
  for (int gx = 20; gx < 240; gx += 40) canvas.drawFastVLine(gx, 32, 198, 0x111827U);
  for (int gy = 50; gy < 230; gy += 40) canvas.drawFastHLine(0, gy, 240, 0x111827U);

  // 적 웨이브
  for (int e = 0; e < 14; e++) {
    if (!mgSurvEnemies[e].active) continue;
    int ex = (int)mgSurvEnemies[e].x + sx, ey = (int)mgSurvEnemies[e].y + sy;
    canvas.fillRoundRect(ex - 6, ey - 6, 12, 12, 3, 0xFB7185U);
    canvas.fillRect(ex - 2, ey - 2, 2, 2, TFT_BLACK);
    canvas.fillRect(ex + 1, ey - 2, 2, 2, TFT_BLACK);
  }

  // 자동 마법탄
  for (int b = 0; b < 10; b++) {
    if (mgSurvBolts[b].active) {
      canvas.fillCircle((int)mgSurvBolts[b].x + sx, (int)mgSurvBolts[b].y + sy, 3, 0x38BDF8U);
    }
  }

  // 플레이어 & 회전 화염 오브
  int px = (int)mgSurvX + sx, py = (int)mgSurvY + sy;
  canvas.fillCircle(px, py, 8, EYE_COLORS[eyeColorIdx]);
  canvas.drawCircle(px, py, 8, TFT_WHITE);

  int orbCnt = min(4, 1 + mgSurvLv / 2);
  for (int o = 0; o < orbCnt; o++) {
    float oa = mgOrbAngle + (o * 6.28318f / orbCnt);
    int ox = px + (int)(cosf(oa) * 26.0f);
    int oy = py + (int)(sinf(oa) * 26.0f);
    canvas.fillCircle(ox, oy, 4, 0xFB923CU);
    canvas.fillCircle(ox, oy, 2, 0xFEF08AU);
  }

  mgDrawBackChip("<허브");
  if (mgSurvState == 1) {
    char hud[32]; snprintf(hud, sizeof(hud), "Lv%d  K:%d  HP:%d", mgSurvLv, mgSurvKills, mgSurvHp);
    canvas.setFont(&lgfx::fonts::Font0); canvas.setTextDatum(TR_DATUM); canvas.setTextColor(0xFACC15U);
    canvas.drawString(hud, 218, 12);

    bool novaReady = (millis() >= mgNovaCdMs);
    canvas.fillRoundRect(46, 232, 148, 30, 15, novaReady ? 0x0284C7U : 0x1E293BU);
    canvas.setFont(&lgfx::fonts::efontKR_12); canvas.setTextDatum(MC_DATUM); canvas.setTextColor(TFT_WHITE);
    canvas.drawString(novaReady ? "노바 대폭발 (탭)" : "노바 충전 중...", 120, 247);
  } else if (mgSurvState == 0) {
    canvas.fillRoundRect(26, 76, 188, 134, 18, 0x0F172AU); canvas.drawRoundRect(26, 76, 188, 134, 18, 0x38BDF8U);
    canvas.setFont(&lgfx::fonts::efontKR_16); canvas.setTextDatum(TC_DATUM); canvas.setTextColor(0x38BDF8U);
    canvas.drawString("픽셀 서바이버", 120, 90);
    char bStr[24]; snprintf(bStr, sizeof(bStr), "최고 처치: %d", mgSurvBest);
    canvas.setTextColor(0xFACC15U); canvas.drawString(bStr, 120, 114);
    canvas.setFont(&lgfx::fonts::efontKR_12); canvas.setTextColor(0x94A3B8U);
    canvas.drawString("드래그 이동 · 화염오브 · 낙뢰", 120, 140);
    canvas.fillRoundRect(52, 166, 136, 32, 16, 0x0284C7U);
    canvas.setFont(&lgfx::fonts::efontKR_16); canvas.setTextColor(TFT_WHITE);
    canvas.drawString("생존 시작!", 120, 182);
  } else {
    canvas.fillRoundRect(30, 76, 180, 128, 18, 0x0F172AU); canvas.drawRoundRect(30, 76, 180, 128, 18, 0xFB7185U);
    canvas.setFont(&lgfx::fonts::Font4); canvas.setTextDatum(TC_DATUM); canvas.setTextColor(0xFB7185U);
    canvas.drawString("GAME OVER", 120, 88);
    char sStr[28]; snprintf(sStr, sizeof(sStr), "처치 %d / 최고 %d", mgSurvKills, mgSurvBest);
    canvas.setFont(&lgfx::fonts::efontKR_12); canvas.setTextColor(TFT_WHITE); canvas.drawString(sStr, 120, 130);
    canvas.fillRoundRect(54, 160, 132, 30, 15, 0x16A34AU);
    canvas.setFont(&lgfx::fonts::efontKR_16); canvas.drawString("터치로 재도전", 120, 175);
  }
}

void mgDraw(uint32_t frame) {
  switch (mgSub) {
    case MG_HUB:        mgDrawHub(); break;
    case MG_FLAPPY:     mgDrawFlappy(frame); break;
    case MG_MAZE:       mgDrawMaze(); break;
    case MG_2048:       mgDraw2048(); break;
    case MG_BRICK:      mgDrawBrick(); break;
    case MG_TAMA:       mgDrawTama(frame); break;
    case MG_POPIT:      mgDrawPopIt(); break;
    case MG_RUNNER:     mgDrawRunner(frame); break;
    case MG_SHOOTER:    mgDrawShooter(frame); break;
    case MG_SLOT:       mgDrawSlot(); break;
    case MG_DICE:       mgDrawDice(); break;
    case MG_BOSS:       mgDrawBoss(frame); break;
    case MG_SURVIVOR:   mgDrawSurvivor(frame); break;
    case MG_TOWER_DEF:
    case MG_CASTLE_DEF: dgDraw(frame); break;
  }
  // 모든 게임 화면 최상단에 PixelFX 이펙트(폭발·스파크·번개·참격·링·플래시) 오버레이
  pfxDraw();
}
