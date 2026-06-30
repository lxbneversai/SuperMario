#include <algorithm>
#include "debug.h"

#include "Mario.h"
#include "Game.h"

#include "Coin.h"
#include "Portal.h"
#include "Question_Block.h"

#include "Enemy.h"
#include "BossSpawner.h"

#include "CWeaponRock.h"
#include "Flower.h"
#include "Chest.h"
#include "Break_Brick.h"
#include "PlayButton.h"
#include "Yellow_Brick.h"
#include "Spike.h"
#include "Climbing_Plant.h"
#include "TurtleShell.h"
#include "EnemyShootingObject.h"

#include "Item.h"

#include "Collision.h"
#include "SaveGame.h"
#include "Key.h"

int CMario::totalDeaths = 0;
int CMario::lastStageId = 1;


void CMario::Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects)
{
	vy += ay * dt;
	vx += ax * dt;

	if (abs(vx) > abs(maxVx)) vx = maxVx;

	// when Mario dies
	if (state == MARIO_STATE_DIE)
	{
		if (!isDeadHandled)
		{
			die_start = GetTickCount64();
			isDeadHandled = true;
			CMario::lastStageId = CGame::GetInstance()->GetCurrentSceneId();
			int stageId = CGame::GetInstance()->GetCurrentSceneId();
			if (!(stageId >= 1 && stageId <= 6 && completed[stageId])) CMario::totalDeaths++;
		}

		if (GetTickCount64() - die_start > 1500)
		{
			CGame::GetInstance()->InitiateSwitchScene(8);
		}

		vy += MARIO_GRAVITY * dt;
		y += vy * dt;
		return;


	}

	// reset untouchable timer if untouchable time has passed
	if (GetTickCount64() - untouchable_start > MARIO_UNTOUCHABLE_TIME)
	{
		untouchable_start = 0;
		untouchable = 0;
	}

	if (GetTickCount64() - timer_debug_position_broadcast > 1000)
	{
		timer_debug_position_broadcast = GetTickCount64();
		DebugOut(L"[INFO] Mario position: (%f, %f)\n", x, y);
	}

	if (GetTickCount64() - attacking_start > MARIO_ATTACK_COOLDOWN)
	{
		attacking_start = 0;
		isAttacking = 0;
	}

	isOnPlatform = false;
	isOnMusicBrick = false;
	ridingPlatform = nullptr;
	CCollision::GetInstance()->Process(this, dt, coObjects);

	if (ridingPlatform != nullptr)
	{
		float pvx, pvy;
		ridingPlatform->GetSpeed(pvx, pvy);
		x += pvx * dt;
	}


	if (coObjects) CheckVineOverlap(coObjects);

	if (isOnVine && state == MARIO_STATE_CLIMBING && currentVine)
	{
		ay = 0;
		vx = 0;

		float topY = currentVine->GetTopY();
		float bottomY = currentVine->GetBottomY();

		if (y < topY)
		{
			y = topY;
			vy = -MARIO_JUMP_SPEED_Y * 0.6f;
			DetachFromVine();
			if (currentVine) { currentVine->NotifyMarioReleased(); currentVine = nullptr; }
			isOnPlatform = false;
		}
		if (y > bottomY) { y = bottomY; vy = 0; }
	}

	if (!isOnVine || state != MARIO_STATE_CLIMBING)
	{
		ay = MARIO_GRAVITY;
	}

	if (CGame::GetInstance()->GetCurrentSceneId() == 0 || CGame::GetInstance()->GetCurrentSceneId() == 7 || CGame::GetInstance()->GetCurrentSceneId() == 8)
	{
		if (x < 5)
		{
			x = 5;
			vx = 0;
		}

		if (x > 300)
		{
			x = 300;
			vx = 0;
		}
	}

	if (y > 260)
	{
		SetState(MARIO_STATE_DIE);
	}

	//DebugOut(L"[INFO] Mario vx: %f, vy: %f\n", vx, vy);
	//DebugOut(L"[INFO] isInteract: %d\n", isInteract);

}

void CMario::CheckVineOverlap(vector<LPGAMEOBJECT>* coObjects)
{
	float ml, mt, mr, mb;
	GetBoundingBox(ml, mt, mr, mb);

	bool foundVine = false;
	for (auto obj : *coObjects)
	{
		CClimbingPlant* vine = dynamic_cast<CClimbingPlant*>(obj);
		if (!vine) continue;

		float vl, vt, vr, vb;
		vine->GetBoundingBox(vl, vt, vr, vb);

		bool overlap = (ml < vr && mr > vl && mt < vb && mb > vt);
		if (!overlap) continue;

		float marioCenterX = (ml + mr) / 2.0f;
		bool  fromSide = (marioCenterX > vl && marioCenterX < vr);
		bool  droppingThrough = (!isOnVine && mb < vt + VINE_CELL_HEIGHT * 0.5f);
		if (!fromSide || droppingThrough) continue;

		if (!isOnVine)
		{
			float targetX = vine->GetCenterX();
			x = x + (targetX - x) * 0.25f;
			vx = 0;
		}
		vine->NotifyMarioGrabbing();
		isOnVine = true;
		currentVine = vine;
		foundVine = true;
		break;
	}

	if (!foundVine && isOnVine)
	{
		if (currentVine) currentVine->NotifyMarioReleased();
		isOnVine = false;
		currentVine = nullptr;
		if (state == MARIO_STATE_CLIMBING)
			SetState(MARIO_STATE_IDLE);
	}
}

void CMario::OnNoCollision(DWORD dt)
{
	x += vx * dt;
	y += vy * dt;
	isOnPlatform = false;
	isOnMusicBrick = false;
}

void CMario::OnCollisionWith(LPCOLLISIONEVENT e)
{

	if (e->ny != 0 && e->obj->IsBlocking())
	{
		vy = 0;
		if (e->ny < 0)
		{
			isOnPlatform = true;
			if (dynamic_cast<CMusicBrick*>(e->obj))
				isOnMusicBrick = true;

			CFlyWood* wood = dynamic_cast<CFlyWood*>(e->obj);
			if (wood)
			{
				ridingPlatform = wood;
				wood->NotifyMarioLanded();
			}
		}
	}

	else if (e->nx != 0 && e->obj->IsBlocking())
	{
		vx = 0;
	}









	if (dynamic_cast<CEnemy*>(e->obj))
	{
		if (!isSitting)
		{
			OnCollisionWithGoomba(e);
		}
	}

	else if (dynamic_cast<CTurtleShell*>(e->obj))
	{
		if (e->nx != 0)
		{
			CTurtleShell* shell = dynamic_cast<CTurtleShell*>(e->obj);
			shell->Push(nx);
		}
	}
	else if (dynamic_cast<CEnemyShootingObject*>(e->obj))
	{
		if (untouchable == 0) // Chỉ xử lý khi Mario KHÔNG trong trạng thái bất tử
		{
			if (!isSitting)
			{
				// Tùy chọn: Xóa cây boomerang ngay sau khi trúng Mario
				e->obj->Delete();

				if (level > MARIO_LEVEL_SMALL) // Nếu đang là Mario lớn
				{
					level = MARIO_LEVEL_SMALL; // Giảm xuống Mario nhỏ
					StartUntouchable();        // Bật trạng thái nhấp nháy bất tử
				}
				else // Nếu đang là Mario nhỏ sẵn rồi
				{
					DebugOut(L">>> Mario TRÚNG BOOMERANG DIE >>> \n");
					SetState(MARIO_STATE_DIE); // Chết luôn
				}
			}
		}
	}
	else if (dynamic_cast<CBossSpawner*>(e->obj))
	{
		e->obj->SetState(BOSS_SPAWNER_STATE_SPAWN);
	}








	else if (dynamic_cast<CCoin*>(e->obj))
		OnCollisionWithCoin(e);
	else if (dynamic_cast<CPortal*>(e->obj))
		OnCollisionWithPortal(e);
	else if (dynamic_cast<CFlower*>(e->obj))
	{
		SwitchItem(new FirePower());
		level = MARIO_LEVEL_BIG;
		e->obj->Delete();
	}
	else if (dynamic_cast<CQuestion_Block*>(e->obj))
	{
		CQuestion_Block* questionBlock = dynamic_cast<CQuestion_Block*>(e->obj);
		if (e->ny > 0)
		{
			questionBlock->Activate();
			questionBlock->StartBounce();
		}
	}
	else if (dynamic_cast<CChest*>(e->obj))
	{
		CChest* chest = dynamic_cast<CChest*>(e->obj);
		if (e->ny > 0) chest->StartBounce();
		chest->Activate();
	}
	else if (dynamic_cast<CBreakBrick*>(e->obj))
	{
		if (e->ny > 0)
		{
			dynamic_cast<CBreakBrick*>(e->obj)->StartBounce();
			dynamic_cast<CBreakBrick*>(e->obj)->OnHit();
		}
	}
	else if (dynamic_cast<CWeaponRock*>(e->obj) && isInteract)
	{
		CWeaponRock* weaponRock = dynamic_cast<CWeaponRock*>(e->obj);
		weaponRock->Activate(this);

	}
	else if (dynamic_cast<CYellowBrick*>(e->obj))
	{
		if (e->ny > 0)
		{
			dynamic_cast<CYellowBrick*>(e->obj)->StartBounce();
			dynamic_cast<CYellowBrick*>(e->obj)->OnHit();
		}
	}
	else if (dynamic_cast<CMusicBrick*>(e->obj))
	{
		dynamic_cast<CMusicBrick*>(e->obj)->OnHit();
	}
	else if (dynamic_cast<CSpike*>(e->obj))	//giẫm Spike
	{
		if (untouchable == 0)	//nếu ko bất tử
		{
			if (level > MARIO_LEVEL_SMALL)	//nếu đang big
			{
				level = MARIO_LEVEL_SMALL;
				StartUntouchable();
			}
			else	//nếu đang small
			{
				SetState(MARIO_STATE_DIE);
			}
		}
	}
	else if (dynamic_cast<CKey*>(e->obj))
	{
		OnCollisionWithKey(e);
	}
}

void CMario::OnCollisionWithGoomba(LPCOLLISIONEVENT e)
{
	CEnemy* enemy = dynamic_cast<CEnemy*>(e->obj);

	// jump on top >> kill Goomba and deflect a bit 
	if (e->ny < 0)
	{
		if (enemy->GetState() != ENEMY_STATE_DIE)
		{
			enemy->OnStomp();
			vy = -MARIO_JUMP_DEFLECT_SPEED;
			last_stomp_time = GetTickCount64();  // ghi lại thời điểm giẫm
		}
	}
	else // hit by Goomba
	{
		if (untouchable == 0)
		{
			if (enemy->GetState() != ENEMY_STATE_DIE)
			{
				// Nếu vừa mới giẫm xong (đang trong thời gian deflect) thì bỏ qua
				if (GetTickCount64() - last_stomp_time < MARIO_STOMP_GRACE_TIME) return;

				if (level > MARIO_LEVEL_SMALL)
				{
					level = MARIO_LEVEL_SMALL;
					StartUntouchable();
				}
				else
				{
					DebugOut(L">>> Mario DIE >>> \n");
					SetState(MARIO_STATE_DIE);
				}
			}
		}
	}
}

void CMario::OnCollisionWithCoin(LPCOLLISIONEVENT e)
{
	e->obj->Delete();

	int currentStage = CGame::GetInstance()->GetCurrentSceneId();
	if (currentStage >= 1 && currentStage <= 6 && completed[currentStage]) return;

	CGame::GetInstance()->AddCoinCount(1);

	int coin;
	CGame::GetInstance()->GetCoinCount(coin);
	DebugOut(L"snfaoincisaiw");

	if (coin >= 100)
	{
		CGame::GetInstance()->AddCoinCount(-100);
		if (CMario::totalDeaths > 0)
			CMario::totalDeaths--;
	}
}
void CMario::OnCollisionWithKey(LPCOLLISIONEVENT e)
{
	CKey* key = dynamic_cast<CKey*>(e->obj);
	if (!key) return;

	if (GetTickCount64() - key->GetSpawnTime() < 800)
		return; // Chưa đủ thời gian

	hasKey = true;
	key->Delete();
	
}
void CMario::OnCollisionWithPortal(LPCOLLISIONEVENT e)
{
	if (!hasKey)
		return;      // Chưa có chìa khóa thì không làm gì

	CPortal* p = (CPortal*)e->obj;
	int currentStage = CGame::GetInstance()->GetCurrentSceneId();

	CMario::lastStageId = currentStage;

	if (currentStage >= 1 && currentStage <= 6)
	{
		completed[currentStage] = true;
		SaveGame();
	}

	hasKey = false;   // Nếu muốn mỗi màn phải nhặt lại key

	CGame::GetInstance()->InitiateSwitchScene(9);
}

//
// Get animation ID for small Mario
//
int CMario::GetAniIdSmall()
{
	int aniId = -1;
	if (!isOnPlatform)
	{
		if (abs(ax) == MARIO_ACCEL_RUN_X)
		{
			if (nx >= 0)
				aniId = ID_ANI_MARIO_SMALL_JUMP_RUN_RIGHT;
			else
				aniId = ID_ANI_MARIO_SMALL_JUMP_RUN_LEFT;
		}
		else
		{
			if (nx >= 0)
				aniId = ID_ANI_MARIO_SMALL_JUMP_WALK_RIGHT;
			else
				aniId = ID_ANI_MARIO_SMALL_JUMP_WALK_LEFT;
		}
	}
	else
		if (isSitting)
		{
			if (nx > 0)
				aniId = ID_ANI_MARIO_SIT_RIGHT;
			else
				aniId = ID_ANI_MARIO_SIT_LEFT;
		}
		else
			if (vx == 0)
			{
				if (nx > 0) aniId = ID_ANI_MARIO_SMALL_IDLE_RIGHT;
				else aniId = ID_ANI_MARIO_SMALL_IDLE_LEFT;
			}
			else if (vx > 0)
			{
				if (ax < 0)
					aniId = ID_ANI_MARIO_SMALL_BRACE_RIGHT;
				else if (ax == MARIO_ACCEL_RUN_X)
					aniId = ID_ANI_MARIO_SMALL_RUNNING_RIGHT;
				else if (ax == MARIO_ACCEL_WALK_X)
					aniId = ID_ANI_MARIO_SMALL_WALKING_RIGHT;
			}
			else // vx < 0
			{
				if (ax > 0)
					aniId = ID_ANI_MARIO_SMALL_BRACE_LEFT;
				else if (ax == -MARIO_ACCEL_RUN_X)
					aniId = ID_ANI_MARIO_SMALL_RUNNING_LEFT;
				else if (ax == -MARIO_ACCEL_WALK_X)
					aniId = ID_ANI_MARIO_SMALL_WALKING_LEFT;
			}

	if (aniId == -1) aniId = ID_ANI_MARIO_SMALL_IDLE_RIGHT;

	return aniId;
}


//
// Get animdation ID for big Mario
//
int CMario::GetAniIdBig()
{
	int aniId = -1;
	if (!isOnPlatform)
	{
		if (abs(ax) == MARIO_ACCEL_RUN_X)
		{
			if (nx >= 0)
				aniId = ID_ANI_MARIO_JUMP_RUN_RIGHT;
			else
				aniId = ID_ANI_MARIO_JUMP_RUN_LEFT;
		}
		else
		{
			if (nx >= 0)
				aniId = ID_ANI_MARIO_JUMP_WALK_RIGHT;
			else
				aniId = ID_ANI_MARIO_JUMP_WALK_LEFT;
		}
	}
	else
		if (isSitting)
		{
			if (nx > 0)
				aniId = ID_ANI_MARIO_SIT_RIGHT;
			else
				aniId = ID_ANI_MARIO_SIT_LEFT;
		}
		else
			if (vx == 0)
			{
				if (nx > 0) aniId = ID_ANI_MARIO_IDLE_RIGHT;
				else aniId = ID_ANI_MARIO_IDLE_LEFT;
			}
			else if (vx > 0)
			{
				if (ax < 0)
					aniId = ID_ANI_MARIO_BRACE_RIGHT;
				else if (ax == MARIO_ACCEL_RUN_X)
					aniId = ID_ANI_MARIO_RUNNING_RIGHT;
				else if (ax == MARIO_ACCEL_WALK_X)
					aniId = ID_ANI_MARIO_WALKING_RIGHT;
			}
			else // vx < 0
			{
				if (ax > 0)
					aniId = ID_ANI_MARIO_BRACE_LEFT;
				else if (ax == -MARIO_ACCEL_RUN_X)
					aniId = ID_ANI_MARIO_RUNNING_LEFT;
				else if (ax == -MARIO_ACCEL_WALK_X)
					aniId = ID_ANI_MARIO_WALKING_LEFT;
			}

	if (aniId == -1) aniId = ID_ANI_MARIO_IDLE_RIGHT;

	return aniId;
}

void CMario::Render()
{
	if (CGame::GetInstance()->GetCurrentSceneId() == 7 || CGame::GetInstance()->GetCurrentSceneId() == 8 || CGame::GetInstance()->GetCurrentSceneId() == 9)
		return;

	CAnimations* animations = CAnimations::GetInstance();
	int aniId = -1;

	if (state == MARIO_STATE_DIE)
		aniId = ID_ANI_MARIO_DIE;
	else if (level == MARIO_LEVEL_BIG)
		aniId = GetAniIdBig();
	else if (level == MARIO_LEVEL_SMALL)
		aniId = GetAniIdSmall();

	animations->Get(aniId)->Render(x, y);

	//RenderBoundingBox();

	DebugOutTitle(L"Coins: %d", coin);
}

void CMario::SetState(int state)
{
	// DIE is the end state, cannot be changed! 
	if (this->state == MARIO_STATE_DIE) return;

	switch (state)
	{
	case MARIO_STATE_RUNNING_RIGHT:
		if (isSitting) break;
		maxVx = MARIO_RUNNING_SPEED;
		ax = MARIO_ACCEL_RUN_X;
		nx = 1;
		break;
	case MARIO_STATE_RUNNING_LEFT:
		if (isSitting) break;
		maxVx = -MARIO_RUNNING_SPEED;
		ax = -MARIO_ACCEL_RUN_X;
		nx = -1;
		break;
	case MARIO_STATE_WALKING_RIGHT:
		if (isSitting) break;
		maxVx = MARIO_WALKING_SPEED;
		ax = MARIO_ACCEL_WALK_X;
		nx = 1;
		break;
	case MARIO_STATE_WALKING_LEFT:
		if (isSitting) break;
		maxVx = -MARIO_WALKING_SPEED;
		ax = -MARIO_ACCEL_WALK_X;
		nx = -1;
		break;
	case MARIO_STATE_JUMP:
		if (isSitting) break;
		if (isOnVine)
		{
			if (currentVine) currentVine->NotifyMarioReleased();
			DetachFromVine();
			y += -MARIO_JUMP_SPEED_Y;
			break;
		}
		if (isOnPlatform)
		{
			if (isOnMusicBrick)
			{
				if (abs(this->vx) == MARIO_RUNNING_SPEED)
					vy = -MARIO_JUMP_RUN_SPEED_Y * 2.0f;
				else
					vy = -MARIO_JUMP_SPEED_Y * 2.0f;
			}
			else
			{
				if (abs(this->vx) == MARIO_RUNNING_SPEED)
					vy = -MARIO_JUMP_RUN_SPEED_Y;
				else
					vy = -MARIO_JUMP_SPEED_Y;
			}
		}
		break;

	case MARIO_STATE_RELEASE_JUMP:
		if (vy < 0) vy += MARIO_JUMP_SPEED_Y / 2;
		break;

	case MARIO_STATE_SIT:
		if (isOnPlatform && level != MARIO_LEVEL_SMALL)
		{
			state = MARIO_STATE_IDLE;
			isSitting = true;
			vx = 0; vy = 0.0f;
			maxVx = 0;
			y += MARIO_SIT_HEIGHT_ADJUST;
		}
		break;

	case MARIO_STATE_SIT_RELEASE:
		if (isSitting)
		{
			isSitting = false;
			state = MARIO_STATE_IDLE;
			y -= MARIO_SIT_HEIGHT_ADJUST;
		}
		break;

	case MARIO_STATE_IDLE:
		ax = 0.0f;
		vx = 0.0f;
		break;

	case MARIO_STATE_CLIMBING:
		ax = 0;
		vx = 0;
		ay = 0;
		break;

	case MARIO_STATE_DIE:
		if (state == MARIO_STATE_DIE) break;
		vy = -MARIO_JUMP_DEFLECT_SPEED;
		vx = 0;
		ax = 0;
		break;
	}

	CGameObject::SetState(state);
	//DebugOut(L"[INFO] CurrentState: %d\n", state);
}

void CMario::GetBoundingBox(float& left, float& top, float& right, float& bottom)
{
	if (level == MARIO_LEVEL_BIG)
	{
		if (isSitting)
		{
			left = x - MARIO_BIG_SITTING_BBOX_WIDTH / 2;
			top = y - MARIO_BIG_SITTING_BBOX_HEIGHT / 2;
			right = left + MARIO_BIG_SITTING_BBOX_WIDTH;
			bottom = top + MARIO_BIG_SITTING_BBOX_HEIGHT;
		}
		else
		{
			left = x - MARIO_BIG_BBOX_WIDTH / 2;
			top = y - MARIO_BIG_BBOX_HEIGHT / 2;
			right = left + MARIO_BIG_BBOX_WIDTH;
			bottom = top + MARIO_BIG_BBOX_HEIGHT;
		}
	}
	else
	{
		left = x - MARIO_SMALL_BBOX_WIDTH / 2;
		top = y - MARIO_SMALL_BBOX_HEIGHT / 2;
		right = left + MARIO_SMALL_BBOX_WIDTH;
		bottom = top + MARIO_SMALL_BBOX_HEIGHT;
	}
}

void CMario::SetLevel(int l)
{
	// Adjust position to avoid falling off platform
	if (this->level == MARIO_LEVEL_SMALL)
	{
		y -= (MARIO_BIG_BBOX_HEIGHT - MARIO_SMALL_BBOX_HEIGHT) / 2;
	}
	level = l;
}

void CMario::SwitchItem(Item* item)
{
	if (item == nullptr) return;
	if (currentItem != nullptr) currentItem->Delete();
	currentItem = item;
}

void CMario::ActivateCurrentItem() {
	DebugOut(L"[INFO] Attempting to activate current item...\n");
	if (currentItem == nullptr || currentItem->IsDeleted())
		return;

	currentItem->Activate(this);
}