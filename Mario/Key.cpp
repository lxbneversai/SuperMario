#include "Key.h"
#include "Game.h"
#include "Textures.h"
#include "Mario.h"

#define ID_ANI_KEY 8000001

void CKey::Render()
{
    CAnimations::GetInstance()->Get(ID_ANI_KEY)->Render(x, y, 0.7f, 0.7f);
}

void CKey::Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects)
{
    CGameObject::Update(dt, coObjects);

    CCollision::GetInstance()->Process(this, dt, coObjects);
}

void CKey::GetBoundingBox(float& l, float& t, float& r, float& b)
{
    l = x - 8;
    t = y - 8;
    r = x + 8;
    b = y + 8;
}

