#pragma once
#include "GameObject.h"

#define ID_ANI_FIRE_BOUNCE 13201

#define FIRE_BOUNCE_BBOX_WIDTH 9
#define FIRE_BOUNCE_BBOX_HEIGHT 9

#define FIRE_BOUNCE_SPEED 0.3f

#define FIRE_BOUNCE_GRAVITY 0.001f

#define FIRE_BOUNCE_BOUNCYNESS_VELOCITY 0.15f

#define FIRE_BOUNCE_MAX_BOUNCE_COUNT 5

#define FIRE_BOUNCE_DESPAWN_TIME 5000

class CFireBounce :  public CGameObject
{
	int render_nx = 1;
	int render_ny = 1;


	int nx;
	int ny;

	float ay;

	bool onLoop;
	int despawn_timer;
	int bounce_counter = 0;



	bool hasHit = false;

public:
	int IsCollidable() { return 1; }
	int IsBlocking() { return 0; }


	CFireBounce(float x, float y, int nx = 1, int ny = 0) : CGameObject(x, y), nx(nx), ny(ny) {
		despawn_timer = GetTickCount64();
		vy = -0.1;
		ay = FIRE_BOUNCE_GRAVITY;
	}


	void Render();

	void Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects = NULL);


	void GetBoundingBox(float& l, float& t, float& r, float& b);


	virtual void OnCollisionWith(LPCOLLISIONEVENT e);

};

