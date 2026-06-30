#pragma once

#include "GameObject.h"
#include "Animations.h"
#include "Animation.h"

#define ID_ANI_FLOWER 7100001
#define FLOWER_BBOX_WIDTH 16
#define FLOWER_BBOX_HEIGHT 16
#define FLOWER_WIDTH	16

#define FLOWER_STATE_SPAWN 100
#define FLOWER_STATE_IDLE 200

#define FLOWER_RAISE_SPEED 0.05f

class CFlower : public CGameObject {
	int initial_y;
public:
	CFlower(float x, float y,int initial_state = FLOWER_STATE_IDLE) : CGameObject(x, y) { this->state = initial_state; this->initial_y = y; }
	void Render();
	virtual void Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects = NULL);
	void GetBoundingBox(float& l, float& t, float& r, float& b);

	void OnCollisionWith(LPCOLLISIONEVENT e);

	void OnSpawn();

	virtual int IsCollidable() { return 1; }
	virtual int IsBlocking() { return 0; }
};