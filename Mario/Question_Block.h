#pragma once
#include "GameObject.h"
#include "Animation.h"
#include "Animations.h"
#include "AssetIDs.h"
#include "BlockBounce.h"
#include "debug.h"

#define ID_ANI_QUESTION_BLOCK_ACTIVE 12000
#define ID_ANI_QUESTION_BLOCK_INACTIVE 12001
#define ID_ANI_QUESTION_BLOCK_RAINBOW_ACTIVE 12100

#define QUESTION_BLOCK_STATE_ACTIVE 100
#define QUESTION_BLOCK_STATE_INACTIVE 200

#define QUESTION_BLOCK_WIDTH 16
#define QUESTION_BLOCK_BBOX_WIDTH 16
#define QUESTION_BLOCK_BBOX_HEIGHT 16




class CQuestion_Block : public CGameObject
{ 
private:
	int activationCount;
	int itemType;
	BlockBounce bounce;

public:
	CQuestion_Block(float x, float y, int itemType = OBJECT_TYPE_COIN , int activationCount = 1) : 
		CGameObject(x, y), itemType(itemType), activationCount(activationCount) 
	{
		if(activationCount > 0) {
			state = QUESTION_BLOCK_STATE_ACTIVE;
		}
		else
		state = QUESTION_BLOCK_STATE_INACTIVE;
	}

	void Render();
	void Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects = NULL) { bounce.UpdateBounce(dt); }
	void GetBoundingBox(float& l, float& t, float& r, float& b);
	void StartBounce() { bounce.StartBounce(); }
	void Activate();

	void SetState(int state)
	{
		CGameObject::SetState(state);
	}

};

