#include "BossPhase2.h"
#include "debug.h"

CBossPhase2::CBossPhase2(float x, float y, float HuongDix) :CEnemy(x, y, HuongDix)
{
	this->Health = 5;
	this->KnockbackSpeedX = 0.015f;
	this->KnockbackSpeedY = 0.035f;



	this->ax = 0;
	this->vy = 0.075;
	this->ay = BOSSPHASE2_GRAVITY;
	die_start = -1;
	SetState(BOSSPHASE2_STATE_WALKING);
}

void CBossPhase2::GetBoundingBox(float& left, float& top, float& right, float& bottom)
{
	if (state == BOSSPHASE2_STATE_DIE)
	{
		left = x - BOSSPHASE2_BBOX_WIDTH / 2;
		top = y - BOSSPHASE2_BBOX_HEIGHT_DIE / 2;
		right = left + BOSSPHASE2_BBOX_WIDTH;
		bottom = top + BOSSPHASE2_BBOX_HEIGHT_DIE;
	}
	else
	{
		left = x - BOSSPHASE2_BBOX_WIDTH / 2;
		top = y - BOSSPHASE2_BBOX_HEIGHT / 2;
		right = left + BOSSPHASE2_BBOX_WIDTH;
		bottom = top + BOSSPHASE2_BBOX_HEIGHT;
	}
}

void CBossPhase2::OnNoCollision(DWORD dt)
{
	x += vx * dt;
	y += vy * dt;
};

void CBossPhase2::OnCollisionWith(LPCOLLISIONEVENT e)
{
	if (!e->obj->IsBlocking()) return;
	if (dynamic_cast<CEnemy*>(e->obj)) return;


	if (e->nx != 0)
	{
		// chỉ đổi hướng nếu đang đi về phía tường
		if ((vx > 0 && e->nx < 0) || (vx < 0 && e->nx > 0))
		{
			vx = -vx;
			HuongDix = -HuongDix;
		}
	}
	if (e->ny != 0)
	{
		if ((vy > 0 && e->ny < 0) || (vy < 0 && e->ny > 0))
		{
			vy = -vy;
		}
	}
}

void CBossPhase2::Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects)
{
	if ((state == BOSSPHASE2_STATE_DIE) && (GetTickCount64() - die_start > BOSSPHASE2_DIE_TIMEOUT))
	{
		isDeleted = true;
		return;
	}

	CGameObject::Update(dt, coObjects);
	CCollision::GetInstance()->Process(this, dt, coObjects);
}


void CBossPhase2::Render()
{
	int aniId = ID_ANI_BOSSPHASE2_WALKING;
	if (state == BOSSPHASE2_STATE_DIE)
	{
		aniId = ID_ANI_BOSSPHASE2_DIE;
	}

	CAnimations::GetInstance()->Get(aniId)->Render(x, y);
	RenderBoundingBox();
}

void CBossPhase2::SetState(int state)
{
	CGameObject::SetState(state);
	switch (state)
	{
	case BOSSPHASE2_STATE_DIE:
		die_start = GetTickCount64();
		y += (BOSSPHASE2_BBOX_HEIGHT - BOSSPHASE2_BBOX_HEIGHT_DIE) / 2;
		vx = 0;
		vy = 0.1;
		ay = 0;
		break;
	case BOSSPHASE2_STATE_WALKING:
		vx = -HuongDix * BOSSPHASE2_WALKING_SPEED;
		break;
	}
}

bool CBossPhase2::IsGroundAhead(vector<LPGAMEOBJECT>* coObjects)
{
	return true;
}

void CBossPhase2::OnStomp()
{
	Health--;
	if (Health <= 0)
	{
		SetState(ENEMY_STATE_DIE);
	}


	if (vx != 0)
	{
		vx += (vx / abs(vx)) * KnockbackSpeedX;
	}
	if (vy != 0)
	{
		vy += (vy / abs(vy)) * KnockbackSpeedY;
	}
}