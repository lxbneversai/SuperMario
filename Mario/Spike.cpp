#include "Spike.h"
#include "Animations.h"

CSpike::CSpike(float x, float y, float minX, float maxX) : CGameObject(x, y)
{
    this->x = x;
    this->y = y;

    this->minX = minX;
    this->maxX = maxX;

    vx = 0.05f;
}

void CSpike::Render()
{
    CAnimations::GetInstance()->Get(91001)->Render(x, y);   //91001 la animationID cua Spike

    RenderBoundingBox();
}

void CSpike::GetBoundingBox(float& l, float& t, float& r, float& b)
{
    l = x - SPIKE_BBOX_WIDTH / 2;
    t = y - SPIKE_BBOX_HEIGHT / 2;
    r = l + SPIKE_BBOX_WIDTH;
    b = t + SPIKE_BBOX_HEIGHT;
}

void CSpike::Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects)
{    
    if (minX != maxX)
    {
        x += vx * dt;

        if (x <= minX)
        {
            x = minX;
            vx = -vx;
        }

        if (x >= maxX)
        {
            x = maxX;
            vx = -vx;
        }
    }
}