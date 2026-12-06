#pragma once
// ============================================================
// DUO RING 9단계 모듈: 커플 매직 4대 기능 (couple_magic.h)
//   1) 커스텀 PixelFX 부팅 로고 4종 (M:BOOT,0..3[,이니셜] / M:BOOT_TEST)
//   2) 커플 근접 만남 자동 감지 팝업 & 누적 카운터 (CM:MEET,횟수[,장소])
//   3) 데이트·영화 취향 매칭 스와이프 폭죽 팝업 (CM:MATCH,제목)
//   4) 상황 맞춤형 스마트 무드 자동 대기화면 (M:MOOD,0|1)
// 위치: keychain_pet/couple_magic.h
// ============================================================

// ------------------------------------------------------------
// 1. 커스텀 부팅 로고 설정
//    0: 네온 하트 폭발, 1: 사이버 스캔, 2: 도트 냥이 인사, 3: 커플 이니셜
// ------------------------------------------------------------
static uint8_t cmBootLogoIdx  = 0;
static String  cmCoupleInit   = "D ♥ R";
static bool    cmPendingBootPreview = false;

// ------------------------------------------------------------
// 2. 커플 만남 감지 & 취향 매칭 전체화면 축하 오버레이
// ------------------------------------------------------------
// overlayType: 0=없음, 1=커플 근접 만남("우리 만났다!"), 2=취향 매칭("MATCH!")
static uint8_t       cmOverlayType    = 0;
static String        cmOverlayTitle   = "";
static String        cmOverlaySub     = "";
static unsigned long cmOverlayUntilMs = 0;
static uint32_t      cmMeetCount      = 0;

// ------------------------------------------------------------
// 3. 상황 맞춤형 스마트 무드 대기화면 자동 전환
// ------------------------------------------------------------
static bool          cmSmartMoodOn      = true;
static uint8_t       cmSavedEyeStyle    = 0;
static bool          cmHeartEyeActive   = false;
static unsigned long cmHeartEyeUntilMs  = 0;
static uint8_t       cmLastAppliedMood  = 0; // 0:미적용, 1:맑음/낮, 2:비/눈, 3:심야
static unsigned long cmNextMoodCheckMs  = 0;

static bool cmTouching = false;

// ============================================================
// 초기화
// ============================================================
void cmInit() {
  cmBootLogoIdx = prefs.getUChar("cm_boot", 0) % 4;
  cmCoupleInit  = prefs.getString("cm_init", "D ♥ R");
  cmMeetCount   = prefs.getUInt("cm_meet", 0);
  cmSmartMoodOn = prefs.getBool("cm_mood", true);
  cmNextMoodCheckMs = millis() + 8000UL;
}

// ============================================================
// 1) 커스텀 PixelFX 부팅 애니메이션 재생 (약 1.3초)
// ============================================================
void cmPlayBootAnimation() {
  pfxClear();
  tft.setBrightness(BRIGHT_ACTIVE);

  const int totalFrames = 34;
  for (int f = 0; f < totalFrames; f++) {
    canvas.fillScreen(0x05070EU);

    if (cmBootLogoIdx == 0) {
      // 0: 네온 하트 폭발
      if (f == 4)  pfxPixelHeartBurst(120, 126);
      if (f == 12) pfxMagicBurst(120, 126, 0xFB7185U);
      int r = min(22, f * 2);
      canvas.fillCircle(108, 118, r / 2 + 4, 0xFB7185U);
      canvas.fillCircle(132, 118, r / 2 + 4, 0xFB7185U);
      canvas.fillTriangle(96, 122, 144, 122, 120, 148, 0xFB7185U);
      canvas.setFont(&lgfx::fonts::Font4);
      canvas.setTextDatum(MC_DATUM);
      canvas.setTextColor(TFT_WHITE);
      canvas.drawString("DUO RING", 120, 192);
    } else if (cmBootLogoIdx == 1) {
      // 1: 사이버 스캔 & 번개
      if (f == 8)  pfxLightning(28, 86, 212, 86, 0x22E8FFU);
      if (f == 18) pfxSpark(120, 140, 0x38BDF8U);
      int scanY = 56 + ((f * 6) % 168);
      canvas.drawFastHLine(24, scanY, 192, 0x22E8FFU);
      canvas.drawRoundRect(34, 96, 172, 74, 16, 0x38BDF8U);
      canvas.setFont(&lgfx::fonts::Font4);
      canvas.setTextDatum(MC_DATUM);
      canvas.setTextColor(0x22E8FFU);
      canvas.drawString("DUO RING", 120, 126);
      canvas.setFont(&lgfx::fonts::Font0);
      canvas.setTextColor(0x94A3B8U);
      canvas.drawString("SYSTEM ONLINE", 120, 152);
    } else if (cmBootLogoIdx == 2) {
      // 2: 파스텔 도트 냥이 인사
      if (f == 10) pfxPixelHeartBurst(120, 96);
      int hop = (int)(fabsf(sinf(f * 0.25f)) * 10.0f);
      int cy = 132 - hop;
      canvas.fillTriangle(86, cy - 18, 92, cy - 42, 108, cy - 22, 0x5EF9F2U);
      canvas.fillTriangle(154, cy - 18, 148, cy - 42, 132, cy - 22, 0xFFB088U);
      canvas.fillRoundRect(82, cy - 22, 76, 54, 16, 0x5EF9F2U);
      canvas.fillRect(102, cy - 4, 8, 8, 0x111827U);
      canvas.fillRect(130, cy - 4, 8, 8, 0x111827U);
      canvas.fillRect(102, cy - 4, 3, 3, 0xFFF3B0U);
      canvas.fillRect(130, cy - 4, 3, 3, 0xFFF3B0U);
      canvas.setFont(&lgfx::fonts::efontKR_16);
      canvas.setTextDatum(MC_DATUM);
      canvas.setTextColor(0x5EF9F2U);
      canvas.drawString("안녕! 오늘도 좋은 하루", 120, 204);
    } else {
      // 3: 커플 이니셜 황금 마법진
      if (f == 6)  pfxMagicBurst(120, 132, 0xFACC15U);
      if (f == 16) pfxPixelHeartBurst(120, 132);
      canvas.drawCircle(120, 132, 58, 0xFACC15U);
      canvas.drawCircle(120, 132, 50, 0xFB7185U);
      canvas.setFont(&lgfx::fonts::efontKR_24);
      canvas.setTextDatum(MC_DATUM);
      canvas.setTextColor(TFT_WHITE);
      canvas.drawString(cmCoupleInit, 120, 132);
      canvas.setFont(&lgfx::fonts::Font0);
      canvas.setTextColor(0xFACC15U);
      canvas.drawString("COUPLE KEYRING", 120, 214);
    }

    pfxUpdate();
    pfxDraw();
    canvas.pushSprite(0, 0);
    delay(32);
  }
  pfxClear();
}

// ============================================================
// 2) 연인 하트 수신 시 스마트 무드 연동 (10분간 하트 뿅뿅 눈)
// ============================================================
void cmOnHeartReceived() {
  if (!cmSmartMoodOn) return;
  if (!cmHeartEyeActive) {
    cmSavedEyeStyle = rsStyleIdx;
  }
  rsStyleIdx = 5; // 5: 하트 뿅뿅 눈
  cmHeartEyeActive = true;
  cmHeartEyeUntilMs = millis() + 600000UL; // 10분 유지
}

// ============================================================
// 3) BLE 수신 명령 처리
//    - M:BOOT,0..3[,이니셜]
//    - M:BOOT_TEST
//    - M:MOOD,0|1
//    - CM:MEET,횟수[,장소]
//    - CM:MATCH,항목명
// ============================================================
bool cmProcessBle(const char* cmd) {
  if (!cmd || !cmd[0]) return false;

  if (strncmp(cmd, "M:BOOT_TEST", 11) == 0) {
    cmPendingBootPreview = true;
    markActivity();
    return true;
  }

  if (strncmp(cmd, "M:BOOT,", 7) == 0) {
    String s(cmd + 7);
    int c1 = s.indexOf(',');
    int idx = (c1 > 0) ? (int)s.substring(0, c1).toInt() : (int)s.toInt();
    cmBootLogoIdx = (uint8_t)constrain(idx, 0, 3);
    prefs.putUChar("cm_boot", cmBootLogoIdx);
    if (c1 > 0 && c1 + 1 < (int)s.length()) {
      String ini = s.substring(c1 + 1);
      ini.trim();
      if (ini.length() > 0) {
        if (ini.length() > 14) ini = ini.substring(0, 14);
        cmCoupleInit = ini;
        prefs.putString("cm_init", cmCoupleInit);
      }
    }
    cmPendingBootPreview = true;
    markActivity();
    sfxHappy();
    return true;
  }

  if (strncmp(cmd, "M:MOOD,", 7) == 0) {
    cmSmartMoodOn = (cmd[7] == '1');
    prefs.putBool("cm_mood", cmSmartMoodOn);
    cmLastAppliedMood = 0;
    if (!cmSmartMoodOn && cmHeartEyeActive) {
      rsStyleIdx = cmSavedEyeStyle;
      cmHeartEyeActive = false;
    }
    sfxClick();
    return true;
  }

  // 🤝 커플 근접 만남 감지 팝업: CM:MEET,횟수[,장소]
  if (strncmp(cmd, "CM:MEET,", 8) == 0) {
    String s(cmd + 8);
    int c1 = s.indexOf(',');
    uint32_t cnt = (c1 > 0) ? (uint32_t)s.substring(0, c1).toInt() : (uint32_t)s.toInt();
    if (cnt > 0) {
      cmMeetCount = cnt;
      prefs.putUInt("cm_meet", cmMeetCount);
    } else {
      cmMeetCount++;
      prefs.putUInt("cm_meet", cmMeetCount);
    }
    String place = (c1 > 0 && c1 + 1 < (int)s.length()) ? s.substring(c1 + 1) : "오늘도 행복한 데이트!";
    place.trim();
    cmOverlayType    = 1;
    cmOverlayTitle   = "우리 만났다! #" + String(cmMeetCount);
    cmOverlaySub     = place;
    cmOverlayUntilMs = millis() + 8500UL;
    markActivity();
    pfxPixelHeartBurst(120, 120);
    pfxMagicBurst(120, 120, 0xFB7185U);
    sfxCoupleAlert();
    return true;
  }

  // 🎬 데이트 · 영화 취향 매칭 폭죽: CM:MATCH,제목
  if (strncmp(cmd, "CM:MATCH,", 9) == 0) {
    String title(cmd + 9);
    title.trim();
    if (title.length() == 0) title = "오늘의 데이트 확정!";
    cmOverlayType    = 2;
    cmOverlayTitle   = "MATCH! 취향 일치";
    cmOverlaySub     = title;
    cmOverlayUntilMs = millis() + 9000UL;
    markActivity();
    pfxMagicBurst(120, 118, 0xFACC15U);
    pfxLightning(40, 62, 200, 62, 0x38BDF8U);
    sfxCoupleAlert();
    return true;
  }

  return false;
}

// ============================================================
// 4) 업데이트 루프 (부팅 프리뷰 · 스마트 무드 자동 전환 · 하트 눈 복원)
// ============================================================
void cmUpdate() {
  // 앱에서 부팅 로고 미리보기 요청 시 즉시 실행
  if (cmPendingBootPreview) {
    cmPendingBootPreview = false;
    cmPlayBootAnimation();
    return;
  }

  // 10분 하트 눈 유지 후 원래 눈 스타일로 복원
  if (cmHeartEyeActive && millis() >= cmHeartEyeUntilMs) {
    cmHeartEyeActive = false;
    rsStyleIdx = cmSavedEyeStyle;
  }

  // 축하 오버레이 재생 중 PixelFX 파티클 업데이트
  if (cmOverlayType > 0 && millis() < cmOverlayUntilMs) {
    pfxUpdate();
  } else if (cmOverlayType > 0) {
    cmOverlayType = 0;
  }

  // 상황 맞춤형 스마트 무드 자동 전환 (대기화면 MODE_PET / MODE_FEED 일 때만 동작)
  if (!cmSmartMoodOn || millis() < cmNextMoodCheckMs) return;
  cmNextMoodCheckMs = millis() + 30000UL; // 30초마다 부드럽게 체크

  if (appMode != MODE_PET && appMode != MODE_FEED) return;
  if (cmHeartEyeActive) return;

  bool isRainOrSnow = lwWeatherReady &&
                      ((lwWeatherCode >= 51 && lwWeatherCode <= 86) || lwWeatherCode >= 95);
  struct tm t;
  bool hasTm = getNowTm(t);
  bool isLateNight = hasTm && (t.tm_hour >= 22 || t.tm_hour < 5);

  uint8_t wantMood = isRainOrSnow ? 2 : (isLateNight ? 3 : 1);
  if (wantMood == cmLastAppliedMood) return;
  cmLastAppliedMood = wantMood;

  if (wantMood == 2) {
    // 비/눈 → 필름 야경 빗방울 셰이더
    fdSceneIdx = 1;
    appMode = MODE_FEED;
  } else if (wantMood == 3) {
    // 심야 22시~05시 → 드림 노을 · EXIT 셰이더
    fdSceneIdx = 3;
    appMode = MODE_FEED;
  } else if (appMode == MODE_FEED && fdSceneIdx != 4) {
    // 맑은 낮 → 로봇 펫 대기화면 복귀 (사용자가 폰에서 보낸 커스텀 짤 4번은 유지)
    appMode = MODE_PET;
  }
}

// ============================================================
// 5) 오버레이 터치 닫기 & 렌더링
// ============================================================
bool cmHandleOverlayTouch(bool nowTouch) {
  if (cmOverlayType == 0 || millis() >= cmOverlayUntilMs) return false;
  if (nowTouch && !cmTouching) {
    cmTouching = true;
    cmOverlayType = 0;
    cmOverlayUntilMs = 0;
    sfxClick();
  } else if (!nowTouch) {
    cmTouching = false;
  }
  return true;
}

void cmDrawOverlays(uint32_t frame) {
  if (cmOverlayType == 0 || millis() >= cmOverlayUntilMs) return;

  uint32_t borderCol = (cmOverlayType == 1) ? 0xFB7185U : 0xFACC15U;
  canvas.fillRoundRect(14, 42, 212, 196, 24, 0x0F1222U);
  canvas.drawRoundRect(14, 42, 212, 196, 24, borderCol);
  canvas.drawRoundRect(16, 44, 208, 192, 22, borderCol);

  if (cmOverlayType == 1) {
    // 만남 감지: 뛰는 두 개의 하트 아이콘
    int pulse = (int)(sinf(frame * 0.28f) * 3.0f);
    canvas.fillCircle(108, 92, 12 + pulse / 2, 0xFB7185U);
    canvas.fillCircle(132, 92, 12 + pulse / 2, 0xFB7185U);
    canvas.fillTriangle(95, 96, 145, 96, 120, 124, 0xFB7185U);
  } else {
    // 취향 매칭: 반짝이는 별 배지
    canvas.fillCircle(120, 96, 22, 0xFACC15U);
    canvas.fillCircle(120, 96, 15, 0x0F1222U);
    canvas.setFont(&lgfx::fonts::Font4);
    canvas.setTextDatum(MC_DATUM);
    canvas.setTextColor(0xFACC15U);
    canvas.drawString("OK", 120, 96);
  }

  canvas.setFont(&lgfx::fonts::efontKR_24);
  canvas.setTextDatum(MC_DATUM);
  canvas.setTextColor(TFT_WHITE);
  canvas.drawString(cmOverlayTitle, 120, 152);

  canvas.setFont(&lgfx::fonts::efontKR_16);
  canvas.setTextColor(borderCol);
  String sub = cmOverlaySub;
  if (sub.length() > 24) sub = sub.substring(0, 22) + "..";
  canvas.drawString(sub, 120, 186);

  canvas.setFont(&lgfx::fonts::efontKR_12);
  canvas.setTextColor(0x94A3B8U);
  canvas.drawString("(터치해서 닫기)", 120, 218);

  pfxDraw();
}
