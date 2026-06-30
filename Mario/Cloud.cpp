#include "Cloud.h"
#include "AssetIDs.h"
#include "Sprite.h"
#include "Sprites.h"
#include "Textures.h"
#include "Game.h"

void CCloud::Update(DWORD dt)
{
	x += vx * dt;
}

void CCloud::Render()
{
	if (length <= 0) return;

	CSprites* s = CSprites::GetInstance();
	float xx = x;

	s->Get(ID_SPRITE_CLOUD_BEGIN)->Draw(xx, y);
	xx += CLOUD_SPRITE_WIDTH;

	for (int i = 1; i < length - 1; i++)
	{
		s->Get(ID_SPRITE_CLOUD_MIDDLE)->Draw(xx, y);
		xx += CLOUD_SPRITE_WIDTH;
	}

	if (length > 1)
		s->Get(ID_SPRITE_CLOUD_END)->Draw(xx, y);

	//RenderBoundingBox();
}

void CCloud::GetBoundingBox(float& l, float& t, float& r, float& b)
{
	l = x - CLOUD_BBOX_WIDTH / 2;
	t = y - CLOUD_BBOX_HEIGHT / 2;
	r = l + CLOUD_BBOX_WIDTH * length;
	b = t + CLOUD_BBOX_HEIGHT;
}