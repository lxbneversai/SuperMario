#pragma once
#include "Enemy.h"

#define BOSSPHASE2_GRAVITY 0.02f
#define BOSSPHASE2_WALKING_SPEED 0.05f


#define BOSSPHASE2_BBOX_WIDTH 24
#define BOSSPHASE2_BBOX_HEIGHT 24
#define BOSSPHASE2_BBOX_HEIGHT_DIE 24

#define BOSSPHASE2_DIE_TIMEOUT 750

#define BOSSPHASE2_STATE_WALKING 100
#define BOSSPHASE2_STATE_DIE 200

#define ID_ANI_BOSSPHASE2_WALKING 9005
#define ID_ANI_BOSSPHASE2_DIE 9006



class CBossPhase2 : public CEnemy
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
	CBossPhase2(float x, float y, float HuongDix);
	virtual void SetState(int state);

	virtual bool IsGroundAhead(vector<LPGAMEOBJECT>* coObjects);

	virtual void OnStomp() override;
};

