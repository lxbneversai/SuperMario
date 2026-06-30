#pragma once
#include "Enemy.h"

#define TURTLE_GRAVITY 0.004f
#define TURTLE_WALKING_SPEED 0.075f


#define TURTLE_BBOX_WIDTH 18
#define TURTLE_BBOX_HEIGHT 26
#define TURTLE_BBOX_HEIGHT_DIE 16

#define TURTLE_DIE_TIMEOUT 60

#define TURTLE_STATE_WALKING 100
#define TURTLE_STATE_DIE 200

#define ID_ANI_TURTLE_WALKING 6000
#define ID_ANI_TURTLE_DIE 6001

class CTurtle : public CEnemy
{
protected:
	float ax;
	float ay;


	ULONGLONG die_start;

	virtual void GetBoundingBox(float& left, float& top, float& right, float& bottom);
	virtual void Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects);
	virtual void Render();

	virtual int IsCollidable() { return 1; };
	virtual int IsBlocking() { return 0; }
	virtual void OnNoCollision(DWORD dt);

	virtual void OnCollisionWith(LPCOLLISIONEVENT e);

public:
	CTurtle(float x, float y, float HuongDix);
	virtual void SetState(int state);
};

