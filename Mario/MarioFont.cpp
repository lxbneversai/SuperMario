#include "MarioFont.h"
#include "Game.h"
#include "Textures.h"

void CMarioFont::Render()
{
    LPTEXTURE tex = CTextures::GetInstance()->Get(1);
    CGame::GetInstance()->Draw(x, y, tex, nullptr, 1.0f, 200, 200);
	
}
