#include "ShootingBoombarangTurtle.h"
#include "debug.h"
#include "PlayScene.h"
#include "TurtleShell.h"
#include "Boombarang.h"

CShootingBoombarangTurtle::CShootingBoombarangTurtle(float x, float y, float HuongDix) : CEnemy(x, y, HuongDix)
{
	this->Health = 2;
	this->KnockbackSpeedX = 0.1f;
	this->KnockbackSpeedY = 0.2f;

	this->ax = 0;
	this->ay = SHOOTINGBOOMBARANGTURTLE_GRAVITY;

	this->HuongDix = 1;
	die_start = -1;

	Reset_Boomarang_Time = GetTickCount64() + RESET_BOOMARANG_INTERVAL;

	SetState(SHOOTINGBOOMBARANGTURTLE_STATE_WALKING);
}



void CShootingBoombarangTurtle::GetBoundingBox(float& left, float& top, float& right, float& bottom)
{
	left = x - SHOOTINGBOOMBARANGTURTLE_BBOX_WIDTH / 2;
	top = y - SHOOTINGBOOMBARANGTURTLE_BBOX_HEIGHT / 2;
	right = left + SHOOTINGBOOMBARANGTURTLE_BBOX_WIDTH;
	bottom = top + SHOOTINGBOOMBARANGTURTLE_BBOX_HEIGHT;
}

void CShootingBoombarangTurtle::OnNoCollision(DWORD dt)
{
	x += vx * dt;
	y += vy * dt;
};

void CShootingBoombarangTurtle::OnCollisionWith(LPCOLLISIONEVENT e)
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

void CShootingBoombarangTurtle::Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects)
{
	vy += ay * dt;
	vx += ax * dt;

	if (state == SHOOTINGBOOMBARANGTURTLE_STATE_DIE || y > 1000)
	{
		DebugOut(L">>> ShootingBoombarangTurtle DIE >>> \n");

		// Spawn mai rùa tại vị trí chết
		if (CPlayScene* scene = dynamic_cast<CPlayScene*>(CGame::GetInstance()->GetCurrentScene()))
		{
			scene->AddObject(new CTurtleShell(x, y));
		}

		isDeleted = true;
		return;
	}

	if (state == SHOOTINGBOOMBARANGTURTLE_STATE_WALKING && GetTickCount64() >= Reset_Boomarang_Time)
	{
		ResetBoomarang();
	}
	else if (state == SHOOTINGBOOMBARANGTURTLE_STATE_WALKINGWITHBOOMBARANG && GetTickCount64() >= next_shoot_time)
	{
		Shoot();
	}



	CGameObject::Update(dt, coObjects);
	CCollision::GetInstance()->Process(this, dt, coObjects);
}

void CShootingBoombarangTurtle::Shoot()
{
	CPlayScene* scene = dynamic_cast<CPlayScene*>(CGame::GetInstance()->GetCurrentScene());
	if (scene)
	{
		CBoombarang* boombarang = new CBoombarang(x, y - 10, this->HuongDix);

		boombarang->SetState(1);
		scene->AddObject(boombarang);
	}


	Reset_Boomarang_Time = GetTickCount64() + RESET_BOOMARANG_INTERVAL;

	SetState(SHOOTINGBOOMBARANGTURTLE_STATE_WALKING);
}

void CShootingBoombarangTurtle::ResetBoomarang()
{
	// --- Tính toán thời gian random cho lần ném TIẾP THEO ---
	int delay = SHOOTING_INTERVAL_MIN + rand() % (SHOOTING_INTERVAL_MAX - SHOOTING_INTERVAL_MIN);
	next_shoot_time = GetTickCount64() + delay;

	SetState(SHOOTINGBOOMBARANGTURTLE_STATE_WALKINGWITHBOOMBARANG);
}

void CShootingBoombarangTurtle::Render()
{
	int aniId = ID_ANI_SHOOTINGBOOMBARANGTURTLE_WALKINGWTHBOOMBARANG;
	if (state == SHOOTINGBOOMBARANGTURTLE_STATE_WALKING)
	{
		aniId = ID_ANI_SHOOTINGBOOMBARANGTURTLE_WALKING;
	}

	CAnimations::GetInstance()->Get(aniId)->Render(x, y, HuongDix);
	//RenderBoundingBox();
}

void CShootingBoombarangTurtle::SetState(int state)
{
	CGameObject::SetState(state);
	switch (state)
	{
	case SHOOTINGBOOMBARANGTURTLE_STATE_WALKINGWITHBOOMBARANG:
		vx = 0;
		vy = 0;
		break;
	case SHOOTINGBOOMBARANGTURTLE_STATE_WALKING:
		vx = -HuongDix * SHOOTINGBOOMBARANGTURTLE_WALKING_SPEED;
		break;
	case SHOOTINGBOOMBARANGTURTLE_STATE_DIE:
		break;
	}
}
