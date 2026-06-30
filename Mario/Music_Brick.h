#pragma once

#include "GameObject.h"
#include "Animation.h"
#include "Animations.h"

#define ID_ANI_MUSIC_BRICK_SILVER   7600001
#define ID_ANI_MUSIC_BRICK_GOLD     7600002

#define MUSIC_BRICK_BBOX_WIDTH   16
#define MUSIC_BRICK_BBOX_HEIGHT  16

#define MUSIC_BRICK_STATE_SILVER  100
#define MUSIC_BRICK_STATE_GOLD    200

class CMusicBrick : public CGameObject
{
public:
    CMusicBrick(float x, float y) : CGameObject(x, y)
    {
        state = MUSIC_BRICK_STATE_SILVER;
    }

    void Render();
    void Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects = NULL) {}
    void GetBoundingBox(float& l, float& t, float& r, float& b);

    int IsCollidable() override { return 1; }
    int IsBlocking()   override { return 1; }

    void OnHit();
};