#include "PlayButton.h"
#include "Game.h"
#include "Textures.h"

void CPlayButton::Render()
{
    LPTEXTURE tex = CTextures::GetInstance()->Get(2);

    POINT p;
    GetCursorPos(&p);
    ScreenToClient(CGame::GetInstance()->GetHWND(), &p);

    RECT rect;
    GetClientRect(CGame::GetInstance()->GetHWND(), &rect);

    float scaleX =
        (float)CGame::GetInstance()->GetBackBufferWidth() / rect.right;

    float scaleY =
        (float)CGame::GetInstance()->GetBackBufferHeight() / rect.bottom;

    int mx = p.x * scaleX;
    int my = p.y * scaleY;

    bool hover =
        mx >= x - 37 && mx <= x + 37 &&
        my >= y - 15 && my <= y + 15;

    if (hover)
        CGame::GetInstance()->Draw(x, y, tex, nullptr, 1.0f, 80, 33);
    else
        CGame::GetInstance()->Draw(x, y, tex, nullptr, 1.0f, 73.5f, 29.8f);
}

void CPlayButton::GetBoundingBox(float& l, float& t, float& r, float& b)
{
    /*l = x - 40;
    t = y - 15;
    r = l + 73.5;
    b = t + 29.8;*/
}
void CPlayButton::Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects)
{
}
