#pragma once
#include "GameObject.h"
#include "CSlash.h"
#include "PlayScene.h"

class Item :   public CGameObject
{
protected:
	bool isOnCoolDown;
	ULONGLONG activation_start;
	int Activation_cooldown = 250;
	int UseageCount = 0;

public:
	Item() : CGameObject() { isOnCoolDown = false; activation_start = 0; }
	virtual void Activate(LPGAMEOBJECT user = NULL) {isOnCoolDown = true; activation_start = GetTickCount64(); }
	virtual bool IsUseable() { return true; }
	virtual bool CanActivate() {
		if (!IsUseable()) return false;

		if (isOnCoolDown) {
			if (GetTickCount64() - activation_start > Activation_cooldown) {
				isOnCoolDown = false;
				activation_start = 0;
				return true;
			}
			else return false;
		}
		else return true;
		
	}


	void GetBoundingBox(float& left, float& top, float& right, float& bottom) {}
	void Render() {}
	void Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects = NULL) {}
};


class Sword : public Item
{
	protected:
		int Attack_ani_up_or_down = 1;
		int nx = 1;
	public:
		Sword() {}
		virtual void Activate(LPGAMEOBJECT user = NULL);

	
};

class FirePower : public Item
{
protected:
	int nx = 1;
public:
	FirePower() {}
	virtual void Activate(LPGAMEOBJECT user = NULL);


};

