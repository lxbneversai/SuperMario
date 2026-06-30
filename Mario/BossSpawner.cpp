#include "BossSpawner.h"

void CBossSpawner::Render()
{
	int aniId = ID_ANI_BOSS_SPAWNER_IDLE;
	if (state == BOSS_SPAWNER_STATE_SPAWN)
	{
		aniId = ID_ANI_BOSS_SPAWNER_SPAWN;
	}

	CAnimations::GetInstance()->Get(aniId)->Render(x,y);
	RenderBoundingBox();
}

void CBossSpawner::GetBoundingBox(float& l, float& t, float& r, float& b)
{
    l = x - BOSS_SPAWNER_BBOX_WIDTH / 2;
    t = y - BOSS_SPAWNER_BBOX_HEIGHT / 2;
    r = l + BOSS_SPAWNER_BBOX_WIDTH;
    b = t + BOSS_SPAWNER_BBOX_HEIGHT;
}

void CBossSpawner::Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects)
{
    if ((state == BOSS_SPAWNER_STATE_SPAWN) && (GetTickCount64() - spawn_start_time > BOSS_SPAWNER_SPAWN_TIMEOUT))
    {
        if (CPlayScene* scene = dynamic_cast<CPlayScene*>(CGame::GetInstance()->GetCurrentScene())) {
            scene->AddObject(new CBoss(x, y, -1));
        }
        isDeleted = true;
        return;
    }

    CGameObject::Update(dt, coObjects);
}

void CBossSpawner::SetState(int state) {
	CGameObject::SetState(state);
	if (state == BOSS_SPAWNER_STATE_SPAWN && hasSpawned == false) {
		spawn_start_time = GetTickCount64();
		hasSpawned = true;
	}
}