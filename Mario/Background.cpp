#include "Background.h"
#include "Textures.h"
#include "Game.h"
#include "Mario.h"

void CBackground::Render()
{
    LPTEXTURE tex;
    if (CGame::GetInstance()->GetCurrentSceneId() == 7 || CGame::GetInstance()->GetCurrentSceneId() == 0)
        tex = CTextures::GetInstance()->Get(5); // ID background
    else
        tex = CTextures::GetInstance()->Get(6); //id stage clear

    CGame::GetInstance()->Draw(
        x,
        y,
        tex,
        nullptr,
        1.0f,
        305,   // chiều rộng màn hình
        210    // chiều cao màn hình
    );
}


void CBackground::GetBoundingBox(float& left, float& top, float& right, float& bottom)
{
    left = top = right = bottom = 0;
}

void CBackground::Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects)
{
    if (CGame::GetInstance()->GetCurrentSceneId() == 9)
    {
        if (startTime == 0)
            startTime = GetTickCount64();

        if (GetTickCount64() - startTime > 2000)
        {
            int stage = CMario::lastStageId; // hoặc scene vừa chơi xong
            CGame::GetInstance()->InitiateSwitchScene(stage + 1);

            startTime = 0;
        }
    }
}