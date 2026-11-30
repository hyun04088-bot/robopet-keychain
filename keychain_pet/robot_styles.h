#pragma once
// ============================================================
// RoboPet 5단계 모듈: 로봇 눈 디자인 8종 + 즉석 컬러 변경
// 위치: keychain_pet/robot_styles.h
// ============================================================

static const uint8_t RS_STYLE_COUNT = 8;
static const char* RS_STYLE_NAMES[RS_STYLE_COUNT] = {
  "클래식", "사이버LED", "고양이눈", "순정만화",
  "8비트도트", "하트뿅뿅", "별빛눈", "시크바이저"
};

static uint8_t rsStyleIdx = 0;
static unsigned long rsToastUntilMs = 0;
static String rsToast = "";

void rsInit() {
  rsStyleIdx = prefs.getUChar("eye_sty", 0) % RS_STYLE_COUNT;
}

bool rsHandlePetTap(int tx, int ty) {
  if (ty >= 232 && ty <= 274) {
    if (tx < 152) {
      rsStyleIdx = (rsStyleIdx + 1) % RS_STYLE_COUNT;
      prefs.putUChar("eye_sty", rsStyleIdx);
      rsToast = String("눈 디자인: ") + RS_STYLE_NAMES[rsStyleIdx];
      rsToastUntilMs = millis() + 1800;
      sfxClick();
      return true;
    } else {
      eyeColorIdx = (eyeColorIdx + 1) % 6;
      prefs.putUChar("color", eyeColorIdx);
      rsToast = "눈 색상 변경!";
      rsToastUntilMs = millis() + 1400;
      sfxClick();
      return true;
    }
  }
  return false;
}

static void rsDrawSparkleStar(int cx, int cy, int r, uint32_t col) {
  int ir = max(3, r / 3);
  canvas.fillTriangle(cx, cy - r, cx - ir, cy, cx + ir, cy, col);
  canvas.fillTriangle(cx, cy + r, cx - ir, cy, cx + ir, cy, col);
  canvas.fillTriangle(cx - r, cy, cx, cy - ir, cx, cy + ir, col);
  canvas.fillTriangle(cx + r, cy, cx, cy - ir, cx, cy + ir, col);
}

static void rsDrawHeartEye(int cx, int cy, int sz, uint32_t col) {
  int r = max(4, sz / 2);
  canvas.fillCircle(cx - r / 2 - 2, cy - r / 3, r / 2 + 2, col);
  canvas.fillCircle(cx + r / 2 + 2, cy - r / 3, r / 2 + 2, col);
  canvas.fillTriangle(cx - r - 2, cy - 1, cx + r + 2, cy - 1, cx, cy + r + 3, col);
}

void rsDrawPetScreen(uint32_t frame) {
  int cx = 120 + (int)eyeX;
  int cy = 128 + (int)eyeY;
  int gap = 50;
  uint32_t col = EYE_COLORS[eyeColorIdx];

  if (currentMood == MOOD_HAPPY) {
    if (rsStyleIdx == 4) {
      for (int s = -1; s <= 1; s += 2) {
        int ex = cx + s * gap;
        canvas.fillRect(ex - 18, cy + 2, 12, 8, col);
        canvas.fillRect(ex - 6,  cy - 8, 12, 8, col);
        canvas.fillRect(ex + 6,  cy + 2, 12, 8, col);
      }
      canvas.fillRect(cx - 12, cy + 26, 24, 6, col);
      canvas.fillRect(cx - 72, cy + 16, 16, 8, 0xFB7185U);
      canvas.fillRect(cx + 56, cy + 16, 16, 8, 0xFB7185U);
    } else if (rsStyleIdx == 5) {
      int pulse = (int)(sinf(frame * 0.3f) * 3);
      rsDrawHeartEye(cx - gap, cy, 28 + pulse, 0xFB7185U);
      rsDrawHeartEye(cx + gap, cy, 28 + pulse, 0xFB7185U);
      canvas.fillArc(cx, cy + 28, 14, 9, 25, 155, col);
    } else {
      canvas.fillArc(cx - gap, cy + 8, 26, 17, 200, 340, col);
      canvas.fillArc(cx + gap, cy + 8, 26, 17, 200, 340, col);
      canvas.fillArc(cx, cy + 26, 14, 9, 25, 155, col);
      canvas.fillEllipse(cx - 70, cy + 20, 11, 6, 0xFB7185U);
      canvas.fillEllipse(cx + 70, cy + 20, 11, 6, 0xFB7185U);
    }
  } else if (currentMood == MOOD_DIZZY) {
    float spin = frame * 0.25f;
    for (int side = -1; side <= 1; side += 2) {
      int ex = cx + side * gap;
      canvas.drawCircle(ex, cy, 23, col);
      canvas.drawCircle(ex, cy, 13, col);
      canvas.fillCircle(ex + (int)(cosf(spin * side) * 7), cy + (int)(sinf(spin * side) * 7), 5, col);
    }
    canvas.drawRoundRect(cx - 14, cy + 34, 28, 8, 4, col);
  } else if (currentMood == MOOD_GRUMPY) {
    if (rsStyleIdx == 7) {
      canvas.fillRoundRect(cx - 82, cy - 14, 164, 28, 12, 0xEF4444U);
      canvas.fillTriangle(cx - 86, cy - 22, cx + 86, cy - 22, cx, cy - 2, TFT_BLACK);
    } else {
      canvas.fillRoundRect(cx - gap - 24, cy - 18, 48, 40, 11, col);
      canvas.fillRoundRect(cx + gap - 24, cy - 18, 48, 40, 11, col);
      canvas.fillTriangle(cx - gap - 28, cy - 22, cx - gap + 28, cy - 22, cx - gap + 28, cy + 4, TFT_BLACK);
      canvas.fillTriangle(cx + gap - 28, cy - 22, cx + gap + 28, cy - 22, cx + gap - 28, cy + 4, TFT_BLACK);
      canvas.fillArc(cx, cy + 46, 13, 9, 205, 335, col);
    }
  } else {
    bool surp = (currentMood == MOOD_SURPRISED);
    float openRatio = surp ? 1.15f : max(0.08f, 1.0f - blinkAmt);

    switch (rsStyleIdx) {
      case 0: {
        int ew = surp ? 50 : 48, eh = max(5, (int)(48 * openRatio));
        canvas.fillRoundRect(cx - gap - ew / 2, cy - eh / 2, ew, eh, surp ? 22 : 14, col);
        canvas.fillRoundRect(cx + gap - ew / 2, cy - eh / 2, ew, eh, surp ? 22 : 14, col);
        if (eh > 22) {
          canvas.fillCircle(cx - gap - 10, cy - eh / 2 + 12, 5, TFT_WHITE);
          canvas.fillCircle(cx + gap - 10, cy - eh / 2 + 12, 5, TFT_WHITE);
        }
        if (surp) canvas.drawCircle(cx, cy + 36, 8, col);
        else canvas.fillArc(cx, cy + 25, 13, 9, 25, 155, col);
        break;
      }
      case 1: {
        int ew = 54, eh = max(6, (int)(44 * openRatio));
        canvas.fillRoundRect(cx - gap - ew / 2, cy - eh / 2, ew, eh, 12, col);
        canvas.fillRoundRect(cx + gap - ew / 2, cy - eh / 2, ew, eh, 12, col);
        for (int y = cy - eh / 2; y <= cy + eh / 2; y += 5) {
          canvas.drawFastHLine(cx - gap - ew / 2, y, ew, TFT_BLACK);
          canvas.drawFastHLine(cx + gap - ew / 2, y, ew, TFT_BLACK);
        }
        int mw = surp ? 16 : 26;
        canvas.fillRoundRect(cx - mw / 2, cy + 32, mw, surp ? 12 : 5, 3, col);
        break;
      }
      case 2: {
        int eh = max(5, (int)(46 * openRatio));
        canvas.fillEllipse(cx - gap, cy, 24, eh / 2, col);
        canvas.fillEllipse(cx + gap, cy, 24, eh / 2, col);
        if (eh > 20) {
          int pw = surp ? 10 : 6;
          canvas.fillEllipse(cx - gap, cy, pw, eh / 2 - 5, TFT_BLACK);
          canvas.fillEllipse(cx + gap, cy, pw, eh / 2 - 5, TFT_BLACK);
          canvas.fillCircle(cx - gap - 4, cy - 8, 3, TFT_WHITE);
          canvas.fillCircle(cx + gap - 4, cy - 8, 3, TFT_WHITE);
        }
        canvas.drawArc(cx - 7, cy + 28, 8, 6, 15, 170, col);
        canvas.drawArc(cx + 7, cy + 28, 8, 6, 10, 165, col);
        canvas.drawLine(cx - 74, cy + 16, cx - 96, cy + 12, col);
        canvas.drawLine(cx - 74, cy + 24, cx - 96, cy + 28, col);
        canvas.drawLine(cx + 74, cy + 16, cx + 96, cy + 12, col);
        canvas.drawLine(cx + 74, cy + 24, cx + 96, cy + 28, col);
        break;
      }
      case 3: {
        int r = max(4, (int)(26 * openRatio));
        if (r > 10) {
          for (int s = -1; s <= 1; s += 2) {
            int ex = cx + s * gap;
            canvas.fillCircle(ex, cy, r, col);
            canvas.fillCircle(ex, cy + 3, r - 6, 0x090D18U);
            canvas.fillCircle(ex, cy + 5, r - 11, col);
            canvas.fillCircle(ex - 7, cy - 7, 6, TFT_WHITE);
            canvas.fillCircle(ex + 6, cy + 6, 3, TFT_WHITE);
            canvas.drawLine(ex + s * 18, cy - 16, ex + s * 28, cy - 22, col);
            canvas.drawLine(ex + s * 21, cy - 10, ex + s * 30, cy - 13, col);
          }
        } else {
          canvas.fillRoundRect(cx - gap - 22, cy - 3, 44, 6, 3, col);
          canvas.fillRoundRect(cx + gap - 22, cy - 3, 44, 6, 3, col);
        }
        canvas.fillEllipse(cx - 72, cy + 22, 10, 5, 0xFB7185U);
        canvas.fillEllipse(cx + 72, cy + 22, 10, 5, 0xFB7185U);
        canvas.fillArc(cx, cy + 28, 10, 7, 25, 155, col);
        break;
      }
      case 4: {
        int eh = max(6, ((int)(42 * openRatio) / 6) * 6);
        int ew = 42;
        for (int s = -1; s <= 1; s += 2) {
          int ex = cx + s * gap;
          canvas.fillRect(ex - ew / 2, cy - eh / 2, ew, eh, col);
          canvas.fillRect(ex - ew / 2, cy - eh / 2, 6, 6, TFT_BLACK);
          canvas.fillRect(ex + ew / 2 - 6, cy - eh / 2, 6, 6, TFT_BLACK);
          canvas.fillRect(ex - ew / 2, cy + eh / 2 - 6, 6, 6, TFT_BLACK);
          canvas.fillRect(ex + ew / 2 - 6, cy + eh / 2 - 6, 6, 6, TFT_BLACK);
          if (eh >= 24) canvas.fillRect(ex - 12, cy - eh / 2 + 6, 8, 8, TFT_WHITE);
        }
        canvas.fillRect(cx - 76, cy + 22, 14, 6, 0xFB7185U);
        canvas.fillRect(cx + 62, cy + 22, 14, 6, 0xFB7185U);
        canvas.fillRect(cx - 12, cy + 28, 24, 6, col);
        canvas.fillRect(cx - 18, cy + 22, 6, 6, col);
        canvas.fillRect(cx + 12, cy + 22, 6, 6, col);
        break;
      }
      case 5: {
        int hsz = max(6, (int)((surp ? 28 : 24) * openRatio));
        if (hsz > 10) {
          rsDrawHeartEye(cx - gap, cy, hsz, col);
          rsDrawHeartEye(cx + gap, cy, hsz, col);
          canvas.fillCircle(cx - gap - 9, cy - 6, 3, TFT_WHITE);
          canvas.fillCircle(cx + gap - 9, cy - 6, 3, TFT_WHITE);
        } else {
          canvas.fillRoundRect(cx - gap - 20, cy - 3, 40, 6, 3, col);
          canvas.fillRoundRect(cx + gap - 20, cy - 3, 40, 6, 3, col);
        }
        canvas.fillArc(cx, cy + 28, 12, 8, 25, 155, col);
        break;
      }
      case 6: {
        int sr = max(6, (int)((surp ? 30 : 26) * openRatio));
        if (sr > 10) {
          rsDrawSparkleStar(cx - gap, cy, sr, col);
          rsDrawSparkleStar(cx + gap, cy, sr, col);
          canvas.fillCircle(cx - gap, cy, 5, TFT_WHITE);
          canvas.fillCircle(cx + gap, cy, 5, TFT_WHITE);
          if ((frame / 8) % 2 == 0) {
            rsDrawSparkleStar(cx - gap - 24, cy - 22, 6, 0xFEF08AU);
            rsDrawSparkleStar(cx + gap + 24, cy - 20, 6, 0xFEF08AU);
          }
        } else {
          canvas.fillRoundRect(cx - gap - 22, cy - 3, 44, 6, 3, col);
          canvas.fillRoundRect(cx + gap - 22, cy - 3, 44, 6, 3, col);
        }
        canvas.fillArc(cx, cy + 28, 12, 8, 25, 155, col);
        break;
      }
      case 7: {
        int vh = max(6, (int)((surp ? 34 : 24) * openRatio));
        canvas.fillRoundRect(cx - 82, cy - vh / 2, 164, vh, 12, 0x151D2EU);
        canvas.drawRoundRect(cx - 82, cy - vh / 2, 164, vh, 12, col);
        int scanX = cx + (int)(sinf(frame * 0.08f) * 52.0f);
        canvas.fillRoundRect(scanX - 24, cy - vh / 2 + 4, 48, max(2, vh - 8), 6, col);
        canvas.fillRoundRect(scanX - 10, cy - vh / 2 + 6, 20, max(2, vh - 12), 4, TFT_WHITE);
        break;
      }
    }
  }

  for (int i = 0; i < 8; i++) {
    if (particles[i].life > 0) {
      int px = (int)particles[i].x, py = (int)particles[i].y;
      canvas.fillCircle(px - 3, py, 4, 0xFB7185U);
      canvas.fillCircle(px + 3, py, 4, 0xFB7185U);
      canvas.fillTriangle(px - 7, py + 1, px + 7, py + 1, px, py + 9, 0xFB7185U);
    }
  }

  if (millis() < rsToastUntilMs) {
    canvas.fillRoundRect(42, 40, 156, 24, 12, 0x151D2EU);
    canvas.setFont(&lgfx::fonts::efontKR_12); canvas.setTextDatum(MC_DATUM); canvas.setTextColor(0xFEF08AU);
    canvas.drawString(rsToast, 120, 52);
  }

  canvas.fillRoundRect(24, 238, 126, 26, 13, 0x111827U);
  canvas.drawRoundRect(24, 238, 126, 26, 13, 0x26334DU);
  canvas.setFont(&lgfx::fonts::efontKR_12); canvas.setTextDatum(MC_DATUM); canvas.setTextColor(0xCBD5E1U);
  String lbl = String("눈: ") + RS_STYLE_NAMES[rsStyleIdx];
  canvas.drawString(lbl, 87, 251);

  canvas.fillRoundRect(156, 238, 60, 26, 13, 0x111827U);
  canvas.drawRoundRect(156, 238, 60, 26, 13, col);
  canvas.fillCircle(173, 251, 6, col);
  canvas.setTextColor(0xE2E8F0U);
  canvas.drawString("색상", 198, 251);
}
