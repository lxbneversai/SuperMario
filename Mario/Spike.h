#pragma once

#include "GameObject.h"

#define SPIKE_BBOX_WIDTH 17
#define SPIKE_BBOX_HEIGHT 17

#define ID_ANI_SPIKE 9000

class CSpike : public CGameObject
{
    float vx;
    float minX;
    float maxX;
public:
    CSpike(float x, float y, float minX, float maxX);

    void Render();
    void Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects);

    void GetBoundingBox(float& l, float& t, float& r, float& b);

    int IsBlocking() { return 0; }
    int IsCollidable() { return 1; }
};