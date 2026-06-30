#include "FireBall.h"

#include "debug.h"

CFireBall::CFireBall(float x, float y, float HuongDiX) : CEnemyShootingObject(x, y, HuongDiX)
{
	this->ax = 0;
	this->ay = FIREBALL_GRAVITY;
	this->HuongDiX = -HuongDiX;
}

void CFireBall::GetBoundingBox(float& left, float& top, float& right, float& bottom)
{
	left = x - FIREBALL_BBOX_WIDTH / 2;
	top = y - FIREBALL_BBOX_HEIGHT / 2;
	right = left + FIREBALL_BBOX_WIDTH;
	bottom = top + FIREBALL_BBOX_HEIGHT;
}

void CFireBall::OnNoCollision(DWORD dt)
{
	x += vx * dt;
	y += vy * dt;
};

void CFireBall::Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects)
{
	vy += ay * dt;
	vx += ax * dt;

	x += vx * dt;
	y += vy * dt;

	if (y > 1000)
	{
		isDeleted = true;
		return;
	}

	CGameObject::Update(dt, coObjects);
}


void CFireBall::Render()
{
	int aniId = ID_ANI_FIREBALL;

	CAnimations::GetInstance()->Get(aniId)->Render(x, y, HuongDiX, 1, -HuongDiX * 90);
	//RenderBoundingBox();
}

void CFireBall::SetState(int state)
{
	CGameObject::SetState(state);

	vx = HuongDiX * FIREBALL_WALKING_SPEED;
}

void CFireBall::OnCollisionWith(LPCOLLISIONEVENT e)
{
	if (!e->obj->IsBlocking())
	{
		vx = -vx;
		vy = -vy;
		HuongDiX = -HuongDiX;
	}
}