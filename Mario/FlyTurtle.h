#pragma once
#include "Enemy.h"

#define FLYTURTLE_GRAVITY 0.0005f
#define FLYTURTLE_WALKING_SPEED 0.05f


#define FLYTURTLE_BBOX_WIDTH 18
#define FLYTURTLE_BBOX_HEIGHT 26
#define FLYTURTLE_BBOX_HEIGHT_DIE 16

#define FLYTURTLE_DIE_TIMEOUT 60

#define FLYTURTLE_STATE_WALKING 100
#define FLYTURTLE_STATE_DIE 200

#define ID_ANI_FLYTURTLE_WALKING 7000
//#define ID_ANI_FLYTURTLE_DIE 7001

// Hop mechanic
#define FLYTURTLE_HOP_SPEED_Y 0.25f
#define FLYTURTLE_HOP_INTERVAL_MIN 2000
#define FLYTURTLE_HOP_INTERVAL_MAX 5000



class CFlyTurtle : public CEnemy
{
protected:
	float ax;
	float ay;

	float HuongDix;

	ULONGLONG die_start;

	ULONGLONG next_hop_time;

	virtual void GetBoundingBox(float& left, float& top, float& right, float& bottom);
	virtual void Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects);
	virtual void Render();

	virtual int IsCollidable() { return 1; };
	virtual int IsBlocking() { return 0; }
	virtual void OnNoCollision(DWORD dt);

	virtual void OnCollisionWith(LPCOLLISIONEVENT e);

	void Hop();

public:
	CFlyTurtle(float x, float y, float HuongDix);
	virtual void SetState(int state);
};



