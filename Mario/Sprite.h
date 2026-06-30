#pragma once

#include "Texture.h"

class CSprite
{
	int id;				// Sprite ID in the sprite database

	int left;
	int top;
	int right;
	int bottom;

	LPTEXTURE texture;
	D3DX10_SPRITE sprite;
	D3DXMATRIX matScaling;
public:
	CSprite(int id, int left, int top, int right, int bottom, LPTEXTURE tex);

	void Draw(float x, float y, float flipX = 1,float flipY = 1, float rotationAngle = 0.0f);
	void Draw_Static(float x, float y, float flipX = 1, float flipY = 1, float rotationAngle = 0.0f);
};

typedef CSprite* LPSPRITE;