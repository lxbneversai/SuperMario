#pragma once

#include "GameObject.h"
#include "debug.h"

class CKey : public CGameObject
{
private:
    ULONGLONG spawnTime;
public:
    ULONGLONG GetSpawnTime() { return spawnTime; }
    CKey(float x, float y) : CGameObject(x, y)
    {
        spawnTime = GetTickCount64();
    }

    void Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects);
    void GetBoundingBox(float& l, float& t, float& r, float& b);
    void Render();
    int IsBlocking() { return 0; }
    int IsCollidable()
    {
        if (GetTickCount64() - spawnTime < 800)
            return 0;       // chưa cho va chạm

        return 1;
    }


};