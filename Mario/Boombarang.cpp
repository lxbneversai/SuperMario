#include "Boombarang.h"
#include "debug.h"

CBoombarang::CBoombarang(float x, float y, float HuongDiX) : CEnemyShootingObject(x, y, HuongDiX)
{
	this->ax = 0;
	this->ay = BOOMBARANG_GRAVITY;
	this->HuongDiX = -HuongDiX;
}

void CBoombarang::GetBoundingBox(float& left, float& top, float& right, float& bottom)
{
	left = x - BOOMBARANG_BBOX_WIDTH / 2;
	top = y - BOOMBARANG_BBOX_HEIGHT / 2;
	right = left + BOOMBARANG_BBOX_WIDTH;
	bottom = top + BOOMBARANG_BBOX_HEIGHT;
}

void CBoombarang::OnNoCollision(DWORD dt)
{
	x += vx * dt;
	y += vy * dt;
};

void CBoombarang::Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects)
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


void CBoombarang::Render()
{
	int aniId = ID_ANI_BOOMBARANGE;

	CAnimations::GetInstance()->Get(aniId)->Render(x, y, HuongDiX);
	//RenderBoundingBox();
}

void CBoombarang::SetState(int state)
{
	CGameObject::SetState(state);

	vx = HuongDiX * BOOMBARANG_WALKING_SPEED;
}

void CBoombarang::OnCollisionWith(LPCOLLISIONEVENT e)
{

}