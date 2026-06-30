#pragma once

#include "GameObject.h"
#include "Animation.h"
#include "Animations.h"
#include "BlockBounce.h"

#define ID_ANI_YELLOW_BRICK         110000
#define ID_ANI_YELLOW_BRICK_PARTICLE 110001

#define YELLOW_BRICK_BBOX_WIDTH     16
#define YELLOW_BRICK_BBOX_HEIGHT    16

#define YELLOW_BRICK_STATE_IDLE     100
#define YELLOW_BRICK_STATE_BROKEN   200

#define YELLOW_BRICK_PARTICLE_COUNT 4
#define YELLOW_BRICK_COIN_COUNT     10
#define YELLOW_BRICK_PARTICLE_LIFETIME 1000

#define YELLOW_BRICK_PARTICLE_GRAVITY 0.0003f

class CGoldParticle : public CGameObject
{
private:
    DWORD lifeTimer;

public:
    CGoldParticle(float x, float y, float vx, float vy)
        : CGameObject(x, y), lifeTimer(0)
    {
        this->vx = vx;
        this->vy = vy;
    }

    int IsBlocking()   override { return 0; }

    void GetBoundingBox(float& l, float& t, float& r, float& b) override
    {
        l = t = r = b = 0;
    }

    void Render() override
    {
        CAnimations::GetInstance()->Get(ID_ANI_YELLOW_BRICK_PARTICLE)->Render(x, y);
    }

    void Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects = NULL) override
    {
        lifeTimer += dt;
        if (lifeTimer >= YELLOW_BRICK_PARTICLE_LIFETIME)
        {
            Delete();
            return;
        }
        vy += YELLOW_BRICK_PARTICLE_GRAVITY * dt;
        x += vx * dt;
        y += vy * dt;
    }
};

class CYellowBrick : public CGameObject
{
private:
    BlockBounce bounce;

public:
    CYellowBrick(float x, float y) : CGameObject(x, y)
    {
        state = YELLOW_BRICK_STATE_IDLE;
    }

    void Render();
    void Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects = NULL);
    void GetBoundingBox(float& l, float& t, float& r, float& b);
    void StartBounce() { bounce.StartBounce(); }

    // Chỉ block/collidable khi chưa bị vỡ
    int IsCollidable() override { return (state == YELLOW_BRICK_STATE_IDLE) ? 1 : 0; }
    int IsBlocking()   override { return (state == YELLOW_BRICK_STATE_IDLE) ? 1 : 0; }

    // Gọi khi Mario đụng từ dưới lên (ny > 0 trong collision)
    void OnHit();
};