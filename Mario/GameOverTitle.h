#pragma once
#include "GameObject.h"
class CGameOverTitle : public CGameObject
{
public:
    CGameOverTitle(float x, float y) : CGameObject(x, y) {}
    void Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects) {}
    void GetBoundingBox(float& l, float& t, float& r, float& b) {}
    void Render();
};

