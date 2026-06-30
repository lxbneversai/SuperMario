#pragma once
#include "Enemy.h"

#define SHOOTINGBOOMBARANGTURTLE_GRAVITY 0.004f
#define SHOOTINGBOOMBARANGTURTLE_WALKING_SPEED 0.075f


#define SHOOTINGBOOMBARANGTURTLE_BBOX_WIDTH 24
#define SHOOTINGBOOMBARANGTURTLE_BBOX_HEIGHT 26

#define SHOOTINGBOOMBARANGTURTLE_STATE_WALKINGWITHBOOMBARANG 100
#define SHOOTINGBOOMBARANGTURTLE_STATE_DIE 200
#define SHOOTINGBOOMBARANGTURTLE_STATE_WALKING 300


#define ID_ANI_SHOOTINGBOOMBARANGTURTLE_WALKING 8000
#define ID_ANI_SHOOTINGBOOMBARANGTURTLE_WALKINGWTHBOOMBARANG 8001

#define SHOOTING_INTERVAL_MIN 300
#define SHOOTING_INTERVAL_MAX 4000

#define RESET_BOOMARANG_INTERVAL 3000

class CShootingBoombarangTurtle : public CEnemy
{
protected:
	float ax;
	float ay;

	ULONGLONG die_start;

	ULONGLONG Reset_Boomarang_Time;

	ULONGLONG next_shoot_time;

	void Shoot();
	void ResetBoomarang();

	virtual void GetBoundingBox(float& left, float& top, float& right, float& bottom);
	virtual void Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects);
	virtual void Render();

	virtual int IsCollidable() { return 1; };
	virtual int IsBlocking() { return 0; }
	virtual void OnNoCollision(DWORD dt);

	virtual void OnCollisionWith(LPCOLLISIONEVENT e);

public:
	CShootingBoombarangTurtle(float x, float y, float HuongDix);
	virtual void SetState(int state);
};

