#include "Music_Brick.h"

void CMusicBrick::Render()
{
    CAnimations* animations = CAnimations::GetInstance();

    if (state == MUSIC_BRICK_STATE_GOLD)
        animations->Get(ID_ANI_MUSIC_BRICK_GOLD)->Render(x, y);
    else
        animations->Get(ID_ANI_MUSIC_BRICK_SILVER)->Render(x, y);

    // RenderBoundingBox();
}

void CMusicBrick::GetBoundingBox(float& l, float& t, float& r, float& b)
{
    l = x - MUSIC_BRICK_BBOX_WIDTH / 2.0f;
    t = y - MUSIC_BRICK_BBOX_HEIGHT / 2.0f;
    r = l + MUSIC_BRICK_BBOX_WIDTH;
    b = t + MUSIC_BRICK_BBOX_HEIGHT;
}

void CMusicBrick::OnHit()
{
    if (state == MUSIC_BRICK_STATE_GOLD) return;
    state = MUSIC_BRICK_STATE_GOLD;
}