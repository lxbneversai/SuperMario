#include "StageButton.h"
#include "Game.h"
#include "Textures.h"
#include "SaveGame.h"

CStageButton::CStageButton(float x, float y, int stage)
{
    this->x = x;
    this->y = y;
    this->stage = stage;
}

void CStageButton::Render()
{
    int texID;

    // xác định màn nào được mở
    bool unlocked[7];

    unlocked[1] = true;   // màn 1 luôn mở

    for (int i = 2; i <= 6; i++)
        unlocked[i] = completed[i - 1];

    // chọn texture
    if (!unlocked[stage])
        texID = 80 + stage;      // stage_no
    else if (completed[stage])
        texID = 70 + stage;      // stage_yes
    else
        texID = 60 + stage;      // stage thường

    LPTEXTURE tex = CTextures::GetInstance()->Get(texID);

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
        mx >= x - 57 && mx <= x + 57 &&
        my >= y - 23 && my <= y + 23;

    CGame::GetInstance()->Draw(x, y, tex, nullptr, 1.0f, 120, 34);

    if (hover && unlocked[stage])
    {
        LPTEXTURE black = CTextures::GetInstance()->Get(-200);
        RECT r = { 0,0,1,1 };

        CGame::GetInstance()->Draw(
            x, y,
            black,
            &r,
            0.18f,
            120, 34
        );
    }
}
void CStageButton::GetBoundingBox(float& l, float& t, float& r, float& b)
{
    
}