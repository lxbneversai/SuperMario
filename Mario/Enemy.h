#pragma once
#include "GameObject.h"
#include "IStompable.h"

#define GRAVITY 0.002f
#define WALKING_SPEED 0.05f


#define BBOX_WIDTH 16
#define BBOX_HEIGHT 14
#define BBOX_HEIGHT_DIE 7

#define DIE_TIMEOUT 500

#define STATE_WALKING 100
#define ENEMY_STATE_DIE 200

#define ID_ANI_WALKING 5000
#define ID_ANI_DIE 5001


class CEnemy : public CGameObject, public IStompable
{
public:
	CEnemy(float x, float y, float HuongDix) : CGameObject(x, y) 
	{
		this->HuongDix = HuongDix;
	};

	virtual void OnStomp() override;

protected:
	int Health;
	float HuongDix;

	float KnockbackSpeedX;
	float KnockbackSpeedY;

	bool IsGroundAhead(vector<LPGAMEOBJECT>* coObjects);

public:
	void AddVy(float vy) {
		vy += vy;
	}
};

