```cpp
#pragma once
// ============================================================
// RoboPet 3단계 모듈: 날씨 · 버스 · 찾기 · 어플 원격제어(M: / M:AUTO)
// 위치: keychain_pet/live_widgets.h
// ============================================================
#include <BLEScan.h>
#include <BLEAdvertisedDevice.h>

static bool lwWeatherReady = false;
static float lwTemp = 0.0f;
static float lwFeels = 0.0f;
static int lwRainProb = 0;
static int lwWeatherCode = 0;
static String lwCityName = "서울";
static unsigned long lwWeatherSyncMs = 0;

struct LwBusSlot {
  String number;
  int initMin;
  int stopsLeft;
  bool valid;
  bool alerted3m;
};
static bool lwBusReady = false;
static String lwBusStop = "출퇴근 정류장";
static LwBusSlot lwBuses[2] = {
  { "", 0, 0, false, false },
  { "", 0, 0, false, false }
};
static unsigned long lwBusSyncMs = 0;

static uint8_t lwFinderTab = 0;
static unsigned long lwPhoneRingUntilMs = 0;

struct LwBleItem {
  String name;
  String addr;
  int rssi;
  uint8_t brand;
};
static const int LW_MAX_SCAN = 5;
static LwBleItem lwScanList[LW_MAX_SCAN];
static int lwScanCount = 0;
static bool lwTracking = false;
static String lwTrackAddr = "";
static String lwTrackName = "";
static int lwTrackRssi = -100;
static bool lwTrackFound = false;
static bool lwAutoRadar = false;
static unsigned long lwNextRadarScanMs = 0;
static unsigned long lwNextRadarBeepMs = 0;

static bool lwAlarmActive = false;
static unsigned long lwLastAlarmBeepMs = 0;
static String lwOwnerContact = "어플에서 연락처 등록";

// 블루투스 자동 모드 전환 안내 배너
static String lwAutoBannerText = "";
static unsigned long lwAutoBannerUntilMs = 0;

static bool lwTouching = false;
static int lwStartX = 0, lwStartY = 0, lwLastX = 0, lwLastY = 0;

void lwInit() {
  lwCityName     = prefs.getString("lw_city", "서울");
  lwBusStop      = prefs.getString("lw_bstop", "출퇴근 정류장");
  lwOwnerContact = prefs.getString("lw_owner", "어플에서 연락처 등록");
}

bool lwIsBlockingDim() {
  if (lwAlarmActive) return true;
  if (appMode == MODE_FINDER && lwFinderTab == 1 && lwAutoRadar) return true;
  return false;
}

int lwRssiToPercent(int rssi) {
  if (rssi <= -95) return 0;
  if (rssi >= -40) return 100;
  return map(rssi, -95, -40, 0, 100);
}

int lwGetRemainingBusMin(int idx) {
  if (!lwBuses[idx].valid) return -1;
  int elapsedMin = (int)((millis() - lwBusSyncMs) / 60000UL);
  return max(0, lwBuses[idx].initMin - elapsedMin);
}

bool lwProcessBle(const char* cmd) {
  if (!cmd || !cmd[0]) return false;

  // 🎛️ 어플 원격 제어 & 블루투스 자동 전환 명령 (M:COL / M:SND / M:APP / M:BRT / M:AUTO)
  if (cmd[0] == 'M' && cmd[1] == ':') {
    String s(cmd + 2);
    if (s.startsWith("COL,")) {
      eyeColorIdx = (uint8_t)constrain((int)s.substring(4).toInt(), 0, 5);
      prefs.putUChar("color", eyeColorIdx);
      markActivity();
      sfxClick();
    } else if (s.startsWith("SND,")) {
      soundOn = (s.substring(4).toInt() == 1);
      prefs.putBool("sound", soundOn);
      if (soundOn) sfxClick();
    } else if (s.startsWith("APP,")) {
      int m = (int)s.substring(4).toInt();
      if (m >= MODE_LAUNCHER && m < MODE_WIFI_SETUP) {
        appMode = (AppMode)m;
        memoEditMode = false;
        shutterCounting = false;
        markActivity();
        applyCurrentBrightness();
        sfxSwipe();
      }
    } else if (s.startsWith("AUTO,")) {
      // M:AUTO,모드번호,안내문구 (예: M:AUTO,7,이어폰 연결 → 음악)
      String body = s.substring(5);
      int c1 = body.indexOf(',');
      int m = (c1 > 0) ? (int)body.substring(0, c1).toInt() : (int)body.toInt();
      String label = (c1 > 0 && c1 + 1 < (int)body.length()) ? body.substring(c1 + 1) : "블루투스 자동 전환";
      label.trim();
      if (m >= MODE_LAUNCHER && m < MODE_WIFI_SETUP) {
        appMode = (AppMode)m;
        memoEditMode = false;
        shutterCounting = false;
        lwAutoBannerText = label;
        lwAutoBannerUntilMs = millis() + 3800UL;
        markActivity();
        applyCurrentBrightness();
        sfxSwipe();
      }
    } else if (s.startsWith("BRT,")) {
      int b = constrain((int)s.substring(4).toInt(), 30, 255);
      screenAwake = true;
      isDimmed = false;
      tft.setBrightness(b);
    }
    return true;
  }

  if (cmd[0] == 'W' && cmd[1] == ':') {
    String s(cmd + 2);
    int c1 = s.indexOf(','), c2 = s.indexOf(',', c1 + 1), c3 = s.indexOf(',', c2 + 1), c4 = s.indexOf(',', c3 + 1);
    if (c1 > 0 && c2 > c1 && c3 > c2) {
      lwTemp        = s.substring(0, c1).toFloat();
      lwFeels       = s.substring(c1 + 1, c2).toFloat();
      lwRainProb    = constrain((int)s.substring(c2 + 1, c3).toInt(), 0, 100);
      lwWeatherCode = (c4 > c3) ? (int)s.substring(c3 + 1, c4).toInt() : (int)s.substring(c3 + 1).toInt();
      if (c4 > c3 && c4 + 1 < (int)s.length()) {
        lwCityName = s.substring(c4 + 1); lwCityName.trim(); prefs.putString("lw_city", lwCityName);
      }
      lwWeatherReady = true; lwWeatherSyncMs = millis(); sfxClick();
    }
    return true;
  }

  if (cmd[0] == 'B' && cmd[1] == ':') {
    String s(cmd + 2);
    int p1 = s.indexOf('|');
    if (p1 > 0) {
      lwBusStop = s.substring(0, p1); lwBusStop.trim(); prefs.putString("lw_bstop", lwBusStop);
      String rest = s.substring(p1 + 1);
      int p2 = rest.indexOf('|');
      String bStr[2] = { (p2 >= 0) ? rest.substring(0, p2) : rest, (p2 >= 0) ? rest.substring(p2 + 1) : "" };
      for (int i = 0; i < 2; i++) {
        lwBuses[i].valid = false; lwBuses[i].alerted3m = false;
        int c1 = bStr[i].indexOf(','), c2 = bStr[i].indexOf(',', c1 + 1);
        if (c1 > 0) {
          lwBuses[i].number    = bStr[i].substring(0, c1);
          lwBuses[i].initMin   = (int)max(0L, (c2 > c1 ? bStr[i].substring(c1 + 1, c2) : bStr[i].substring(c1 + 1)).toInt());
          lwBuses[i].stopsLeft = (c2 > c1) ? (int)max(0L, bStr[i].substring(c2 + 1).toInt()) : 0;
          lwBuses[i].valid     = (lwBuses[i].number.length() > 0);
        }
      }
      lwBusReady = true; lwBusSyncMs = millis(); sfxHappy();
    }
    return true;
  }

  if (cmd[0] == 'F' && cmd[1] == ':') {
    lwAlarmActive = (cmd[2] == '1');
    markActivity();
    if (lwAlarmActive) { lwLastAlarmBeepMs = 0; tft.setBrightness(255); }
    else { noTone(PIN_BUZZER); applyCurrentBrightness(); }
    return true;
  }

  if (cmd[0] == 'L' && cmd[1] == ':') {
    String contact(cmd + 2); contact.trim();
    if (contact.length() > 0) { lwOwnerContact = contact; prefs.putString("lw_owner", lwOwnerContact); sfxHappy(); }
    return true;
  }
  return false;
}

void lwRunBleScan(bool trackOnly) {
  canvas.fillRoundRect(26, 108, 188, 62, 16, 0x0F172AU);
  canvas.drawRoundRect(26, 108, 188, 62, 16, 0x38BDF8U);
  canvas.setFont(&lgfx::fonts::efontKR_16); canvas.setTextDatum(MC_DATUM); canvas.setTextColor(0x38BDF8U);
  canvas.drawString(trackOnly ? "신호 거리 측정 중..." : "주변 기기 스캔 중...", 120, 132);
  canvas.setFont(&lgfx::fonts::efontKR_12); canvas.setTextColor(0x94A3B8U);
  canvas.drawString("2초만 기다려 주세요", 120, 154);
  canvas.pushSprite(0, 0);

  BLEScan* pScan = BLEDevice::getScan();
  pScan->setActiveScan(true);
  pScan->setInterval(100);
  pScan->setWindow(80);

  BLEScanResults* results = pScan->start(2, false);
  if (results) {
    int count = results->getCount();
    if (trackOnly) {
      lwTrackFound = false;
      int bestSameBrandRssi = -110;
      for (int i = 0; i < count; i++) {
        BLEAdvertisedDevice dev = results->getDevice(i);
        String addr = dev.getAddress().toString();
        String name = dev.getName();
        int rssi = dev.getRSSI();

        if (addr.equalsIgnoreCase(lwTrackAddr) ||
            (lwTrackName.length() > 0 && name.length() > 0 && name.equalsIgnoreCase(lwTrackName))) {
          lwTrackRssi = rssi; lwTrackFound = true; break;
        }
        if (dev.haveManufacturerData() && (lwTrackName.startsWith("AirPods") || lwTrackName.startsWith("Galaxy"))) {
          String mfg = dev.getManufacturerData();
          if (mfg.length() >= 2) {
            uint16_t cid = ((uint8_t)mfg[1] << 8) | (uint8_t)mfg[0];
            if ((lwTrackName.startsWith("AirPods") && cid == 0x004C) ||
                (lwTrackName.startsWith("Galaxy")  && cid == 0x0075)) {
              if (rssi > bestSameBrandRssi) bestSameBrandRssi = rssi;
            }
          }
        }
      }
      if (!lwTrackFound && bestSameBrandRssi > -105) { lwTrackRssi = bestSameBrandRssi; lwTrackFound = true; }
      if (lwTrackFound) { int pct = lwRssiToPercent(lwTrackRssi); queueNote(550 + pct * 9, 55); }
    } else {
      lwScanCount = 0;
      for (int i = 0; i < count; i++) {
        BLEAdvertisedDevice dev = results->getDevice(i);
        String name = dev.getName();
        String addr = dev.getAddress().toString();
        int rssi = dev.getRSSI();
        uint8_t brand = 0;

        if (dev.haveManufacturerData()) {
          String mfg = dev.getManufacturerData();
          if (mfg.length() >= 2) {
            uint16_t cid = ((uint8_t)mfg[1] << 8) | (uint8_t)mfg[0];
            if (cid == 0x004C) {
              brand = 1;
              if (name.length() == 0) name = (mfg.length() >= 3 && (uint8_t)mfg[2] == 0x07) ? "AirPods/Apple" : "Apple 기기";
            } else if (cid == 0x0075) {
              brand = 2; if (name.length() == 0) name = "Galaxy/Buds";
            } else if (cid == 0x012D) {
              brand = 3; if (name.length() == 0) name = "Sony 오디오";
            }
          }
        }
        if (name.length() == 0) {
          if (rssi < -78) continue;
          name = "BLE " + addr.substring(addr.length() - 5);
        }

        int pos = lwScanCount;
        if (pos < LW_MAX_SCAN) lwScanCount++;
        else if (rssi <= lwScanList[LW_MAX_SCAN - 1].rssi) continue;
        else pos = LW_MAX_SCAN - 1;

        while (pos > 0 && rssi > lwScanList[pos - 1].rssi) {
          lwScanList[pos] = lwScanList[pos - 1]; pos--;
        }
        lwScanList[pos] = { name, addr, rssi, brand };
      }
      sfxClick();
    }
  }
  pScan->clearResults();
  if (!bleConnected) BLEDevice::startAdvertising();
}

void lwUpdate() {
  if (lwAlarmActive) {
    if (millis() - lwLastAlarmBeepMs > 280) {
      lwLastAlarmBeepMs = millis();
      static bool hiTone = false; hiTone = !hiTone;
      tone(PIN_BUZZER, hiTone ? 2100 : 1450, 240);
    }
  }

  if (lwBusReady) {
    for (int i = 0; i < 2; i++) {
      if (lwBuses[i].valid && !lwBuses[i].alerted3m && lwBuses[i].initMin > 0) {
        if (lwGetRemainingBusMin(i) <= 3) { lwBuses[i].alerted3m = true; sfxCoupleAlert(); }
      }
    }
  }

  if (appMode == MODE_FINDER && lwFinderTab == 1 && lwTracking) {
    if (lwTrackFound && millis() >= lwNextRadarBeepMs) {
      int pct = lwRssiToPercent(lwTrackRssi);
      unsigned long gap = map(pct, 0, 100, 1400, 220);
      lwNextRadarBeepMs = millis() + gap;
      queueNote(600 + pct * 8, 35);
    }
    if (lwAutoRadar && millis() >= lwNextRadarScanMs) {
      lwRunBleScan(true); lwNextRadarScanMs = millis() + 3500;
    }
  }
}

bool lwHandleAlarmTouch(bool nowTouch) {
  if (!lwAlarmActive) return false;
  if (nowTouch) { lwAlarmActive = false; noTone(PIN_BUZZER); applyCurrentBrightness(); sfxHappy(); }
  return true;
}

void lwHandleTouch(bool nowTouch, int tx, int ty) {
  if (nowTouch && !lwTouching) {
    lwTouching = true; lwStartX = lwLastX = tx; lwStartY = lwLastY = ty;
  } else if (nowTouch && lwTouching) {
    lwLastX = tx; lwLastY = ty;
  } else if (!nowTouch && lwTouching) {
    lwTouching = false;
    bool isTap = (hypotf(lwLastX - lwStartX, lwLastY - lwStartY) < 24);
    if (!isTap) return;

    if (lwLastX < 76 && lwLastY < 34) { lwAutoRadar = false; appMode = MODE_LAUNCHER; sfxSwipe(); return; }

    if (appMode == MODE_WEATHER) {
      if (lwLastY >= 216 && lwLastY <= 262) { sendBleDrawMsg("REQ:W"); sfxClick(); }
      return;
    }
    if (appMode == MODE_BUS) {
      if (lwLastY >= 220 && lwLastY <= 264) { sendBleDrawMsg("REQ:B"); sfxClick(); }
      return;
    }

    if (appMode == MODE_FINDER) {
      if (lwLastY >= 36 && lwLastY <= 68) {
        lwFinderTab = constrain((lwLastX - 15) / 70, 0, 2); lwAutoRadar = false; sfxClick(); return;
      }
      if (lwFinderTab == 0) {
        if (lwLastY >= 86 && lwLastY <= 214 && lwLastX >= 48 && lwLastX <= 192) {
          sendBleDrawMsg("P:RING"); lwPhoneRingUntilMs = millis() + 3500; sfxCoupleAlert();
        }
      } else if (lwFinderTab == 1) {
        if (!lwTracking) {
          if (lwLastY >= 226) lwRunBleScan(false);
          else if (lwLastY >= 74 && lwLastY < 224 && lwScanCount > 0) {
            int row = (lwLastY - 74) / 30;
            if (row >= 0 && row < lwScanCount) {
              lwTrackAddr = lwScanList[row].addr; lwTrackName = lwScanList[row].name;
              lwTrackRssi = lwScanList[row].rssi; lwTrackFound = true;
              lwTracking = true; lwAutoRadar = false; sfxClick();
            }
          }
        } else {
          if (lwLastY >= 224) {
            if (lwLastX < 80) { lwTracking = false; lwAutoRadar = false; sfxClick(); }
            else if (lwLastX < 160) lwRunBleScan(true);
            else { lwAutoRadar = !lwAutoRadar; lwNextRadarScanMs = millis() + 300; sfxClick(); }
          }
        }
      } else if (lwFinderTab == 2) {
        if (lwLastY >= 216 && lwLastY <= 260) { lwAlarmActive = true; lwLastAlarmBeepMs = 0; tft.setBrightness(255); }
      }
    }
  }
}

void lwDrawExtraIcon(int cx, int cy, uint8_t id, uint32_t col) {
  if (id == 12) {
    canvas.fillCircle(cx - 4, cy - 4, 6, 0xFACC15U);
    canvas.fillCircle(cx + 2, cy + 3, 6, col);
    canvas.fillCircle(cx + 8, cy + 4, 5, col);
    canvas.fillCircle(cx - 4, cy + 4, 5, col);
  } else if (id == 13) {
    canvas.drawRoundRect(cx - 10, cy - 10, 20, 18, 4, col);
    canvas.fillRect(cx - 7, cy - 6, 14, 7, col);
    canvas.fillCircle(cx - 5, cy + 5, 2, col);
    canvas.fillCircle(cx + 5, cy + 5, 2, col);
  } else if (id == 14) {
    canvas.drawCircle(cx, cy, 11, col);
    canvas.drawCircle(cx, cy, 6, col);
    canvas.fillCircle(cx, cy, 2, col);
    canvas.drawLine(cx, cy, cx + 8, cy - 7, col);
  } else if (id == 15) {
    canvas.drawArc(cx, cy + 6, 12, 10, 225, 315, col);
    canvas.drawArc(cx, cy + 6, 7, 5, 225, 315, col);
    canvas.fillCircle(cx, cy + 6, 2, col);
  }
}

void lwDrawWeatherScreen(uint32_t frame) {
  canvas.fillScreen(0x071022U);
  drawStatusBar(true);

  bool isRain = (lwWeatherCode >= 51 && lwWeatherCode <= 67) || (lwWeatherCode >= 80 && lwWeatherCode <= 82) || lwWeatherCode >= 95;
  bool isSnow = (lwWeatherCode >= 71 && lwWeatherCode <= 77) || (lwWeatherCode >= 85 && lwWeatherCode <= 86);
  bool isCloud = (lwWeatherCode >= 1 && lwWeatherCode <= 48);

  canvas.setFont(&lgfx::fonts::efontKR_16); canvas.setTextDatum(TC_DATUM); canvas.setTextColor(0xBAE6FDU);
  canvas.drawString(lwCityName, 120, 34);

  int ix = 72, iy = 96;
  if (!isRain && !isSnow && !isCloud) {
    canvas.fillCircle(ix, iy, 17, 0xFACC15U);
    float ang0 = frame * 0.05f;
    for (int i = 0; i < 8; i++) {
      float a = ang0 + i * 0.7854f;
      canvas.drawLine(ix + (int)(cosf(a)*21), iy + (int)(sinf(a)*21),
                      ix + (int)(cosf(a)*27), iy + (int)(sinf(a)*27), 0xFDE047U);
    }
  } else {
    uint32_t cCol = isRain ? 0x64748BU : (isSnow ? 0xCBD5E1U : 0x94A3B8U);
    canvas.fillCircle(ix - 12, iy + 2, 13, cCol); canvas.fillCircle(ix + 2, iy - 6, 16, cCol);
    canvas.fillCircle(ix + 16, iy + 2, 12, cCol); canvas.fillRoundRect(ix - 16, iy + 2, 36, 13, 6, cCol);
    if (isRain) {
      for (int i = 0; i < 4; i++) {
        int dy = (frame * 3 + i * 9) % 24, rx = ix - 14 + i * 10;
        canvas.drawLine(rx, iy + 16 + dy, rx - 3, iy + 22 + dy, 0x38BDF8U);
      }
    } else if (isSnow) {
      for (int i = 0; i < 4; i++) {
        int dy = (frame * 2 + i * 8) % 24, sx = ix - 14 + i * 10 + (int)(sinf(frame * 0.15f + i) * 3);
        canvas.fillCircle(sx, iy + 17 + dy, 2, TFT_WHITE);
      }
    }
  }

  if (lwWeatherReady) {
    char tBuf[16]; snprintf(tBuf, sizeof(tBuf), "%.1f", lwTemp);
    canvas.setFont(&lgfx::fonts::Font6); canvas.setTextDatum(MC_DATUM); canvas.setTextColor(TFT_WHITE);
    canvas.drawString(tBuf, 160, 96);
    canvas.setFont(&lgfx::fonts::Font2); canvas.setTextColor(0x38BDF8U); canvas.drawString("C", 216, 82);

    const char* condStr = isRain ? "비 · 우산 챙기세요!" :
                          isSnow ? "눈 · 미끄럼 조심!" :
                          isCloud ? "구름 많음 / 흐림" : "맑고 화창해요!";
    canvas.setFont(&lgfx::fonts::efontKR_16); canvas.setTextColor(isRain ? 0x38BDF8U : 0xFACC15U);
    canvas.drawString(condStr, 120, 146);

    canvas.fillRoundRect(18, 166, 98, 42, 12, 0x151E33U);
    canvas.fillRoundRect(124, 166, 98, 42, 12, 0x151E33U);
    canvas.setFont(&lgfx::fonts::efontKR_12); canvas.setTextColor(0x94A3B8U);
    canvas.drawString("체감 온도", 67, 178); canvas.drawString("강수 확률", 173, 178);

    char fBuf[16], rBuf[16];
    snprintf(fBuf, sizeof(fBuf), "%.1f C", lwFeels); snprintf(rBuf, sizeof(rBuf), "%d%%", lwRainProb);
    canvas.setFont(&lgfx::fonts::Font2);
    canvas.setTextColor(0xFB923CU); canvas.drawString(fBuf, 67, 197);
    canvas.setTextColor(0x38BDF8U); canvas.drawString(rBuf, 173, 197);
  } else {
    canvas.setFont(&lgfx::fonts::efontKR_16); canvas.setTextDatum(MC_DATUM); canvas.setTextColor(0x94A3B8U);
    canvas.drawString("날씨 대기 중", 164, 96);
    canvas.setFont(&lgfx::fonts::efontKR_12);
    canvas.drawString("RoboPet 어플과 연결 시", 120, 158);
    canvas.drawString("현재 위치 날씨가 자동 동기화!", 120, 178);
  }

  canvas.fillRoundRect(46, 224, 148, 32, 16, 0x0284C7U);
  canvas.setFont(&lgfx::fonts::efontKR_16); canvas.setTextDatum(MC_DATUM); canvas.setTextColor(TFT_WHITE);
  canvas.drawString("날씨 새로고침", 120, 240);
}

void lwDrawBusScreen() {
  canvas.fillScreen(0x090E1AU);
  drawStatusBar(true);

  canvas.fillRoundRect(18, 34, 204, 30, 12, 0x172554U);
  canvas.setFont(&lgfx::fonts::efontKR_16); canvas.setTextDatum(MC_DATUM); canvas.setTextColor(0x93C5FDU);
  canvas.drawString(lwBusStop, 120, 49);

  if (!lwBusReady || (!lwBuses[0].valid && !lwBuses[1].valid)) {
    canvas.setFont(&lgfx::fonts::efontKR_16); canvas.setTextColor(0xFACC15U); canvas.drawString("출퇴근 버스 알림", 120, 118);
    canvas.setFont(&lgfx::fonts::efontKR_12); canvas.setTextColor(0x94A3B8U);
    canvas.drawString("RoboPet 어플 [찾기·날씨]에서", 120, 148);
    canvas.drawString("버스 정보를 전송해 주세요!", 120, 168);
  } else {
    for (int i = 0; i < 2; i++) {
      int by = 74 + i * 72;
      canvas.fillRoundRect(18, by, 204, 62, 14, 0x151D2EU);
      if (!lwBuses[i].valid) {
        canvas.setFont(&lgfx::fonts::efontKR_12); canvas.setTextDatum(MC_DATUM); canvas.setTextColor(0x475569U);
        canvas.drawString("버스 슬롯 비어있음", 120, by + 31); continue;
      }
      int rem = lwGetRemainingBusMin(i);
      uint32_t urgCol = (rem <= 1) ? 0xFB7185U : (rem <= 3 ? 0xFB923CU : 0x4ADE80U);
      canvas.drawRoundRect(18, by, 204, 62, 14, urgCol);

      canvas.fillRoundRect(26, by + 12, 74, 38, 10, 0x1E293BU);
      canvas.setFont(&lgfx::fonts::Font4); canvas.setTextDatum(MC_DATUM); canvas.setTextColor(0x38BDF8U);
      canvas.drawString(lwBuses[i].number, 63, by + 31);

      char minBuf[24];
      if (rem == 0) snprintf(minBuf, sizeof(minBuf), "곧 도착!");
      else snprintf(minBuf, sizeof(minBuf), "%d분 후", rem);
      canvas.setFont(&lgfx::fonts::efontKR_24); canvas.setTextDatum(MR_DATUM); canvas.setTextColor(urgCol);
      canvas.drawString(minBuf, 210, by + 24);

      if (lwBuses[i].stopsLeft > 0) {
        char stBuf[24]; snprintf(stBuf, sizeof(stBuf), "%d정거장 전", lwBuses[i].stopsLeft);
        canvas.setFont(&lgfx::fonts::efontKR_12); canvas.setTextColor(0x94A3B8U);
        canvas.drawString(stBuf, 210, by + 49);
      }
    }
  }

  canvas.fillRoundRect(46, 226, 148, 32, 16, 0x16A34AU);
  canvas.setFont(&lgfx::fonts::efontKR_16); canvas.setTextDatum(MC_DATUM); canvas.setTextColor(TFT_WHITE);
  canvas.drawString("버스 새로고침", 120, 242);
}

void lwDrawFinderScreen(uint32_t frame) {
  canvas.fillScreen(0x090D18U);
  drawStatusBar(true);

  const char* tNames[3] = { "폰 찾기", "이어폰", "분실정보" };
  for (int i = 0; i < 3; i++) {
    int bx = 15 + i * 71;
    bool on = (lwFinderTab == i);
    canvas.fillRoundRect(bx, 36, 68, 28, 10, on ? 0x0284C7U : 0x1E293BU);
    canvas.setFont(&lgfx::fonts::efontKR_12); canvas.setTextDatum(MC_DATUM);
    canvas.setTextColor(on ? TFT_WHITE : 0x94A3B8U); canvas.drawString(tNames[i], bx + 34, 50);
  }

  if (lwFinderTab == 0) {
    bool ringing = (millis() < lwPhoneRingUntilMs);
    if (ringing) { int r = 52 + (int)((frame * 3) % 24); canvas.drawCircle(120, 148, r, 0xFB7185U); }
    canvas.fillCircle(120, 148, 52, ringing ? 0xE11D48U : 0x1E293BU);
    canvas.drawCircle(120, 148, 52, ringing ? 0xFDA4AFU : 0x38BDF8U);
    canvas.setFont(&lgfx::fonts::efontKR_16); canvas.setTextDatum(MC_DATUM); canvas.setTextColor(TFT_WHITE);
    canvas.drawString(ringing ? "울리는 중!" : "내 폰 울리기", 120, 148);

    canvas.setFont(&lgfx::fonts::efontKR_12);
    canvas.setTextColor(bleConnected ? 0x4ADE80U : 0xFB7185U);
    canvas.drawString(bleConnected ? "터치하면 폰에서 최대 알람!" : "먼저 폰과 BLE 연결 필요", 120, 232);
    canvas.setTextColor(0x64748BU); canvas.drawString("(RoboPet 어플 연동 작동)", 120, 250);

  } else if (lwFinderTab == 1) {
    if (!lwTracking) {
      if (lwScanCount == 0) {
        canvas.setFont(&lgfx::fonts::efontKR_16); canvas.setTextDatum(MC_DATUM); canvas.setTextColor(0x38BDF8U);
        canvas.drawString("블루투스 이어폰 찾기", 120, 122);
        canvas.setFont(&lgfx::fonts::efontKR_12); canvas.setTextColor(0x94A3B8U);
        canvas.drawString("에어팟·버즈 주변 신호를", 120, 150);
        canvas.drawString("스캔해서 거리 레이더로 추적!", 120, 168);
      } else {
        for (int i = 0; i < lwScanCount; i++) {
          int ry = 74 + i * 30;
          int pct = lwRssiToPercent(lwScanList[i].rssi);
          uint32_t barCol = pct >= 70 ? 0x4ADE80U : (pct >= 40 ? 0xFACC15U : 0x94A3B8U);
          canvas.fillRoundRect(16, ry, 208, 26, 8, 0x151D2EU);
          canvas.setFont(&lgfx::fonts::efontKR_12); canvas.setTextDatum(ML_DATUM);
          canvas.setTextColor(lwScanList[i].brand > 0 ? 0x38BDF8U : TFT_WHITE);
          String nm = lwScanList[i].name;
          if (nm.length() > 14) nm = nm.substring(0, 14);
          canvas.drawString(nm, 24, ry + 13);

          char pStr[12]; snprintf(pStr, sizeof(pStr), "%d%%", pct);
          canvas.setTextDatum(MR_DATUM); canvas.setTextColor(barCol); canvas.drawString(pStr, 216, ry + 13);
        }
      }
      canvas.fillRoundRect(42, 230, 156, 30, 15, 0x0284C7U);
      canvas.setFont(&lgfx::fonts::efontKR_16); canvas.setTextDatum(MC_DATUM); canvas.setTextColor(TFT_WHITE);
      canvas.drawString("주변 기기 스캔", 120, 245);
    } else {
      canvas.setFont(&lgfx::fonts::efontKR_16); canvas.setTextDatum(TC_DATUM); canvas.setTextColor(0x38BDF8U);
      canvas.drawString(lwTrackName, 120, 72);

      int pct = lwTrackFound ? lwRssiToPercent(lwTrackRssi) : 0;
      uint32_t rCol = pct >= 75 ? 0xFB7185U : (pct >= 45 ? 0xFACC15U : 0x38BDF8U);
      canvas.drawCircle(120, 150, 50, 0x1E293BU); canvas.drawCircle(120, 150, 32, 0x1E293BU);
      if (lwTrackFound) canvas.fillArc(120, 150, 52, 42, 270, 270 + max(5, (pct * 360) / 100), rCol);
      char pBuf[16];
      if (lwTrackFound) snprintf(pBuf, sizeof(pBuf), "%d%%", pct);
      else snprintf(pBuf, sizeof(pBuf), "없음");
      canvas.setFont(&lgfx::fonts::Font4); canvas.setTextDatum(MC_DATUM); canvas.setTextColor(TFT_WHITE);
      canvas.drawString(pBuf, 120, 144);

      const char* hint = !lwTrackFound ? "신호 못 찾음" :
                         (pct >= 80 ? "바로 코앞!!" : (pct >= 55 ? "아주 가까워요" : "조금 멀어요"));
      canvas.setFont(&lgfx::fonts::efontKR_12); canvas.setTextColor(rCol); canvas.drawString(hint, 120, 172);

      canvas.fillRoundRect(16,  226, 62, 32, 10, 0x334155U);
      canvas.fillRoundRect(84,  226, 72, 32, 10, 0x0284C7U);
      canvas.fillRoundRect(162, 226, 62, 32, 10, lwAutoRadar ? 0x16A34AU : 0x1E293BU);
      canvas.setFont(&lgfx::fonts::efontKR_12); canvas.setTextColor(TFT_WHITE);
      canvas.drawString("목록", 47, 242); canvas.drawString("지금스캔", 120, 242);
      canvas.drawString(lwAutoRadar ? "자동ON" : "자동OFF", 193, 242);
    }
  } else {
    canvas.fillRoundRect(18, 78, 204, 126, 16, 0x151D2EU);
    canvas.drawRoundRect(18, 78, 204, 126, 16, 0xFB7185U);
    canvas.setFont(&lgfx::fonts::efontKR_16); canvas.setTextDatum(MC_DATUM);
    canvas.setTextColor(0xFB7185U); canvas.drawString("주인을 찾습니다!", 120, 104);
    canvas.setTextColor(TFT_WHITE); canvas.drawString(lwOwnerContact, 120, 142);
    canvas.setFont(&lgfx::fonts::efontKR_12); canvas.setTextColor(0x94A3B8U);
    canvas.drawString("폰 어플에 마지막 GPS 자동 저장", 120, 180);

    canvas.fillRoundRect(42, 220, 156, 34, 16, 0xE11D48U);
    canvas.setFont(&lgfx::fonts::efontKR_16); canvas.setTextColor(TFT_WHITE);
    canvas.drawString("사이렌 테스트", 120, 237);
  }
}

void lwDrawAlarmOverlay() {
  if (lwAlarmActive) {
    bool flashRed = (((millis() / 180) % 2) == 0);
    canvas.fillScreen(flashRed ? 0xDC2626U : 0xFFFFFFU);
    canvas.setFont(&lgfx::fonts::efontKR_24); canvas.setTextDatum(MC_DATUM);
    canvas.setTextColor(flashRed ? TFT_WHITE : 0xDC2626U); canvas.drawString("여기 있어요!!", 120, 96);
    canvas.setFont(&lgfx::fonts::efontKR_16);
    canvas.drawString(lwOwnerContact, 120, 148);
    canvas.drawString("(화면을 터치하면 꺼짐)", 120, 210);
    return;
  }

  // 블루투스 자동 전환 배너 (이어폰/차량 연결 시 3.8초 표시)
  if (millis() < lwAutoBannerUntilMs && lwAutoBannerText.length() > 0) {
    canvas.fillRoundRect(16, 34, 208, 30, 14, 0x0F172AU);
    canvas.drawRoundRect(16, 34, 208, 30, 14, 0x38BDF8U);
    canvas.setFont(&lgfx::fonts::efontKR_12);
    canvas.setTextDatum(MC_DATUM);
    canvas.setTextColor(0x7DD3FCU);
    canvas.drawString(lwAutoBannerText, 120, 49);
  }
}
```
