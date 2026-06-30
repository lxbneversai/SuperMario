#include "FireBallSpawner.h"
#include "PlayScene.h"
#include "FireBall.h"

CFireBallSpawner::CFireBallSpawner(float x, float y) : CGameObject(x, y) 
{
	spawn_start_time = GetTickCount64();
	next_spawn_time = GetTickCount64();
}

void CFireBallSpawner::Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects)
{
	if (GetTickCount64() - next_spawn_time > FIREBALL_SPAWN_INTERVAL)
	{
		if (CPlayScene* scene = dynamic_cast<CPlayScene*>(CGame::GetInstance()->GetCurrentScene())) {
			int minX = -150;
			int maxX = 150;
			int minY = -30;
			int maxY = 30;


			for (int i = 0; i < 5; i++) {
				int rdX = minX + rand() % (maxX - minX);
				int rdY = minY + rand() % (maxY - minY);
				int rd = (rand() % 2 == 0) ? -1 : 1;

				CFireBall* fireBall = new CFireBall(x + rdX, y + rdY, rd);
				fireBall->SetState(1);
				scene->AddObject(fireBall);
			}
		}

		next_spawn_time = GetTickCount64();
	}

	if (GetTickCount64() - spawn_start_time > FIREBALL_SPAWNER_TIMEOUT)
	{
		isDeleted = true;
		return;
	}
}