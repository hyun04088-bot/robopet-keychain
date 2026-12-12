#pragma once
// ============================================================
// RoboPet 4단계 모듈 v2: 창가 고양이 + 파스텔 도트 다마고치 냥이
// 위치: keychain_pet/window_cat.h (최종 검증본)
// ============================================================

struct WcCoat {
  const char* name;
  uint32_t body;
  uint32_t stripe;
  uint32_t belly;
  uint32_t earIn;
};

static const WcCoat WC_COATS[5] = {
  { "치즈냥", 0xF59E0BU, 0xB45309U, 0xFEF3C7U, 0xFDA4AFU },
  { "턱시도", 0x1F2937U, 0x0F172AU, 0xF8FAFCU, 0xFB7185U },
  { "하얀냥", 0xF1F5F9U, 0xCBD5E1U, 0xFFFFFFU, 0xFDA4AFU },
  { "러블냥", 0x64748BU, 0x475569U, 0x94A3B8U, 0xF9A8D4U },
  { "삼색냥", 0xF8FAFCU, 0xEA580CU, 0x1E293BU, 0xFDA4AFU }
};

struct WcPixelPalette {
  const char* name;
  uint32_t mainCol;
  uint32_t shadeCol;
  uint32_t accentCol;
  uint32_t glintCol;
};

static const WcPixelPalette WC_PIXEL_PALS[5] = {
  { "민트소다", 0x5EF9F2U, 0x8EC8FFU, 0xFFB088U, 0xFFF3B0U },
  { "딸기우유", 0xFF9EC4U, 0xFFC2E2U, 0xFFE599U, 0xFFFFFFU },
  { "치즈도트", 0xFBBF24U, 0xFDE68AU, 0xFB923CU, 0xFFFFFFU },
  { "라벤더",   0xC4B5FDU, 0xDDD6FEU, 0xF9A8D4U, 0xFEF08AU },
  { "레몬크림", 0xFEF08AU, 0xFEF9C3U, 0x6EE7B7U, 0xFFFFFFU }
};

static const char* const WC_PIXEL_CAT_BODY[15] = {
  ".......MM....SP.....",
  "......MMMM..SSPP....",
  "......MMMMMMSSPP....",
  ".....MMMMMMMMSSPP...",
  ".....MMMMMMMMSSSP...",
  "....MMMMMMMMMSSSSP..",
  "....MMMMMMMMMSSSSP..",
  "....MMMMMMMMMSSSSP..",
  "...MMMMMMMMMMSSSSP..",
  "...MMMMMMMMMMSSSS...",
  "...MMMMMMMMMMSSSS...",
  "...MMMMMMMMMMSSS....",
  "....MMMMMMMMMSS.....",
  ".....MM..MM..MM.....",
  ".....MM..MM..MM....."
};

static bool wcPixelMode = true;
static uint8_t wcCoatIdx = 0;
static uint8_t wcPixelPalIdx = 0;
static uint8_t wcTimeOverride = 0;
static uint32_t wcAffinity = 10;
static unsigned long wcPurrUntilMs = 0;
static unsigned long wcSnackUntilMs = 0;
static unsigned long wcPlayUntilMs = 0;
static unsigned long wcToastUntilMs = 0;
static String wcToast = "";

static float wcYarnX = 180.0f, wcYarnY = 205.0f, wcYarnVx = 0.0f;
struct WcHeart { float x, y, vy, life; };
static WcHeart wcHearts[6];

static bool wcTouching = false;
static int wcStartX = 0, wcStartY = 0, wcLastX = 0, wcLastY = 0;
static float wcRubDist = 0.0f;
static bool wcRubDone = false;
static unsigned long wcLastTelemetryMs = 0;

void wcInit() {
  wcPixelMode   = prefs.getBool("wc_pix", true);
  wcCoatIdx     = prefs.getUChar("wc_coat", 0) % 5;
  wcPixelPalIdx = prefs.getUChar("wc_ppal", 0) % 5;
  wcAffinity    = prefs.getUInt("wc_aff", 10);
}

void wcSpawnHearts(int cnt) {
  for (int i = 0; i < 6 && cnt > 0; i++) {
    if (wcHearts[i].life <= 0.0f) {
      wcHearts[i] = { (float)random(75, 165), (float)random(88, 128), -1.0f - random(0, 8) * 0.08f, 1.0f };
      cnt--;
    }
  }
}

void wcPurrSound() {
  queueNote(165, 55); queueNote(195, 55); queueNote(175, 65);
}

void wcUpdate() {
  // BLE 연결 중 25초마다 키링 배터리·걸음수를 폰으로 송신
  if (bleConnected && (wcLastTelemetryMs == 0 || millis() - wcLastTelemetryMs > 25000UL)) {
    wcLastTelemetryMs = millis();
    char pkt[40];
    snprintf(pkt, sizeof(pkt), "K:%d,%lu", readBatteryPercent(), (unsigned long)stepCount);
    sendBleDrawMsg(pkt);
  }
  if (!bleConnected) wcLastTelemetryMs = 0;

  if (appMode != MODE_CAT) return;

  for (int i = 0; i < 6; i++) {
    if (wcHearts[i].life > 0.0f) {
      wcHearts[i].y += wcHearts[i].vy;
      wcHearts[i].life -= 0.025f;
    }
  }
  if (millis() < wcPlayUntilMs) {
    wcYarnX += wcYarnVx;
    if (wcYarnX < 38.0f)  { wcYarnX = 38.0f;  wcYarnVx =  fabsf(wcYarnVx); }
    if (wcYarnX > 202.0f) { wcYarnX = 202.0f; wcYarnVx = -fabsf(wcYarnVx); }
  }
}

uint8_t wcGetScenePeriod() {
  if (wcTimeOverride >= 1 && wcTimeOverride <= 4) return wcTimeOverride;
  struct tm t;
  if (!getNowTm(t)) return 3;
  int h = t.tm_hour;
  if (h >= 6 && h <= 10)  return 1;
  if (h >= 11 && h <= 16) return 2;
  if (h >= 17 && h <= 19) return 3;
  return 4;
}

void wcHandleTouch(bool nowTouch, int tx, int ty) {
  if (nowTouch && !wcTouching) {
    wcTouching = true; wcStartX = wcLastX = tx; wcStartY = wcLastY = ty;
    wcRubDist = 0.0f; wcRubDone = false;
  } else if (nowTouch && wcTouching) {
    int dx = tx - wcLastX, dy = ty - wcLastY;
    wcLastX = tx; wcLastY = ty;
    if (ty >= 82 && ty <= 218) {
      wcRubDist += hypotf((float)dx, (float)dy);
      if (wcRubDist > 65.0f && !wcRubDone) {
        wcRubDone = true; wcPurrUntilMs = millis() + 3000;
        wcAffinity++; prefs.putUInt("wc_aff", wcAffinity);
        wcSpawnHearts(4); wcToast = "골골골~ 기분 최고!"; wcToastUntilMs = millis() + 2000;
        wcPurrSound();
      }
    }
  } else if (!nowTouch && wcTouching) {
    wcTouching = false;
    bool isTap = (hypotf((float)(wcLastX - wcStartX), (float)(wcLastY - wcStartY)) < 24.0f && !wcRubDone);
    if (!isTap) return;

    if (wcLastX < 76 && wcLastY < 34) { appMode = MODE_LAUNCHER; sfxSwipe(); return; }

    if (wcLastX >= 146 && wcLastY >= 32 && wcLastY <= 66) {
      wcPixelMode = !wcPixelMode; prefs.putBool("wc_pix", wcPixelMode);
      wcToast = wcPixelMode ? "모드: 파스텔 도트 냥이" : "모드: 감성 창가 고양이";
      wcToastUntilMs = millis() + 1800; sfxSwipe(); return;
    }

    if (!wcPixelMode && wcLastY >= 36 && wcLastY <= 116) {
      wcTimeOverride = (wcTimeOverride + 1) % 5;
      const char* pNames[5] = { "시간: 실시간 자동", "미리보기: 아침 햇살", "미리보기: 오후 식빵", "미리보기: 주황 노을", "미리보기: 별밤 달빛" };
      wcToast = pNames[wcTimeOverride]; wcToastUntilMs = millis() + 1800; sfxClick(); return;
    }

    if (wcLastY > 74 && wcLastY <= 216) {
      wcPurrUntilMs = millis() + 2000; wcSpawnHearts(2);
      wcToast = "야옹~ 쓰다듬어 줘!"; wcToastUntilMs = millis() + 1600;
      queueNote(980, 45); queueNote(1280, 65); return;
    }

    if (wcLastY >= 224) {
      if (wcLastX < 82) {
        wcSnackUntilMs = millis() + 2800; wcAffinity += 2; prefs.putUInt("wc_aff", wcAffinity);
        wcSpawnHearts(3); wcToast = wcPixelMode ? "사탕 냠냠! ♥+2" : "츄르 냠냠! ♥+2";
        wcToastUntilMs = millis() + 1800; sfxHappy();
      } else if (wcLastX < 158) {
        wcPlayUntilMs = millis() + 3600; wcYarnX = 185.0f; wcYarnVx = -3.4f;
        wcAffinity++; prefs.putUInt("wc_aff", wcAffinity);
        wcToast = "털실 공 굴리기!"; wcToastUntilMs = millis() + 1800; sfxPoke();
      } else {
        if (wcPixelMode) {
          wcPixelPalIdx = (wcPixelPalIdx + 1) % 5; prefs.putUChar("wc_ppal", wcPixelPalIdx);
          wcToast = String("컬러: ") + WC_PIXEL_PALS[wcPixelPalIdx].name;
        } else {
          wcCoatIdx = (wcCoatIdx + 1) % 5; prefs.putUChar("wc_coat", wcCoatIdx);
          wcToast = String("털색: ") + WC_COATS[wcCoatIdx].name;
        }
        wcToastUntilMs = millis() + 1800; sfxClick();
      }
    }
  }
}

void wcDrawAppIcon(int cx, int cy, uint32_t col) {
  canvas.fillTriangle(cx - 10, cy - 2, cx - 8, cy - 12, cx - 2, cy - 5, col);
  canvas.fillTriangle(cx + 10, cy - 2, cx + 8, cy - 12, cx + 2, cy - 5, col);
  canvas.fillCircle(cx, cy + 2, 9, col);
  canvas.fillCircle(cx - 3, cy + 1, 1, TFT_BLACK);
  canvas.fillCircle(cx + 3, cy + 1, 1, TFT_BLACK);
}

void wcDrawPixelCatMode(uint32_t frame) {
  const WcPixelPalette& pal = WC_PIXEL_PALS[wcPixelPalIdx];
  bool purring = (millis() < wcPurrUntilMs);
  bool eating  = (millis() < wcSnackUntilMs);
  bool playing = (millis() < wcPlayUntilMs);

  canvas.fillScreen(0x04060CU);

  static const int bgX[6] = { 30, 206, 42, 198, 28, 212 };
  static const int bgY[6] = { 76, 86, 178, 162, 134, 124 };
  for (int i = 0; i < 6; i++) {
    if (((frame / 10 + i) % 3) != 0) canvas.fillRect(bgX[i], bgY[i], 3, 3, (i % 2 == 0) ? 0x1E293BU : 0x334155U);
  }

  int hopY = 0;
  if (purring)      hopY = -(int)(fabsf(sinf(frame * 0.35f)) * 12.0f);
  else if (eating)  hopY = ((frame / 6) % 2 == 0) ? -3 : 0;
  else              hopY = ((frame / 18) % 2 == 0) ? 0 : -3;

  const int S = 7, ox = 48, oy = 90 + hopY;
  auto px = [&](int gx, int gy, uint32_t c) { canvas.fillRect(ox + gx * S, oy + gy * S, S, S, c); };

  int shW = (hopY < -5) ? 74 : 92;
  canvas.fillRect(120 - shW / 2, 196, shW, 6, 0x141B2DU);

  int tailPhase = (frame / (purring ? 5 : 14)) % 3;
  if (tailPhase == 0) {
    px(2, 10, pal.mainCol); px(2, 9, pal.mainCol); px(1, 9, pal.mainCol); px(1, 8, pal.mainCol); px(2, 8, pal.mainCol);
  } else if (tailPhase == 1) {
    px(2, 10, pal.mainCol); px(1, 10, pal.mainCol); px(1, 9, pal.mainCol); px(0, 9, pal.mainCol); px(0, 8, pal.mainCol);
  } else {
    px(2, 10, pal.mainCol); px(2, 9, pal.mainCol); px(2, 8, pal.mainCol); px(1, 7, pal.mainCol); px(2, 7, pal.mainCol);
  }

  for (int r = 0; r < 15; r++) {
    for (int c = 0; c < 20; c++) {
      char ch = WC_PIXEL_CAT_BODY[r][c];
      if (ch == 'M')      px(c, r, pal.mainCol);
      else if (ch == 'S') px(c, r, pal.shadeCol);
      else if (ch == 'P') px(c, r, pal.accentCol);
    }
  }

  bool blink = ((frame % 85) > 80);
  if (purring) {
    px(10, 6, 0x111827U); px(14, 6, 0x111827U);
    canvas.fillRect(ox + 10 * S - 2, oy + 6 * S + 3, S + 4, 3, 0x111827U);
    canvas.fillRect(ox + 14 * S - 2, oy + 6 * S + 3, S + 4, 3, 0x111827U);
    px(9, 7, 0xFF7AA2U); px(15, 7, 0xFF7AA2U);
  } else if (blink) {
    canvas.fillRect(ox + 10 * S, oy + 6 * S + 4, S, 3, 0x111827U);
    canvas.fillRect(ox + 14 * S, oy + 6 * S + 4, S, 3, 0x111827U);
  } else {
    int look = playing ? (wcYarnX > 120 ? 1 : -1) : 0;
    canvas.fillRect(ox + 10 * S + look, oy + 6 * S, S, S, 0x111827U);
    canvas.fillRect(ox + 14 * S + look, oy + 6 * S, S, S, 0x111827U);
    canvas.fillRect(ox + 10 * S + look, oy + 6 * S, 3, 3, pal.glintCol);
    canvas.fillRect(ox + 14 * S + look, oy + 6 * S, 3, 3, pal.glintCol);
  }

  canvas.fillRect(ox + 12 * S + 2, oy + 7 * S - 1, 3, 3, 0x111827U);
  canvas.fillRect(ox + 12 * S - 1, oy + 7 * S + 2, 3, 2, 0x111827U);
  canvas.fillRect(ox + 12 * S + 5, oy + 7 * S + 2, 3, 2, 0x111827U);

  if (eating) {
    int lx = ox + 17 * S, ly = oy + 7 * S;
    canvas.fillRect(lx + 4, ly + 8, 3, 14, TFT_WHITE);
    canvas.fillRect(lx, ly - 2, 12, 12, 0xFB7185U);
    canvas.fillRect(lx + 3, ly + 1, 6, 6, 0xFEF08AU);
  }
  if (playing) {
    int yx = (int)wcYarnX, yy = 192;
    canvas.fillRect(yx - 7, yy - 7, 14, 14, 0xFB7185U);
    canvas.fillRect(yx - 3, yy - 3, 6, 6, 0xFECDD3U);
  }

  for (int i = 0; i < 6; i++) {
    if (wcHearts[i].life > 0.0f) {
      int hx = (int)wcHearts[i].x, hy = (int)wcHearts[i].y;
      canvas.fillRect(hx - 4, hy, 4, 4, 0xFB7185U);
      canvas.fillRect(hx + 2, hy, 4, 4, 0xFB7185U);
      canvas.fillRect(hx - 4, hy + 3, 10, 4, 0xFB7185U);
      canvas.fillRect(hx - 1, hy + 7, 4, 3, 0xFB7185U);
    }
  }

  drawStatusBar(true);

  canvas.fillRoundRect(148, 36, 72, 22, 11, 0x1E293BU);
  canvas.drawRoundRect(148, 36, 72, 22, 11, pal.mainCol);
  canvas.setFont(&lgfx::fonts::efontKR_12); canvas.setTextDatum(MC_DATUM); canvas.setTextColor(pal.mainCol);
  canvas.drawString("창가모드", 184, 47);

  char affBuf[24]; snprintf(affBuf, sizeof(affBuf), "♥ %lu", (unsigned long)wcAffinity);
  canvas.fillRoundRect(20, 36, 68, 22, 11, 0x151D2EU);
  canvas.setFont(&lgfx::fonts::efontKR_12); canvas.setTextDatum(MC_DATUM); canvas.setTextColor(0xFB7185U);
  canvas.drawString(affBuf, 54, 47);

  if (millis() < wcToastUntilMs) {
    canvas.fillRoundRect(34, 62, 172, 22, 11, 0x151D2EU);
    canvas.setFont(&lgfx::fonts::efontKR_12); canvas.setTextColor(0xFEF08AU);
    canvas.drawString(wcToast, 120, 73);
  }

  canvas.fillRoundRect(16,  228, 66, 34, 12, 0xDB2777U);
  canvas.fillRoundRect(87,  228, 66, 34, 12, 0x0284C7U);
  canvas.fillRoundRect(158, 228, 66, 34, 12, 0x4F46E5U);
  canvas.setFont(&lgfx::fonts::efontKR_12); canvas.setTextDatum(MC_DATUM); canvas.setTextColor(TFT_WHITE);
  canvas.drawString("사탕간식", 49, 245); canvas.drawString("털실놀이", 120, 245); canvas.drawString(pal.name, 191, 245);
}

void wcDrawWindowCatMode(uint32_t frame) {
  uint8_t period = wcGetScenePeriod();
  const WcCoat& coat = WC_COATS[wcCoatIdx];

  uint32_t wallCol = (period == 4) ? 0x0C101DU : (period == 3 ? 0x1F1622U : 0x1A1E2CU);
  canvas.fillScreen(wallCol);

  int wx = 24, wy = 36, ww = 192, wh = 160;
  uint32_t skyTop = 0x38BDF8U, skyBot = 0xBAE6FDU;
  if (period == 1)      { skyTop = 0x38BDF8U; skyBot = 0xFEF08AU; }
  else if (period == 2) { skyTop = 0x0284C7U; skyBot = 0x7DD3FCU; }
  else if (period == 3) { skyTop = 0x4C1D95U; skyBot = 0xFB923CU; }
  else                  { skyTop = 0x05091AU; skyBot = 0x1E293BU; }

  canvas.fillRect(wx, wy,          ww, wh / 2, skyTop);
  canvas.fillRect(wx, wy + wh / 2, ww, wh / 2, skyBot);
  if (period == 3) canvas.fillRect(wx, wy + 52, ww, 42, 0xDB2777U);

  if (period == 1) {
    canvas.fillCircle(wx + 148, wy + 52, 16, 0xFDE047U);
    canvas.fillCircle(wx + 148, wy + 52, 11, 0xFEF9C3U);
  } else if (period == 2) {
    int cx1 = wx + 25 + ((frame / 2) % 130);
    canvas.fillCircle(cx1, wy + 38, 10, TFT_WHITE);
    canvas.fillCircle(cx1 + 12, wy + 34, 13, TFT_WHITE);
    canvas.fillCircle(cx1 + 24, wy + 38, 10, TFT_WHITE);
  } else if (period == 3) {
    canvas.fillCircle(wx + 96, wy + 106, 22, 0xFACC15U);
    canvas.fillRect(wx, wy + 114, ww, 46, 0x31102FU);
  } else {
    static const int sx[8] = { 38, 64, 92, 128, 156, 184, 52, 144 };
    static const int sy[8] = { 52, 74, 48, 66,  54,  82,  92, 98 };
    for (int i = 0; i < 8; i++) canvas.fillRect(sx[i], sy[i], 2, 2, ((frame / 8 + i) % 3 == 0) ? 0xFEF08AU : 0x94A3B8U);
    canvas.fillCircle(wx + 150, wy + 44, 14, 0xFEF08AU);
    canvas.fillCircle(wx + 156, wy + 40, 12, skyTop);
    int sp = frame % 120;
    if (sp < 18) {
      int mx = wx + 24 + sp * 6, my = wy + 18 + sp * 3;
      canvas.drawLine(mx, my, mx - 14, my - 7, 0xFEF9C3U);
      canvas.fillCircle(mx, my, 2, TFT_WHITE);
    }
  }

  if (lwWeatherReady) {
    bool isRain = (lwWeatherCode >= 51 && lwWeatherCode <= 67) || (lwWeatherCode >= 80 && lwWeatherCode <= 82) || lwWeatherCode >= 95;
    bool isSnow = (lwWeatherCode >= 71 && lwWeatherCode <= 77) || (lwWeatherCode >= 85 && lwWeatherCode <= 86);
    if (isRain) {
      for (int i = 0; i < 12; i++) {
        int rx = wx + 10 + (i * 17) % (ww - 16), ry = wy + ((frame * 5 + i * 29) % (wh - 12));
        canvas.drawLine(rx, ry, rx - 3, ry + 8, 0xBAE6FDU);
      }
    } else if (isSnow) {
      for (int i = 0; i < 12; i++) {
        int rx = wx + 10 + (i * 19 + (int)(sinf(frame * 0.08f + i) * 5)) % (ww - 16), ry = wy + ((frame * 2 + i * 23) % (wh - 8));
        canvas.fillCircle(rx, ry, 2, TFT_WHITE);
      }
    }
  }

  canvas.drawFastVLine(wx + ww / 2, wy, wh, 0x451A03U);
  canvas.drawFastVLine(wx + ww / 2 + 1, wy, wh, 0x78350FU);
  canvas.drawFastHLine(wx, wy + wh / 2, ww, 0x451A03U);
  canvas.drawFastHLine(wx, wy + wh / 2 + 1, ww, 0x78350FU);
  canvas.drawRoundRect(wx - 2, wy - 2, ww + 4, wh + 4, 6, 0x78350FU);
  canvas.fillRoundRect(12, 194, 216, 22, 6, 0x78350FU);
  canvas.fillRect(14, 194, 212, 5, 0x92400EU);

  canvas.fillRect(28, 178, 16, 16, 0xC2410CU);
  canvas.fillCircle(36, 173, 7, 0x22C55EU);
  canvas.fillCircle(30, 175, 5, 0x16A34AU);
  canvas.fillCircle(42, 175, 5, 0x4ADE80U);

  bool purring = (millis() < wcPurrUntilMs);
  bool eating  = (millis() < wcSnackUntilMs);
  bool playing = (millis() < wcPlayUntilMs);
  int breathe  = (int)(sinf(frame * 0.09f) * 2.0f);
  int cx = 122, cy = 170 + (period == 4 ? 4 : 0);

  int tailSwing = (int)(sinf(frame * (purring ? 0.24f : 0.09f)) * 12.0f);
  canvas.drawLine(cx + 26, cy + 16, cx + 44 + tailSwing / 2, cy + 8 - abs(tailSwing) / 2, coat.body);
  canvas.drawLine(cx + 26, cy + 17, cx + 44 + tailSwing / 2, cy + 9 - abs(tailSwing) / 2, coat.body);
  canvas.fillCircle(cx + 44 + tailSwing / 2, cy + 9 - abs(tailSwing) / 2, 4, coat.stripe);

  int bodyH = (period == 1) ? 30 : 26;
  canvas.fillRoundRect(cx - 32, cy - 4 + breathe, 64, bodyH, 13, coat.body);
  canvas.fillRoundRect(cx - 10, cy - 3 + breathe, 8, 12, 3, coat.stripe);
  canvas.fillRoundRect(cx + 4,  cy - 3 + breathe, 8, 14, 3, coat.stripe);
  canvas.fillEllipse(cx - 8, cy + 16, 14, 7, coat.belly);
  canvas.fillRoundRect(cx - 26, cy + 16, 15, 9, 4, coat.belly);
  canvas.fillRoundRect(cx - 6,  cy + 16, 15, 9, 4, coat.belly);

  int hx = cx - 18, hy = cy - 16 + breathe + (eating ? 4 : 0);
  canvas.fillTriangle(hx - 18, hy - 4, hx - 16, hy - 25, hx - 4, hy - 14, coat.body);
  canvas.fillTriangle(hx + 18, hy - 4, hx + 16, hy - 25, hx + 4, hy - 14, coat.body);
  canvas.fillTriangle(hx - 14, hy - 7, hx - 14, hy - 19, hx - 7, hy - 13, coat.earIn);
  canvas.fillTriangle(hx + 14, hy - 7, hx + 14, hy - 19, hx + 7, hy - 13, coat.earIn);
  canvas.fillEllipse(hx, hy, 22, 18, coat.body);
  if (wcCoatIdx == 1 || wcCoatIdx == 4) canvas.fillEllipse(hx, hy + 6, 14, 9, coat.belly);
  canvas.fillRect(hx - 2, hy - 15, 4, 6, coat.stripe);

  bool blink = ((frame % 95) > 90);
  if (purring || eating) {
    canvas.drawArc(hx - 8, hy + 1, 6, 4, 200, 340, 0x111827U);
    canvas.drawArc(hx + 8, hy + 1, 6, 4, 200, 340, 0x111827U);
    canvas.fillEllipse(hx - 14, hy + 5, 4, 2, 0xFB7185U);
    canvas.fillEllipse(hx + 14, hy + 5, 4, 2, 0xFB7185U);
  } else if (period == 4 || blink) {
    canvas.drawFastHLine(hx - 12, hy, 8, 0x111827U);
    canvas.drawFastHLine(hx + 4,  hy, 8, 0x111827U);
    if (period == 4 && (frame / 20) % 2 == 0) {
      canvas.setFont(&lgfx::fonts::Font0); canvas.setTextDatum(MC_DATUM); canvas.setTextColor(0x93C5FDU);
      canvas.drawString("zZ", hx + 26, hy - 18 - (frame % 12) / 2);
    }
  } else {
    int lookDx = playing ? (wcYarnX > hx ? 2 : -2) : 0;
    canvas.fillCircle(hx - 8, hy - 1, 4, 0x111827U);
    canvas.fillCircle(hx + 8, hy - 1, 4, 0x111827U);
    canvas.fillCircle(hx - 9 + lookDx, hy - 2, 1, TFT_WHITE);
    canvas.fillCircle(hx + 7 + lookDx, hy - 2, 1, TFT_WHITE);
  }

  canvas.fillTriangle(hx - 2, hy + 3, hx + 2, hy + 3, hx, hy + 6, 0xFB7185U);
  canvas.drawLine(hx, hy + 6, hx - 3, hy + 8, 0x111827U);
  canvas.drawLine(hx, hy + 6, hx + 3, hy + 8, 0x111827U);
  canvas.drawLine(hx - 15, hy + 4, hx - 26, hy + 2, 0x94A3B8U);
  canvas.drawLine(hx + 15, hy + 4, hx + 26, hy + 2, 0x94A3B8U);

  if (eating) {
    canvas.fillRoundRect(hx - 8, hy + 16, 16, 7, 3, 0x38BDF8U);
    canvas.fillTriangle(hx + 8, hy + 19, hx + 14, hy + 15, hx + 14, hy + 23, 0x38BDF8U);
  }
  if (playing) {
    canvas.fillCircle((int)wcYarnX, (int)wcYarnY, 9, 0xFB7185U);
    canvas.drawArc((int)wcYarnX, (int)wcYarnY, 7, 6, (frame * 12) % 360, (frame * 12 + 120) % 360, 0xFECDD3U);
  }

  for (int i = 0; i < 6; i++) {
    if (wcHearts[i].life > 0.0f) {
      int px = (int)wcHearts[i].x, py = (int)wcHearts[i].y;
      canvas.fillCircle(px - 3, py, 3, 0xFB7185U);
      canvas.fillCircle(px + 3, py, 3, 0xFB7185U);
      canvas.fillTriangle(px - 6, py + 1, px + 6, py + 1, px, py + 7, 0xFB7185U);
    }
  }

  drawStatusBar(true);

  canvas.fillRoundRect(148, 36, 72, 22, 11, 0x0F172AU);
  canvas.drawRoundRect(148, 36, 72, 22, 11, 0x5EF9F2U);
  canvas.setFont(&lgfx::fonts::efontKR_12); canvas.setTextDatum(MC_DATUM); canvas.setTextColor(0x5EF9F2U);
  canvas.drawString("도트모드", 184, 47);

  if (millis() < wcToastUntilMs) {
    canvas.fillRoundRect(34, 64, 172, 22, 11, 0x0F172AU);
    canvas.setFont(&lgfx::fonts::efontKR_12); canvas.setTextColor(0xFEF08AU);
    canvas.drawString(wcToast, 120, 75);
  }

  canvas.fillRoundRect(16,  228, 66, 34, 12, 0xEA580CU);
  canvas.fillRoundRect(87,  228, 66, 34, 12, 0xDB2777U);
  canvas.fillRoundRect(158, 228, 66, 34, 12, 0x4F46E5U);
  canvas.setFont(&lgfx::fonts::efontKR_12); canvas.setTextDatum(MC_DATUM); canvas.setTextColor(TFT_WHITE);
  canvas.drawString("츄르간식", 49, 245); canvas.drawString("털실놀이", 120, 245); canvas.drawString(coat.name, 191, 245);
}

void wcDrawScreen(uint32_t frame) {
  if (wcPixelMode) wcDrawPixelCatMode(frame);
  else wcDrawWindowCatMode(frame);
}
