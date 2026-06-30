#pragma once
#include "GameObject.h"

#include "Animation.h"
#include "Animations.h"

#include "Brick.h"
#include "PlayScene.h"
#include "CSlash.h"
#include "Music_Brick.h"
#include "Climbing_Plant.h"
#include "Fly_Wood.h"


#include "debug.h"

class Item;

#define MARIO_STOMP_GRACE_TIME 1000   // 1000ms sau khi giẫm thì miễn damage








#define MARIO_WALKING_SPEED		0.1f
#define MARIO_RUNNING_SPEED		0.2f


#define MARIO_ACCEL_WALK_X	0.0005f
#define MARIO_ACCEL_RUN_X	0.0007f

#define MARIO_JUMP_SPEED_Y		0.4f
#define MARIO_JUMP_RUN_SPEED_Y	0.5f

#define MARIO_GRAVITY			0.001f

#define MARIO_JUMP_DEFLECT_SPEED  0.3f

#define MARIO_STATE_DIE				-10
#define MARIO_STATE_IDLE			0
#define MARIO_STATE_WALKING_RIGHT	100
#define MARIO_STATE_WALKING_LEFT	200

#define MARIO_STATE_JUMP			300
#define MARIO_STATE_RELEASE_JUMP    301

#define MARIO_STATE_RUNNING_RIGHT	400
#define MARIO_STATE_RUNNING_LEFT	500

#define MARIO_STATE_SIT				600
#define MARIO_STATE_SIT_RELEASE		601

#define MARIO_STATE_CLIMBING        700
#define MARIO_CLIMB_SPEED           0.08f


#pragma region ANIMATION_ID

#define ID_ANI_MARIO_IDLE_RIGHT 400
#define ID_ANI_MARIO_IDLE_LEFT 401

#define ID_ANI_MARIO_WALKING_RIGHT 500
#define ID_ANI_MARIO_WALKING_LEFT 501

#define ID_ANI_MARIO_RUNNING_RIGHT 600
#define ID_ANI_MARIO_RUNNING_LEFT 601

#define ID_ANI_MARIO_JUMP_WALK_RIGHT 700
#define ID_ANI_MARIO_JUMP_WALK_LEFT 701

#define ID_ANI_MARIO_JUMP_RUN_RIGHT 800
#define ID_ANI_MARIO_JUMP_RUN_LEFT 801

#define ID_ANI_MARIO_SIT_RIGHT 900
#define ID_ANI_MARIO_SIT_LEFT 901

#define ID_ANI_MARIO_BRACE_RIGHT 1000
#define ID_ANI_MARIO_BRACE_LEFT 1001

#define ID_ANI_MARIO_DIE 999

// SMALL MARIO
#define ID_ANI_MARIO_SMALL_IDLE_RIGHT 1100
#define ID_ANI_MARIO_SMALL_IDLE_LEFT 1102

#define ID_ANI_MARIO_SMALL_WALKING_RIGHT 1200
#define ID_ANI_MARIO_SMALL_WALKING_LEFT 1201

#define ID_ANI_MARIO_SMALL_RUNNING_RIGHT 1300
#define ID_ANI_MARIO_SMALL_RUNNING_LEFT 1301

#define ID_ANI_MARIO_SMALL_BRACE_RIGHT 1400
#define ID_ANI_MARIO_SMALL_BRACE_LEFT 1401

#define ID_ANI_MARIO_SMALL_JUMP_WALK_RIGHT 1500
#define ID_ANI_MARIO_SMALL_JUMP_WALK_LEFT 1501

#define ID_ANI_MARIO_SMALL_JUMP_RUN_RIGHT 1600
#define ID_ANI_MARIO_SMALL_JUMP_RUN_LEFT 1601

#pragma endregion

#define GROUND_Y 160.0f




#define	MARIO_LEVEL_SMALL	1
#define	MARIO_LEVEL_BIG		2

#define MARIO_BIG_BBOX_WIDTH  14
#define MARIO_BIG_BBOX_HEIGHT 24
#define MARIO_BIG_SITTING_BBOX_WIDTH  14
#define MARIO_BIG_SITTING_BBOX_HEIGHT 16

#define MARIO_SIT_HEIGHT_ADJUST ((MARIO_BIG_BBOX_HEIGHT-MARIO_BIG_SITTING_BBOX_HEIGHT)/2)

#define MARIO_SMALL_BBOX_WIDTH  13
#define MARIO_SMALL_BBOX_HEIGHT 12


#define MARIO_UNTOUCHABLE_TIME 2500

#define MARIO_ATTACK_COOLDOWN 250

class CMario : public CGameObject
{
private:
	BOOLEAN isOnMusicBrick;
	BOOLEAN isSitting;
	float maxVx;
	float maxVy;
	float ax;				// acceleration on x 
	float ay;				// acceleration on y 

	int level;

	ULONGLONG die_start = 0;
	bool isDeadHandled = false;

	int untouchable;
	ULONGLONG untouchable_start;

	int isAttacking;
	ULONGLONG attacking_start;
	int Attack_up_or_down = 1;

	int timer_debug_position_broadcast = 0;


	BOOLEAN isOnPlatform;
	int coin;

	BOOLEAN isOnVine;
	CClimbingPlant* currentVine;
	CFlyWood* ridingPlatform;

	Item* currentItem;




	ULONGLONG last_stomp_time = 0;


	float last_vx = 0;
	bool hasKey = false;




	void OnCollisionWithGoomba(LPCOLLISIONEVENT e);
	void OnCollisionWithCoin(LPCOLLISIONEVENT e);
	void OnCollisionWithPortal(LPCOLLISIONEVENT e);
	void OnCollisionWithKey(LPCOLLISIONEVENT e);
	void CheckVineOverlap(vector<LPGAMEOBJECT>* coObjects);

	int GetAniIdBig();
	int GetAniIdSmall();

public:
	bool isInteract = false;
	bool canAttack = false;
	static int lastStageId;
	static int totalDeaths;


	CMario(float x, float y) : CGameObject(x, y)
	{
		isOnMusicBrick = false;
		isSitting = false;
		maxVx = 0.0f;
		ax = 0.0f;
		ay = MARIO_GRAVITY;

		level = MARIO_LEVEL_BIG;

		untouchable = 0;
		untouchable_start = -1;

		isAttacking = 0;
		attacking_start = -1;
		Attack_up_or_down = 1;

		

		isOnPlatform = false;
		coin = 0;

		isOnVine = false;
		currentVine = nullptr;
	}
	void Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects);
	void Render();
	void SetState(int state);

	void CoinIncrease() { 
		CGame::GetInstance()->AddCoinCount(1);
		DebugOut(L"[INFO] Coin increased. \n");
	}


	int IsCollidable()
	{
		return (state != MARIO_STATE_DIE);
	}

	int IsBlocking() { return (state != MARIO_STATE_DIE && untouchable == 0); }

	void OnNoCollision(DWORD dt);
	void OnCollisionWith(LPCOLLISIONEVENT e);

	void SetLevel(int l);
	void StartUntouchable() { untouchable = 1; untouchable_start = GetTickCount64(); }

	void SwitchItem(Item* item);
	void ActivateCurrentItem();

	void GetCoinCount(int& coinCount) { coinCount = coin; }
	void SetCoinCount(int coinCount) { coin = coinCount; }


	void GetBoundingBox(float& left, float& top, float& right, float& bottom);

	bool IsOnVine() { return isOnVine; }
	void DetachFromVine() { isOnVine = false; currentVine = nullptr; }
};