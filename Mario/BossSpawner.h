#pragma once
#include "GameObject.h"
#include "Animations.h"
#include "PlayScene.h"
#include "Boss.h"

#define BOSS_SPAWNER_BBOX_WIDTH  150
#define BOSS_SPAWNER_BBOX_HEIGHT 150

#define ID_ANI_BOSS_SPAWNER_IDLE 9000
#define ID_ANI_BOSS_SPAWNER_SPAWN 9001

#define BOSS_SPAWNER_STATE_IDLE 100
#define BOSS_SPAWNER_STATE_SPAWN 200

#define BOSS_SPAWNER_SPAWN_TIMEOUT 4000

class CBossSpawner : public CGameObject {
public:
	bool hasSpawned = false;

	ULONGLONG spawn_start_time = -1;

    CBossSpawner(float x, float y) : CGameObject(x, y) {}

    virtual int IsCollidable() { return 1; }
    virtual int IsBlocking() { return 0; }
    virtual void Render();
    virtual void Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects = NULL);
    virtual void GetBoundingBox(float& l, float& t, float& r, float& b);
    virtual void SetState(int state);
};