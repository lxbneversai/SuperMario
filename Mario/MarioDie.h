#pragma once
#include "GameObject.h"
class CMarioDie : public CGameObject
{
public:
    CMarioDie(float x, float y) : CGameObject(x, y) {}
    void Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects) {}
    void GetBoundingBox(float& l, float& t, float& r, float& b) {}
    void Render();
};
