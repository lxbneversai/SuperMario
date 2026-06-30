#include "TitleStage.h"
#include "Game.h"
#include "Textures.h"

void CTitleStage::Render()
{
    LPTEXTURE tex = CTextures::GetInstance()->Get(3);
    CGame::GetInstance()->Draw(x, y, tex, nullptr, 1.0f,180,88);
}