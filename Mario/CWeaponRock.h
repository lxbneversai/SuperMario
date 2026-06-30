#pragma once
#include "GameObject.h"
#include "Mario.h"
#include "Item.h"


#define WEAPONROCK_ANI_ID 13100
#define RUBBLE_ANI_ID 13101

#define WEAPONROCK_BBOX_WIDTH 50
#define WEAPONROCK_BBOX_HEIGHT 50

#define WEAPONROCK_OFFSET_Y 27
#define RUBBLE_OFFSET_Y -13

#define WEAPONROCK_ACTIVE_STATE 1
#define WEAPONROCK_INACTIVE_STATE 0

class CWeaponRock :public CGameObject
{
protected:
	float render_y;
	Item* item;
public:
	CWeaponRock(float x, float y) : CGameObject(x, y) { 
		this->state = WEAPONROCK_ACTIVE_STATE;
		this->y = y - WEAPONROCK_OFFSET_Y;
		this->item = new Sword();
	}

	virtual void GetBoundingBox(float& left, float& top, float& right, float& bottom) {
		left = x - WEAPONROCK_BBOX_WIDTH / 2;
		top = y - WEAPONROCK_BBOX_HEIGHT / 2 ;
		right = left + WEAPONROCK_BBOX_WIDTH;
		bottom = top + WEAPONROCK_BBOX_HEIGHT;
	}

	virtual void Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects = NULL) {
		if (state == WEAPONROCK_ACTIVE_STATE)
			render_y = y;
		else if (state == WEAPONROCK_INACTIVE_STATE)
			render_y = y - RUBBLE_OFFSET_Y;
	}

	virtual void Render() {
		if (state == WEAPONROCK_ACTIVE_STATE)
			CAnimations::GetInstance()->Get(WEAPONROCK_ANI_ID)->Render(x, render_y,0.1,0.1);
		else if (state == WEAPONROCK_INACTIVE_STATE)
			CAnimations::GetInstance()->Get(RUBBLE_ANI_ID)->Render(x, render_y, 0.1, 0.1);

		RenderBoundingBox();
	}

	void Activate(CMario * mario = NULL) {
		if(mario == NULL) {
			DebugOut(L"[ERROR] Weapon Rock cannot find Mario when activating!\n");
			return;
		}

		if (state == WEAPONROCK_INACTIVE_STATE) return;

		if(item != NULL) {
			mario->SwitchItem(item);
			DebugOut(L"Weapon Rock activated, giving item to Mario\n");
			item = NULL;
		}

		
		state = WEAPONROCK_INACTIVE_STATE;

		
	}

	virtual int IsCollidable() { return state == WEAPONROCK_ACTIVE_STATE ? 1 : 0; }
	virtual int IsBlocking() { return 0; }
	virtual void OnCollisionWith(LPCOLLISIONEVENT e) {}
	virtual ~CWeaponRock() {};
};

