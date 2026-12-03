```cpp
#pragma once
// ============================================================
// RoboPet / DUO RING 모듈:
//   1) PixelFX 스타일 픽셀 이펙트 엔진 (폭발·스파크·화염·마법·하트·화면흔들림)
//   2) 8비트 칩튠 게임 BGM 시퀀서 (4종 오리지널 루프 + SFX 자동 양보)
// 위치: keychain_pet/pixelfx_bgm.h
// ============================================================

// ============================================================
// PART 1. PIXELFX ENGINE (초경량 60FPS 도트 파티클 & 스크린 쉐이크)
// ============================================================
struct PfxParticle {
  float x, y;
  float vx, vy;
  float gravity;
  uint32_t col;
  uint32_t colEnd;
  uint8_t size;
  uint8_t life;
  uint8_t maxLife;
  uint8_t shape; // 0:사각픽셀, 1:십자별, 2:픽셀하트
};

struct PfxRing {
  float x, y;
  float r, vr, maxR;
  uint32_t col;
  bool active;
};

struct PfxBolt {
  int x0, y0, x1, y1;
  uint32_t col;
  uint8_t life;
};

struct PfxSlash {
  int cx, cy, r;
  uint32_t col;
  uint8_t life;
  uint8_t maxLife;
};

static const int PFX_MAX_PARTS   = 48;
static const int PFX_MAX_RINGS   = 6;
static const int PFX_MAX_BOLTS   = 4;
static const int PFX_MAX_SLASHES = 4;

static PfxParticle pfxParts[PFX_MAX_PARTS];
static PfxRing     pfxRings[PFX_MAX_RINGS];
static PfxBolt     pfxBolts[PFX_MAX_BOLTS];
static PfxSlash    pfxSlashes[PFX_MAX_SLASHES];

static int      pfxShakeFrames = 0;
static int      pfxShakeMag    = 0;
static int      pfxShakeX      = 0;
static int      pfxShakeY      = 0;
static uint32_t pfxFlashCol    = 0;
static int      pfxFlashFrames = 0;

void pfxClear() {
  for (int i = 0; i < PFX_MAX_PARTS; i++) pfxParts[i].life = 0;
  for (int i = 0; i < PFX_MAX_RINGS; i++) pfxRings[i].active = false;
  for (int i = 0; i < PFX_MAX_BOLTS; i++) pfxBolts[i].life = 0;
  for (int i = 0; i < PFX_MAX_SLASHES; i++) pfxSlashes[i].life = 0;
  pfxShakeFrames = 0;
  pfxShakeX = pfxShakeY = 0;
  pfxFlashFrames = 0;
}

static void pfxSpawnOne(float x, float y, float vx, float vy, float g,
                        uint32_t c1, uint32_t c2, uint8_t sz, uint8_t life, uint8_t shape = 0) {
  int slot = -1;
  uint8_t minLife = 255;
  int oldestSlot = 0;
  for (int i = 0; i < PFX_MAX_PARTS; i++) {
    if (pfxParts[i].life == 0) { slot = i; break; }
    if (pfxParts[i].life < minLife) { minLife = pfxParts[i].life; oldestSlot = i; }
  }
  if (slot < 0) slot = oldestSlot;
  pfxParts[slot] = { x, y, vx, vy, g, c1, c2, sz, life, life, shape };
}

static void pfxSpawnRing(float x, float y, float r0, float vr, float maxR, uint32_t col) {
  for (int i = 0; i < PFX_MAX_RINGS; i++) {
    if (!pfxRings[i].active) {
      pfxRings[i] = { x, y, r0, vr, maxR, col, true };
      return;
    }
  }
  pfxRings[0] = { x, y, r0, vr, maxR, col, true };
}

void pfxShake(int frames, int mag) {
  if (frames > pfxShakeFrames) pfxShakeFrames = frames;
  if (mag > pfxShakeMag) pfxShakeMag = mag;
}

void pfxFlash(uint32_t col, int frames = 2) {
  pfxFlashCol = col;
  pfxFlashFrames = frames;
}

// 1) 💥 픽셀 폭발 (우주슈팅 격파 / 게임오버 충돌 / 함정)
void pfxExplosion(float x, float y, uint32_t coreCol = 0xFEF08AU, uint32_t outerCol = 0xF43F5EU) {
  pfxSpawnRing(x, y, 3.0f, 3.2f, 28.0f, coreCol);
  pfxSpawnRing(x, y, 2.0f, 2.1f, 22.0f, outerCol);
  for (int i = 0; i < 16; i++) {
    float ang = (i * 0.3927f) + (random(-12, 13) * 0.02f);
    float spd = 1.4f + (random(0, 26) * 0.14f);
    uint8_t sz = (i % 3 == 0) ? 4 : 3;
    pfxSpawnOne(x, y, cosf(ang) * spd, sinf(ang) * spd, 0.08f,
                (i % 2 == 0) ? coreCol : outerCol, 0x475569U, sz, 14 + random(0, 10), 0);
  }
  pfxShake(6, 4);
}

// 2) ⚡ 타격/점수 스파크 (벽돌 깨기 / 레이저 히트 / 점수 획득)
void pfxSpark(float x, float y, uint32_t col = 0x38BDF8U) {
  for (int i = 0; i < 10; i++) {
    float ang = random(0, 628) * 0.01f;
    float spd = 1.8f + (random(0, 20) * 0.12f);
    pfxSpawnOne(x, y, cosf(ang) * spd, sinf(ang) * spd, 0.12f,
                0xFFFFFFU, col, (i % 2 == 0) ? 3 : 2, 10 + random(0, 8), 0);
  }
}

// 3) 🔥 화염/부스터 불꽃 (점프 부스트 / 로켓 꼬리)
void pfxFireBurst(float x, float y) {
  for (int i = 0; i < 8; i++) {
    float vx = random(-14, 15) * 0.10f;
    float vy = 0.6f + random(0, 14) * 0.12f;
    uint32_t c1 = (i % 2 == 0) ? 0xFEF08AU : 0xFB923CU;
    pfxSpawnOne(x + random(-4, 5), y, vx, vy, -0.05f, c1, 0xEF4444U, 3, 12 + random(0, 6), 0);
  }
}

// 4) ✨ 마법진 별빛 버스트 (잭팟 / 스테이지 클리어 / 신기록 / 레벨업)
void pfxMagicBurst(float x, float y, uint32_t col = 0xFACC15U) {
  pfxSpawnRing(x, y, 4.0f, 3.6f, 44.0f, col);
  pfxSpawnRing(x, y, 2.0f, 2.2f, 30.0f, 0xFFFFFFU);
  for (int i = 0; i < 14; i++) {
    float ang = i * 0.4488f;
    float spd = 1.6f + (i % 3) * 0.85f;
    pfxSpawnOne(x, y, cosf(ang) * spd, sinf(ang) * spd, 0.03f,
                0xFFFFFFU, col, 3, 18 + random(0, 8), 1);
  }
}

// 5) 💖 픽셀 하트 폭죽 (커플 톡톡 / 다마고치 행복)
void pfxPixelHeartBurst(float x, float y) {
  for (int i = 0; i < 8; i++) {
    float vx = random(-18, 19) * 0.10f;
    float vy = -1.2f - random(0, 14) * 0.10f;
    uint32_t c = (i % 2 == 0) ? 0xFB7185U : 0xF472B6U;
    pfxSpawnOne(x + random(-10, 11), y, vx, vy, 0.04f, c, 0xFECDD3U, 3, 22 + random(0, 10), 2);
  }
}

// 6) 💨 착지/점프 도트 먼지 구름
void pfxSmokePuff(float x, float y, uint32_t col = 0x94A3B8U) {
  for (int i = 0; i < 6; i++) {
    float vx = (i < 3 ? -1.0f : 1.0f) * (0.6f + random(0, 12) * 0.1f);
    float vy = -0.3f - random(0, 8) * 0.08f;
    pfxSpawnOne(x + random(-6, 7), y, vx, vy, -0.02f, col, 0x334155U, 3, 11 + random(0, 5), 0);
  }
}

// 7) ⚡ 지그재그 픽셀 번개 강타 (마법 보스전 · 서바이버 자동 낙뢰)
void pfxLightning(int x0, int y0, int x1, int y1, uint32_t col = 0x38BDF8U) {
  int slot = 0;
  for (int i = 0; i < PFX_MAX_BOLTS; i++) {
    if (pfxBolts[i].life == 0) { slot = i; break; }
  }
  pfxBolts[slot] = { x0, y0, x1, y1, col, 9 };
  pfxSpark((float)x1, (float)y1, col);
  pfxSpawnRing((float)x1, (float)y1, 3.0f, 3.4f, 24.0f, 0xFEF08AU);
  pfxShake(5, 3);
}

// 8) ⚔️ 초승달 픽셀 검기 참격 (근접 광역 베기 · 탄막 소거)
void pfxSlash(int cx, int cy, int r, uint32_t col = 0x22E8FFU) {
  int slot = 0;
  for (int i = 0; i < PFX_MAX_SLASHES; i++) {
    if (pfxSlashes[i].life == 0) { slot = i; break; }
  }
  pfxSlashes[slot] = { cx, cy, r, col, 8, 8 };
  for (int i = 0; i < 8; i++) {
    float ang = (200.0f + i * 20.0f) * 0.0174533f;
    pfxSpawnOne((float)cx + cosf(ang) * r, (float)cy + sinf(ang) * r,
                cosf(ang) * 1.6f, sinf(ang) * 1.6f, 0.0f, 0xFFFFFFU, col, 3, 9, 0);
  }
}

int pfxGetShakeX() { return pfxShakeX; }
int pfxGetShakeY() { return pfxShakeY; }

void pfxUpdate() {
  if (pfxShakeFrames > 0) {
    pfxShakeFrames--;
    if (pfxShakeFrames > 0) {
      pfxShakeX = random(-pfxShakeMag, pfxShakeMag + 1);
      pfxShakeY = random(-pfxShakeMag, pfxShakeMag + 1);
    } else {
      pfxShakeX = pfxShakeY = pfxShakeMag = 0;
    }
  }
  if (pfxFlashFrames > 0) pfxFlashFrames--;

  for (int i = 0; i < PFX_MAX_PARTS; i++) {
    PfxParticle& p = pfxParts[i];
    if (p.life == 0) continue;
    p.x += p.vx;
    p.y += p.vy;
    p.vy += p.gravity;
    p.vx *= 0.96f;
    p.life--;
  }

  for (int i = 0; i < PFX_MAX_RINGS; i++) {
    PfxRing& rg = pfxRings[i];
    if (!rg.active) continue;
    rg.r += rg.vr;
    if (rg.r >= rg.maxR) rg.active = false;
  }

  for (int i = 0; i < PFX_MAX_BOLTS; i++) {
    if (pfxBolts[i].life > 0) pfxBolts[i].life--;
  }
  for (int i = 0; i < PFX_MAX_SLASHES; i++) {
    if (pfxSlashes[i].life > 0) pfxSlashes[i].life--;
  }
}

void pfxDraw() {
  // 히트 플래시 테두리
  if (pfxFlashFrames > 0) {
    canvas.drawRect(0, 0, 240, 280, pfxFlashCol);
    canvas.drawRect(1, 1, 238, 278, pfxFlashCol);
    canvas.drawRect(2, 2, 236, 276, pfxFlashCol);
  }

  // 지그재그 픽셀 번개
  for (int i = 0; i < PFX_MAX_BOLTS; i++) {
    PfxBolt& b = pfxBolts[i];
    if (b.life == 0) continue;
    const int segs = 6;
    int px = b.x0 + pfxShakeX;
    int py = b.y0 + pfxShakeY;
    for (int s = 1; s <= segs; s++) {
      int nx = b.x0 + ((b.x1 - b.x0) * s) / segs + pfxShakeX;
      int ny = b.y0 + ((b.y1 - b.y0) * s) / segs + pfxShakeY;
      if (s < segs) nx += (int)random(-12, 13);
      canvas.drawLine(px - 1, py, nx - 1, ny, b.col);
      canvas.drawLine(px + 1, py, nx + 1, ny, b.col);
      canvas.drawLine(px, py, nx, ny, (b.life > 4) ? 0xFFFFFFU : 0xFEF08AU);
      px = nx; py = ny;
    }
  }

  // 초승달 픽셀 참격 호
  for (int i = 0; i < PFX_MAX_SLASHES; i++) {
    PfxSlash& sl = pfxSlashes[i];
    if (sl.life == 0) continue;
    int grow = (sl.maxLife - sl.life) * 2;
    int rr = sl.r + grow;
    int thick = max(2, (int)sl.life);
    canvas.fillArc(sl.cx + pfxShakeX, sl.cy + pfxShakeY, rr, max(1, rr - thick), 205, 335, sl.col);
    if (sl.life > 4) {
      canvas.drawArc(sl.cx + pfxShakeX, sl.cy + pfxShakeY, rr, max(1, rr - 2), 212, 328, 0xFFFFFFU);
    }
  }

  // 충격파 링
  for (int i = 0; i < PFX_MAX_RINGS; i++) {
    PfxRing& rg = pfxRings[i];
    if (!rg.active) continue;
    canvas.drawCircle((int)rg.x + pfxShakeX, (int)rg.y + pfxShakeY, (int)rg.r, rg.col);
  }

  // 도트 파티클
  for (int i = 0; i < PFX_MAX_PARTS; i++) {
    PfxParticle& p = pfxParts[i];
    if (p.life == 0) continue;
    int px = (int)p.x + pfxShakeX;
    int py = (int)p.y + pfxShakeY;
    uint32_t col = (p.life > p.maxLife / 2) ? p.col : p.colEnd;
    int sz = (p.life < 4 && p.size > 1) ? (p.size - 1) : p.size;

    if (p.shape == 0) {
      canvas.fillRect(px - sz / 2, py - sz / 2, sz, sz, col);
    } else if (p.shape == 1) {
      // 픽셀 십자 별
      canvas.drawFastHLine(px - sz, py, sz * 2 + 1, col);
      canvas.drawFastVLine(px, py - sz, sz * 2 + 1, col);
      canvas.fillRect(px - 1, py - 1, 3, 3, 0xFFFFFFU);
    } else {
      // 미니 도트 하트 (5x5)
      canvas.fillRect(px - 2, py - 1, 2, 2, col);
      canvas.fillRect(px + 1, py - 1, 2, 2, col);
      canvas.fillRect(px - 2, py,     5, 2, col);
      canvas.fillRect(px - 1, py + 2, 3, 1, col);
    }
  }
}

// ============================================================
// PART 2. 8-BIT CHIPTUNE BGM SEQUENCER (패시브 부저 전용 브금 엔진)
// ============================================================
enum BgmTrackId : uint8_t {
  BGM_NONE = 0,
  BGM_ARCADE_RUN,   // 로보 러너 · 플래피 로보 (경쾌한 업템포 8비트)
  BGM_SPACE_ACTION, // 우주 슈팅 · 벽돌 깨기 · 픽셀 서바이버 (박진감 있는 아케이드)
  BGM_COZY_PUZZLE,  // 2048 · 구슬 미로 · 다마고치 (아기자기한 칩튠)
  BGM_CASINO_PARTY, // 슬롯머신 · 주사위 (신나는 파티 리듬)
  BGM_BOSS_BATTLE   // 마법 보스전 (빠르고 강렬한 8비트 보스 테마)
};

// 음계 주파수 테이블 (Hz, 0 = 쉼표)
#define N_R   0
#define N_C4  262
#define N_D4  294
#define N_E4  330
#define N_F4  349
#define N_G4  392
#define N_A4  440
#define N_AS4 466
#define N_B4  494
#define N_C5  523
#define N_CS5 554
#define N_D5  587
#define N_DS5 622
#define N_E5  659
#define N_F5  698
#define N_FS5 740
#define N_G5  784
#define N_A5  880
#define N_B5  988
#define N_C6  1047

struct BgmStep {
  uint16_t freq;
  uint16_t durMs;
};

// Track 1: 경쾌한 아케이드 런 (32스텝 루프)
static const BgmStep BGM_MELODY_ARCADE[32] = {
  {N_E5,130},{N_G5,130},{N_A5,130},{N_R,130},  {N_G5,130},{N_E5,130},{N_C5,130},{N_D5,130},
  {N_E5,130},{N_E5,130},{N_G5,130},{N_A5,130}, {N_C6,260},{N_A5,130},{N_G5,130},{N_R,130},
  {N_F5,130},{N_A5,130},{N_G5,130},{N_E5,130}, {N_D5,130},{N_F5,130},{N_E5,130},{N_C5,130},
  {N_D5,130},{N_G4,130},{N_B4,130},{N_D5,130}, {N_C5,260},{N_R,130}, {N_G4,130},{N_R,130}
};

// Track 2: 박진감 넘치는 스페이스 액션 (32스텝 루프, 마이너 아르페지오)
static const BgmStep BGM_MELODY_SPACE[32] = {
  {N_A4,115},{N_C5,115},{N_E5,115},{N_A5,115}, {N_E5,115},{N_C5,115},{N_A4,115},{N_R,115},
  {N_G4,115},{N_B4,115},{N_D5,115},{N_G5,115}, {N_D5,115},{N_B4,115},{N_G4,115},{N_R,115},
  {N_F4,115},{N_A4,115},{N_C5,115},{N_F5,115}, {N_E5,115},{N_D5,115},{N_C5,115},{N_B4,115},
  {N_E4,115},{N_G4,115},{N_B4,115},{N_E5,115}, {N_DS5,115},{N_E5,230},{N_R,115},{N_R,115}
};

// Track 3: 아기자기한 코지 퍼즐 & 다마고치 (24스텝 루프)
static const BgmStep BGM_MELODY_COZY[24] = {
  {N_C5,180},{N_E5,180},{N_G5,180},{N_E5,180}, {N_A5,180},{N_G5,180},{N_E5,180},{N_R,180},
  {N_F5,180},{N_D5,180},{N_B4,180},{N_D5,180}, {N_G5,180},{N_F5,180},{N_D5,180},{N_R,180},
  {N_E5,180},{N_C5,180},{N_D5,180},{N_E5,180}, {N_F5,180},{N_E5,180},{N_D5,180},{N_C5,320}
};

// Track 4: 신나는 카지노 파티 (24스텝 루프)
static const BgmStep BGM_MELODY_PARTY[24] = {
  {N_C5,125},{N_E5,125},{N_G5,125},{N_AS4,125},{N_C5,125},{N_R,125}, {N_G5,125},{N_E5,125},
  {N_F5,125},{N_A5,125},{N_C6,125},{N_A5,125}, {N_G5,250},{N_R,125}, {N_E5,125},{N_D5,125},
  {N_C5,125},{N_D5,125},{N_E5,125},{N_G5,125}, {N_A5,125},{N_G5,125},{N_C6,250},{N_R,125}
};

// Track 5: 강렬한 8비트 보스 배틀 (32스텝 고속 루프)
static const BgmStep BGM_MELODY_BOSS[32] = {
  {N_E5,95},{N_E5,95},{N_G5,95},{N_E5,95}, {N_A5,95},{N_G5,95},{N_FS5,95},{N_E5,95},
  {N_D5,95},{N_D5,95},{N_F5,95},{N_D5,95}, {N_G5,95},{N_F5,95},{N_E5,95},{N_D5,95},
  {N_C5,95},{N_E5,95},{N_G5,95},{N_C6,95}, {N_B5,95},{N_A5,95},{N_G5,95},{N_FS5,95},
  {N_E5,95},{N_DS5,95},{N_E5,95},{N_G5,95},{N_B5,190},{N_R,95},{N_B4,95},{N_R,95}
};

static bool          bgmEnabled   = true;
static BgmTrackId    bgmCurTrack  = BGM_NONE;
static uint8_t       bgmStepIdx   = 0;
static unsigned long bgmNextStepMs = 0;

void bgmInit() {
  bgmEnabled = prefs.getBool("bgm_on", true);
  bgmCurTrack = BGM_NONE;
  bgmStepIdx = 0;
  bgmNextStepMs = 0;
}

bool bgmIsEnabled() {
  return bgmEnabled;
}

void bgmToggle() {
  bgmEnabled = !bgmEnabled;
  prefs.putBool("bgm_on", bgmEnabled);
  if (!bgmEnabled) {
    noTone(PIN_BUZZER);
  } else {
    bgmNextStepMs = millis();
  }
}

void bgmSetTrack(BgmTrackId track) {
  if (bgmCurTrack == track) return;
  bgmCurTrack = track;
  bgmStepIdx = 0;
  bgmNextStepMs = millis() + 80;
  if (track == BGM_NONE) {
    noTone(PIN_BUZZER);
  }
}

static const BgmStep* bgmGetSteps(BgmTrackId t, uint8_t &lenOut) {
  switch (t) {
    case BGM_ARCADE_RUN:   lenOut = 32; return BGM_MELODY_ARCADE;
    case BGM_SPACE_ACTION: lenOut = 32; return BGM_MELODY_SPACE;
    case BGM_COZY_PUZZLE:  lenOut = 24; return BGM_MELODY_COZY;
    case BGM_CASINO_PARTY: lenOut = 24; return BGM_MELODY_PARTY;
    case BGM_BOSS_BATTLE:  lenOut = 32; return BGM_MELODY_BOSS;
    default:               lenOut = 0;  return nullptr;
  }
}

// loop()에서 매 프레임 호출: SFX/알람이 울릴 때는 자동으로 양보(Ducking)
void bgmUpdate(bool alarmBusy) {
  if (bgmCurTrack == BGM_NONE) return;
  unsigned long now = millis();
  if (now < bgmNextStepMs) return;

  uint8_t totalSteps = 0;
  const BgmStep* track = bgmGetSteps(bgmCurTrack, totalSteps);
  if (!track || totalSteps == 0) return;

  const BgmStep& st = track[bgmStepIdx];
  bgmStepIdx = (bgmStepIdx + 1) % totalSteps;
  bgmNextStepMs = now + st.durMs;

  // 효과음(noteQueue)이나 사이렌 알람이 울리는 중이면 BGM 출력만 잠시 양보
  bool sfxBusy = (noteHead != noteTail) || (now < noteEndMs);
  if (soundOn && bgmEnabled && !alarmBusy && !sfxBusy) {
    if (st.freq > 0) {
      // 스타카토(82% 길이)로 끊어쳐서 8비트 게임보이 특유의 쫀득한 리듬 구현
      uint16_t playDur = (uint16_t)((st.durMs * 82UL) / 100UL);
      tone(PIN_BUZZER, st.freq, playDur);
    } else {
      noTone(PIN_BUZZER);
    }
  }
}
