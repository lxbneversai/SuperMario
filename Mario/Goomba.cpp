#include "Goomba.h"
#include "debug.h"
#include "Key.h"
#include "PlayScene.h"
#include "Game.h"

CGoomba::CGoomba(float x, float y, float HuongDix, bool dropKey) : CEnemy(x, y, HuongDix)
{
	this->dropKey = dropKey;
	DebugOut(L"Goomba (%0.f,%0.f) dropKey = %d\n", x, y, this->dropKey);

	this->Health = 2;
	this->KnockbackSpeedX = 0.1f;
	this->KnockbackSpeedY = 0.2f;



	this->ax = 0;
	this->ay = GOOMBA_GRAVITY;
	die_start = -1;
	SetState(GOOMBA_STATE_WALKING);
}

void CGoomba::GetBoundingBox(float& left, float& top, float& right, float& bottom)
{
	if (state == GOOMBA_STATE_DIE)
	{
		left = x - GOOMBA_BBOX_WIDTH / 2;
		top = y - GOOMBA_BBOX_HEIGHT_DIE / 2;
		right = left + GOOMBA_BBOX_WIDTH;
		bottom = top + GOOMBA_BBOX_HEIGHT_DIE;
	}
	else
	{
		left = x - GOOMBA_BBOX_WIDTH / 2;
		top = y - GOOMBA_BBOX_HEIGHT / 2;
		right = left + GOOMBA_BBOX_WIDTH;
		bottom = top + GOOMBA_BBOX_HEIGHT;
	}
}

void CGoomba::OnNoCollision(DWORD dt)
{
	x += vx * dt;
	y += vy * dt;
};

void CGoomba::OnCollisionWith(LPCOLLISIONEVENT e)
{
	if (!e->obj->IsBlocking()) return;
	if (dynamic_cast<CEnemy*>(e->obj)) return;

	if (e->ny != 0)
	{
		vy = 0;
	}
	else if (e->nx != 0)
	{
		// chỉ đổi hướng nếu đang đi về phía tường
		if ((vx > 0 && e->nx < 0) || (vx < 0 && e->nx > 0))
		{
			vx = -vx;
			HuongDix = -HuongDix;
		}
	}
}

void CGoomba::Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects)
{
	if (state == GOOMBA_STATE_DIE)
	{
		vy = 0;

		if (GetTickCount64() - die_start > GOOMBA_DIE_TIMEOUT)
		{
			if (dropKey)
			{
				DebugOut(L"SPAWN KEY\n");

				CPlayScene* scene =
					(CPlayScene*)CGame::GetInstance()->GetCurrentScene();

				scene->AddObject(new CKey(x, y - 10));
			}

			isDeleted = true;
			return;
		}
	}
	else
	{
		vy += ay * dt;
		vx += ax * dt;
		// đổi hướng nếu trước mặt ko có địa hình để đi tiếp
		if (!IsGroundAhead(coObjects))
		{
			vx = -vx;
			HuongDix = -HuongDix;
		}
	}

	if ((state == GOOMBA_STATE_DIE) && (GetTickCount64() - die_start > GOOMBA_DIE_TIMEOUT))
	{
		isDeleted = true;
		return;
	}

	CGameObject::Update(dt, coObjects);
	CCollision::GetInstance()->Process(this, dt, coObjects);
}


void CGoomba::Render()
{
	int aniId = ID_ANI_GOOMBA_WALKING;
	if (state == GOOMBA_STATE_DIE)
	{
		aniId = ID_ANI_GOOMBA_DIE;
	}

	CAnimations::GetInstance()->Get(aniId)->Render(x, y);
	//RenderBoundingBox();
}

void CGoomba::SetState(int state)
{
	CGameObject::SetState(state);
	switch (state)
	{
	case GOOMBA_STATE_DIE:
		die_start = GetTickCount64();

		y += (GOOMBA_BBOX_HEIGHT - GOOMBA_BBOX_HEIGHT_DIE) / 2;

		vx = 0;
		vy = 0;
		ay = 0;



		break;
	case GOOMBA_STATE_WALKING:
		vx = -HuongDix * GOOMBA_WALKING_SPEED;
		break;
	}
}
