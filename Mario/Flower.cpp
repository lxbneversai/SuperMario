#include "Flower.h"
#include "Mario.h"
#include "CFireStraight.h"
#include "Item.h"

void CFlower::Render()
{
	CAnimations* animations = CAnimations::GetInstance();
	animations->Get(ID_ANI_FLOWER)->Render(x, y);

}

void CFlower::GetBoundingBox(float& l, float& t, float& r, float& b)
{
	l = x - FLOWER_BBOX_WIDTH / 2;
	t = y - FLOWER_BBOX_HEIGHT / 2;
	r = l + FLOWER_BBOX_WIDTH;
	b = t + FLOWER_BBOX_HEIGHT;
}

void CFlower::OnCollisionWith(LPCOLLISIONEVENT e)
{

}

void CFlower::Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects)
{
	if (state == FLOWER_STATE_SPAWN) {
		OnSpawn();
	}

	y += vy * dt;
		
}

void CFlower::OnSpawn()
{
	if (state != FLOWER_STATE_SPAWN) return;

	if(y < initial_y - FLOWER_WIDTH)
	{
		DebugOut(L"Flower spawned\n");	
		y = initial_y - FLOWER_WIDTH;
		SetState(FLOWER_STATE_IDLE);
		vy = 0;
	}
	else
		vy = -FLOWER_RAISE_SPEED;
}