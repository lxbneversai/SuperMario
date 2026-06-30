#include "Cloud_Single.h"

void CCloudSingle::Render()
{
    CSprites::GetInstance()->Get(ID_SPRITE_CLOUD_SINGLE)->Draw(x, y);
}

void CCloudSingle::GetBoundingBox(float& l, float& t, float& r, float& b)
{
    l = x - CLOUD_SINGLE_CELL_W / 2.0f;
    t = y - CLOUD_SINGLE_CELL_H / 2.0f;
    r = l + CLOUD_SINGLE_CELL_W;
    b = t + CLOUD_SINGLE_CELL_H;
}