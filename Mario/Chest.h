#pragma once

#include "GameObject.h"
#include "Animation.h"
#include "Animations.h"
#include "AssetIDs.h"
#include "BlockBounce.h"
#include "debug.h"

#define ID_ANI_CHEST_CLOSED  6700001
#define ID_ANI_CHEST_OPEN    6700002

#define CHEST_STATE_CLOSED   100
#define CHEST_STATE_OPEN     200

#define CHEST_BBOX_WIDTH     16
#define CHEST_BBOX_HEIGHT    16
#define CHEST_WIDTH			 16

#define CHEST_ITEM_COIN      0
#define CHEST_ITEM_GOOMBA    1

class CChest : public CGameObject
{
private:
	int itemType;
	bool activated;
	bool pendingSpawn;
	BlockBounce bounce;

public:
	CChest(float x, float y, int itemType = CHEST_ITEM_COIN) :
		CGameObject(x, y), itemType(itemType), activated(false), pendingSpawn(false)
	{
		state = CHEST_STATE_CLOSED;
	}

	void Render();
	void Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects = NULL);
	void GetBoundingBox(float& l, float& t, float& r, float& b);
	void StartBounce() { bounce.StartBounce(); }
	void Activate();

	int IsCollidable() { return 1; }

	void SetState(int state)
	{
		CGameObject::SetState(state);
	}
};