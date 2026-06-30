#include "Game.h"
#include "Textures.h"
#include "GameOverTitle.h"

void CGameOverTitle::Render()
{
    LPTEXTURE tex = CTextures::GetInstance()->Get(7);
    CGame::GetInstance()->Draw(x, y, tex, nullptr, 1.0f, 240, 160);

}