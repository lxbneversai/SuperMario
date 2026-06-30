#pragma once
#include "Enemy.h"


#define FLYTURTLE_SPEED 0.05f


#define FLYTURTLE_BBOX_WIDTH 18
#define FLYTURTLE_BBOX_HEIGHT 26
#define FLYTURTLE_BBOX_HEIGHT_DIE 16

#define FLYTURTLE_DIE_TIMEOUT 60

#define FLYTURTLE_STATE_FLOAT 100
#define FLYTURTLE_STATE_DIE 200

#define ID_ANI_FLYTURTLE_FLOAT  7000
//#define ID_ANI_FLYTURTLE_DIE 7001



class CFlyTurtle_Float : public CEnemy
{
protected:
	float ax;
	float ay;

	float HuongDix;

	ULONGLONG die_start;

	virtual void GetBoundingBox(float& left, float& top, float& right, float& bottom);
	virtual void Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects);
	virtual void Render();

	virtual int IsCollidable() { return 1; };
	virtual int IsBlocking() { return 0; }
	virtual void OnNoCollision(DWORD dt);

	virtual void OnCollisionWith(LPCOLLISIONEVENT e);
public:
	CFlyTurtle_Float(float x, float y, float HuongDix);
	virtual void SetState(int state);
};