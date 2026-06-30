#include "Yellow_Brick.h"
#include "Coin.h"
#include "Game.h"
#include "PlayScene.h"
#include "debug.h"

static const float PARTICLE_VX[4] = { -0.08f,  0.08f, -0.05f,  0.05f };
static const float PARTICLE_VY[4] = { -0.15f, -0.15f, -0.10f, -0.10f };

void CYellowBrick::Render()
{
    if (state == YELLOW_BRICK_STATE_BROKEN) return;

    CAnimations::GetInstance()->Get(ID_ANI_YELLOW_BRICK)->Render(x, y + bounce.bounceOffsetY);
    // RenderBoundingBox();
}

void CYellowBrick::Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects)
{
    bounce.UpdateBounce(dt);
}

void CYellowBrick::GetBoundingBox(float& l, float& t, float& r, float& b)
{
    l = x - YELLOW_BRICK_BBOX_WIDTH / 2.0f;
    t = y - YELLOW_BRICK_BBOX_HEIGHT / 2.0f;
    r = l + YELLOW_BRICK_BBOX_WIDTH;
    b = t + YELLOW_BRICK_BBOX_HEIGHT;
}

void CYellowBrick::OnHit()
{
    if (state != YELLOW_BRICK_STATE_IDLE) return;

    state = YELLOW_BRICK_STATE_BROKEN;

    CPlayScene* scene = dynamic_cast<CPlayScene*>(
        CGame::GetInstance()->GetCurrentScene());

    if (scene == NULL)
    {
        DebugOut(L"[ERROR] YellowBrick cannot find current scene!\n");
        Delete();
        return;
    }

    for (int i = 0; i < YELLOW_BRICK_PARTICLE_COUNT; i++)
    {
        CGoldParticle* p = new CGoldParticle(
            x, y,
            PARTICLE_VX[i],
            PARTICLE_VY[i]);
        scene->AddObject(p);
    }

    for (int i = 0; i < YELLOW_BRICK_COIN_COUNT; i++)
    {
        CCoin* coin = new CCoin(x, y);
        scene->AddObject(coin);
    }

    DebugOut(L"[INFO] YellowBrick broken: spawned %d particles + %d coins\n",
        YELLOW_BRICK_PARTICLE_COUNT, YELLOW_BRICK_COIN_COUNT);

    Delete();
}