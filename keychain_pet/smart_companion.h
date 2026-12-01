```cpp
#pragma once
// ============================================================
// RoboPet 업그레이드 모듈: VIP 알림 미리보기 · 폰 배터리 알림
//                        오늘의 할 일(To-Do) · 시계(디데이/스톱워치/타이머)
// 위치: keychain_pet/smart_companion.h
// ============================================================

// ------------------------------------------------------------
// 1. VIP 스마트폰 알림 미리보기 (BLE 명령: N:앱이름|보낸사람|메시지)
// ------------------------------------------------------------
struct ScNotifItem {
  String appName;
  String sender;
  String message;
  String timeStr;
  uint32_t badgeCol;
  bool valid;
};

static const int SC_MAX_NOTIFS = 5;
static ScNotifItem scNotifs[SC_MAX_NOTIFS];
static int scActiveNotifIdx = -1;
static unsigned long scNotifPopupUntilMs = 0;

// ------------------------------------------------------------
// 2. 스마트폰 배터리 원격 모니터링 (BLE 명령: P:BAT,퍼센트,충전여부)
// ------------------------------------------------------------
static int scPhoneBatPct = -1;       // -1: 아직 수신 안 됨
static bool scPhoneCharging = false;
static bool scAlertedFull100 = false;
static bool scAlertedLow15 = false;
static String scBatBannerText = "";
static uint32_t scBatBannerCol = 0x4ADE80U;
static unsigned long scBatBannerUntilMs = 0;

// ------------------------------------------------------------
// 3. 오늘의 할 일(To-Do) 체크리스트 (BLE 명령: O:항목1|항목2|항목3|항목4)
// ------------------------------------------------------------
static const int SC_MAX_TODOS = 4;
static String scTodoText[SC_MAX_TODOS];
static bool scTodoDone[SC_MAX_TODOS];
static int scTodoCount = 0;

// ------------------------------------------------------------
// 4. 시계 앱 내부 3단 탭 (0: 디데이시계, 1: 스톱워치, 2: 타이머)
// ------------------------------------------------------------
static uint8_t scClockTab = 0;

// 스톱워치 상태
static bool scSwRunning = false;
static unsigned long scSwStartMs = 0;
static unsigned long scSwAccumMs = 0;
static unsigned long scSwLapMs = 0;

// 타이머 상태
static const uint32_t SC_TIMER_PRESETS[5] = { 60, 180, 300, 600, 1500 }; // 1분, 3분, 5분, 10분, 25분
static uint32_t scTmSetSec = 180;      // 기본 3분
static uint32_t scTmRemainMs = 180000;
static bool scTmRunning = false;
static unsigned long scTmEndMs = 0;
static bool scTmAlarmActive = false;
static unsigned long scTmLastBeepMs = 0;

// 내부 터치 상태
static bool scTouching = false;
static int scStartX = 0, scStartY = 0, scLastX = 0, scLastY = 0;

// ============================================================
// 초기화 & 영구 저장
// ============================================================
void scSaveTodos() {
  prefs.putInt("td_cnt", scTodoCount);
  uint8_t mask = 0;
  for (int i = 0; i < SC_MAX_TODOS; i++) {
    char k[12];
    snprintf(k, sizeof(k), "td_%d", i);
    prefs.putString(k, scTodoText[i]);
    if (scTodoDone[i]) mask |= (1 << i);
  }
  prefs.putUChar("td_done", mask);
}

void scInit() {
  for (int i = 0; i < SC_MAX_NOTIFS; i++) {
    scNotifs[i].valid = false;
  }

  scTodoCount = constrain(prefs.getInt("td_cnt", 0), 0, SC_MAX_TODOS);
  uint8_t mask = prefs.getUChar("td_done", 0);
  for (int i = 0; i < SC_MAX_TODOS; i++) {
    char k[12];
    snprintf(k, sizeof(k), "td_%d", i);
    scTodoText[i] = prefs.getString(k, "");
    scTodoDone[i] = ((mask & (1 << i)) != 0);
  }

  // 처음 부팅 시 비어있으면 기본 안내 항목 2개 세팅
  if (scTodoCount == 0 && scTodoText[0].length() == 0) {
    scTodoCount = 2;
    scTodoText[0] = "물 1잔 마시기";
    scTodoText[1] = "어플에서 할 일 등록하기";
    scTodoDone[0] = false;
    scTodoDone[1] = false;
    scSaveTodos();
  }
}

bool scIsBlockingDim() {
  if (scTmAlarmActive) return true;
  if (appMode == MODE_CLOCK && scClockTab == 1 && scSwRunning) return true;
  if (appMode == MODE_CLOCK && scClockTab == 2 && scTmRunning) return true;
  return false;
}

uint32_t scGetAppBadgeColor(const String& app) {
  String low = app;
  low.toLowerCase();
  if (low.indexOf("kakao") >= 0 || app.indexOf("카톡") >= 0 || app.indexOf("카카오") >= 0) return 0xFACC15U;
  if (low.indexOf("insta") >= 0 || app.indexOf("인스타") >= 0) return 0xEC4899U;
  if (low.indexOf("call") >= 0 || low.indexOf("phone") >= 0 || app.indexOf("전화") >= 0) return 0x4ADE80U;
  if (low.indexOf("msg") >= 0 || low.indexOf("sms") >= 0 || app.indexOf("문자") >= 0) return 0x38BDF8U;
  return 0xC084FCU;
}

// ============================================================
// BLE 수신 명령 처리 (N:VIP알림, P:BAT폰배터리, O:할일목록)
// ============================================================
bool scProcessBle(const char* cmd) {
  if (!cmd || !cmd[0]) return false;

  // 🔔 N:앱이름|보낸사람|메시지 내용
  if (cmd[0] == 'N' && cmd[1] == ':') {
    String body(cmd + 2);
    int p1 = body.indexOf('|');
    int p2 = body.indexOf('|', p1 + 1);
    String appName = (p1 > 0) ? body.substring(0, p1) : "알림";
    String sender  = (p1 > 0 && p2 > p1) ? body.substring(p1 + 1, p2) : "VIP";
    String msg     = (p2 > p1) ? body.substring(p2 + 1) : ((p1 > 0) ? body.substring(p1 + 1) : body);
    appName.trim(); sender.trim(); msg.trim();

    // 기존 알림 한 칸씩 뒤로 밀기
    for (int i = SC_MAX_NOTIFS - 1; i > 0; i--) {
      scNotifs[i] = scNotifs[i - 1];
    }
    char tBuf[10] = "방금";
    struct tm t;
    if (getNowTm(t)) snprintf(tBuf, sizeof(tBuf), "%02d:%02d", t.tm_hour, t.tm_min);

    scNotifs[0] = { appName, sender, msg, String(tBuf), scGetAppBadgeColor(appName), true };
    scActiveNotifIdx = 0;
    scNotifPopupUntilMs = millis() + 8500UL;
    markActivity();
    sfxCoupleAlert();
    return true;
  }

  // 🔋 P:BAT,퍼센트,충전중(0|1)
  if (strncmp(cmd, "P:BAT,", 6) == 0) {
    String s(cmd + 6);
    int c1 = s.indexOf(',');
    int pct = (c1 > 0) ? s.substring(0, c1).toInt() : s.toInt();
    bool chg = (c1 > 0) ? (s.substring(c1 + 1).toInt() == 1) : false;

    scPhoneBatPct = constrain(pct, 0, 100);
    scPhoneCharging = chg;

    // 100% 완충 알림 (충전 중일 때 1회만 울림)
    if (scPhoneBatPct >= 100 && scPhoneCharging) {
      if (!scAlertedFull100) {
        scAlertedFull100 = true;
        scBatBannerText = "폰 100% 완충! 충전기 분리";
        scBatBannerCol = 0x4ADE80U;
        scBatBannerUntilMs = millis() + 8000UL;
        markActivity();
        sfxHappy();
      }
    } else if (scPhoneBatPct < 98) {
      scAlertedFull100 = false;
    }

    // 15% 이하 저전력 알림 (비충전 중일 때 1회만 울림)
    if (scPhoneBatPct <= 15 && !scPhoneCharging) {
      if (!scAlertedLow15) {
        scAlertedLow15 = true;
        scBatBannerText = "폰 배터리 " + String(scPhoneBatPct) + "%! 충전 필요";
        scBatBannerCol = 0xFB7185U;
        scBatBannerUntilMs = millis() + 8000UL;
        markActivity();
        sfxGrumpy();
      }
    } else if (scPhoneBatPct > 18 || scPhoneCharging) {
      scAlertedLow15 = false;
    }
    return true;
  }

  // ✅ O:할일1|할일2|할일3|할일4
  if (cmd[0] == 'O' && cmd[1] == ':') {
    String body(cmd + 2);
    for (int i = 0; i < SC_MAX_TODOS; i++) {
      scTodoText[i] = "";
      scTodoDone[i] = false;
    }
    scTodoCount = 0;
    int pos = 0;
    while (pos < (int)body.length() && scTodoCount < SC_MAX_TODOS) {
      int bar = body.indexOf('|', pos);
      if (bar < 0) bar = body.length();
      String item = body.substring(pos, bar);
      item.trim();
      pos = bar + 1;
      if (item.length() > 0) {
        scTodoText[scTodoCount] = item;
        scTodoDone[scTodoCount] = false;
        scTodoCount++;
      }
    }
    scSaveTodos();
    appMode = MODE_TODO;
    markActivity();
    sfxHappy();
    return true;
  }

  return false;
}

// ============================================================
// 업데이트 루프 (타이머 카운트다운 & 알람음)
// ============================================================
void scUpdate() {
  if (scTmRunning) {
    long rem = (long)(scTmEndMs - millis());
    if (rem <= 0) {
      scTmRunning = false;
      scTmRemainMs = 0;
      scTmAlarmActive = true;
      scTmLastBeepMs = 0;
      markActivity();
      tft.setBrightness(255);
    } else {
      scTmRemainMs = (uint32_t)rem;
    }
  }

  if (scTmAlarmActive) {
    if (millis() - scTmLastBeepMs > 320UL) {
      scTmLastBeepMs = millis();
      static bool tmTone = false;
      tmTone = !tmTone;
      tone(PIN_BUZZER, tmTone ? 1760 : 1318, 220);
    }
  }
}

// ============================================================
// 팝업/타이머 알람 우선 터치 처리
// ============================================================
bool scHandleOverlayTouch(bool nowTouch) {
  if (scTmAlarmActive) {
    if (nowTouch) {
      scTmAlarmActive = false;
      scTmRemainMs = scTmSetSec * 1000UL;
      noTone(PIN_BUZZER);
      applyCurrentBrightness();
      sfxClick();
    }
    return true;
  }
  if (scActiveNotifIdx >= 0 && millis() < scNotifPopupUntilMs) {
    if (nowTouch && !scTouching) {
      scTouching = true;
      scNotifPopupUntilMs = 0;
      scActiveNotifIdx = -1;
      sfxClick();
    } else if (!nowTouch) {
      scTouching = false;
    }
    return true;
  }
  return false;
}

// ============================================================
// 전용 앱 터치 처리 (MODE_TODO & MODE_CLOCK 스톱워치/타이머)
// ============================================================
void scHandleTodoTouch(bool nowTouch, int tx, int ty) {
  if (nowTouch && !scTouching) {
    scTouching = true; scStartX = scLastX = tx; scStartY = scLastY = ty;
  } else if (nowTouch && scTouching) {
    scLastX = tx; scLastY = ty;
  } else if (!nowTouch && scTouching) {
    scTouching = false;
    bool isTap = (hypotf(scLastX - scStartX, scLastY - scStartY) < 24);
    if (!isTap) return;

    // 좌상단 <메뉴 버튼
    if (scLastX < 76 && scLastY < 34) {
      appMode = MODE_LAUNCHER;
      sfxSwipe();
      return;
    }

    // 할 일 4개 슬롯 터치 (y: 44 ~ 216, 각 높이 42)
    if (scLastY >= 44 && scLastY < 216 && scTodoCount > 0) {
      int idx = (scLastY - 44) / 43;
      if (idx >= 0 && idx < scTodoCount) {
        scTodoDone[idx] = !scTodoDone[idx];
        scSaveTodos();
        if (scTodoDone[idx]) sfxHappy();
        else sfxClick();

        // 완료 상태를 어플에도 알려줌
        uint8_t mask = 0;
        for (int i = 0; i < scTodoCount; i++) if (scTodoDone[i]) mask |= (1 << i);
        char pkt[24];
        snprintf(pkt, sizeof(pkt), "O_DONE:%u", mask);
        sendBleDrawMsg(pkt);
      }
      return;
    }

    // 하단 버튼 2개 (y: 224 ~ 260)
    if (scLastY >= 224 && scLastY <= 262) {
      if (scLastX < 120) {
        // 완료된 항목만 정리
        int writeIdx = 0;
        for (int i = 0; i < scTodoCount; i++) {
          if (!scTodoDone[i]) {
            scTodoText[writeIdx] = scTodoText[i];
            scTodoDone[writeIdx] = false;
            writeIdx++;
          }
        }
        for (int i = writeIdx; i < SC_MAX_TODOS; i++) {
          scTodoText[i] = "";
          scTodoDone[i] = false;
        }
        scTodoCount = writeIdx;
        scSaveTodos();
        sfxClick();
      } else {
        // 어플에 할 일 새로고침 요청
        sendBleDrawMsg("REQ:O");
        sfxClick();
      }
    }
  }
}

void scHandleClockTouch(bool nowTouch, int tx, int ty) {
  if (nowTouch && !scTouching) {
    scTouching = true; scStartX = scLastX = tx; scStartY = scLastY = ty;
  } else if (nowTouch && scTouching) {
    scLastX = tx; scLastY = ty;
  } else if (!nowTouch && scTouching) {
    scTouching = false;
    int dx = scLastX - scStartX, dy = scLastY - scStartY;
    bool isTap = (hypotf(dx, dy) < 24);

    // 좌상단 <메뉴 버튼
    if (isTap && scLastX < 76 && scLastY < 34) {
      appMode = MODE_LAUNCHER;
      sfxSwipe();
      return;
    }

    // 위로 스와이프 → 앱 서랍 복귀
    if (!isTap && dy < -55 && abs(dy) > abs(dx)) {
      appMode = MODE_LAUNCHER;
      sfxSwipe();
      return;
    }

    // 좌우 스와이프 → 로봇 펫 <-> 시계 전환
    if (!isTap && abs(dx) > 55 && abs(dx) > abs(dy)) {
      appMode = MODE_PET;
      sfxSwipe();
      return;
    }

    if (!isTap) return;

    // 상단 3단 탭 선택 (y: 34 ~ 64) -> [디데이] [스톱워치] [타이머]
    if (scLastY >= 34 && scLastY <= 66) {
      scClockTab = (uint8_t)constrain((scLastX - 15) / 70, 0, 2);
      sfxClick();
      return;
    }

    // 탭 1: 스톱워치 버튼 처리
    if (scClockTab == 1) {
      if (scLastY >= 198 && scLastY <= 252) {
        if (scLastX < 120) {
          // 시작 / 일시정지
          if (scSwRunning) {
            scSwAccumMs += (millis() - scSwStartMs);
            scSwRunning = false;
            sfxClick();
          } else {
            scSwStartMs = millis();
            scSwRunning = true;
            sfxJump();
          }
        } else {
          // 실행 중이면 LAP 기록, 정지 중이면 초기화
          if (scSwRunning) {
            scSwLapMs = scSwAccumMs + (millis() - scSwStartMs);
            sfxScore();
          } else {
            scSwAccumMs = 0;
            scSwLapMs = 0;
            sfxClick();
          }
        }
      }
      return;
    }

    // 탭 2: 타이머 버튼 처리
    if (scClockTab == 2) {
      // 프리셋 5개 (1분 / 3분 / 5분 / 10분 / 25분) (y: 72 ~ 100)
      if (!scTmRunning && scLastY >= 70 && scLastY <= 104) {
        int idx = constrain((scLastX - 14) / 43, 0, 4);
        scTmSetSec = SC_TIMER_PRESETS[idx];
        scTmRemainMs = scTmSetSec * 1000UL;
        sfxClick();
        return;
      }
      // -1분 / +1분 미세 조절 (y: 112 ~ 170, 좌우 영역)
      if (!scTmRunning && scLastY >= 112 && scLastY <= 174) {
        if (scLastX < 68) {
          scTmSetSec = (scTmSetSec > 60) ? (scTmSetSec - 60) : 30;
          scTmRemainMs = scTmSetSec * 1000UL;
          sfxClick();
          return;
        } else if (scLastX > 172) {
          scTmSetSec = min((uint32_t)5940, scTmSetSec + 60);
          scTmRemainMs = scTmSetSec * 1000UL;
          sfxClick();
          return;
        }
      }
      // 하단 시작/정지 & 초기화 버튼 (y: 204 ~ 256)
      if (scLastY >= 204 && scLastY <= 258) {
        if (scLastX < 120) {
          if (scTmRunning) {
            scTmRunning = false;
            sfxClick();
          } else {
            if (scTmRemainMs == 0) scTmRemainMs = scTmSetSec * 1000UL;
            scTmEndMs = millis() + scTmRemainMs;
            scTmRunning = true;
            sfxJump();
          }
        } else {
          scTmRunning = false;
          scTmRemainMs = scTmSetSec * 1000UL;
          sfxClick();
        }
      }
    }
  }
}

// ============================================================
// 아이콘 & 화면 렌더링
// ============================================================
void scDrawTodoIcon(int cx, int cy, uint32_t col) {
  canvas.drawRoundRect(cx - 10, cy - 11, 20, 22, 4, col);
  canvas.drawLine(cx - 5, cy - 4, cx - 2, cy - 1, col);
  canvas.drawLine(cx - 2, cy - 1, cx + 5, cy - 7, col);
  canvas.drawFastHLine(cx - 5, cy + 4, 11, col);
}

void scDrawClockTabs() {
  const char* names[3] = { "디데이", "스톱워치", "타이머" };
  for (int i = 0; i < 3; i++) {
    int bx = 15 + i * 71;
    bool on = (scClockTab == i);
    canvas.fillRoundRect(bx, 35, 68, 26, 10, on ? 0x0284C7U : 0x1E293BU);
    canvas.setFont(&lgfx::fonts::efontKR_12);
    canvas.setTextDatum(MC_DATUM);
    canvas.setTextColor(on ? TFT_WHITE : 0x94A3B8U);
    canvas.drawString(names[i], bx + 34, 48);
  }
}

void scDrawClockModeScreen() {
  canvas.fillScreen(TFT_BLACK);
  drawStatusBar(true);
  scDrawClockTabs();

  if (scClockTab == 0) {
    // 0) 기존 디데이 시계 + 폰 배터리 상태 표시
    struct tm t;
    bool valid = getNowTm(t);
    static const char* WDAYS[7] = { "일", "월", "화", "수", "목", "금", "토" };
    canvas.setFont(&lgfx::fonts::efontKR_16);
    canvas.setTextDatum(TC_DATUM);
    if (valid) {
      char dBuf[40];
      snprintf(dBuf, sizeof(dBuf), "%04d.%02d.%02d (%s)", t.tm_year + 1900, t.tm_mon + 1, t.tm_mday, WDAYS[t.tm_wday % 7]);
      canvas.setTextColor(0x94A3B8U);
      canvas.drawString(dBuf, 120, 68);
      char hm[10];
      snprintf(hm, sizeof(hm), "%02d:%02d", t.tm_hour, t.tm_min);
      canvas.setFont(&lgfx::fonts::Font6);
      canvas.setTextColor(TFT_WHITE);
      canvas.drawString(hm, 112, 92);
      char sc[6];
      snprintf(sc, sizeof(sc), "%02d", t.tm_sec);
      canvas.setFont(&lgfx::fonts::Font2);
      canvas.setTextDatum(BL_DATUM);
      canvas.setTextColor(EYE_COLORS[eyeColorIdx]);
      canvas.drawString(sc, 194, 136);
    } else {
      canvas.setTextColor(0xFACC15U);
      canvas.drawString("시간 동기화 대기 중", 120, 72);
      canvas.setFont(&lgfx::fonts::Font6);
      canvas.setTextColor(0x475569U);
      canvas.drawString("--:--", 120, 94);
    }

    canvas.fillRoundRect(18, 148, 204, 78, 16, 0x1E1528U);
    canvas.drawRoundRect(18, 148, 204, 78, 16, 0xFB7185U);
    canvas.fillCircle(36, 166, 4, 0xFB7185U);
    canvas.fillCircle(43, 166, 4, 0xFB7185U);
    canvas.fillTriangle(32, 168, 47, 168, 39, 176, 0xFB7185U);
    canvas.setFont(&lgfx::fonts::efontKR_16);
    canvas.setTextDatum(ML_DATUM);
    canvas.setTextColor(0xFECDD3U);
    canvas.drawString(ddayLabel, 54, 169);

    char ddayStr[24];
    if (valid) {
      long diff = dateToDays(t.tm_year + 1900, t.tm_mon + 1, t.tm_mday) - dateToDays(ddayYear, ddayMonth, ddayDay);
      if (diff >= 0) snprintf(ddayStr, sizeof(ddayStr), "D+%ld", diff + 1);
      else snprintf(ddayStr, sizeof(ddayStr), "D-%ld", -diff);
    } else {
      snprintf(ddayStr, sizeof(ddayStr), "어플 연결 필요");
    }
    canvas.setFont(valid ? (const lgfx::IFont*)&lgfx::fonts::Font4 : (const lgfx::IFont*)&lgfx::fonts::efontKR_16);
    canvas.setTextDatum(MC_DATUM);
    canvas.setTextColor(0xFB7185U);
    canvas.drawString(ddayStr, 120, 204);

    // 하단 요약 (걸음수 + 연결된 폰 배터리 잔량)
    char footStr[44];
    if (scPhoneBatPct >= 0) {
      snprintf(footStr, sizeof(footStr), "%lu보 · 폰 %d%%%s", (unsigned long)stepCount, scPhoneBatPct, scPhoneCharging ? "⚡" : "");
    } else {
      snprintf(footStr, sizeof(footStr), "오늘 %lu 걸음", (unsigned long)stepCount);
    }
    canvas.setFont(&lgfx::fonts::efontKR_16);
    canvas.setTextDatum(MC_DATUM);
    canvas.setTextColor(0x4ADE80U);
    canvas.drawString(footStr, 120, 246);

  } else if (scClockTab == 1) {
    // 1) 정밀 스톱워치 화면
    unsigned long elapsed = scSwAccumMs + (scSwRunning ? (millis() - scSwStartMs) : 0);
    uint32_t mins = (elapsed / 60000UL) % 100;
    uint32_t secs = (elapsed / 1000UL) % 60;
    uint32_t cs   = (elapsed / 10UL) % 100;

    canvas.fillRoundRect(16, 76, 208, 76, 18, 0x111827U);
    canvas.drawRoundRect(16, 76, 208, 76, 18, scSwRunning ? 0x4ADE80U : 0x334155U);

    char mainBuf[16];
    snprintf(mainBuf, sizeof(mainBuf), "%02lu:%02lu", mins, secs);
    canvas.setFont(&lgfx::fonts::Font6);
    canvas.setTextDatum(MR_DATUM);
    canvas.setTextColor(TFT_WHITE);
    canvas.drawString(mainBuf, 168, 116);

    char csBuf[8];
    snprintf(csBuf, sizeof(csBuf), ".%02lu", cs);
    canvas.setFont(&lgfx::fonts::Font4);
    canvas.setTextDatum(ML_DATUM);
    canvas.setTextColor(0x38BDF8U);
    canvas.drawString(csBuf, 170, 124);

    // 랩타임 표시
    canvas.setFont(&lgfx::fonts::efontKR_16);
    canvas.setTextDatum(MC_DATUM);
    if (scSwLapMs > 0) {
      char lapBuf[32];
      snprintf(lapBuf, sizeof(lapBuf), "LAP  %02lu:%02lu.%02lu",
               (scSwLapMs / 60000UL) % 100, (scSwLapMs / 1000UL) % 60, (scSwLapMs / 10UL) % 100);
      canvas.setTextColor(0xFACC15U);
      canvas.drawString(lapBuf, 120, 174);
    } else {
      canvas.setTextColor(0x64748BU);
      canvas.drawString("0.01초 정밀 스톱워치", 120, 174);
    }

    // 하단 컨트롤 버튼 2개
    canvas.fillRoundRect(18,  204, 98, 46, 14, scSwRunning ? 0xEA580CU : 0x16A34AU);
    canvas.fillRoundRect(124, 204, 98, 46, 14, 0x334155U);
    canvas.setFont(&lgfx::fonts::efontKR_16);
    canvas.setTextDatum(MC_DATUM);
    canvas.setTextColor(TFT_WHITE);
    canvas.drawString(scSwRunning ? "일시정지" : "시작", 67, 227);
    canvas.drawString(scSwRunning ? "랩 기록" : "초기화", 173, 227);

  } else {
    // 2) 프리셋 카운트다운 타이머 화면
    const char* pLabels[5] = { "1분", "3분", "5분", "10분", "25분" };
    for (int i = 0; i < 5; i++) {
      int px = 14 + i * 43;
      bool sel = (scTmSetSec == SC_TIMER_PRESETS[i]);
      canvas.fillRoundRect(px, 72, 40, 26, 8, sel ? 0x0284C7U : 0x1E293BU);
      canvas.setFont(&lgfx::fonts::efontKR_12);
      canvas.setTextDatum(MC_DATUM);
      canvas.setTextColor(sel ? TFT_WHITE : 0x94A3B8U);
      canvas.drawString(pLabels[i], px + 20, 85);
    }

    // -1분 / +1분 미세 조절 버튼 (정지 상태일 때 표시)
    if (!scTmRunning) {
      canvas.fillRoundRect(18,  122, 44, 42, 12, 0x1E293BU);
      canvas.fillRoundRect(178, 122, 44, 42, 12, 0x1E293BU);
      canvas.setFont(&lgfx::fonts::Font2);
      canvas.setTextDatum(MC_DATUM);
      canvas.setTextColor(0x38BDF8U);
      canvas.drawString("-1m", 40, 143);
      canvas.drawString("+1m", 200, 143);
    }

    // 남은 시간 표시 (올림 초 계산)
    uint32_t dispSec = (scTmRemainMs + 999UL) / 1000UL;
    uint32_t mm = dispSec / 60;
    uint32_t ss = dispSec % 60;
    char tStr[16];
    snprintf(tStr, sizeof(tStr), "%02lu:%02lu", mm, ss);
    canvas.setFont(&lgfx::fonts::Font4);
    canvas.setTextDatum(MC_DATUM);
    canvas.setTextColor(scTmRunning ? 0xFACC15U : TFT_WHITE);
    canvas.drawString(tStr, 120, 143);

    // 진행률 바
    float pct = (scTmSetSec > 0) ? min(1.0f, (float)scTmRemainMs / (float)(scTmSetSec * 1000UL)) : 0.0f;
    canvas.fillRoundRect(24, 178, 192, 10, 5, 0x1E293BU);
    if (pct > 0.01f) {
      canvas.fillRoundRect(24, 178, max(6, (int)(192 * pct)), 10, 5, scTmRunning ? 0xFACC15U : 0x38BDF8U);
    }

    // 하단 시작/정지 & 초기화 버튼
    canvas.fillRoundRect(18,  204, 98, 46, 14, scTmRunning ? 0xEA580CU : 0x16A34AU);
    canvas.fillRoundRect(124, 204, 98, 46, 14, 0x334155U);
    canvas.setFont(&lgfx::fonts::efontKR_16);
    canvas.setTextDatum(MC_DATUM);
    canvas.setTextColor(TFT_WHITE);
    canvas.drawString(scTmRunning ? "일시정지" : "타이머시작", 67, 227);
    canvas.drawString("초기화", 173, 227);
  }
}

void scDrawTodoScreen() {
  canvas.fillScreen(0x090D18U);
  drawStatusBar(true);

  if (scTodoCount == 0) {
    canvas.setFont(&lgfx::fonts::efontKR_16);
    canvas.setTextDatum(MC_DATUM);
    canvas.setTextColor(0x4ADE80U);
    canvas.drawString("오늘의 할 일 완료!", 120, 118);
    canvas.setFont(&lgfx::fonts::efontKR_12);
    canvas.setTextColor(0x94A3B8U);
    canvas.drawString("RoboPet 어플에서 새 할 일을", 120, 146);
    canvas.drawString("전송해 보세요!", 120, 166);
  } else {
    for (int i = 0; i < scTodoCount; i++) {
      int ry = 44 + i * 43;
      bool done = scTodoDone[i];
      canvas.fillRoundRect(16, ry, 208, 37, 11, done ? 0x111827U : 0x162033U);
      canvas.drawRoundRect(16, ry, 208, 37, 11, done ? 0x334155U : 0x38BDF8U);

      // 체크박스 아이콘
      if (done) {
        canvas.fillRoundRect(24, ry + 9, 19, 19, 5, 0x16A34AU);
        canvas.drawLine(28, ry + 18, 32, ry + 23, TFT_WHITE);
        canvas.drawLine(32, ry + 23, 39, ry + 14, TFT_WHITE);
      } else {
        canvas.drawRoundRect(24, ry + 9, 19, 19, 5, 0x38BDF8U);
      }

      canvas.setFont(&lgfx::fonts::efontKR_16);
      canvas.setTextDatum(ML_DATUM);
      canvas.setTextColor(done ? 0x64748BU : TFT_WHITE);
      String txt = scTodoText[i];
      if (txt.length() > 26) txt = txt.substring(0, 26);
      canvas.drawString(txt, 50, ry + 19);

      if (done) {
        int tw = min(160, (int)canvas.textWidth(txt));
        canvas.drawFastHLine(50, ry + 19, tw, 0x64748BU);
      }
    }
  }

  canvas.fillRoundRect(18,  226, 98, 32, 12, 0x334155U);
  canvas.fillRoundRect(124, 226, 98, 32, 12, 0x0284C7U);
  canvas.setFont(&lgfx::fonts::efontKR_12);
  canvas.setTextDatum(MC_DATUM);
  canvas.setTextColor(TFT_WHITE);
  canvas.drawString("완료 비우기", 67, 242);
  canvas.drawString("어플 동기화", 173, 242);
}

// ============================================================
// 전체화면 오버레이 (VIP 알림 팝업 / 폰 배터리 배너 / 타이머 알람)
// ============================================================
void scDrawOverlays() {
  // 1) 타이머 종료 알람 (최우선)
  if (scTmAlarmActive) {
    bool flash = (((millis() / 200) % 2) == 0);
    canvas.fillScreen(flash ? 0x0284C7U : 0xFACC15U);
    canvas.setFont(&lgfx::fonts::efontKR_24);
    canvas.setTextDatum(MC_DATUM);
    canvas.setTextColor(flash ? TFT_WHITE : 0x0F172AU);
    canvas.drawString("타이머 종료!", 120, 114);
    canvas.setFont(&lgfx::fonts::efontKR_16);
    canvas.drawString("(화면을 터치하면 꺼짐)", 120, 166);
    return;
  }

  // 2) VIP 스마트폰 알림 팝업 카드
  if (scActiveNotifIdx >= 0 && millis() < scNotifPopupUntilMs) {
    const ScNotifItem& n = scNotifs[scActiveNotifIdx];
    canvas.fillRoundRect(14, 38, 212, 204, 22, 0x0F172AU);
    canvas.drawRoundRect(14, 38, 212, 204, 22, n.badgeCol);
    canvas.drawRoundRect(16, 40, 208, 200, 20, n.badgeCol);

    // 앱 이름 배지 & 시간
    canvas.fillRoundRect(26, 50, 96, 22, 11, n.badgeCol);
    canvas.setFont(&lgfx::fonts::efontKR_12);
    canvas.setTextDatum(MC_DATUM);
    canvas.setTextColor(0x090D18U);
    canvas.drawString(n.appName, 74, 61);

    canvas.setTextDatum(MR_DATUM);
    canvas.setTextColor(0x94A3B8U);
    canvas.drawString(n.timeStr, 212, 61);

    // 보낸 사람
    canvas.setFont(&lgfx::fonts::efontKR_24);
    canvas.setTextDatum(MC_DATUM);
    canvas.setTextColor(TFT_WHITE);
    canvas.drawString(n.sender, 120, 98);

    // 메시지 본문 2줄 분할 출력
    canvas.setFont(&lgfx::fonts::efontKR_16);
    canvas.setTextColor(0xE2E8F0U);
    String m = n.message;
    if (m.length() <= 24) {
      canvas.drawString(m, 120, 146);
    } else {
      int splitPos = 24;
      while (splitPos > 0 && (m[splitPos] & 0xC0) == 0x80) splitPos--; // UTF-8 한글 깨짐 방지
      canvas.drawString(m.substring(0, splitPos), 120, 138);
      String line2 = m.substring(splitPos);
      if (line2.length() > 24) line2 = line2.substring(0, 22) + "..";
      canvas.drawString(line2, 120, 164);
    }

    canvas.setFont(&lgfx::fonts::efontKR_12);
    canvas.setTextColor(n.badgeCol);
    canvas.drawString("(터치해서 닫기)", 120, 218);
    return;
  }

  // 3) 스마트폰 배터리 100% 완충 / 15% 부족 상단 알림 배너
  if (millis() < scBatBannerUntilMs && scBatBannerText.length() > 0) {
    canvas.fillRoundRect(16, 34, 208, 32, 14, 0x0F172AU);
    canvas.drawRoundRect(16, 34, 208, 32, 14, scBatBannerCol);
    canvas.setFont(&lgfx::fonts::efontKR_12);
    canvas.setTextDatum(MC_DATUM);
    canvas.setTextColor(scBatBannerCol);
    canvas.drawString(scBatBannerText, 120, 50);
  }
}
```
