#include "Boss.h"
#include "PlayScene.h"
#include "debug.h"
#include "FireBallSpawner.h"

CBoss::CBoss(float x, float y, float HuongDix) :CEnemy(x, y, HuongDix)
{
	this->Health = 4;
	this->KnockbackSpeedX = 0.1f;
	this->KnockbackSpeedY = 0.2f;



	this->ax = 0;
	this->ay = BOSS_GRAVITY;
	die_start = -1;

	Reset_Boomarang_Time = GetTickCount64() + RESET_FIREBALL_INTERVAL;

	SetState(BOSS_STATE_WALKING);
}

void CBoss::GetBoundingBox(float& left, float& top, float& right, float& bottom)
{
	if (state == BOSS_STATE_DIE)
	{
		left = x - BOSS_BBOX_WIDTH / 2;
		top = y - BOSS_BBOX_HEIGHT_DIE / 2;
		right = left + BOSS_BBOX_WIDTH;
		bottom = top + BOSS_BBOX_HEIGHT_DIE;
	}
	else
	{
		left = x - BOSS_BBOX_WIDTH / 2;
		top = y - BOSS_BBOX_HEIGHT / 2;
		right = left + BOSS_BBOX_WIDTH;
		bottom = top + BOSS_BBOX_HEIGHT;
	}
}

void CBoss::OnNoCollision(DWORD dt)
{
	x += vx * dt;
	y += vy * dt;
};

void CBoss::OnCollisionWith(LPCOLLISIONEVENT e)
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

void CBoss::Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects)
{
	if (state == BOSS_STATE_DIE  && !isDead)
	{
		vy = -BOSS_GRAVITY * 325;
		isDead = true;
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



	if ((state == BOSS_STATE_DIE) && (GetTickCount64() - die_start > BOSS_DIE_TIMEOUT))
	{
		if (CPlayScene* scene = dynamic_cast<CPlayScene*>(CGame::GetInstance()->GetCurrentScene())) {
			
			scene->AddObject(new CBossPhase2(x - 150, y, 1));
			scene->AddObject(new CBossPhase2(x + 150, y, 1));
			scene->AddObject(new CBossPhase2(x, y, 1));
			
			
			
			
			int minX = -150;
			int maxX = 150;
			int minY = -30;
			int maxY = 30;



			for (int i = 0; i < 3; i++) {
				int rdX = minX + rand() % (maxX - minX);
				int rdY = minY + rand() % (maxY - minY);

				CFireBallSpawner* fireBallSpawner = new CFireBallSpawner(x + rdX, y + rdY);
				scene->AddObject(fireBallSpawner);
			}


			for (int i = 0; i < 4; i++) {
				int rdX = minX + rand() % (maxX - minX);
				int rdY = minY + rand() % (maxY - minY);
				int rd = (rand() % 2 == 0) ? -1 : 1;

				CGoomba* goomba = new CGoomba(x + rdX, y + rdY, rd);
				goomba->AddVy(10);

				scene->AddObject(goomba);
			}

			for (int i = 0; i < 1; i++) {
				int rdX = minX + rand() % (maxX - minX);
				int rdY = minY + rand() % (maxY - minY);
				int rd = (rand() % 2 == 0) ? -1 : 1;

				CTurtle* turtle = new CTurtle(x + rdX, y + rdY, rd);
				turtle->AddVy(10);

				scene->AddObject(turtle);
			}

			for (int i = 0; i < 1; i++) {
				int rdX = minX + rand() % (maxX - minX);
				int rdY = minY + rand() % (maxY - minY);
				int rd = (rand() % 2 == 0) ? -1 : 1;

				CFlyTurtle* flyTurtle = new CFlyTurtle(x + rdX, y + rdY, rd);
				flyTurtle->AddVy(10);

				scene->AddObject(flyTurtle);
			}

			for (int i = 0; i < 2; i++) {
				int rdX = minX + rand() % (maxX - minX);
				int rdY = minY + rand() % (maxY - minY);
				int rd = (rand() % 2 == 0) ? -1 : 1;

				CShootingBoombarangTurtle* shootingBoombarangTurtle = new CShootingBoombarangTurtle(x + rdX, y + rdY, rd);
				shootingBoombarangTurtle->AddVy(10);

				scene->AddObject(shootingBoombarangTurtle);
			}
		}

		isDeleted = true;
		return;
	}

	if (state == BOSS_STATE_WALKING && GetTickCount64() >= Reset_Boomarang_Time)
	{
		ResetFireBall();
	}
	else if (state == BOSS_STATE_READYTOFIRE && GetTickCount64() >= next_shoot_time)
	{
		Shoot();
	}


	CGameObject::Update(dt, coObjects);
	CCollision::GetInstance()->Process(this, dt, coObjects);
}


void CBoss::Render()
{
	int aniId = ID_ANI_BOSS_PHASE1_WALKING;
	if (state == BOSS_STATE_DIE)
	{
		aniId = ID_ANI_BOSS_DIE;
	}
	if (state == BOSS_STATE_READYTOFIRE)
	{
		aniId = ID_ANI_BOSS_FIRE;
	}

	CAnimations::GetInstance()->Get(aniId)->Render(x, y, HuongDix);
	RenderBoundingBox();
}

void CBoss::SetState(int state)
{
	CGameObject::SetState(state);
	switch (state)
	{
	case BOSS_STATE_DIE:
		die_start = GetTickCount64();
		x = 280;
		ay = 0.00125;


		y += (BOSS_BBOX_HEIGHT - BOSS_BBOX_HEIGHT_DIE) / 2;
		vx = 0;
		break;
	case BOSS_STATE_WALKING:
		vx = -HuongDix *BOSS_WALKING_SPEED;
		break;
	case BOSS_STATE_READYTOFIRE:
		vx = 0;
		break;
	}
}

bool CBoss::IsGroundAhead(vector<LPGAMEOBJECT>* coObjects)
{
	return true;
}

void CBoss::Shoot()
{
	CPlayScene* scene = dynamic_cast<CPlayScene*>(CGame::GetInstance()->GetCurrentScene());
	if (scene)
	{
		int minX = -10;
		int maxX = 10;
		int minY = -80;
		int maxY = -100;

		int rdX = minX + rand() % (maxX - minX);
		int rdY = minY + rand() % (maxY - minY);

		CFireBallSpawner* fireBallSpawner = new CFireBallSpawner(x + rdX, y + rdY);
		scene->AddObject(fireBallSpawner);
	}


	Reset_Boomarang_Time = GetTickCount64() + RESET_FIREBALL_INTERVAL;

	SetState(BOSS_STATE_WALKING);
}

void CBoss::ResetFireBall()
{
	// --- Tính toán thời gian random cho lần ném TIẾP THEO ---
	int delay = SHOOTINGFIREBALL_INTERVAL_MIN + rand() % (SHOOTINGFIREBALL_INTERVAL_MAX - SHOOTINGFIREBALL_INTERVAL_MIN);
	next_shoot_time = GetTickCount64() + delay;

	SetState(BOSS_STATE_READYTOFIRE);
}