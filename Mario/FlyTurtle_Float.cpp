#include "FlyTurtle_Float.h"
#include "debug.h"
#include "PlayScene.h"
#include "TurtleShell.h"

CFlyTurtle_Float::CFlyTurtle_Float(float x, float y, float HuongDix) :CEnemy(x, y, HuongDix)
{
	this->Health = 5;
	this->KnockbackSpeedX = 0.0f;
	this->KnockbackSpeedY = 0.075f;

	this->HuongDix = HuongDix;


	this->ax = 0;
	this->ay = 0;
	die_start = -1;

	SetState(FLYTURTLE_STATE_FLOAT);
}

void CFlyTurtle_Float::GetBoundingBox(float& left, float& top, float& right, float& bottom)
{
	left = x - FLYTURTLE_BBOX_WIDTH / 2;
	top = y - FLYTURTLE_BBOX_HEIGHT / 2;
	right = left + FLYTURTLE_BBOX_WIDTH;
	bottom = top + FLYTURTLE_BBOX_HEIGHT;
}

void CFlyTurtle_Float::OnNoCollision(DWORD dt){
	x += vx * dt;
	y += vy * dt;
};

void CFlyTurtle_Float::OnCollisionWith(LPCOLLISIONEVENT e)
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

void CFlyTurtle_Float::Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects)
{
	vy = 0;
	ay = 0;



	vy += ay * dt;
	vx += ax * dt;

	/* đổi hướng nếu trước mặt ko có địa hình để đi tiếp
		if (!IsGroundAhead(coObjects))
		{
			vx = -vx;
			HuongDix = -HuongDix;
		}
	*/

	if (state == FLYTURTLE_STATE_DIE || y > 1000)
	{
		DebugOut(L">>> FlyTurtle DIE >>> \n");

		// Spawn mai rùa tại vị trí chết
		if (CPlayScene* scene = dynamic_cast<CPlayScene*>(CGame::GetInstance()->GetCurrentScene()))
		{
			scene->AddObject(new CTurtleShell(x, y));
		}

		isDeleted = true;
		return;
	}



	CGameObject::Update(dt, coObjects);
	CCollision::GetInstance()->Process(this, dt, coObjects);
}

void CFlyTurtle_Float::Render()
{
	int aniId = ID_ANI_FLYTURTLE_FLOAT;

	CAnimations::GetInstance()->Get(aniId)->Render(x, y, HuongDix);
	RenderBoundingBox();
}

void CFlyTurtle_Float::SetState(int state)
{
	CGameObject::SetState(state);
	switch (state)
	{
		//case FLYTURTLE_STATE_DIE:
		//	die_start = GetTickCount64();
		//	y += (FLYTURTLE_BBOX_HEIGHT - FLYTURTLE_BBOX_HEIGHT_DIE) / 2;
		//	vx = 0;
		//	vy = 0;
		//	ay = 0;
		//	break;
	case FLYTURTLE_STATE_FLOAT:
		vx = -HuongDix * FLYTURTLE_SPEED;
		break;
	}
}