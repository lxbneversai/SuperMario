#include "Fly_Wood.h"
#include "Mario.h"

void CFlyWood::Render()
{
    CSprites* s = CSprites::GetInstance();
    float xx = x;

    s->Get(ID_SPRITE_FLYWOOD_LEFT)->Draw(xx, y);
    xx += FLYWOOD_SPRITE_WIDTH;

    for (int i = 1; i < length - 1; i++)
    {
        s->Get(ID_SPRITE_FLYWOOD_MIDDLE)->Draw(xx, y);
        xx += FLYWOOD_SPRITE_WIDTH;
    }

    if (length > 1)
        s->Get(ID_SPRITE_FLYWOOD_RIGHT)->Draw(xx, y);
}

void CFlyWood::Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects)
{
    marioOnTopPrev = marioOnTop;
    marioOnTop = false;

    CGameObject::Update(dt, coObjects);

    vector<LPGAMEOBJECT> walls;
    if (coObjects)
    {
        for (auto obj : *coObjects)
        {
            if (obj == this) continue;
            if (!obj->IsBlocking()) continue;
            walls.push_back(obj);
        }
    }
    CCollision::GetInstance()->Process(this, dt, &walls);

    switch (bounceState)
    {
    case FLYWOOD_STATE_IDLE:
        if (marioOnTopPrev)
            bounceState = FLYWOOD_STATE_DROPPING;
        break;

    case FLYWOOD_STATE_DROPPING:
        bounceOffset += FLYWOOD_BOUNCE_SPEED * dt;
        if (bounceOffset >= FLYWOOD_BOUNCE_DROP)
        {
            bounceOffset = FLYWOOD_BOUNCE_DROP;
            bounceState = FLYWOOD_STATE_HOLDING;
            holdStart = GetTickCount64();
        }
        break;

    case FLYWOOD_STATE_HOLDING:
        if (marioOnTopPrev)
            holdStart = GetTickCount64();

        if (GetTickCount64() - holdStart >= FLYWOOD_HOLD_TIME)
            bounceState = FLYWOOD_STATE_RISING;
        break;

    case FLYWOOD_STATE_RISING:
        bounceOffset -= FLYWOOD_BOUNCE_SPEED * dt;
        if (bounceOffset <= 0)
        {
            bounceOffset = 0;
            bounceState = FLYWOOD_STATE_IDLE;
        }
        if (marioOnTopPrev)
        {
            bounceState = FLYWOOD_STATE_DROPPING;
        }
        break;
    }

    y = baseY + bounceOffset;
}

void CFlyWood::GetBoundingBox(float& l, float& t, float& r, float& b)
{
    l = x - FLYWOOD_SPRITE_WIDTH / 2.0f;
    t = y - FLYWOOD_BBOX_HEIGHT / 2.0f;
    r = l + FLYWOOD_SPRITE_WIDTH * length;
    b = t + FLYWOOD_BBOX_HEIGHT;
}