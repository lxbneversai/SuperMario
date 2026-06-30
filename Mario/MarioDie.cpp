#include "Game.h"
#include "Textures.h"
#include "MarioDie.h"

void CMarioDie::Render()
{
    LPTEXTURE tex = CTextures::GetInstance()->Get(8);
    CGame::GetInstance()->Draw(x, y, tex, nullptr, 1.0f, 95, 71);

}