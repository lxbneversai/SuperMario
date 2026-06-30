#include "BackButton.h"
#include "Game.h"
#include "Textures.h"

void CBackButton::Render()
{
    LPTEXTURE tex = CTextures::GetInstance()->Get(4);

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
        mx >= x - 32 && mx <= x + 32 &&
        my >= y - 14 && my <= y + 14;

    // vẽ nút
    CGame::GetInstance()->Draw(x, y, tex, nullptr, 1.0f, 64, 28);

    // đổ bóng khi hover
    if (hover)
    {
        LPTEXTURE black = CTextures::GetInstance()->Get(-200);
        RECT r = { 0, 0, 1, 1 };

        CGame::GetInstance()->Draw(
            x, y,
            black,
            &r,
            0.18f,
            64, 28
        );
    }
}

void CBackButton::GetBoundingBox(float& l, float& t, float& r, float& b)
{
    
}
void CBackButton::Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects)
{
}
