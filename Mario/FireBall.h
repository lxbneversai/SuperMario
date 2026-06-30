#pragma once
#include "EnemyShootingObject.h"

#define FIREBALL_GRAVITY 0.0004f
#define FIREBALL_WALKING_SPEED 0.175f


#define FIREBALL_BBOX_WIDTH 15
#define FIREBALL_BBOX_HEIGHT 15

#define ID_ANI_FIREBALL 9004

class CFireBall : public CEnemyShootingObject
{
protected:
	float ax;
	float ay;

	float HuongDiX;


	ULONGLONG die_start;

	virtual void GetBoundingBox(float& left, float& top, float& right, float& bottom);
	virtual void Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects);
	virtual void Render();

	virtual int IsCollidable() { return 1; };
	virtual int IsBlocking() { return 0; }
	virtual void OnNoCollision(DWORD dt);

	virtual void OnCollisionWith(LPCOLLISIONEVENT e);

public:
	virtual void SetState(int state);

	CFireBall(float x, float y, float HuongDiX);
};