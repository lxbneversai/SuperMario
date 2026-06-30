#pragma once
#include "GameObject.h"
#include "debug.h"

#define SLASH_TICK_PER_FRAME 50

#define ID_ANI_SLASH 13000

#define SLASH_BBOX_WIDTH 64
#define SLASH_BBOX_HEIGHT 30

#define SLASH_INVERSE_OFFSET 7

class CSlash : public CGameObject
{
private:
	float render_y;
	float render_x;
	bool onLoop;
	int nx;
	int ny;


	bool hasHit = false;

public:
	int IsCollidable() { return 1; }
	int IsBlocking() { return 0; }


	CSlash(float x, float y,int nx = 1,int ny = 1) : CGameObject(x, y), render_y(y), render_x(x), onLoop(false), nx(nx), ny(ny) {
		
	}
	

	void Render();

	void Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects = NULL);


	void GetBoundingBox(float& l, float& t, float& r, float& b);


	virtual void OnCollisionWith(LPCOLLISIONEVENT e);
};

