```cpp
#pragma once
// ============================================================
// RoboPet 6단계 모듈:
//   1) 심해 아쿠아리움 & 손가락 물결 연못 (MODE_AQUARIUM)
//   2) 실시간 GPS·대중교통 연동 디지털 나침반 내비 (MODE_NAV)
// 위치: keychain_pet/nav_aquarium.h
// ============================================================

// ------------------------------------------------------------
// 1. 아쿠아리움 & 연못 상태 변수
// ------------------------------------------------------------
struct NaFish {
  float x, y;
  float vx, vy;
  uint32_t bodyCol;
  uint32_t finCol;
  uint8_t size;
};

struct NaJelly {
  float x, y;
  float phase;
  uint32_t col;
};

struct NaRipple {
  float x, y;
  float r;
  bool active;
};

struct NaFood {
  float x, y;
  bool active;
};

struct NaBubble {
  float x, y;
  float spd;
  uint8_t r;
};

static bool naPondTheme = false; // false: 심해 아쿠아리움(해파리+열대어), true: 에메랄드 연못(비단잉어)
static NaFish naFishes[5];
static NaJelly naJellies[2];
static NaRipple naRipples[6];
static NaFood naFoods[8];
static NaBubble naBubbles[8];
static float naAttrX = 120.0f, naAttrY = 140.0f;
static unsigned long naAttrUntilMs = 0;
static unsigned long naLastFoodShakeMs = 0;

// ------------------------------------------------------------
// 2. 디지털 나침반 & 네이버지도 스타일 경로/대중교통 내비
//    BLE 명령: V:heading,targetBrg,distM,dest|step|transit|curLoc
// ------------------------------------------------------------
static bool naNavReady = false;
static float naHeadingDeg = 0.0f;      // 폰 나침반 방위각 (0=북, 90=동, 180=남, 270=서)
static float naSmoothHeading = 0.0f;   // 부드러운 회전 보간용
static float naTargetBrgDeg = 0.0f;    // 목적지 방위각
static bool naHasTarget = false;
static int naDistMeters = 0;
static String naCurLoc = "GPS 위치 대기 중";
static String naDestName = "목적지 미설정";
static String naStepMsg = "어플 [내비] 탭에서 경로 설정";
static String naTransitInfo = "대중교통 정보 대기 중";
static uint8_t naNavSubTab = 0;        // 0: 나침반 방향지시등, 1: 대중교통 상세 카드
static unsigned long naNavSyncMs = 0;

// 터치 내부 상태
static bool naTouching = false;
static int naStartX = 0, naStartY = 0, naLastX = 0, naLastY = 0;

// ============================================================
// 초기화 & 유틸리티
// ============================================================
void naSpawnRipple(int x, int y) {
  for (int i = 0; i < 6; i++) {
    if (!naRipples[i].active) {
      naRipples[i] = { (float)x, (float)y, 4.0f, true };
      return;
    }
  }
  naRipples[0] = { (float)x, (float)y, 4.0f, true };
}

void naDropFood(int count) {
  int dropped = 0;
  for (int i = 0; i < 8 && dropped < count; i++) {
    if (!naFoods[i].active) {
      naFoods[i] = { (float)random(36, 204), (float)random(40, 72), true };
      dropped++;
    }
  }
  if (dropped > 0) sfxPoke();
}

void naInit() {
  naPondTheme = prefs.getBool("na_pond", false);

  const uint32_t fBody[5] = { 0xFB923CU, 0x38BDF8U, 0xFACC15U, 0xFB7185U, 0x4ADE80U };
  const uint32_t fFin[5]  = { 0xFEF08AU, 0xBAE6FDU, 0xFB923CU, 0xFECDD3U, 0xA7F3D0U };
  for (int i = 0; i < 5; i++) {
    naFishes[i] = {
      (float)random(40, 200),
      (float)random(70, 210),
      (random(0, 2) == 0 ? 1.0f : -1.0f) * (0.9f + i * 0.15f),
      (random(-10, 11)) * 0.04f,
      fBody[i], fFin[i],
      (uint8_t)(8 + (i % 3) * 2)
    };
  }

  naJellies[0] = { 72.0f, 118.0f, 0.0f, 0xC084FCU };
  naJellies[1] = { 172.0f, 160.0f, 2.4f, 0x22E8FFU };

  for (int i = 0; i < 6; i++) naRipples[i].active = false;
  for (int i = 0; i < 8; i++) naFoods[i].active = false;
  for (int i = 0; i < 8; i++) {
    naBubbles[i] = { (float)random(20, 220), (float)random(50, 260), 0.55f + (i % 3) * 0.25f, (uint8_t)(2 + (i % 2)) };
  }
}

bool naIsBlockingDim() {
  if (appMode == MODE_NAV && naHasTarget) return true;
  return false;
}

static float naWrapAngleDiff(float target, float current) {
  float d = fmodf(target - current + 540.0f, 360.0f) - 180.0f;
  return d;
}

// ============================================================
// BLE 수신 명령 처리 (V: 나침반/경로/대중교통 데이터)
// ============================================================
bool naProcessBle(const char* cmd) {
  if (!cmd || !cmd[0]) return false;

  if (strncmp(cmd, "V_CLR", 5) == 0) {
    naHasTarget = false;
    naDistMeters = 0;
    naDestName = "목적지 미설정";
    naStepMsg = "어플 [내비] 탭에서 경로 설정";
    naTransitInfo = "대중교통 정보 대기 중";
    sfxClick();
    return true;
  }

  // V:heading,targetBrg,distM,dest|step|transit|curLoc
  if (cmd[0] == 'V' && cmd[1] == ':') {
    String s(cmd + 2);
    int c1 = s.indexOf(',');
    int c2 = s.indexOf(',', c1 + 1);
    int c3 = s.indexOf(',', c2 + 1);
    if (c1 > 0 && c2 > c1 && c3 > c2) {
      naHeadingDeg = fmodf(s.substring(0, c1).toFloat() + 360.0f, 360.0f);
      float tb = s.substring(c1 + 1, c2).toFloat();
      int dist = (int)s.substring(c2 + 1, c3).toInt();

      String rest = s.substring(c3 + 1);
      int p1 = rest.indexOf('|');
      int p2 = (p1 >= 0) ? rest.indexOf('|', p1 + 1) : -1;
      int p3 = (p2 >= 0) ? rest.indexOf('|', p2 + 1) : -1;

      String dest    = (p1 >= 0) ? rest.substring(0, p1) : rest;
      String step    = (p1 >= 0 && p2 > p1) ? rest.substring(p1 + 1, p2) : ((p1 >= 0) ? rest.substring(p1 + 1) : "");
      String transit = (p2 >= 0 && p3 > p2) ? rest.substring(p2 + 1, p3) : ((p2 >= 0) ? rest.substring(p2 + 1) : "");
      String curLoc  = (p3 >= 0) ? rest.substring(p3 + 1) : "";

      dest.trim(); step.trim(); transit.trim(); curLoc.trim();

      if (tb >= 0.0f && dest.length() > 0 && dest != "-") {
        naTargetBrgDeg = fmodf(tb + 360.0f, 360.0f);
        naHasTarget = true;
        naDistMeters = (dist < 0) ? 0 : dist;
        naDestName = dest;
      } else if (dest == "-") {
        naHasTarget = false;
      }
      if (step.length() > 0) naStepMsg = step;
      if (transit.length() > 0) naTransitInfo = transit;
      if (curLoc.length() > 0) naCurLoc = curLoc;

      naNavReady = true;
      naNavSyncMs = millis();
    }
    return true;
  }

  return false;
}

// ============================================================
// 물리 업데이트 (물고기·해파리·물결·나침반 스무딩)
// ============================================================
void naUpdate() {
  // 나침반 방위각 부드러운 보간
  float diff = naWrapAngleDiff(naHeadingDeg, naSmoothHeading);
  naSmoothHeading = fmodf(naSmoothHeading + diff * 0.22f + 360.0f, 360.0f);

  if (appMode != MODE_AQUARIUM) return;

  // 키링 흔들면 먹이 자동 투하
  if ((fabsf(imuAx) > 1.35f || fabsf(imuAy) > 1.35f) && millis() - naLastFoodShakeMs > 1600UL) {
    naLastFoodShakeMs = millis();
    naDropFood(4);
  }

  // 물결 원 확장
  for (int i = 0; i < 6; i++) {
    if (!naRipples[i].active) continue;
    naRipples[i].r += 2.2f;
    if (naRipples[i].r > 62.0f) naRipples[i].active = false;
  }

  // 먹이 천천히 가라앉기
  for (int i = 0; i < 8; i++) {
    if (!naFoods[i].active) continue;
    naFoods[i].y += 0.65f;
    naFoods[i].x += sinf(millis() * 0.005f + i) * 0.35f;
    if (naFoods[i].y > 224.0f) naFoods[i].active = false;
  }

  // 거품 상승
  for (int i = 0; i < 8; i++) {
    naBubbles[i].y -= naBubbles[i].spd;
    if (naBubbles[i].y < 36.0f) {
      naBubbles[i].y = 236.0f;
      naBubbles[i].x = (float)random(20, 220);
    }
  }

  // 해파리 유영 (심해 모드)
  for (int i = 0; i < 2; i++) {
    naJellies[i].phase += 0.06f;
    naJellies[i].y += sinf(naJellies[i].phase) * 0.45f;
    naJellies[i].x += cosf(naJellies[i].phase * 0.4f + i) * 0.25f;
    naJellies[i].x = constrain(naJellies[i].x, 38.0f, 202.0f);
    naJellies[i].y = constrain(naJellies[i].y, 70.0f, 195.0f);
  }

  // 물고기 AI (가장 가까운 먹이 > 손가락 터치 지점 > 자유 유영)
  bool fingerAttract = (millis() < naAttrUntilMs);
  for (int i = 0; i < 5; i++) {
    float tx = 0.0f, ty = 0.0f;
    bool hasGoal = false;
    int foodIdx = -1;
    float bestD = 999.0f;

    for (int f = 0; f < 8; f++) {
      if (!naFoods[f].active) continue;
      float d = hypotf(naFoods[f].x - naFishes[i].x, naFoods[f].y - naFishes[i].y);
      if (d < bestD) { bestD = d; foodIdx = f; }
    }

    if (foodIdx >= 0) {
      tx = naFoods[foodIdx].x; ty = naFoods[foodIdx].y; hasGoal = true;
      if (bestD < 12.0f) {
        naFoods[foodIdx].active = false;
        queueNote(880 + i * 80, 20);
      }
    } else if (fingerAttract) {
      tx = naAttrX; ty = naAttrY; hasGoal = true;
    }

    if (hasGoal) {
      float dx = tx - naFishes[i].x;
      float dy = ty - naFishes[i].y;
      float dist = hypotf(dx, dy);
      if (dist > 6.0f) {
        naFishes[i].vx += (dx / dist) * 0.16f;
        naFishes[i].vy += (dy / dist) * 0.16f;
      }
    } else {
      // 살짝 기울기에 맞춰 물결 흐름 반응
      naFishes[i].vx += (-imuAx * 0.03f) + (random(-10, 11) * 0.004f);
      naFishes[i].vy += (imuAy * 0.02f) + (random(-10, 11) * 0.004f);
    }

    float spd = hypotf(naFishes[i].vx, naFishes[i].vy);
    float maxSpd = hasGoal ? 2.6f : 1.55f;
    if (spd > maxSpd) {
      naFishes[i].vx = (naFishes[i].vx / spd) * maxSpd;
      naFishes[i].vy = (naFishes[i].vy / spd) * maxSpd;
    } else if (spd < 0.45f) {
      naFishes[i].vx *= 1.08f;
      if (fabsf(naFishes[i].vx) < 0.25f) naFishes[i].vx = (i % 2 == 0) ? 0.6f : -0.6f;
    }

    naFishes[i].x += naFishes[i].vx;
    naFishes[i].y += naFishes[i].vy;

    if (naFishes[i].x < 22.0f)  { naFishes[i].x = 22.0f;  naFishes[i].vx =  fabsf(naFishes[i].vx); }
    if (naFishes[i].x > 218.0f) { naFishes[i].x = 218.0f; naFishes[i].vx = -fabsf(naFishes[i].vx); }
    if (naFishes[i].y < 52.0f)  { naFishes[i].y = 52.0f;  naFishes[i].vy =  fabsf(naFishes[i].vy); }
    if (naFishes[i].y > 214.0f) { naFishes[i].y = 214.0f; naFishes[i].vy = -fabsf(naFishes[i].vy); }
  }
}

// ============================================================
// 터치 처리 (아쿠아리움 물결 / 내비게이션 탭 & 새로고침)
// ============================================================
void naHandleTouch(bool nowTouch, int tx, int ty) {
  if (appMode == MODE_AQUARIUM && nowTouch && ty >= 40 && ty <= 222) {
    naAttrX = (float)tx;
    naAttrY = (float)ty;
    naAttrUntilMs = millis() + 2600UL;
    if (!naTouching) {
      naSpawnRipple(tx, ty);
      queueNote(660 + (ty % 300), 18);
    }
  }

  if (nowTouch && !naTouching) {
    naTouching = true; naStartX = naLastX = tx; naStartY = naLastY = ty;
  } else if (nowTouch && naTouching) {
    if (appMode == MODE_AQUARIUM && ty >= 40 && ty <= 222 && hypotf(tx - naLastX, ty - naLastY) > 22.0f) {
      naSpawnRipple(tx, ty);
    }
    naLastX = tx; naLastY = ty;
  } else if (!nowTouch && naTouching) {
    naTouching = false;
    bool isTap = (hypotf(naLastX - naStartX, naLastY - naStartY) < 24.0f);
    if (!isTap) return;

    // 좌상단 <메뉴 버튼
    if (naLastX < 76 && naLastY < 34) {
      appMode = MODE_LAUNCHER;
      sfxSwipe();
      return;
    }

    if (appMode == MODE_AQUARIUM) {
      if (naLastY >= 228) {
        if (naLastX < 120) {
          naDropFood(5);
        } else {
          naPondTheme = !naPondTheme;
          prefs.putBool("na_pond", naPondTheme);
          sfxSwipe();
        }
      }
      return;
    }

    if (appMode == MODE_NAV) {
      if (naLastY >= 34 && naLastY <= 64) {
        naNavSubTab = (naLastX < 120) ? 0 : 1;
        sfxClick();
      } else if (naLastY >= 232) {
        sendBleDrawMsg("REQ:V");
        sfxClick();
      } else {
        // 중앙 나침반 영역 탭 시 탭 전환
        naNavSubTab = 1 - naNavSubTab;
        sfxClick();
      }
    }
  }
}

// ============================================================
// 앱 아이콘 렌더링 (18: 아쿠아리움, 19: 나침반 내비)
// ============================================================
void naDrawAppIcon(int cx, int cy, uint8_t id, uint32_t col) {
  if (id == 18) { // 물고기 아이콘
    canvas.fillEllipse(cx - 2, cy, 9, 6, col);
    canvas.fillTriangle(cx + 5, cy, cx + 12, cy - 6, cx + 12, cy + 6, col);
    canvas.fillCircle(cx - 6, cy - 1, 1, TFT_BLACK);
  } else if (id == 19) { // 나침반 화살표 아이콘
    canvas.drawCircle(cx, cy, 11, col);
    canvas.fillTriangle(cx, cy - 8, cx - 4, cy + 1, cx + 4, cy + 1, 0xFB7185U);
    canvas.fillTriangle(cx, cy + 8, cx - 4, cy + 1, cx + 4, cy + 1, TFT_WHITE);
  }
}

// ============================================================
// 화면 1: 심해 아쿠아리움 & 손가락 물결 연못
// ============================================================
void naDrawAquariumScreen(uint32_t frame) {
  if (!naPondTheme) {
    // 딥 오션 배경
    canvas.fillRect(0, 0, 240, 95, 0x051428U);
    canvas.fillRect(0, 95, 240, 100, 0x040D1DU);
    canvas.fillRect(0, 195, 240, 85, 0x030812U);

    // 바닥 해초 흔들림
    for (int s = 0; s < 5; s++) {
      int bx = 26 + s * 48;
      int sway = (int)(sinf(frame * 0.08f + s) * 6.0f);
      canvas.drawLine(bx, 228, bx + sway, 202, 0x15803DU);
      canvas.drawLine(bx + 1, 228, bx + 1 + sway, 202, 0x22C55EU);
    }

    // 올라가는 기포
    for (int i = 0; i < 8; i++) {
      canvas.drawCircle((int)naBubbles[i].x, (int)naBubbles[i].y, naBubbles[i].r, 0x38BDF8U);
    }

    // 네온 해파리 2마리
    for (int i = 0; i < 2; i++) {
      int jx = (int)naJellies[i].x, jy = (int)naJellies[i].y;
      int pulse = (int)(sinf(naJellies[i].phase) * 2.0f);
      canvas.fillArc(jx, jy, 14 + pulse, 0, 180, 360, naJellies[i].col);
      canvas.fillCircle(jx, jy - 4, 4, TFT_WHITE);
      for (int t = -2; t <= 2; t++) {
        int tx = jx + t * 5;
        int sw = (int)(sinf(naJellies[i].phase + t) * 3.0f);
        canvas.drawLine(tx, jy, tx + sw, jy + 16, naJellies[i].col);
      }
    }
  } else {
    // 맑은 에메랄드 연못 배경 + 연잎
    canvas.fillRect(0, 0, 240, 280, 0x062925U);
    canvas.fillCircle(36, 72, 20, 0x15803DU);
    canvas.fillTriangle(36, 72, 56, 62, 56, 82, 0x062925U);
    canvas.fillCircle(206, 184, 22, 0x166534U);
    canvas.fillTriangle(206, 184, 184, 174, 184, 194, 0x062925U);
    // 연꽃 포인트
    canvas.fillCircle(202, 176, 5, 0xF472B6U);
    canvas.fillCircle(202, 176, 2, 0xFEF08AU);
  }

  // 먹이 알갱이
  for (int i = 0; i < 8; i++) {
    if (naFoods[i].active) {
      canvas.fillCircle((int)naFoods[i].x, (int)naFoods[i].y, 3, 0xFACC15U);
      canvas.fillCircle((int)naFoods[i].x, (int)naFoods[i].y, 1, TFT_WHITE);
    }
  }

  // 열대어 / 비단잉어 5마리
  for (int i = 0; i < 5; i++) {
    int fx = (int)naFishes[i].x, fy = (int)naFishes[i].y;
    int dir = (naFishes[i].vx >= 0.0f) ? 1 : -1;
    int sz = naFishes[i].size;
    int wag = (int)(sinf(frame * 0.35f + i * 1.3f) * 3.0f);
    uint32_t bCol = naPondTheme ? ((i % 2 == 0) ? 0xF97316U : 0xF8FAFCU) : naFishes[i].bodyCol;
    uint32_t fCol = naPondTheme ? 0xEF4444U : naFishes[i].finCol;

    // 꼬리지느러미
    canvas.fillTriangle(fx - dir * (sz - 2), fy,
                        fx - dir * (sz + 7), fy - 5 + wag,
                        fx - dir * (sz + 7), fy + 5 + wag, fCol);
    // 몸통
    canvas.fillEllipse(fx, fy, sz, max(4, sz - 3), bCol);
    if (naPondTheme) canvas.fillCircle(fx - dir * 2, fy, 3, fCol); // 코이 무늬
    // 눈
    canvas.fillCircle(fx + dir * (sz / 2), fy - 1, 2, TFT_BLACK);
    canvas.fillCircle(fx + dir * (sz / 2), fy - 2, 1, TFT_WHITE);
  }

  // 터치 동심원 물결
  for (int i = 0; i < 6; i++) {
    if (!naRipples[i].active) continue;
    int r = (int)naRipples[i].r;
    uint32_t rc = (r < 32) ? 0xBAE6FDU : 0x38BDF8U;
    canvas.drawCircle((int)naRipples[i].x, (int)naRipples[i].y, r, rc);
    if (r > 10) canvas.drawCircle((int)naRipples[i].x, (int)naRipples[i].y, r - 8, 0x0284C7U);
  }

  drawStatusBar(true);

  // 하단 컨트롤 바
  canvas.fillRoundRect(16,  230, 100, 32, 12, 0x0284C7U);
  canvas.fillRoundRect(124, 230, 100, 32, 12, 0x0F766EU);
  canvas.setFont(&lgfx::fonts::efontKR_12);
  canvas.setTextDatum(MC_DATUM);
  canvas.setTextColor(TFT_WHITE);
  canvas.drawString("먹이 주기", 66, 246);
  canvas.drawString(naPondTheme ? "심해 모드" : "연못 모드", 174, 246);
}

// ============================================================
// 화면 2: 디지털 나침반 & 네이버지도 스타일 대중교통 길찾기
// ============================================================
void naDrawNavScreen(uint32_t frame) {
  canvas.fillScreen(0x070B14U);
  drawStatusBar(true);

  // 상단 2개 서브탭 (방향 나침반 / 대중교통 안내)
  canvas.fillRoundRect(16,  35, 100, 26, 10, naNavSubTab == 0 ? 0x059669U : 0x1E293BU);
  canvas.fillRoundRect(124, 35, 100, 26, 10, naNavSubTab == 1 ? 0x059669U : 0x1E293BU);
  canvas.setFont(&lgfx::fonts::efontKR_12);
  canvas.setTextDatum(MC_DATUM);
  canvas.setTextColor(naNavSubTab == 0 ? TFT_WHITE : 0x94A3B8U);
  canvas.drawString("나침반 길찾기", 66, 48);
  canvas.setTextColor(naNavSubTab == 1 ? TFT_WHITE : 0x94A3B8U);
  canvas.drawString("대중교통 경로", 174, 48);

  if (naNavSubTab == 0) {
    // 현재 위치 한 줄
    canvas.setFont(&lgfx::fonts::efontKR_12);
    canvas.setTextDatum(TC_DATUM);
    canvas.setTextColor(0x94A3B8U);
    canvas.drawString(naCurLoc, 120, 66);

    // 디지털 나침반 원판 (중심: 120, 134, 반지름: 46)
    int cx = 120, cy = 134, R = 46;
    canvas.drawCircle(cx, cy, R, 0x334155U);
    canvas.drawCircle(cx, cy, R - 10, 0x1E293BU);

    // N / E / S / W 방위 마커 (현재 헤딩에 따라 회전!)
    const char* dirs[4] = { "N", "E", "S", "W" };
    for (int i = 0; i < 4; i++) {
      float deg = (i * 90.0f) - naSmoothHeading;
      float rad = (deg - 90.0f) * 3.14159265f / 180.0f;
      int lx = cx + (int)(cosf(rad) * (R - 5));
      int ly = cy + (int)(sinf(rad) * (R - 5));
      canvas.setFont(&lgfx::fonts::Font0);
      canvas.setTextDatum(MC_DATUM);
      canvas.setTextColor(i == 0 ? 0xFB7185U : 0x94A3B8U);
      canvas.drawString(dirs[i], lx, ly);
    }

    // 목적지가 있으면 목적지 방향(초록 네이버 화살표), 없으면 북쪽 방향 화살표!
    float arrowDeg = naHasTarget ? (naTargetBrgDeg - naSmoothHeading) : (-naSmoothHeading);
    float rad = (arrowDeg - 90.0f) * 3.14159265f / 180.0f;
    float perp = rad + 1.5707963f;

    int tipX  = cx + (int)(cosf(rad) * 30.0f);
    int tipY  = cy + (int)(sinf(rad) * 30.0f);
    int leftX = cx - (int)(cosf(rad) * 14.0f) + (int)(cosf(perp) * 13.0f);
    int leftY = cy - (int)(sinf(rad) * 14.0f) + (int)(sinf(perp) * 13.0f);
    int rgtX  = cx - (int)(cosf(rad) * 14.0f) - (int)(cosf(perp) * 13.0f);
    int rgtY  = cy - (int)(sinf(rad) * 14.0f) - (int)(sinf(perp) * 13.0f);

    uint32_t arrCol = naHasTarget ? 0x22C55EU : 0x38BDF8U;
    canvas.fillTriangle(tipX, tipY, leftX, leftY, rgtX, rgtY, arrCol);
    canvas.fillCircle(cx, cy, 4, TFT_WHITE);

    // 하단 목적지 · 거리 · 안내 카드 (네이버 지도 배너 느낌)
    canvas.fillRoundRect(16, 186, 208, 44, 12, 0x111C2EU);
    canvas.drawRoundRect(16, 186, 208, 44, 12, naHasTarget ? 0x22C55EU : 0x334155U);

    canvas.setFont(&lgfx::fonts::efontKR_12);
    canvas.setTextDatum(TL_DATUM);
    canvas.setTextColor(0x4ADE80U);
    String dTitle = naDestName;
    if (dTitle.length() > 18) dTitle = dTitle.substring(0, 18);
    canvas.drawString(dTitle, 24, 192);

    if (naHasTarget) {
      char distBuf[18];
      if (naDistMeters >= 1000) snprintf(distBuf, sizeof(distBuf), "%.1fkm", naDistMeters / 1000.0f);
      else snprintf(distBuf, sizeof(distBuf), "%dm", naDistMeters);
      canvas.setTextDatum(TR_DATUM);
      canvas.setTextColor(0xFACC15U);
      canvas.drawString(distBuf, 216, 192);
    }

    canvas.setFont(&lgfx::fonts::efontKR_12);
    canvas.setTextDatum(TL_DATUM);
    canvas.setTextColor(TFT_WHITE);
    String st = naStepMsg;
    if (st.length() > 26) st = st.substring(0, 26);
    canvas.drawString(st, 24, 210);

  } else {
    // 탭 2: 대중교통 & 상세 경로 안내 카드
    canvas.fillRoundRect(16, 70, 208, 46, 12, 0x151D2EU);
    canvas.setFont(&lgfx::fonts::efontKR_12);
    canvas.setTextDatum(TL_DATUM);
    canvas.setTextColor(0x38BDF8U);
    canvas.drawString("현재 위치", 24, 76);
    canvas.setFont(&lgfx::fonts::efontKR_16);
    canvas.setTextColor(TFT_WHITE);
    canvas.drawString(naCurLoc, 24, 93);

    canvas.fillRoundRect(16, 122, 208, 52, 12, 0x11241DU);
    canvas.drawRoundRect(16, 122, 208, 52, 12, 0x22C55EU);
    canvas.setFont(&lgfx::fonts::efontKR_12);
    canvas.setTextColor(0x4ADE80U);
    canvas.drawString("대중교통 (버스 · 지하철)", 24, 129);
    canvas.setFont(&lgfx::fonts::efontKR_16);
    canvas.setTextColor(TFT_WHITE);
    canvas.drawString(naTransitInfo, 24, 148);

    canvas.fillRoundRect(16, 180, 208, 48, 12, 0x151D2EU);
    canvas.setFont(&lgfx::fonts::efontKR_12);
    canvas.setTextColor(0xFACC15U);
    canvas.drawString("다음 이동 안내", 24, 186);
    canvas.setTextColor(0xE2E8F0U);
    canvas.drawString(naStepMsg, 24, 204);
  }

  // 하단 새로고침 버튼
  canvas.fillRoundRect(46, 236, 148, 28, 14, 0x059669U);
  canvas.setFont(&lgfx::fonts::efontKR_12);
  canvas.setTextDatum(MC_DATUM);
  canvas.setTextColor(TFT_WHITE);
  canvas.drawString(naNavReady ? "경로·나침반 새로고침" : "어플에서 경로 받기", 120, 250);
}
```
