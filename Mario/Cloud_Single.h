#pragma once

#include "GameObject.h"
#include "Sprites.h"

#define ID_SPRITE_CLOUD_SINGLE 750001

#define CLOUD_SINGLE_CELL_W  16
#define CLOUD_SINGLE_CELL_H  16

class CCloudSingle : public CGameObject
{
public:
    CCloudSingle(float x, float y) : CGameObject(x, y) {}

    void Render();
    void Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects = NULL) {}
    void GetBoundingBox(float& l, float& t, float& r, float& b);

    int IsDirectionColliable(float nx, float ny) override
    {
        if (nx == 0 && ny == -1) return 1;
        return 0;
    }
};