#pragma once
#include "Enemy.h"

#include "Goomba.h"
#include "Turtle.h"
#include "FlyTurtle.h"
#include "ShootingBoombarangTurtle.h"
#include "FireBall.h"
#include "BossPhase2.h"


#define BOSS_GRAVITY 0.002f
#define BOSS_WALKING_SPEED 0.05f


#define BOSS_BBOX_WIDTH 32
#define BOSS_BBOX_HEIGHT 32
#define BOSS_BBOX_HEIGHT_DIE 32

#define BOSS_DIE_TIMEOUT 750

#define BOSS_STATE_WALKING 100
#define BOSS_STATE_DIE 200
#define BOSS_STATE_READYTOFIRE 300

#define ID_ANI_BOSS_PHASE1_WALKING 9002
#define ID_ANI_BOSS_DIE 9003
#define ID_ANI_BOSS_FIRE 9007



#define SHOOTINGFIREBALL_INTERVAL_MIN 300
#define SHOOTINGFIREBALL_INTERVAL_MAX 4000

#define RESET_FIREBALL_INTERVAL 3000

class CBoss : public CEnemy
{
protected:
	float ax;
	float ay;

	bool isDead = false;


	ULONGLONG die_start;

	ULONGLONG Reset_Boomarang_Time;

	ULONGLONG next_shoot_time;

	void Shoot();
	void ResetFireBall();

	virtual void GetBoundingBox(float& left, float& top, float& right, float& bottom);
	virtual void Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects);
	virtual void Render();

	virtual int IsCollidable() { return 1; };
	virtual int IsBlocking() { return 0; }
	virtual void OnNoCollision(DWORD dt);

	virtual void OnCollisionWith(LPCOLLISIONEVENT e);

public:
	CBoss(float x, float y, float HuongDix);
	virtual void SetState(int state);
	virtual bool IsGroundAhead(vector<LPGAMEOBJECT>* coObjects);
};