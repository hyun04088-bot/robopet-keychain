#pragma once
// ============================================================
// RoboPet / DUO RING 오락실 확장 모듈: 디펜스 게임 2종
//   13) 클래식 타워 디펜스 (S자 경로 · 화염포/번개탑/얼음탑 건설·강화·2배속)
//   14) 캐슬 디펜스 (성벽 방어 · 터치 화염/번개 마법 · 전체 빙결 · 성벽 수리)
// 위치: keychain_pet/defense_games.h
// ============================================================

static bool dgTouching = false;
static int  dgStartX = 0, dgStartY = 0, dgLastX = 0, dgLastY = 0;

// ============================================================
// PART A. ⑬ 클래식 타워 디펜스 (MG_TOWER_DEF)
// ============================================================
struct TdPoint { float x, y; };

static const int TD_WP_COUNT = 6;
static const TdPoint TD_WAYPOINTS[TD_WP_COUNT] = {
  {   0.0f,  60.0f },
  { 198.0f,  60.0f },
  { 198.0f, 124.0f },
  {  42.0f, 124.0f },
  {  42.0f, 188.0f },
  { 226.0f, 188.0f }
};

static const int TD_SLOT_COUNT = 6;
static const TdPoint TD_SLOTS[TD_SLOT_COUNT] = {
  {  52.0f,  92.0f },
  { 108.0f,  92.0f },
  { 162.0f,  92.0f },
  {  86.0f, 156.0f },
  { 142.0f, 156.0f },
  { 198.0f, 156.0f }
};

// 타워 타입: 0=빈슬롯, 1=화염포(범위폭발), 2=번개탑(연쇄낙뢰), 3=얼음탑(감속+냉기)
static const int TD_BUILD_COST[4] = { 0, 40, 55, 45 };
static const char* TD_TOWER_NAME[4] = { "빈터", "화염포", "번개탑", "얼음탑" };

struct TdTower {
  uint8_t  type;
  uint8_t  level;   // 1..3
  uint16_t cdTick;
  uint16_t fireVis; // 발사 반짝임 타이머
};

struct TdEnemy {
  float    x, y;
  uint8_t  wpIdx;
  uint8_t  kind;     // 0:슬라임, 1:고블린(빠름), 2:골렘(튼튼), 3:보스
  int      hp, maxHp;
  float    spd;
  uint16_t slowTick; // 빙결 감속 남은 틱
  bool     active;
};

struct TdProj {
  float   x, y, vx, vy;
  uint8_t type;   // 1:화염구, 3:얼음탄
  int     dmg;
  int     targetIdx;
  bool    active;
};

static int      tdState        = 0; // 0:READY, 1:PLAY, 2:OVER
static int      tdWave         = 1;
static int      tdBestWave     = 0;
static int      tdGold         = 100;
static int      tdLives        = 10;
static int      tdKills        = 0;
static int      tdSelectedSlot = -1;
static bool     tdSpeed2x      = false;
static int      tdToSpawn      = 0;
static uint16_t tdSpawnCd      = 0;
static uint16_t tdWavePause    = 0;
static unsigned long tdOverMs  = 0;
static String   tdToast        = "";
static unsigned long tdToastUntilMs = 0;

static TdTower tdTowers[TD_SLOT_COUNT];
static TdEnemy tdEnemies[16];
static TdProj  tdProjs[14];

static int tdGetUpgradeCost(const TdTower& t) {
  return (t.level == 1) ? 50 : 85;
}

static int tdGetSellValue(const TdTower& t) {
  int spent = TD_BUILD_COST[t.type];
  if (t.level >= 2) spent += 50;
  if (t.level >= 3) spent += 85;
  return (spent * 70) / 100;
}

static float tdGetRange(const TdTower& t) {
  float base = (t.type == 1) ? 62.0f : ((t.type == 2) ? 74.0f : 66.0f);
  return base + (t.level - 1) * 10.0f;
}

static int tdGetDamage(const TdTower& t) {
  if (t.type == 1) return 18 + (t.level - 1) * 14; // 화염 범위딜
  if (t.type == 2) return 22 + (t.level - 1) * 15; // 번개 연쇄딜
  return 10 + (t.level - 1) * 8;                   // 얼음 감속딜
}

static uint16_t tdGetCooldown(const TdTower& t) {
  if (t.type == 1) return (uint16_t)max(18, 40 - (t.level - 1) * 6);
  if (t.type == 2) return (uint16_t)max(20, 44 - (t.level - 1) * 7);
  return (uint16_t)max(16, 34 - (t.level - 1) * 5);
}

static void tdStartWave(int w) {
  tdWave = w;
  tdToSpawn = 6 + w * 2;
  if (tdToSpawn > 24) tdToSpawn = 24;
  tdSpawnCd = 15;
  tdWavePause = 0;
  tdToast = (w % 3 == 0) ? ("BOSS WAVE " + String(w) + "!") : ("WAVE " + String(w) + " 시작!");
  tdToastUntilMs = millis() + 1800UL;
}

void tdReset(bool startNow) {
  tdWave = 1;
  tdGold = 105;
  tdLives = 10;
  tdKills = 0;
  tdSelectedSlot = 0;
  tdSpeed2x = false;
  tdToSpawn = 0;
  tdSpawnCd = 0;
  tdWavePause = 0;
  for (int i = 0; i < TD_SLOT_COUNT; i++) tdTowers[i] = { 0, 0, 0, 0 };
  for (int i = 0; i < 16; i++) tdEnemies[i].active = false;
  for (int i = 0; i < 14; i++) tdProjs[i].active = false;
  tdState = startNow ? 1 : 0;
  pfxClear();
  if (startNow) {
    tdStartWave(1);
    sfxJump();
    bgmSetTrack(BGM_SPACE_ACTION);
  } else {
    bgmSetTrack(BGM_NONE);
  }
}

static void tdDamageEnemy(int idx, int dmg, bool applySlow, uint32_t sparkCol) {
  if (idx < 0 || idx >= 16 || !tdEnemies[idx].active) return;
  tdEnemies[idx].hp -= dmg;
  if (applySlow && tdEnemies[idx].slowTick < 85) tdEnemies[idx].slowTick = 85;
  if (tdEnemies[idx].hp <= 0) {
    float ex = tdEnemies[idx].x, ey = tdEnemies[idx].y;
    uint8_t k = tdEnemies[idx].kind;
    tdEnemies[idx].active = false;
    tdKills++;
    int gGain = (k == 3) ? 45 : ((k == 2) ? 18 : ((k == 1) ? 12 : 10));
    tdGold += gGain;
    pfxExplosion(ex, ey, (k == 3) ? 0xFACC15U : 0xFEF08AU, sparkCol);
    queueNote((k == 3) ? 1320 : 980, 26);
  } else {
    pfxSpark(tdEnemies[idx].x, tdEnemies[idx].y, sparkCol);
  }
}

static void tdStepPhysics() {
  // 1) 웨이브 스폰 처리
  if (tdToSpawn > 0) {
    if (tdSpawnCd > 0) {
      tdSpawnCd--;
    } else {
      for (int i = 0; i < 16; i++) {
        if (!tdEnemies[i].active) {
          bool isBoss = (tdWave % 3 == 0 && tdToSpawn == 1);
          uint8_t k = 0;
          if (isBoss) k = 3;
          else if (tdWave >= 3 && (tdToSpawn % 4 == 0)) k = 2;
          else if (tdWave >= 2 && (tdToSpawn % 3 == 0)) k = 1;

          int baseHp = 26 + tdWave * 16;
          int mHp = isBoss ? (baseHp * 4) : ((k == 2) ? (baseHp * 2) : ((k == 1) ? (baseHp * 8) / 10 : baseHp));
          float mSpd = isBoss ? 0.58f : ((k == 1) ? 1.38f : ((k == 2) ? 0.68f : 0.96f));
          mSpd += min(0.45f, tdWave * 0.03f);

          tdEnemies[i] = { TD_WAYPOINTS[0].x, TD_WAYPOINTS[0].y, 1, k, mHp, mHp, mSpd, 0, true };
          tdToSpawn--;
          tdSpawnCd = (uint16_t)max(16, 36 - tdWave * 2);
          break;
        }
      }
    }
  } else {
    // 남은 적이 없으면 다음 웨이브 대기 후 자동 시작
    bool anyAlive = false;
    for (int i = 0; i < 16; i++) if (tdEnemies[i].active) { anyAlive = true; break; }
    if (!anyAlive) {
      if (tdWavePause == 0) {
        tdWavePause = 70;
        int coinBonus = (tdWave % 3 == 0) ? 15 : 5;
        mgTamaCoins += (uint32_t)coinBonus;
        mgSaveTama();
        tdGold += 25 + tdWave * 5;
        if (tdWave > tdBestWave) {
          tdBestWave = tdWave;
          prefs.putInt("g_td", tdBestWave);
        }
        pfxMagicBurst(120, 124, 0xFACC15U);
        sfxHappy();
      } else {
        tdWavePause--;
        if (tdWavePause == 0) tdStartWave(tdWave + 1);
      }
    }
  }

  // 2) 적 이동 & 성문 도착 판정
  for (int i = 0; i < 16; i++) {
    TdEnemy& e = tdEnemies[i];
    if (!e.active) continue;
    float curSpd = e.spd;
    if (e.slowTick > 0) {
      e.slowTick--;
      curSpd *= 0.48f;
    }
    const TdPoint& dst = TD_WAYPOINTS[e.wpIdx];
    float dx = dst.x - e.x;
    float dy = dst.y - e.y;
    float dist = hypotf(dx, dy);
    if (dist <= curSpd + 0.5f) {
      e.x = dst.x; e.y = dst.y;
      e.wpIdx++;
      if (e.wpIdx >= TD_WP_COUNT) {
        e.active = false;
        int dmgGate = (e.kind == 3) ? 3 : 1;
        tdLives = max(0, tdLives - dmgGate);
        pfxExplosion(224, 188, 0xFFFFFFU, 0xEF4444U);
        pfxFlash(0xEF4444U, 3);
        sfxCrash();
        if (tdLives <= 0) {
          tdState = 2;
          tdOverMs = millis();
          if (tdWave > tdBestWave) {
            tdBestWave = tdWave;
            prefs.putInt("g_td", tdBestWave);
          }
          bgmSetTrack(BGM_NONE);
          return;
        }
      }
    } else {
      e.x += (dx / dist) * curSpd;
      e.y += (dy / dist) * curSpd;
    }
  }

  // 3) 타워 조준 및 공격
  for (int s = 0; s < TD_SLOT_COUNT; s++) {
    TdTower& tw = tdTowers[s];
    if (tw.type == 0) continue;
    if (tw.fireVis > 0) tw.fireVis--;
    if (tw.cdTick > 0) { tw.cdTick--; continue; }

    float range = tdGetRange(tw);
    float sx = TD_SLOTS[s].x, sy = TD_SLOTS[s].y;

    // 가장 성문에 가까운(wpIdx 높은) 적 우선 타겟팅
    int bestIdx = -1;
    int bestProg = -1;
    for (int i = 0; i < 16; i++) {
      if (!tdEnemies[i].active) continue;
      float d = hypotf(tdEnemies[i].x - sx, tdEnemies[i].y - sy);
      if (d <= range) {
        int prog = (int)tdEnemies[i].wpIdx * 1000 - (int)hypotf(TD_WAYPOINTS[tdEnemies[i].wpIdx].x - tdEnemies[i].x,
                                                                 TD_WAYPOINTS[tdEnemies[i].wpIdx].y - tdEnemies[i].y);
        if (prog > bestProg) { bestProg = prog; bestIdx = i; }
      }
    }

    if (bestIdx < 0) continue;
    tw.cdTick = tdGetCooldown(tw);
    tw.fireVis = 7;
    int dmg = tdGetDamage(tw);

    if (tw.type == 2) {
      // ⚡ 번개탑: 즉발 지그재그 번개 + 근처 1체 연쇄 낙뢰!
      float tx = tdEnemies[bestIdx].x, ty = tdEnemies[bestIdx].y;
      pfxLightning((int)sx, (int)sy - 6, (int)tx, (int)ty, 0x38BDF8U);
      queueNote(1380, 18);
      tdDamageEnemy(bestIdx, dmg, false, 0x38BDF8U);

      // 연쇄 타겟 찾기
      int chainIdx = -1;
      float bestChainD = 48.0f;
      for (int j = 0; j < 16; j++) {
        if (j == bestIdx || !tdEnemies[j].active) continue;
        float cd = hypotf(tdEnemies[j].x - tx, tdEnemies[j].y - ty);
        if (cd < bestChainD) { bestChainD = cd; chainIdx = j; }
      }
      if (chainIdx >= 0) {
        pfxLightning((int)tx, (int)ty, (int)tdEnemies[chainIdx].x, (int)tdEnemies[chainIdx].y, 0xFEF08AU);
        tdDamageEnemy(chainIdx, (dmg * 65) / 100, false, 0xFEF08AU);
      }
    } else {
      // 🔥 화염포 / ❄️ 얼음탑: 투사체 발사
      for (int p = 0; p < 14; p++) {
        if (!tdProjs[p].active) {
          float dx = tdEnemies[bestIdx].x - sx;
          float dy = tdEnemies[bestIdx].y - sy;
          float d = max(1.0f, hypotf(dx, dy));
          float pSpd = (tw.type == 1) ? 4.8f : 5.6f;
          tdProjs[p] = { sx, sy - 4.0f, (dx / d) * pSpd, (dy / d) * pSpd, tw.type, dmg, bestIdx, true };
          if (tw.type == 1) { pfxFireBurst(sx, sy - 6.0f); queueNote(520, 18); }
          else { queueNote(880, 16); }
          break;
        }
      }
    }
  }

  // 4) 투사체 이동 및 명중 처리
  for (int p = 0; p < 14; p++) {
    TdProj& pr = tdProjs[p];
    if (!pr.active) continue;

    // 대상이 살아있으면 부드럽게 유도
    if (pr.targetIdx >= 0 && pr.targetIdx < 16 && tdEnemies[pr.targetIdx].active) {
      float dx = tdEnemies[pr.targetIdx].x - pr.x;
      float dy = tdEnemies[pr.targetIdx].y - pr.y;
      float d = hypotf(dx, dy);
      if (d < 10.0f) {
        float hx = tdEnemies[pr.targetIdx].x, hy = tdEnemies[pr.targetIdx].y;
        pr.active = false;
        if (pr.type == 1) {
          // 화염 범위 폭발!
          pfxExplosion(hx, hy, 0xFEF08AU, 0xFB923CU);
          for (int e = 0; e < 16; e++) {
            if (!tdEnemies[e].active) continue;
            float ed = hypotf(tdEnemies[e].x - hx, tdEnemies[e].y - hy);
            if (ed <= 28.0f) tdDamageEnemy(e, (e == pr.targetIdx) ? pr.dmg : (pr.dmg * 60) / 100, false, 0xFB923CU);
          }
        } else {
          // 얼음 감속 파동!
          pfxSpark(hx, hy, 0x22E8FFU);
          for (int e = 0; e < 16; e++) {
            if (!tdEnemies[e].active) continue;
            if (hypotf(tdEnemies[e].x - hx, tdEnemies[e].y - hy) <= 24.0f) {
              tdDamageEnemy(e, pr.dmg, true, 0x22E8FFU);
            }
          }
        }
        continue;
      }
      float spd = hypotf(pr.vx, pr.vy);
      pr.vx = (dx / d) * spd;
      pr.vy = (dy / d) * spd;
    }

    pr.x += pr.vx;
    pr.y += pr.vy;
    if (pr.x < 0 || pr.x > 240 || pr.y < 28 || pr.y > 230) pr.active = false;
  }
}

// ============================================================
// PART B. ⑭ 캐슬 디펜스 (MG_CASTLE_DEF)
// ============================================================
struct CdEnemy {
  float    x, y, vx, spd;
  int      hp, maxHp;
  uint8_t  kind;     // 0:오크, 1:박쥐(지그재그), 2:폭탄병, 3:거대트롤(보스)
  uint16_t slowTick;
  uint16_t atkCd;
  bool     active;
};

struct CdArrow {
  float x, y, vx, vy;
  bool  active;
};

static int      cdState       = 0; // 0:READY, 1:PLAY, 2:OVER
static int      cdWave        = 1;
static int      cdKills       = 0;
static int      cdBestKills   = 0;
static int      cdWallHp      = 100;
static float    cdMana        = 50.0f;
static uint8_t  cdActiveSpell = 0; // 0:화염 폭발(무료), 1:천둥 낙뢰(20MP)
static int      cdToSpawn     = 0;
static uint16_t cdSpawnCd     = 0;
static uint16_t cdWavePause   = 0;
static uint16_t cdArcherCd    = 0;
static unsigned long cdFireCdMs = 0;
static unsigned long cdOverMs   = 0;
static String   cdToast       = "";
static unsigned long cdToastUntilMs = 0;

static CdEnemy cdEnemies[16];
static CdArrow cdArrows[8];

static void cdStartWave(int w) {
  cdWave = w;
  cdToSpawn = 7 + w * 2;
  if (cdToSpawn > 24) cdToSpawn = 24;
  cdSpawnCd = 18;
  cdWavePause = 0;
  cdToast = (w % 3 == 0) ? ("BOSS WAVE " + String(w) + "!") : ("WAVE " + String(w) + " 침공!");
  cdToastUntilMs = millis() + 1800UL;
}

void cdReset(bool startNow) {
  cdWave = 1;
  cdKills = 0;
  cdWallHp = 100;
  cdMana = 60.0f;
  cdActiveSpell = 0;
  cdToSpawn = 0;
  cdSpawnCd = 0;
  cdWavePause = 0;
  cdArcherCd = 20;
  for (int i = 0; i < 16; i++) cdEnemies[i].active = false;
  for (int i = 0; i < 8; i++) cdArrows[i].active = false;
  cdState = startNow ? 1 : 0;
  pfxClear();
  if (startNow) {
    cdStartWave(1);
    sfxJump();
    bgmSetTrack(BGM_BOSS_BATTLE);
  } else {
    bgmSetTrack(BGM_NONE);
  }
}

static void cdDamageEnemy(int idx, int dmg, bool freeze, uint32_t col) {
  if (idx < 0 || idx >= 16 || !cdEnemies[idx].active) return;
  cdEnemies[idx].hp -= dmg;
  if (freeze) cdEnemies[idx].slowTick = 110;
  if (cdEnemies[idx].hp <= 0) {
    float ex = cdEnemies[idx].x, ey = cdEnemies[idx].y;
    uint8_t k = cdEnemies[idx].kind;
    cdEnemies[idx].active = false;
    cdKills++;
    cdMana = min(100.0f, cdMana + (k == 3 ? 25.0f : 7.0f));
    if (cdKills > cdBestKills) {
      cdBestKills = cdKills;
      prefs.putInt("g_cd", cdBestKills);
    }
    pfxExplosion(ex, ey, (k == 3) ? 0xFACC15U : 0xFEF08AU, col);
    queueNote((k == 3) ? 1320 : 940, 22);
  } else {
    pfxSpark(cdEnemies[idx].x, cdEnemies[idx].y, col);
  }
}

static void cdCastAtPoint(int tx, int ty) {
  unsigned long now = millis();
  if (cdActiveSpell == 0) {
    // 🔥 무료 화염 폭발 마법 (짧은 0.24초 쿨타임)
    if (now < cdFireCdMs) return;
    cdFireCdMs = now + 240UL;
    pfxExplosion((float)tx, (float)ty, 0xFEF08AU, 0xFB923CU);
    pfxFireBurst((float)tx, (float)ty);
    queueNote(480, 22); queueNote(700, 24);
    for (int i = 0; i < 16; i++) {
      if (!cdEnemies[i].active) continue;
      if (hypotf(cdEnemies[i].x - (float)tx, cdEnemies[i].y - (float)ty) <= 34.0f) {
        cdDamageEnemy(i, 22, false, 0xFB923CU);
      }
    }
  } else {
    // ⚡ 천둥 낙뢰 마법 (20MP · 광역 고데미지 + 연쇄 2체)
    if (cdMana < 20.0f) {
      cdToast = "마나 부족! (20MP 필요)";
      cdToastUntilMs = now + 1100UL;
      sfxGrumpy();
      return;
    }
    cdMana -= 20.0f;
    pfxLightning(tx + (int)random(-16, 17), 30, tx, ty, 0x38BDF8U);
    pfxFlash(0x38BDF8U, 2);
    queueNote(1480, 24); queueNote(1040, 32);
    int hitCount = 0;
    for (int i = 0; i < 16; i++) {
      if (!cdEnemies[i].active) continue;
      float d = hypotf(cdEnemies[i].x - (float)tx, cdEnemies[i].y - (float)ty);
      if (d <= 44.0f) {
        if (hitCount > 0 && hitCount <= 2) {
          pfxLightning(tx, ty, (int)cdEnemies[i].x, (int)cdEnemies[i].y, 0xFEF08AU);
        }
        cdDamageEnemy(i, 52, false, 0x38BDF8U);
        hitCount++;
      }
    }
  }
}

static void cdCastGlobalFrost() {
  if (cdMana < 35.0f) {
    cdToast = "마나 부족! (빙결 35MP)";
    cdToastUntilMs = millis() + 1100UL;
    sfxGrumpy();
    return;
  }
  cdMana -= 35.0f;
  pfxMagicBurst(120, 120, 0x22E8FFU);
  pfxFlash(0x22E8FFU, 3);
  pfxShake(5, 3);
  sfxCoupleAlert();
  for (int i = 0; i < 16; i++) {
    if (cdEnemies[i].active) cdDamageEnemy(i, 28, true, 0x22E8FFU);
  }
  cdToast = "전 화면 빙결 파동!";
  cdToastUntilMs = millis() + 1300UL;
}

static void cdCastWallRepair() {
  if (cdMana < 40.0f) {
    cdToast = "마나 부족! (수리 40MP)";
    cdToastUntilMs = millis() + 1100UL;
    sfxGrumpy();
    return;
  }
  if (cdWallHp >= 100) {
    cdToast = "성벽 체력이 이미 최대입니다";
    cdToastUntilMs = millis() + 1100UL;
    sfxClick();
    return;
  }
  cdMana -= 40.0f;
  cdWallHp = min(100, cdWallHp + 28);
  pfxMagicBurst(120, 204, 0x4ADE80U);
  pfxFlash(0x4ADE80U, 2);
  sfxHappy();
  cdToast = "성벽 +28% 수리 완료!";
  cdToastUntilMs = millis() + 1300UL;
}

static void cdStepPhysics() {
  // 마나 자연 회복
  cdMana = min(100.0f, cdMana + 0.14f);

  // 웨이브 스폰
  if (cdToSpawn > 0) {
    if (cdSpawnCd > 0) {
      cdSpawnCd--;
    } else {
      for (int i = 0; i < 16; i++) {
        if (!cdEnemies[i].active) {
          bool isBoss = (cdWave % 3 == 0 && cdToSpawn == 1);
          uint8_t k = 0;
          if (isBoss) k = 3;
          else if (cdWave >= 3 && (cdToSpawn % 4 == 0)) k = 2;
          else if (cdWave >= 2 && (cdToSpawn % 3 == 0)) k = 1;

          int baseHp = 24 + cdWave * 14;
          int mHp = isBoss ? (baseHp * 5) : ((k == 2) ? (baseHp * 13) / 10 : ((k == 1) ? (baseHp * 7) / 10 : baseHp));
          float mSpd = isBoss ? 0.42f : ((k == 1) ? 1.15f : ((k == 2) ? 0.85f : 0.68f));
          mSpd += min(0.35f, cdWave * 0.025f);
          float sx = (float)random(24, 216);
          float vx = (k == 1) ? ((random(0, 2) == 0 ? 1.0f : -1.0f) * 1.1f) : 0.0f;

          cdEnemies[i] = { sx, 36.0f, vx, mSpd, mHp, mHp, k, 0, 20, true };
          cdToSpawn--;
          cdSpawnCd = (uint16_t)max(16, 38 - cdWave * 2);
          break;
        }
      }
    }
  } else {
    bool anyAlive = false;
    for (int i = 0; i < 16; i++) if (cdEnemies[i].active) { anyAlive = true; break; }
    if (!anyAlive) {
      if (cdWavePause == 0) {
        cdWavePause = 68;
        mgTamaCoins += (uint32_t)((cdWave % 3 == 0) ? 16 : 8);
        mgSaveTama();
        cdMana = min(100.0f, cdMana + 25.0f);
        pfxMagicBurst(120, 120, 0xFACC15U);
        sfxHappy();
      } else {
        cdWavePause--;
        if (cdWavePause == 0) cdStartWave(cdWave + 1);
      }
    }
  }

  // 성벽 양옆 감시탑 자동 화살 지원
  if (cdArcherCd > 0) {
    cdArcherCd--;
  } else {
    int bestIdx = -1;
    float bestY = 0.0f;
    for (int i = 0; i < 16; i++) {
      if (cdEnemies[i].active && cdEnemies[i].y > bestY) { bestY = cdEnemies[i].y; bestIdx = i; }
    }
    if (bestIdx >= 0) {
      cdArcherCd = 36;
      static bool leftTower = false;
      leftTower = !leftTower;
      float ax = leftTower ? 28.0f : 212.0f;
      float ay = 194.0f;
      float dx = cdEnemies[bestIdx].x - ax;
      float dy = cdEnemies[bestIdx].y - ay;
      float d = max(1.0f, hypotf(dx, dy));
      for (int a = 0; a < 8; a++) {
        if (!cdArrows[a].active) {
          cdArrows[a] = { ax, ay, (dx / d) * 5.8f, (dy / d) * 5.8f, true };
          break;
        }
      }
    }
  }

  // 화살 이동 및 피격
  for (int a = 0; a < 8; a++) {
    if (!cdArrows[a].active) continue;
    cdArrows[a].x += cdArrows[a].vx;
    cdArrows[a].y += cdArrows[a].vy;
    if (cdArrows[a].x < 0 || cdArrows[a].x > 240 || cdArrows[a].y < 30 || cdArrows[a].y > 205) {
      cdArrows[a].active = false;
      continue;
    }
    for (int i = 0; i < 16; i++) {
      if (!cdEnemies[i].active) continue;
      if (hypotf(cdArrows[a].x - cdEnemies[i].x, cdArrows[a].y - cdEnemies[i].y) < 13.0f) {
        cdArrows[a].active = false;
        cdDamageEnemy(i, 12, false, 0xFEF08AU);
        break;
      }
    }
  }

  // 적 전진 및 성벽 공격
  for (int i = 0; i < 16; i++) {
    CdEnemy& e = cdEnemies[i];
    if (!e.active) continue;
    float mult = 1.0f;
    if (e.slowTick > 0) { e.slowTick--; mult = 0.28f; }

    if (e.y < 188.0f) {
      e.y += e.spd * mult;
      e.x += e.vx * mult;
      if (e.x < 18.0f)  { e.x = 18.0f;  e.vx =  fabsf(e.vx); }
      if (e.x > 222.0f) { e.x = 222.0f; e.vx = -fabsf(e.vx); }
    } else {
      // 성벽 도달 → 공격!
      if (e.kind == 2) {
        // 폭탄병: 성벽 자폭 대미지!
        e.active = false;
        cdWallHp = max(0, cdWallHp - 15);
        pfxExplosion(e.x, 194.0f, 0xFFFFFFU, 0xEF4444U);
        pfxFlash(0xEF4444U, 3);
        sfxCrash();
      } else {
        if (e.atkCd > 0) {
          e.atkCd--;
        } else {
          e.atkCd = (e.slowTick > 0) ? 56 : 32;
          int wDmg = (e.kind == 3) ? 12 : 5;
          cdWallHp = max(0, cdWallHp - wDmg);
          pfxSpark(e.x, 196.0f, 0xEF4444U);
          pfxShake(3, 2);
          queueNote(190, 45);
        }
      }
      if (cdWallHp <= 0) {
        cdState = 2;
        cdOverMs = millis();
        pfxExplosion(120, 198, 0xFEF08AU, 0xEF4444U);
        pfxFlash(0xEF4444U, 4);
        sfxCrash();
        bgmSetTrack(BGM_NONE);
        return;
      }
    }
  }
}

// ============================================================
// 공통 인터페이스 (minigames.h에서 호출)
// ============================================================
void dgInit() {
  tdBestWave  = prefs.getInt("g_td", 0);
  cdBestKills = prefs.getInt("g_cd", 0);
  tdReset(false);
  cdReset(false);
}

bool dgIsActivePlay() {
  if (mgSub == MG_TOWER_DEF && tdState == 1) return true;
  if (mgSub == MG_CASTLE_DEF && cdState == 1) return true;
  return false;
}

void dgUpdate() {
  if (mgSub == MG_TOWER_DEF && tdState == 1) {
    int loops = tdSpeed2x ? 2 : 1;
    for (int k = 0; k < loops; k++) {
      if (tdState == 1) tdStepPhysics();
    }
  } else if (mgSub == MG_CASTLE_DEF && cdState == 1) {
    cdStepPhysics();
  }
}

void dgHandleTouch(bool nowTouch, int tx, int ty) {
  if (nowTouch && !dgTouching) {
    dgTouching = true;
    dgStartX = dgLastX = tx;
    dgStartY = dgLastY = ty;

    // 캐슬 디펜스: 전장 터치 즉시 마법 발사 (반응성 극대화!)
    if (mgSub == MG_CASTLE_DEF && cdState == 1 && ty >= 34 && ty <= 214) {
      cdCastAtPoint(tx, ty);
    }
  } else if (nowTouch && dgTouching) {
    dgLastX = tx; dgLastY = ty;
  } else if (!nowTouch && dgTouching) {
    dgTouching = false;
    bool isTap = (hypotf((float)(dgLastX - dgStartX), (float)(dgLastY - dgStartY)) < 26.0f);
    if (!isTap) return;

    // 좌상단 <허브 뒤로가기 (언제든 안전하게 복귀)
    if (dgLastX < 76 && dgLastY < 34) {
      mgSub = MG_HUB;
      pfxClear();
      bgmSetTrack(BGM_NONE);
      sfxSwipe();
      return;
    }

    // ⑬ 타워 디펜스 터치 처리
    if (mgSub == MG_TOWER_DEF) {
      if (tdState == 0 || (tdState == 2 && millis() - tdOverMs > 450UL)) {
        tdReset(true);
        return;
      }
      if (tdState == 1) {
        // 우상단 배속 토글 버튼 (x > 186, y < 34)
        if (dgLastX >= 184 && dgLastY <= 34) {
          tdSpeed2x = !tdSpeed2x;
          sfxClick();
          return;
        }

        // 하단 건설 / 강화 컨트롤 바 (y >= 224)
        if (dgLastY >= 224 && tdSelectedSlot >= 0 && tdSelectedSlot < TD_SLOT_COUNT) {
          TdTower& tw = tdTowers[tdSelectedSlot];
          if (tw.type == 0) {
            uint8_t pick = (dgLastX < 84) ? 1 : ((dgLastX < 156) ? 2 : 3);
            int cost = TD_BUILD_COST[pick];
            if (tdGold >= cost) {
              tdGold -= cost;
              tw = { pick, 1, 6, 8 };
              pfxMagicBurst(TD_SLOTS[tdSelectedSlot].x, TD_SLOTS[tdSelectedSlot].y,
                            (pick == 1) ? 0xFB923CU : ((pick == 2) ? 0x38BDF8U : 0x22E8FFU));
              sfxHappy();
            } else {
              tdToast = "골드 부족! (" + String(cost) + "G 필요)";
              tdToastUntilMs = millis() + 1200UL;
              sfxGrumpy();
            }
          } else {
            if (dgLastX < 126) {
              // 강화 (Lv.1 -> 2 -> 3)
              if (tw.level < 3) {
                int uCost = tdGetUpgradeCost(tw);
                if (tdGold >= uCost) {
                  tdGold -= uCost;
                  tw.level++;
                  pfxMagicBurst(TD_SLOTS[tdSelectedSlot].x, TD_SLOTS[tdSelectedSlot].y, 0xFACC15U);
                  sfxHappy();
                } else {
                  tdToast = "강화 골드 부족! (" + String(uCost) + "G)";
                  tdToastUntilMs = millis() + 1200UL;
                  sfxGrumpy();
                }
              } else {
                tdToast = "최고 레벨(MAX)입니다!";
                tdToastUntilMs = millis() + 1100UL;
                sfxClick();
              }
            } else {
              // 타워 판매
              int refund = tdGetSellValue(tw);
              tdGold += refund;
              tw = { 0, 0, 0, 0 };
              pfxSpark(TD_SLOTS[tdSelectedSlot].x, TD_SLOTS[tdSelectedSlot].y, 0xFACC15U);
              sfxSwipe();
            }
          }
          return;
        }

        // 맵 위 6개 건설 슬롯 선택
        int hitSlot = -1;
        float bestD = 30.0f;
        for (int s = 0; s < TD_SLOT_COUNT; s++) {
          float d = hypotf((float)dgLastX - TD_SLOTS[s].x, (float)dgLastY - TD_SLOTS[s].y);
          if (d < bestD) { bestD = d; hitSlot = s; }
        }
        if (hitSlot >= 0) {
          tdSelectedSlot = hitSlot;
          sfxClick();
        }
      }
      return;
    }

    // ⑭ 캐슬 디펜스 터치 처리
    if (mgSub == MG_CASTLE_DEF) {
      if (cdState == 0 || (cdState == 2 && millis() - cdOverMs > 450UL)) {
        cdReset(true);
        return;
      }
      if (cdState == 1 && dgLastY >= 224) {
        if (dgLastX < 62) {
          cdActiveSpell = 0; sfxClick();
        } else if (dgLastX < 120) {
          cdActiveSpell = 1; sfxClick();
        } else if (dgLastX < 178) {
          cdCastGlobalFrost();
        } else {
          cdCastWallRepair();
        }
      }
    }
  }
}

// ============================================================
// 렌더링: ⑬ 클래식 타워 디펜스
// ============================================================
static void tdDrawScreen(uint32_t frame) {
  int sx = pfxGetShakeX(), sy = pfxGetShakeY();
  canvas.fillScreen(0x0B1512U);

  // S자 도로 그리기 (폭 24px)
  for (int i = 0; i < TD_WP_COUNT - 1; i++) {
    int x0 = (int)TD_WAYPOINTS[i].x + sx,     y0 = (int)TD_WAYPOINTS[i].y + sy;
    int x1 = (int)TD_WAYPOINTS[i + 1].x + sx, y1 = (int)TD_WAYPOINTS[i + 1].y + sy;
    int rx = min(x0, x1) - 11, ry = min(y0, y1) - 11;
    int rw = abs(x1 - x0) + 22, rh = abs(y1 - y0) + 22;
    canvas.fillRoundRect(rx, ry, rw, rh, 6, 0x1E293BU);
    canvas.drawLine(x0, y0, x1, y1, 0x334155U);
  }

  // 오른쪽 하단 아군 성문
  canvas.fillRoundRect(216 + sx, 174 + sy, 20, 28, 4, 0x475569U);
  canvas.fillRect(218 + sx, 180 + sy, 12, 16, 0x0F172AU);
  canvas.fillRect(216 + sx, 172 + sy, 5, 4, 0x94A3B8U);
  canvas.fillRect(224 + sx, 172 + sy, 5, 4, 0x94A3B8U);
  canvas.fillRect(231 + sx, 172 + sy, 5, 4, 0x94A3B8U);

  // 선택된 슬롯 사거리 링 표시
  if (tdState == 1 && tdSelectedSlot >= 0 && tdSelectedSlot < TD_SLOT_COUNT) {
    int cx = (int)TD_SLOTS[tdSelectedSlot].x + sx;
    int cy = (int)TD_SLOTS[tdSelectedSlot].y + sy;
    int r = (tdTowers[tdSelectedSlot].type > 0) ? (int)tdGetRange(tdTowers[tdSelectedSlot]) : 62;
    canvas.drawCircle(cx, cy, r, 0x334155U);
  }

  // 6개 건설 슬롯 및 타워 렌더링
  for (int s = 0; s < TD_SLOT_COUNT; s++) {
    int cx = (int)TD_SLOTS[s].x + sx, cy = (int)TD_SLOTS[s].y + sy;
    bool sel = (tdState == 1 && tdSelectedSlot == s);
    const TdTower& tw = tdTowers[s];

    if (tw.type == 0) {
      canvas.fillRoundRect(cx - 12, cy - 12, 24, 24, 6, sel ? 0x1E3A5FU : 0x132620U);
      canvas.drawRoundRect(cx - 12, cy - 12, 24, 24, 6, sel ? 0x38BDF8U : 0x2E4C42U);
      canvas.drawFastHLine(cx - 4, cy, 9, sel ? 0x38BDF8U : 0x4ADE80U);
      canvas.drawFastVLine(cx, cy - 4, 9, sel ? 0x38BDF8U : 0x4ADE80U);
    } else {
      uint32_t tCol = (tw.type == 1) ? 0xFB923CU : ((tw.type == 2) ? 0x38BDF8U : 0x22E8FFU);
      canvas.fillRoundRect(cx - 13, cy - 13, 26, 26, 6, 0x1E293BU);
      canvas.drawRoundRect(cx - 13, cy - 13, 26, 26, 6, sel ? 0xFFFFFFU : tCol);

      if (tw.type == 1) {
        // 화염포
        canvas.fillCircle(cx, cy, 8, 0xEA580CU);
        canvas.fillCircle(cx, cy, 4, (tw.fireVis > 0) ? 0xFFFFFFU : 0xFEF08AU);
      } else if (tw.type == 2) {
        // 번개탑
        canvas.fillTriangle(cx, cy - 10, cx - 7, cy + 7, cx + 7, cy + 7, 0x2563EBU);
        canvas.fillCircle(cx, cy - 8, 3, (tw.fireVis > 0) ? 0xFFFFFFU : 0xFEF08AU);
      } else {
        // 얼음탑
        canvas.fillTriangle(cx, cy - 9, cx - 8, cy, cx + 8, cy, 0x22E8FFU);
        canvas.fillTriangle(cx, cy + 9, cx - 8, cy, cx + 8, cy, 0x0284C7U);
      }

      // 타워 레벨 노란 점 (1~3개)
      for (int lv = 0; lv < tw.level; lv++) {
        canvas.fillRect(cx - 7 + lv * 6, cy + 9, 3, 3, 0xFACC15U);
      }
    }
  }

  // 적 렌더링 + 미니 체력바
  for (int i = 0; i < 16; i++) {
    const TdEnemy& e = tdEnemies[i];
    if (!e.active) continue;
    int ex = (int)e.x + sx, ey = (int)e.y + sy;
    bool chilled = (e.slowTick > 0);
    uint32_t col = chilled ? 0x38BDF8U :
                   ((e.kind == 3) ? 0xEF4444U : ((e.kind == 2) ? 0xA855F7U : ((e.kind == 1) ? 0xFACC15U : 0x4ADE80U)));
    int sz = (e.kind == 3) ? 9 : ((e.kind == 2) ? 7 : 5);
    canvas.fillRoundRect(ex - sz, ey - sz, sz * 2, sz * 2, 3, col);
    if (e.kind == 3) canvas.drawRoundRect(ex - sz - 1, ey - sz - 1, sz * 2 + 2, sz * 2 + 2, 4, 0xFACC15U);
    canvas.fillRect(ex - 2, ey - 2, 2, 2, TFT_BLACK);
    canvas.fillRect(ex + 1, ey - 2, 2, 2, TFT_BLACK);

    // 체력바
    int bw = sz * 2 + 2;
    int fw = max(1, (e.hp * bw) / max(1, e.maxHp));
    canvas.fillRect(ex - bw / 2, ey - sz - 4, bw, 2, 0x0F172AU);
    canvas.fillRect(ex - bw / 2, ey - sz - 4, fw, 2, (e.hp * 2 > e.maxHp) ? 0x4ADE80U : 0xFB7185U);
  }

  // 투사체 렌더링
  for (int p = 0; p < 14; p++) {
    if (!tdProjs[p].active) continue;
    int px = (int)tdProjs[p].x + sx, py = (int)tdProjs[p].y + sy;
    if (tdProjs[p].type == 1) {
      canvas.fillCircle(px, py, 4, 0xFB923CU);
      canvas.fillCircle(px, py, 2, 0xFEF08AU);
    } else {
      canvas.fillCircle(px, py, 3, 0x22E8FFU);
      canvas.fillCircle(px, py, 1, TFT_WHITE);
    }
  }

  // 상단 HUD
  mgDrawBackChip("<허브");
  if (tdState == 1) {
    char hud[32];
    snprintf(hud, sizeof(hud), "W%d %dG HP:%d", tdWave, tdGold, tdLives);
    canvas.setFont(&lgfx::fonts::Font0);
    canvas.setTextDatum(TC_DATUM);
    canvas.setTextColor(0xFACC15U);
    canvas.drawString(hud, 130, 12);

    canvas.fillRoundRect(188, 7, 36, 20, 10, tdSpeed2x ? 0xEA580CU : 0x1E293BU);
    canvas.setTextDatum(MC_DATUM);
    canvas.setTextColor(TFT_WHITE);
    canvas.drawString(tdSpeed2x ? "2x" : "1x", 206, 17);

    // 안내 토스트
    if (millis() < tdToastUntilMs) {
      canvas.fillRoundRect(42, 34, 156, 20, 10, 0x0F172AU);
      canvas.setFont(&lgfx::fonts::efontKR_12);
      canvas.setTextColor(0xFEF08AU);
      canvas.drawString(tdToast, 120, 44);
    }

    // 하단 건설 / 강화 컨트롤 바
    canvas.fillRect(0, 222, 240, 58, 0x0B0F1AU);
    canvas.drawFastHLine(0, 222, 240, 0x1E293BU);

    if (tdSelectedSlot >= 0 && tdSelectedSlot < TD_SLOT_COUNT) {
      const TdTower& tw = tdTowers[tdSelectedSlot];
      if (tw.type == 0) {
        canvas.fillRoundRect(12,  228, 68, 38, 10, (tdGold >= 40) ? 0xEA580CU : 0x1E293BU);
        canvas.fillRoundRect(86,  228, 68, 38, 10, (tdGold >= 55) ? 0x0284C7U : 0x1E293BU);
        canvas.fillRoundRect(160, 228, 68, 38, 10, (tdGold >= 45) ? 0x0891B2U : 0x1E293BU);
        canvas.setFont(&lgfx::fonts::efontKR_12);
        canvas.setTextDatum(MC_DATUM);
        canvas.setTextColor(TFT_WHITE);
        canvas.drawString("화염 40G", 46,  247);
        canvas.drawString("번개 55G", 120, 247);
        canvas.drawString("얼음 45G", 194, 247);
      } else {
        int uCost = tdGetUpgradeCost(tw);
        int sellV = tdGetSellValue(tw);
        bool canUp = (tw.level < 3 && tdGold >= uCost);
        canvas.fillRoundRect(14,  228, 108, 38, 10, canUp ? 0x16A34AU : 0x1E293BU);
        canvas.fillRoundRect(128, 228, 98,  38, 10, 0x9F1239U);
        canvas.setFont(&lgfx::fonts::efontKR_12);
        canvas.setTextDatum(MC_DATUM);
        canvas.setTextColor(TFT_WHITE);
        char upLbl[24], slLbl[24];
        if (tw.level < 3) snprintf(upLbl, sizeof(upLbl), "Lv%d강화 %dG", tw.level + 1, uCost);
        else snprintf(upLbl, sizeof(upLbl), "%s MAX", TD_TOWER_NAME[tw.type]);
        snprintf(slLbl, sizeof(slLbl), "판매 +%dG", sellV);
        canvas.drawString(upLbl, 68,  247);
        canvas.drawString(slLbl, 177, 247);
      }
    }
  } else if (tdState == 0) {
    canvas.fillRoundRect(26, 62, 188, 152, 18, 0x0F172AU);
    canvas.drawRoundRect(26, 62, 188, 152, 18, 0x4ADE80U);
    canvas.setFont(&lgfx::fonts::efontKR_16); canvas.setTextDatum(TC_DATUM); canvas.setTextColor(0x4ADE80U);
    canvas.drawString("타워 디펜스", 120, 76);
    char bStr[28]; snprintf(bStr, sizeof(bStr), "최고 웨이브: W%d", tdBestWave);
    canvas.setTextColor(0xFACC15U); canvas.drawString(bStr, 120, 100);
    canvas.setFont(&lgfx::fonts::efontKR_12); canvas.setTextColor(0x94A3B8U);
    canvas.drawString("슬롯(+) 탭 → 화염·번개·얼음탑", 120, 128);
    canvas.drawString("웨이브 클리어마다 다마고치 코인!", 120, 146);
    canvas.fillRoundRect(52, 172, 136, 32, 16, 0x16A34AU);
    canvas.setFont(&lgfx::fonts::efontKR_16); canvas.setTextColor(TFT_WHITE);
    canvas.drawString("방어 시작!", 120, 188);
  } else {
    canvas.fillRoundRect(30, 74, 180, 126, 18, 0x0F172AU);
    canvas.drawRoundRect(30, 74, 180, 126, 18, 0xFB7185U);
    canvas.setFont(&lgfx::fonts::Font4); canvas.setTextDatum(TC_DATUM); canvas.setTextColor(0xFB7185U);
    canvas.drawString("DEFENSE FAIL", 120, 88);
    char sStr[32]; snprintf(sStr, sizeof(sStr), "W%d 도달 · 처치 %d", tdWave, tdKills);
    canvas.setFont(&lgfx::fonts::efontKR_12); canvas.setTextColor(TFT_WHITE);
    canvas.drawString(sStr, 120, 128);
    canvas.fillRoundRect(56, 156, 128, 30, 15, 0x16A34AU);
    canvas.setFont(&lgfx::fonts::efontKR_16); canvas.drawString("터치로 재도전", 120, 171);
  }
}

// ============================================================
// 렌더링: ⑭ 캐슬 디펜스
// ============================================================
static void cdDrawScreen(uint32_t frame) {
  int sx = pfxGetShakeX(), sy = pfxGetShakeY();
  canvas.fillScreen(0x0B0F1AU);

  // 어두운 성 앞 잔디 전장
  canvas.fillRect(0, 32, 240, 164, 0x0E1A16U);
  for (int gy = 54; gy < 190; gy += 34) canvas.drawFastHLine(0, gy, 240, 0x13241EU);

  // 아군 성벽 (y=194..216) + 좌우 감시탑
  uint32_t wallCol = (cdWallHp > 35) ? 0x64748BU : 0xB91C1CU;
  canvas.fillRect(0 + sx, 196 + sy, 240, 20, wallCol);
  for (int bx = 4; bx < 236; bx += 18) {
    canvas.fillRect(bx + sx, 191 + sy, 10, 6, 0x94A3B8U);
  }
  // 좌우 감시탑
  canvas.fillRoundRect(14 + sx, 180 + sy, 26, 36, 4, 0x475569U);
  canvas.fillRoundRect(200 + sx, 180 + sy, 26, 36, 4, 0x475569U);
  canvas.fillCircle(27 + sx, 188 + sy, 4, 0x38BDF8U);
  canvas.fillCircle(213 + sx, 188 + sy, 4, 0x38BDF8U);

  // 자동 화살
  for (int a = 0; a < 8; a++) {
    if (!cdArrows[a].active) continue;
    int ax = (int)cdArrows[a].x + sx, ay = (int)cdArrows[a].y + sy;
    canvas.drawLine(ax, ay, ax - (int)cdArrows[a].vx, ay - (int)cdArrows[a].vy, 0xFEF08AU);
    canvas.fillCircle(ax, ay, 2, TFT_WHITE);
  }

  // 몰려오는 적 웨이브
  for (int i = 0; i < 16; i++) {
    const CdEnemy& e = cdEnemies[i];
    if (!e.active) continue;
    int ex = (int)e.x + sx, ey = (int)e.y + sy;
    bool frozen = (e.slowTick > 0);
    if (e.kind == 0) {
      canvas.fillRoundRect(ex - 6, ey - 6, 12, 12, 3, frozen ? 0x38BDF8U : 0x4ADE80U);
      canvas.fillRect(ex - 3, ey - 2, 2, 2, TFT_BLACK);
      canvas.fillRect(ex + 1, ey - 2, 2, 2, TFT_BLACK);
    } else if (e.kind == 1) {
      int fl = ((frame / 3) % 2 == 0) ? -3 : 3;
      canvas.fillCircle(ex, ey, 5, frozen ? 0x38BDF8U : 0xC084FCU);
      canvas.drawLine(ex - 9, ey + fl, ex + 9, ey + fl, 0xE879F9U);
    } else if (e.kind == 2) {
      // 폭탄병 (깜빡이는 도화선!)
      bool blk = ((frame / 4) % 2 == 0);
      canvas.fillCircle(ex, ey, 7, frozen ? 0x38BDF8U : (blk ? 0xEF4444U : 0x1E293BU));
      canvas.fillCircle(ex, ey - 8, 2, 0xFACC15U);
    } else {
      // 거대 보스 트롤
      canvas.fillRoundRect(ex - 11, ey - 11, 22, 22, 5, frozen ? 0x38BDF8U : 0xE11D48U);
      canvas.drawRoundRect(ex - 11, ey - 11, 22, 22, 5, 0xFACC15U);
      canvas.fillRect(ex - 5, ey - 4, 3, 3, 0xFEF08AU);
      canvas.fillRect(ex + 2, ey - 4, 3, 3, 0xFEF08AU);
    }
    int bw = (e.kind == 3) ? 22 : 12;
    int fw = max(1, (e.hp * bw) / max(1, e.maxHp));
    canvas.fillRect(ex - bw / 2, ey - ((e.kind == 3) ? 15 : 10), bw, 2, 0x0F172AU);
    canvas.fillRect(ex - bw / 2, ey - ((e.kind == 3) ? 15 : 10), fw, 2, 0x4ADE80U);
  }

  // 상단 HUD
  mgDrawBackChip("<허브");
  if (cdState == 1) {
    char hud[32];
    snprintf(hud, sizeof(hud), "W%d K:%d HP:%d%%", cdWave, cdKills, cdWallHp);
    canvas.setFont(&lgfx::fonts::Font0);
    canvas.setTextDatum(TR_DATUM);
    canvas.setTextColor((cdWallHp > 35) ? 0xFACC15U : 0xFB7185U);
    canvas.drawString(hud, 218, 12);

    if (millis() < cdToastUntilMs) {
      canvas.fillRoundRect(42, 34, 156, 20, 10, 0x0F172AU);
      canvas.setFont(&lgfx::fonts::efontKR_12);
      canvas.setTextDatum(MC_DATUM);
      canvas.setTextColor(0xFEF08AU);
      canvas.drawString(cdToast, 120, 44);
    }

    // 마나 게이지 바 (y=218)
    canvas.fillRect(0, 216, 240, 64, 0x080C16U);
    canvas.fillRoundRect(14, 219, 212, 6, 3, 0x1E293BU);
    int mpW = (int)((cdMana * 212.0f) / 100.0f);
    if (mpW > 0) canvas.fillRoundRect(14, 219, max(4, mpW), 6, 3, 0x38BDF8U);

    // 하단 4종 마법 버튼 (화염0 / 번개20 / 빙결35 / 수리40)
    const char* sLbl[4]  = { "화염", "번개", "빙결", "수리" };
    const char* sCost[4] = { "무료", "20MP", "35MP", "40MP" };
    const uint32_t sCol[4] = { 0xEA580CU, 0x0284C7U, 0x0891B2U, 0x16A34AU };
    const int reqMp[4] = { 0, 20, 35, 40 };

    for (int i = 0; i < 4; i++) {
      int kx = 10 + i * 56;
      bool sel = (i < 2 && cdActiveSpell == i);
      bool ok  = (cdMana >= (float)reqMp[i]);
      canvas.fillRoundRect(kx, 229, 52, 38, 9, ok ? sCol[i] : 0x1E293BU);
      if (sel) canvas.drawRoundRect(kx, 229, 52, 38, 9, TFT_WHITE);
      canvas.setFont(&lgfx::fonts::efontKR_12);
      canvas.setTextDatum(MC_DATUM);
      canvas.setTextColor(ok ? TFT_WHITE : 0x64748BU);
      canvas.drawString(sLbl[i], kx + 26, 242);
      canvas.setFont(&lgfx::fonts::Font0);
      canvas.drawString(sCost[i], kx + 26, 258);
    }
  } else if (cdState == 0) {
    canvas.fillRoundRect(26, 58, 188, 152, 18, 0x0F172AU);
    canvas.drawRoundRect(26, 58, 188, 152, 18, 0xFB923CU);
    canvas.setFont(&lgfx::fonts::efontKR_16); canvas.setTextDatum(TC_DATUM); canvas.setTextColor(0xFB923CU);
    canvas.drawString("캐슬 디펜스", 120, 72);
    char bStr[28]; snprintf(bStr, sizeof(bStr), "최고 처치: %d", cdBestKills);
    canvas.setTextColor(0xFACC15U); canvas.drawString(bStr, 120, 96);
    canvas.setFont(&lgfx::fonts::efontKR_12); canvas.setTextColor(0x94A3B8U);
    canvas.drawString("적 터치: 화염폭발 · 천둥낙뢰!", 120, 124);
    canvas.drawString("마나로 전 화면 빙결 & 성벽 수리", 120, 142);
    canvas.fillRoundRect(52, 168, 136, 32, 16, 0xEA580CU);
    canvas.setFont(&lgfx::fonts::efontKR_16); canvas.setTextColor(TFT_WHITE);
    canvas.drawString("성벽 방어 시작!", 120, 184);
  } else {
    canvas.fillRoundRect(30, 74, 180, 126, 18, 0x0F172AU);
    canvas.drawRoundRect(30, 74, 180, 126, 18, 0xFB7185U);
    canvas.setFont(&lgfx::fonts::Font4); canvas.setTextDatum(TC_DATUM); canvas.setTextColor(0xFB7185U);
    canvas.drawString("CASTLE FALLEN", 120, 88);
    char sStr[32]; snprintf(sStr, sizeof(sStr), "처치 %d / 최고 %d", cdKills, cdBestKills);
    canvas.setFont(&lgfx::fonts::efontKR_12); canvas.setTextColor(TFT_WHITE);
    canvas.drawString(sStr, 120, 128);
    canvas.fillRoundRect(56, 156, 128, 30, 15, 0x16A34AU);
    canvas.setFont(&lgfx::fonts::efontKR_16); canvas.drawString("터치로 재도전", 120, 171);
  }
}

void dgDraw(uint32_t frame) {
  if (mgSub == MG_TOWER_DEF) tdDrawScreen(frame);
  else if (mgSub == MG_CASTLE_DEF) cdDrawScreen(frame);
}
