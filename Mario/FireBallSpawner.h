#pragma once
#include "GameObject.h"

#define FIREBALL_SPAWNER_TIMEOUT 2500
#define FIREBALL_SPAWN_INTERVAL 200

class CFireBallSpawner : public CGameObject
{
public:
    ULONGLONG spawn_start_time = -1;
    ULONGLONG next_spawn_time = -1;

    CFireBallSpawner() : CGameObject() {};
    CFireBallSpawner(float x, float y);

    virtual void Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects);

    virtual void Render() override
    {
        // No rendering needed for the spawner, so leave it empty
    }

    virtual void GetBoundingBox(float& l, float& t, float& r, float& b) override
    {
        // No bounding box needed for the spawner, so set it to zero
        l = t = r = b = 0;
    }

    virtual void SetState(int state) override
    {
        // Implementation for SetState (if needed)
    }
};