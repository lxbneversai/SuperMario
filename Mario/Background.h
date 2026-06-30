#pragma once
#include "GameObject.h"

class CBackground : public CGameObject
{
    ULONGLONG startTime = 0;

public:
    CBackground(float x, float y) : CGameObject(x, y) {}

    void Render();
    void Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects);
    void GetBoundingBox(float& left, float& top, float& right, float& bottom);

    void SetStartTime()
    {
        startTime = GetTickCount64();
    }
};