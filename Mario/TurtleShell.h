#pragma once
#include "EnemyDropItem.h"

#define SHELLTURTLE_GRAVITY 0.004f
#define SHELLTURTLE_WALKING_SPEED 0.175f


#define SHELLTURTLE_BBOX_WIDTH 18
#define SHELLTURTLE_BBOX_HEIGHT 16

#define SHELLTURTLE_DIE_TIMEOUT 600

#define SHELLTURTLE_STATE_WALKING 100
#define SHELLTURTLE_STATE_DIE 200

#define ID_ANI_TURTLE_DIE 7001

class CTurtleShell : public CEnemyDropItem
{
protected:
	float ax;
	float ay;

	float HuongDix;

	ULONGLONG die_start;


	int Damage_Amount = 0;

	virtual void GetBoundingBox(float& left, float& top, float& right, float& bottom);
	virtual void Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects);
	virtual void Render();

	virtual int IsCollidable() { return 1; };
	virtual int IsBlocking() { return 1; }
	virtual void OnNoCollision(DWORD dt);

	virtual void OnCollisionWith(LPCOLLISIONEVENT e);

public:


	void Push(int direction);

	CTurtleShell(float x, float y);
	virtual void SetState(int state);
};

