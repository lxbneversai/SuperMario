#include "Pipe.h"
#include "AssetIDs.h"
#include "Sprite.h"
#include "Sprites.h"
#include "Textures.h"
#include "Game.h"

void CPipe::Render()
{
	CSprites* s = CSprites::GetInstance();

	float yy = y;

	for (int i = 0; i < height; i++)
	{
		if (i == 0)
		{
			s->Get(ID_SPRITE_PIPE_TOP_LEFT)->Draw(x, yy);
			s->Get(ID_SPRITE_PIPE_TOP_RIGHT)->Draw(x + PIPE_WIDTH, yy);
		}
		else
		{
			s->Get(ID_SPRITE_PIPE_BOTTOM_LEFT)->Draw(x, yy);
			s->Get(ID_SPRITE_PIPE_BOTTOM_RIGHT)->Draw(x + PIPE_WIDTH, yy);
		}

		yy += PIPE_HEIGHT;
	}
}

void CPipe::GetBoundingBox(float& l, float& t, float& r, float& b)
{
	l = x - (PIPE_WIDTH * 2 - PIPE_BBOX_WIDTH * 2) / 2;
	t = y - PIPE_BBOX_HEIGHT / 2;
	r = l + PIPE_WIDTH * 2 - 6;
	b = t + PIPE_BBOX_HEIGHT * height;
}