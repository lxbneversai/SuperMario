#pragma once

#include "GameObject.h"
#include "Collision.h"
#include "Sprites.h"

#define ID_SPRITE_FLYWOOD_LEFT   730001
#define ID_SPRITE_FLYWOOD_MIDDLE 730002
#define ID_SPRITE_FLYWOOD_RIGHT  730003

#define FLYWOOD_SPRITE_WIDTH     16
#define FLYWOOD_BBOX_HEIGHT      16
#define FLYWOOD_SPEED            0.05f
#define FLYWOOD_BOUNCE_DROP      3.0f
#define FLYWOOD_BOUNCE_SPEED     0.04f
#define FLYWOOD_HOLD_TIME        800
#define FLYWOOD_STATE_IDLE     0
#define FLYWOOD_STATE_DROPPING 1
#define FLYWOOD_STATE_HOLDING  2
#define FLYWOOD_STATE_RISING   3

class CMario;
class CFlyWood : public CGameObject
{
private:
    int   length;
    float baseY;
    float bounceOffset;
    int   bounceState;
    ULONGLONG holdStart;
    bool  marioOnTop;
    bool  marioOnTopPrev;

public:
    CFlyWood(float x, float y, int length) : CGameObject(x, y)
    {
        this->length = (length < 2) ? 2 : length;
        this->vx = FLYWOOD_SPEED;
        this->vy = 0;
        this->baseY = y;
        this->bounceOffset = 0;
        this->bounceState = FLYWOOD_STATE_IDLE;
        this->holdStart = 0;
        this->marioOnTop = false;
        this->marioOnTopPrev = false;
    }

    void Render();
    void Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects = NULL);
    void GetBoundingBox(float& l, float& t, float& r, float& b);

    int IsCollidable() override { return 1; }
    int IsBlocking()   override { return 1; }

    void OnNoCollision(DWORD dt) override { x += vx * dt; }

    void OnCollisionWith(LPCOLLISIONEVENT e) override
    {
        if (!e->obj->IsBlocking()) return;
        if (e->nx != 0)
        {
            vx = -vx;
            CFlyWood* other = dynamic_cast<CFlyWood*>(e->obj);
            if (other) other->vx = -other->vx;
        }
    }

    void NotifyMarioLanded() { marioOnTop = true; }
};