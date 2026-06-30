#pragma once
#include "GameObject.h"
#include "Animation.h"
#include "Animations.h"
#include "AssetIDs.h"
#include "BlockBounce.h"
#include "debug.h"

#define ID_ANI_BREAK_BRICK_IDLE      7200001
#define ID_ANI_DEBRIS_LEFT           7200002
#define ID_ANI_DEBRIS_RIGHT          7200003

#define BREAK_BRICK_STATE_IDLE       100
#define BREAK_BRICK_STATE_BROKEN     200

#define BREAK_BRICK_BBOX_WIDTH       16
#define BREAK_BRICK_BBOX_HEIGHT      16
#define BREAK_BRICK_WIDTH            16

#define BREAK_BRICK_HIT_COUNT        3

#define DEBRIS_GRAVITY               0.0003f
#define DEBRIS_LIFETIME              1000

class CBreakBrickDebris : public CGameObject
{
private:
    int   aniId;
    DWORD lifeTimer;

public:
    CBreakBrickDebris(float x, float y, float vx, float vy, int aniId)
        : CGameObject(x, y), aniId(aniId), lifeTimer(0)
    {
        this->vx = vx;
        this->vy = vy;
    }

    int IsCollidable() override { return 0; }
    int IsBlocking()   override { return 0; }

    void GetBoundingBox(float& l, float& t, float& r, float& b) override
    {
        l = t = r = b = 0;
    }

    void Render() override
    {
        CAnimations::GetInstance()->Get(aniId)->Render(x, y);
    }

    void Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects = NULL) override
    {
        lifeTimer += dt;
        if (lifeTimer >= DEBRIS_LIFETIME)
        {
            Delete();
            return;
        }
        vy += DEBRIS_GRAVITY * dt;
        x += vx * dt;
        y += vy * dt;
    }
};

class CBreakBrick : public CGameObject
{
private:
    int   hitCount;
    BlockBounce bounce;

public:
    CBreakBrick(float x, float y)
        : CGameObject(x, y), hitCount(0)
    {
        state = BREAK_BRICK_STATE_IDLE;
    }

    void Render();
    void Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects = NULL);
    void GetBoundingBox(float& l, float& t, float& r, float& b);
    void StartBounce() { bounce.StartBounce(); }
    void OnHit();

    int IsCollidable() override { return (state == BREAK_BRICK_STATE_IDLE) ? 1 : 0; }
    int IsBlocking()   override { return (state == BREAK_BRICK_STATE_IDLE) ? 1 : 0; }

    void SetState(int state) { CGameObject::SetState(state); }
};