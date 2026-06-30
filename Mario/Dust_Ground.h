#pragma once

#include "GameObject.h"
#include "Sprites.h"
#include "AssetIDs.h"

#define DGROUND_CELL_W   16
#define DGROUND_CELL_H   16

class CDustGround : public CGameObject
{
private:
    int length;
    int height;
    int flip;

public:
    CDustGround(float x, float y, int length, int height, int flip = 0)
        : CGameObject(x, y)
    {
        this->length = (length < 2) ? 2 : length;
        this->height = (height < 2) ? 2 : height;
        this->flip = flip;
    }

    void Render();
    void Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects = NULL) {}
    void GetBoundingBox(float& l, float& t, float& r, float& b);
};
