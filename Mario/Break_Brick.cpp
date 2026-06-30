#include "Break_Brick.h"
#include "Game.h"
#include "PlayScene.h"

void CBreakBrick::Render()
{
    if (state == BREAK_BRICK_STATE_BROKEN) return;

    CAnimations::GetInstance()->Get(ID_ANI_BREAK_BRICK_IDLE)->Render(x, y + bounce.bounceOffsetY);
    // RenderBoundingBox();
}

void CBreakBrick::Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects)
{
	bounce.UpdateBounce(dt);
}

void CBreakBrick::GetBoundingBox(float& l, float& t, float& r, float& b)
{
    l = x - BREAK_BRICK_BBOX_WIDTH / 2.0f;
    t = y - BREAK_BRICK_BBOX_HEIGHT / 2.0f;
    r = l + BREAK_BRICK_BBOX_WIDTH;
    b = t + BREAK_BRICK_BBOX_HEIGHT;
}

void CBreakBrick::OnHit()
{
    if (state != BREAK_BRICK_STATE_IDLE) return;

    hitCount++;
    DebugOut(L"[INFO] BreakBrick hit %d/%d\n", hitCount, BREAK_BRICK_HIT_COUNT);

    if (hitCount < BREAK_BRICK_HIT_COUNT) return;
    state = BREAK_BRICK_STATE_BROKEN;

    CPlayScene* scene = dynamic_cast<CPlayScene*>(
        CGame::GetInstance()->GetCurrentScene());

    if (scene == NULL)
    {
        DebugOut(L"[ERROR] BreakBrick cannot find current scene!\n");
        Delete();
        return;
    }

    CBreakBrickDebris* left = new CBreakBrickDebris(
        x - 4, y,
        -0.06f,
        -0.12f,
        ID_ANI_DEBRIS_LEFT);

    CBreakBrickDebris* right = new CBreakBrickDebris(
        x + 4, y,
        0.06f,
        -0.12f,
        ID_ANI_DEBRIS_RIGHT);

    scene->AddObject(left);
    scene->AddObject(right);

    DebugOut(L"[INFO] BreakBrick destroyed, spawned 2 debris\n");

    Delete();
}