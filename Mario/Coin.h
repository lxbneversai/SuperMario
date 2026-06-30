#pragma once

#include "GameObject.h"
#include "Animation.h"
#include "Animations.h"

#define ID_ANI_COIN 11000
#define ID_ANI_FRAME_COIN 11001

#define FRAME_COIN_TICK_PER_FRAME 50
#define FRAME_COIN_UP_DOWN_AMPLITUDE 30.0f

#define	COIN_WIDTH 10
#define COIN_BBOX_WIDTH 10
#define COIN_BBOX_HEIGHT 16

class CCoin : public CGameObject {
public:
	CCoin(float x, float y) : CGameObject(x, y) {}
	void Render();
	void Update(DWORD dt) {}
	void GetBoundingBox(float& l, float& t, float& r, float& b);
	int IsBlocking() { return 0; }
};

class CFrameCoin : public CGameObject {
private:
	ULONGLONG lastMovementTime;
	int currentMovement;
	float anchor_y;
	float anchor_x;

public:
	bool IsColidable() { return 0; }
	int IsBlocking() { return 0; }


	CFrameCoin(float x, float y) : CGameObject(x, y), currentMovement(0), anchor_y(y) , anchor_x(x) {
		lastMovementTime = GetTickCount64();
	}

	void Render() {
		CAnimations* animations = CAnimations::GetInstance();
		animations->Get(ID_ANI_FRAME_COIN)->Render(x, y);
	}

	void Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects = NULL) {
		if (GetTickCount64() - lastMovementTime > FRAME_COIN_TICK_PER_FRAME) {
			lastMovementTime = GetTickCount64();
			currentMovement++;
			if (currentMovement > 5) {
				isDeleted = true;
			}
		}
		else return;

		x = anchor_x;
		y = anchor_y - FRAME_COIN_UP_DOWN_AMPLITUDE * ( sin( currentMovement/5.0f * 3.14159f) );
	}


	void GetBoundingBox(float& l, float& t, float& r, float& b) {}
};