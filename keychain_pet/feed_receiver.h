```cpp
#pragma once
// ============================================================
// RoboPet / DUO RING 8단계 모듈: 감성 짤피드 & 실시간 픽셀 셰이더 (MODE_FEED)
//   1) 0KB 실시간 생성형 감성 픽셀 씬 4종 (릴스 레퍼런스 7장 오마주)
//      - 0: 눈 내리는 픽셀 폭포 (Winter Waterfall / ASCII 도트 셰이더)
//      - 1: 필름 야경 빗방울 시티 (Green Film Night & Red Bokeh)
//      - 2: 다크 네온 블루 글리치 (Projector Dot Matrix & Scanline)
//      - 3: 드림코어 노을 & 리미널 EXIT (Storm Sunset & Glowing Door)
//   2) 스마트폰 1,000+ 짤피드 금고(Vault) BLE 고속 수신 & PSRAM 재생기
//      - RLE + 32색 적응형 팔레트(RPF2) 청크 수신 (1~2초 전송)
//      - 키링 흔들기 또는 [랜덤 짤] 탭 시 스마트폰에 다음 무작위 짤 요청(REQ:FEED)
// 위치: keychain_pet/feed_receiver.h
// ============================================================

static const int FD_BUILTIN_SCENES = 4;
static const int FD_MAX_W          = 80;
static const int FD_MAX_H          = 94;
static const int FD_MAX_FRAMES     = 24;
static const int FD_PAL_MAX        = 32;

// 현재 표시 중인 모드: 0~3 내장 감성 셰이더, 4 스마트폰 전송 짤 클립
static uint8_t fdSceneIdx = 0;

// ------------------------------------------------------------
// BLE 짤피드 수신 (더블 버퍼링: 수신 중에도 기존 화면 끊김 없음)
// ------------------------------------------------------------
static uint16_t fdPlayPal[FD_PAL_MAX];
static uint8_t* fdPlayBuf     = nullptr;
static int      fdPlayW       = 60;
static int      fdPlayH       = 70;
static int      fdPlayFrames  = 0;
static int      fdPlayFps     = 10;
static int      fdCurFrame    = 0;
static String   fdPlayTitle   = "폰 짤피드 대기 중";
static bool     fdHasClip     = false;
static unsigned long fdNextFrameMs = 0;

// 수신 스테이징 버퍼
static uint16_t fdRxPal[FD_PAL_MAX];
static uint8_t* fdRxBuf       = nullptr;
static size_t   fdRxTotalPx   = 0;
static size_t   fdRxWritePos  = 0;
static int      fdRxW         = 60;
static int      fdRxH         = 70;
static int      fdRxFrames    = 0;
static int      fdRxFps       = 10;
static String   fdRxTitle     = "";
static bool     fdReceiving   = false;
static uint16_t fdRxPendRep   = 0; // 청크 경계에 걸린 RLE 반복 카운트 유지

// UI / 제스처 상태
static unsigned long fdHudUntilMs    = 0;
static unsigned long fdLastShakeMs   = 0;
static bool          fdAutoShuffle   = true;
static unsigned long fdNextShuffleMs = 0;

static bool fdTouching = false;
static int  fdStartX = 0, fdStartY = 0, fdLastX = 0, fdLastY = 0;

// 폭포 눈송이 & 야경 빗방울 파티클 상태
struct FdSnowFlake { float x, y, vx, vy; uint8_t sz; };
static FdSnowFlake fdSnow[28];

// ============================================================
// Base64 디코더 & RLE 스트림 디코더
// ============================================================
static int8_t fdB64Val(char c) {
  if (c >= 'A' && c <= 'Z') return (int8_t)(c - 'A');
  if (c >= 'a' && c <= 'z') return (int8_t)(c - 'a' + 26);
  if (c >= '0' && c <= '9') return (int8_t)(c - '0' + 52);
  if (c == '+') return 62;
  if (c == '/') return 63;
  return -1;
}

static size_t fdDecodeBase64(const char* src, uint8_t* dst, size_t maxDst) {
  size_t out = 0;
  uint32_t acc = 0;
  int bits = 0;
  while (*src && out < maxDst) {
    char c = *src++;
    if (c == '=') break;
    int8_t v = fdB64Val(c);
    if (v < 0) continue;
    acc = (acc << 6) | (uint32_t)v;
    bits += 6;
    if (bits >= 8) {
      bits -= 8;
      dst[out++] = (uint8_t)((acc >> bits) & 0xFF);
    }
  }
  return out;
}

static void fdFeedRleBytes(const uint8_t* data, size_t len) {
  if (!fdReceiving || fdRxBuf == nullptr) return;
  for (size_t i = 0; i < len && fdRxWritePos < fdRxTotalPx; i++) {
    uint8_t b = data[i];
    if (fdRxPendRep > 0) {
      uint8_t colIdx = b & 0x1F;
      uint16_t cnt = fdRxPendRep;
      fdRxPendRep = 0;
      while (cnt > 0 && fdRxWritePos < fdRxTotalPx) {
        fdRxBuf[fdRxWritePos++] = colIdx;
        cnt--;
      }
    } else if ((b & 0x80) != 0) {
      fdRxPendRep = (uint16_t)((b & 0x7F) + 2);
    } else {
      fdRxBuf[fdRxWritePos++] = (b & 0x1F);
    }
  }
}

static void fdFreeRxBuf() {
  if (fdRxBuf != nullptr) {
    free(fdRxBuf);
    fdRxBuf = nullptr;
  }
  fdReceiving  = false;
  fdRxTotalPx  = 0;
  fdRxWritePos = 0;
  fdRxPendRep  = 0;
}

// ============================================================
// 초기화 & 모드 진입
// ============================================================
void fdInit() {
  fdSceneIdx    = prefs.getUChar("fd_scene", 0) % FD_BUILTIN_SCENES;
  fdAutoShuffle = prefs.getBool("fd_shuf", true);

  for (int i = 0; i < 28; i++) {
    fdSnow[i] = {
      (float)random(0, 240),
      (float)random(0, 260),
      (random(-6, 7)) * 0.08f,
      0.55f + (i % 4) * 0.35f,
      (uint8_t)((i % 3 == 0) ? 3 : 2)
    };
  }
}

void fdOnEnter() {
  fdHudUntilMs    = millis() + 2600UL;
  fdNextShuffleMs = millis() + 60000UL;
  if (bleConnected && !fdHasClip) {
    sendBleDrawMsg("REQ:FEED");
  }
}

bool fdIsBlockingDim() {
  return (appMode == MODE_FEED && (fdReceiving || fdHasClip));
}

void fdRequestNextRandom() {
  if (bleConnected) {
    sendBleDrawMsg("REQ:FEED");
    fdHudUntilMs = millis() + 2400UL;
    sfxSwipe();
  } else {
    fdSceneIdx = (fdSceneIdx + 1) % FD_BUILTIN_SCENES;
    prefs.putUChar("fd_scene", fdSceneIdx);
    fdHudUntilMs = millis() + 2200UL;
    sfxSwipe();
  }
}

// ============================================================
// BLE 수신 명령 처리
//   - M:BGM,0|1           (어플에서 게임 8비트 BGM 원격 제어)
//   - M:FEED,0..4         (어플에서 특정 감성 씬 즉시 전환)
//   - Z:START,w,h,f,fps,title
//   - Z:PAL,<base64 RGB565 LE>
//   - Z:D,<base64 RLE bytes>
//   - Z:END
// ============================================================
bool fdProcessBle(const char* cmd) {
  if (!cmd || !cmd[0]) return false;

  if (strncmp(cmd, "M:BGM,", 6) == 0) {
    bool wantOn = (cmd[6] == '1');
    if (wantOn != bgmIsEnabled()) bgmToggle();
    sfxClick();
    return true;
  }

  if (strncmp(cmd, "M:FEED,", 7) == 0) {
    int idx = constrain(atoi(cmd + 7), 0, 4);
    if (idx < FD_BUILTIN_SCENES || fdHasClip) {
      fdSceneIdx = (uint8_t)idx;
      if (fdSceneIdx < FD_BUILTIN_SCENES) prefs.putUChar("fd_scene", fdSceneIdx);
      appMode = MODE_FEED;
      fdHudUntilMs = millis() + 2600UL;
      markActivity();
      sfxSwipe();
    }
    return true;
  }

  // Z:START,w,h,frames,fps,title
  if (strncmp(cmd, "Z:START,", 8) == 0) {
    String s(cmd + 8);
    int c1 = s.indexOf(',');
    int c2 = s.indexOf(',', c1 + 1);
    int c3 = s.indexOf(',', c2 + 1);
    int c4 = s.indexOf(',', c3 + 1);
    if (c1 > 0 && c2 > c1 && c3 > c2) {
      fdFreeRxBuf();
      fdRxW      = constrain((int)s.substring(0, c1).toInt(), 16, FD_MAX_W);
      fdRxH      = constrain((int)s.substring(c1 + 1, c2).toInt(), 16, FD_MAX_H);
      fdRxFrames = constrain((int)s.substring(c2 + 1, c3).toInt(), 1, FD_MAX_FRAMES);
      fdRxFps    = constrain((int)(c4 > c3 ? s.substring(c3 + 1, c4) : s.substring(c3 + 1)).toInt(), 2, 20);
      fdRxTitle  = (c4 > c3 && c4 + 1 < (int)s.length()) ? s.substring(c4 + 1) : "랜덤 짤피드";
      fdRxTitle.trim();

      fdRxTotalPx = (size_t)fdRxW * (size_t)fdRxH * (size_t)fdRxFrames;
      fdRxBuf = (uint8_t*)ps_malloc(fdRxTotalPx);
      if (fdRxBuf != nullptr) {
        memset(fdRxBuf, 0, fdRxTotalPx);
        memset(fdRxPal, 0, sizeof(fdRxPal));
        fdRxWritePos = 0;
        fdRxPendRep  = 0;
        fdReceiving  = true;
        appMode      = MODE_FEED;
        fdHudUntilMs = millis() + 5000UL;
        markActivity();
      }
    }
    return true;
  }

  // Z:PAL,<base64 32x2 bytes RGB565>
  if (strncmp(cmd, "Z:PAL,", 6) == 0) {
    uint8_t raw[FD_PAL_MAX * 2];
    size_t n = fdDecodeBase64(cmd + 6, raw, sizeof(raw));
    size_t cnt = min((size_t)FD_PAL_MAX, n / 2);
    for (size_t i = 0; i < cnt; i++) {
      fdRxPal[i] = (uint16_t)raw[i * 2] | ((uint16_t)raw[i * 2 + 1] << 8);
    }
    return true;
  }

  // Z:D,<base64 RLE bytes>
  if (strncmp(cmd, "Z:D,", 4) == 0) {
    if (fdReceiving && fdRxBuf != nullptr) {
      uint8_t raw[184];
      size_t n = fdDecodeBase64(cmd + 4, raw, sizeof(raw));
      if (n > 0) fdFeedRleBytes(raw, n);
    }
    return true;
  }

  // Z:END (더블 버퍼 스왑 후 즉시 루프 재생)
  if (strncmp(cmd, "Z:END", 5) == 0) {
    if (fdReceiving && fdRxBuf != nullptr && fdRxWritePos >= (size_t)(fdRxW * fdRxH)) {
      if (fdPlayBuf != nullptr) free(fdPlayBuf);
      fdPlayBuf    = fdRxBuf;
      fdRxBuf      = nullptr;
      memcpy(fdPlayPal, fdRxPal, sizeof(fdPlayPal));
      fdPlayW      = fdRxW;
      fdPlayH      = fdRxH;
      fdPlayFrames = max(1, (int)(fdRxWritePos / ((size_t)fdRxW * (size_t)fdRxH)));
      fdPlayFps    = fdRxFps;
      fdPlayTitle  = fdRxTitle;
      fdCurFrame   = 0;
      fdHasClip    = true;
      fdSceneIdx   = 4;
      fdNextFrameMs = millis();
      fdHudUntilMs  = millis() + 2800UL;
      fdNextShuffleMs = millis() + 60000UL;
      fdReceiving  = false;
      appMode      = MODE_FEED;
      markActivity();
      pfxSpark(120, 140, 0x38BDF8U);
      sfxHappy();
    } else {
      fdFreeRxBuf();
    }
    return true;
  }

  return false;
}

// ============================================================
// 업데이트 루프 (프레임 진행 · 흔들어 다음 짤 · 자동 셔플)
// ============================================================
void fdUpdate() {
  if (appMode != MODE_FEED) return;

  // 눈송이 업데이트
  for (int i = 0; i < 28; i++) {
    fdSnow[i].x += fdSnow[i].vx + sinf(millis() * 0.002f + i) * 0.25f;
    fdSnow[i].y += fdSnow[i].vy;
    if (fdSnow[i].y > 276.0f) { fdSnow[i].y = -4.0f; fdSnow[i].x = (float)random(0, 240); }
    if (fdSnow[i].x < 0.0f)   fdSnow[i].x = 239.0f;
    if (fdSnow[i].x > 239.0f) fdSnow[i].x = 0.0f;
  }

  // 폰 전송 짤 루프 재생 타이밍
  if (fdSceneIdx == 4 && fdHasClip && fdPlayBuf != nullptr && fdPlayFrames > 1) {
    unsigned long now = millis();
    if (now >= fdNextFrameMs) {
      fdCurFrame = (fdCurFrame + 1) % fdPlayFrames;
      fdNextFrameMs = now + (unsigned long)(1000 / max(2, fdPlayFps));
    }
  }

  // 키링 흔들기 → 다음 랜덤 짤 요청 (또는 내장 감성 씬 전환)
  if (!fdReceiving && (fabsf(imuAx) > 1.40f || fabsf(imuAy) > 1.40f) && millis() - fdLastShakeMs > 1800UL) {
    fdLastShakeMs = millis();
    fdRequestNextRandom();
  }

  // 60초 자동 셔플 (BLE 연결 & 자동셔플 ON일 때)
  if (fdAutoShuffle && bleConnected && !fdReceiving && millis() >= fdNextShuffleMs) {
    fdNextShuffleMs = millis() + 60000UL;
    sendBleDrawMsg("REQ:FEED");
  }
}

// ============================================================
// 터치 처리 (좌우 스와이프 씬 전환 · 하단 랜덤/셔플 제어)
// ============================================================
void fdHandleTouch(bool nowTouch, int tx, int ty) {
  if (nowTouch && !fdTouching) {
    fdTouching = true; fdStartX = fdLastX = tx; fdStartY = fdLastY = ty;
  } else if (nowTouch && fdTouching) {
    fdLastX = tx; fdLastY = ty;
  } else if (!nowTouch && fdTouching) {
    fdTouching = false;
    int dx = fdLastX - fdStartX;
    int dy = fdLastY - fdStartY;
    bool isTap = (hypotf((float)dx, (float)dy) < 24.0f);

    if (isTap && fdLastX < 76 && fdLastY < 34) {
      appMode = MODE_LAUNCHER;
      sfxSwipe();
      return;
    }

    // 좌우 스와이프 → 감성 씬 4종 (+ 폰 짤피드) 순환
    if (!isTap && abs(dx) > 45 && abs(dx) > abs(dy)) {
      int totalModes = fdHasClip ? (FD_BUILTIN_SCENES + 1) : FD_BUILTIN_SCENES;
      fdSceneIdx = (uint8_t)((fdSceneIdx + (dx < 0 ? 1 : totalModes - 1)) % totalModes);
      if (fdSceneIdx < FD_BUILTIN_SCENES) prefs.putUChar("fd_scene", fdSceneIdx);
      fdHudUntilMs = millis() + 2600UL;
      sfxSwipe();
      return;
    }

    if (!isTap) return;

    bool hudOn = (millis() < fdHudUntilMs);
    if (hudOn && fdLastY >= 224) {
      if (fdLastX < 120) {
        fdRequestNextRandom();
      } else {
        fdAutoShuffle = !fdAutoShuffle;
        prefs.putBool("fd_shuf", fdAutoShuffle);
        fdNextShuffleMs = millis() + 60000UL;
        fdHudUntilMs = millis() + 2600UL;
        sfxClick();
      }
      return;
    }

    // 중앙 탭 → HUD 토글
    fdHudUntilMs = hudOn ? 0 : (millis() + 3400UL);
    sfxClick();
  }
}

// ============================================================
// 아이콘 & 4종 실시간 감성 셰이더 렌더링
// ============================================================
void fdDrawAppIcon(int cx, int cy, uint32_t col) {
  canvas.drawRoundRect(cx - 11, cy - 11, 22, 22, 5, col);
  canvas.fillRect(cx - 7, cy - 7, 5, 5, 0x38BDF8U);
  canvas.fillRect(cx + 2, cy - 7, 5, 5, 0xF472B6U);
  canvas.fillRect(cx - 7, cy + 2, 5, 5, 0xFACC15U);
  canvas.fillRect(cx + 2, cy + 2, 5, 5, 0x4ADE80U);
}

// 씬 0: 눈 내리는 픽셀 폭포 (7번 레퍼런스 오마주)
static void fdDrawWaterfall(uint32_t frame) {
  // 하늘 그라데이션
  canvas.fillRect(0, 0,   240, 42, 0x3A4F66U);
  canvas.fillRect(0, 42,  240, 32, 0x5B768FU);
  canvas.fillRect(0, 74,  240, 206, 0x1E2A3AU);

  // 좌·우 픽셀 절벽
  canvas.fillRect(0, 54, 78, 174, 0x6B4338U);
  canvas.fillRect(0, 54, 62, 160, 0x8F5643U);
  canvas.fillTriangle(62, 54, 88, 54, 68, 226, 0x4B2E2BU);
  canvas.fillRect(166, 50, 74, 178, 0x3B3354U);
  canvas.fillRect(178, 50, 62, 165, 0x4E436AU);
  canvas.fillTriangle(156, 50, 176, 50, 168, 226, 0x2A2340U);

  // 절벽 위 눈 덮임
  canvas.fillRect(0, 48, 84, 8, 0xE2E8F0U);
  canvas.fillRect(158, 44, 82, 8, 0xCBD5E1U);

  // 중앙 흐르는 픽셀 폭포 (도트 스트림 애니메이션)
  canvas.fillRect(76, 52, 88, 176, 0x4E86B8U);
  for (int col = 0; col < 11; col++) {
    int wx = 80 + col * 8;
    uint32_t wCol = (col % 2 == 0) ? 0x7DD3FCU : 0xBAE6FDU;
    for (int seg = 0; seg < 6; seg++) {
      int wy = 52 + ((frame * (3 + (col % 3)) + seg * 32 + col * 11) % 172);
      canvas.fillRect(wx, wy, 4, 14, wCol);
    }
  }

  // 폭포 하단 물안개 스프레이 & 설원 시냇물
  canvas.fillRect(0, 224, 240, 56, 0xCBD5E1U);
  canvas.fillEllipse(120, 226, 56, 12, 0xF8FAFCU);
  for (int i = 0; i < 12; i++) {
    int mx = 74 + ((i * 19 + frame * 2) % 92);
    int my = 216 + (int)(sinf(frame * 0.2f + i) * 6.0f);
    canvas.fillRect(mx, my, 4, 4, 0xE0F2FEU);
  }
  canvas.fillTriangle(96, 232, 164, 232, 124, 280, 0x60A5FAU);
  canvas.fillTriangle(106, 236, 146, 236, 126, 280, 0xBAE6FDU);

  // 왼쪽 설화 나무 & 작은 벤치 (7번 사진 디테일!)
  canvas.fillRect(42, 176, 8, 52, 0x3E2723U);
  canvas.fillCircle(46, 154, 28, 0xCBD5E1U);
  canvas.fillCircle(34, 148, 22, 0xF8FAFCU);
  canvas.fillCircle(58, 152, 20, 0xE2E8F0U);
  canvas.fillRect(72, 214, 28, 5, 0x5D4037U);
  canvas.fillRect(76, 219, 3, 9, 0x3E2723U);
  canvas.fillRect(93, 219, 3, 9, 0x3E2723U);

  // 떨어지는 도트 눈송이
  for (int i = 0; i < 28; i++) {
    canvas.fillRect((int)fdSnow[i].x, (int)fdSnow[i].y, fdSnow[i].sz, fdSnow[i].sz, TFT_WHITE);
  }
}

// 씬 1: 필름 야경 빗방울 시티 (5~6번 레퍼런스 오마주)
static void fdDrawNightCity(uint32_t frame) {
  // 깊은 그린-블랙 필름 톤 밤하늘
  canvas.fillRect(0, 0,   240, 120, 0x050C0AU);
  canvas.fillRect(0, 120, 240, 100, 0x0A1612U);
  canvas.fillRect(0, 220, 240, 60,  0x060A09U);

  // 중앙 고층 타워 실루엣 & 미세한 초록/노랑 창문 빛
  canvas.fillRect(88, 62, 64, 162, 0x0F1C18U);
  canvas.fillRect(102, 46, 36, 18, 0x162923U);
  canvas.fillRect(74, 108, 22, 116, 0x0B1512U);
  canvas.fillRect(148, 120, 28, 104, 0x0C1613U);

  // 타워 옥상 항공장애등(붉은 점멸)
  bool redBlink = ((frame / 18) % 2 == 0);
  uint32_t topRed = redBlink ? 0xFF3B30U : 0x7F1D1DU;
  canvas.fillCircle(104, 48, 2, topRed);
  canvas.fillCircle(136, 48, 2, topRed);
  canvas.fillCircle(90,  64, 2, topRed);
  canvas.fillCircle(150, 64, 2, topRed);

  // 가로층 창문 그리드
  for (int r = 0; r < 14; r++) {
    int wy = 72 + r * 10;
    canvas.drawFastHLine(92, wy, 56, 0x1F3B32U);
    if ((r * 7 + 3) % 3 == 0) {
      canvas.fillRect(96 + ((r * 13) % 40), wy - 3, 8, 3, (r % 2 == 0) ? 0xD9F99DU : 0x6EE7B7U);
    }
  }

  // 가로등 붉은 보케(Bokeh) 빛망울 행렬 (5번 사진 핵심 무드!)
  static const int bx[6] = { 196, 174, 152, 130, 108, 86 };
  static const int by[6] = { 132, 162, 184, 198, 208, 216 };
  static const int br[6] = { 14,  11,  9,   7,   6,   5 };
  for (int i = 0; i < 6; i++) {
    int pulse = (int)(sinf(frame * 0.08f + i) * 1.5f);
    canvas.fillCircle(bx[i], by[i], br[i] + pulse, 0x7F1D1DU);
    canvas.fillCircle(bx[i], by[i], max(2, br[i] - 4), 0xEF4444U);
    canvas.fillCircle(bx[i], by[i], max(1, br[i] - 7), 0xFCA5A5U);
  }

  // 차창 모션 빗방울 & 빛 줄기
  for (int i = 0; i < 16; i++) {
    int rx = (i * 23 + frame * 2) % 240;
    int ry = (frame * 6 + i * 37) % 270;
    canvas.drawLine(rx, ry, rx - 3, ry + 11, 0x34D399U);
  }
}

// 씬 2: 다크 네온 블루 도트 글리치 (1번 레퍼런스 오마주)
static void fdDrawNeonGlitch(uint32_t frame) {
  canvas.fillScreen(0x020308U);

  // 프로젝터 LED 도트 파동 매트릭스 (깊은 코발트 + 네온 시안)
  float t = frame * 0.09f;
  for (int gy = 0; gy < 28; gy++) {
    int py = 8 + gy * 10;
    for (int gx = 0; gx < 24; gx++) {
      int px = 6 + gx * 10;
      float wave = sinf(gx * 0.36f + t) * cosf(gy * 0.28f - t * 0.7f);
      float distC = hypotf((float)(px - 128), (float)(py - 126));
      float glow = wave + (1.0f - min(1.0f, distC / 120.0f));
      if (glow > 0.78f) {
        uint32_t c = (glow > 1.32f) ? 0x60A5FAU : ((glow > 1.05f) ? 0x2563EBU : 0x1E3A8AU);
        int sz = (glow > 1.25f) ? 4 : 3;
        canvas.fillRect(px, py, sz, sz, c);
        if (glow > 1.42f) canvas.fillRect(px + 1, py + 1, 2, 2, 0xE0F2FEU);
      }
    }
  }

  // 간헐적 수평 글리치 스캔바
  if ((frame % 23) < 4) {
    int gy = (frame * 37) % 260;
    canvas.fillRect(0, gy, 240, 3, 0x38BDF8U);
    canvas.fillRect(20, gy + 5, 180, 2, 0x1D4ED8U);
  }
}

// 씬 3: 드림코어 노을 & 리미널 EXIT 문 (3~4번 레퍼런스 오마주)
static void fdDrawDreamSunset(uint32_t frame) {
  // 몽환적 퍼플-네이비 밤구름 하늘
  canvas.fillRect(0, 0,   240, 72,  0x0B091AU);
  canvas.fillRect(0, 72,  240, 58,  0x1E1538U);
  canvas.fillRect(0, 130, 240, 48,  0x3B1D4AU);
  canvas.fillRect(0, 178, 240, 102, 0x070912U);

  // 구름 사이 주황빛 노을 코어 (3번 사진 감성)
  int glowR = 30 + (int)(sinf(frame * 0.07f) * 3.0f);
  canvas.fillEllipse(120, 134, glowR + 24, 18, 0xEA580CU);
  canvas.fillEllipse(120, 134, glowR + 8,  11, 0xFACC15U);
  canvas.fillEllipse(120, 134, 16, 6, 0xFEF9C3U);

  // 어두운 구름 덩어리
  canvas.fillCircle(42,  114, 34, 0x161129U);
  canvas.fillCircle(198, 112, 36, 0x161129U);
  canvas.fillCircle(90,  96,  28, 0x120D22U);
  canvas.fillCircle(154, 96,  28, 0x120D22U);

  // 중앙 리미널 반쯤 열린 빛나는 EXIT 도어 (4번 사진 오마주!)
  canvas.fillRect(92, 112, 56, 84, 0x0EA5E9U);
  canvas.fillRect(96, 116, 48, 80, 0xE0F2FEU); // 문틈의 강렬한 빛
  canvas.fillRect(96, 116, 32, 80, 0x0C4A6EU); // 반쯤 열린 문짝
  canvas.fillCircle(122, 158, 2, 0x38BDF8U);   // 문 손잡이
  canvas.fillRoundRect(104, 99, 32, 11, 2, 0x052E16U);
  canvas.drawRoundRect(104, 99, 32, 11, 2, 0x4ADE80U);
  canvas.setFont(&lgfx::fonts::Font0);
  canvas.setTextDatum(MC_DATUM);
  canvas.setTextColor(0x4ADE80U);
  canvas.drawString("EXIT", 120, 105);

  // 원근감 있는 젖은 밤 도로 + 노을 반사 중앙선
  canvas.drawLine(118, 196, 22,  280, 0x334155U);
  canvas.drawLine(122, 196, 218, 280, 0x334155U);
  int dashOff = (frame * 2) % 24;
  for (int i = 0; i < 4; i++) {
    int y0 = 198 + ((i * 22 + dashOff) % 82);
    canvas.drawFastVLine(120, y0, 10, 0xFB923CU);
  }
}

// 씬 4: 스마트폰 1,000+ 짤피드 금고에서 전송된 RPF2 클립 재생
static void fdDrawBleClip() {
  if (!fdHasClip || fdPlayBuf == nullptr || fdPlayFrames <= 0) {
    fdDrawWaterfall(0);
    return;
  }

  canvas.fillScreen(TFT_BLACK);
  int scale = max(1, min(240 / fdPlayW, 280 / fdPlayH));
  int drawW = fdPlayW * scale;
  int ox = (240 - drawW) / 2;
  int oy = (280 - fdPlayH * scale) / 2;

  const uint8_t* framePtr = fdPlayBuf + (size_t)fdCurFrame * (size_t)fdPlayW * (size_t)fdPlayH;
  uint16_t rowBuf[240];

  for (int y = 0; y < fdPlayH; y++) {
    const uint8_t* src = framePtr + (size_t)y * (size_t)fdPlayW;
    int dstX = 0;
    for (int x = 0; x < fdPlayW; x++) {
      uint16_t px = fdPlayPal[src[x] & 0x1F];
      for (int s = 0; s < scale && dstX < 240; s++) {
        rowBuf[dstX++] = px;
      }
    }
    for (int sy = 0; sy < scale; sy++) {
      int py = oy + y * scale + sy;
      if (py >= 0 && py < 280) {
        canvas.pushImage(ox, py, drawW, 1, (const lgfx::rgb565_t*)rowBuf);
      }
    }
  }
}

void fdDrawScreen(uint32_t frame) {
  switch (fdSceneIdx) {
    case 0: fdDrawWaterfall(frame); break;
    case 1: fdDrawNightCity(frame); break;
    case 2: fdDrawNeonGlitch(frame); break;
    case 3: fdDrawDreamSunset(frame); break;
    case 4: fdDrawBleClip(); break;
    default: fdDrawWaterfall(frame); break;
  }

  // 수신 진행률 바 (새 짤 전송 중일 때 하단에 깔끔하게 표시)
  if (fdReceiving && fdRxTotalPx > 0) {
    int pct = (int)min(100UL, (unsigned long)((fdRxWritePos * 100UL) / fdRxTotalPx));
    canvas.fillRoundRect(24, 232, 192, 26, 13, 0x0F172AU);
    canvas.drawRoundRect(24, 232, 192, 26, 13, 0x38BDF8U);
    canvas.fillRoundRect(28, 250, max(4, (pct * 184) / 100), 4, 2, 0x38BDF8U);
    char pMsg[32];
    snprintf(pMsg, sizeof(pMsg), "새 짤 수신 중 %d%%", pct);
    canvas.setFont(&lgfx::fonts::efontKR_12);
    canvas.setTextDatum(MC_DATUM);
    canvas.setTextColor(0xBAE6FDU);
    canvas.drawString(pMsg, 120, 241);
    return;
  }

  // 터치 시 나타나는 미니멀 컨트롤 HUD
  if (millis() < fdHudUntilMs) {
    drawStatusBar(true);

    const char* sNames[5] = {
      "눈 내리는 픽셀 폭포", "필름 야경 빗방울", "다크 네온 글리치", "드림 노을 · EXIT", ""
    };
    String title = (fdSceneIdx == 4) ? fdPlayTitle : String(sNames[fdSceneIdx]);
    canvas.fillRoundRect(28, 36, 184, 24, 12, 0x0F172AU);
    canvas.setFont(&lgfx::fonts::efontKR_12);
    canvas.setTextDatum(MC_DATUM);
    canvas.setTextColor(0xE2E8F0U);
    canvas.drawString(title, 120, 48);

    canvas.fillRoundRect(16,  228, 100, 32, 12, 0x0284C7U);
    canvas.fillRoundRect(124, 228, 100, 32, 12, fdAutoShuffle ? 0x059669U : 0x334155U);
    canvas.setTextColor(TFT_WHITE);
    canvas.drawString(bleConnected ? "랜덤 짤 받기" : "다음 감성 씬", 66, 244);
    canvas.drawString(fdAutoShuffle ? "자동셔플 ON" : "자동셔플 OFF", 174, 244);
  }
}
