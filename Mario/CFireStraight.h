#pragma once
#include "GameObject.h"

#define ID_ANI_FIRE_STRAIGHT 13200

#define FIRE_STRAIGHT_BBOX_WIDTH 9
#define FIRE_STRAIGHT_BBOX_HEIGHT 9

#define FIRE_STRAIGHT_SPEED 0.3f

#define FIRE_STRAIGHT_DESPAWN_TIME 3000

class CFireStraight :  public CGameObject
{
private:

	int render_nx = 1;
	int render_ny = 1;


	int nx;
	int ny;

	bool onLoop;
	
	int  despawn_timer;

	bool hasHit = false;

public:
	int IsCollidable() { return 1; }
	int IsBlocking() { return 0; }


	CFireStraight(float x, float y , int nx = 1, int ny = 0) : CGameObject(x, y), nx(nx), ny(ny){
		despawn_timer = GetTickCount64();
		vx = FIRE_STRAIGHT_SPEED * nx;
		vy = FIRE_STRAIGHT_SPEED * ny;
	}


	void Render();

	void Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects = NULL);


	void GetBoundingBox(float& l, float& t, float& r, float& b);


	virtual void OnCollisionWith(LPCOLLISIONEVENT e);

	
};

  