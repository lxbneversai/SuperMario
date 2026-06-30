#include "Sprite.h"

#include "Game.h"

#include "debug.h"

CSprite::CSprite(int id, int left, int top, int right, int bottom, LPTEXTURE tex)
{
	this->id = id;
	this->left = left;
	this->top = top;
	this->right = right;
	this->bottom = bottom;
	this->texture = tex;

	float texWidth = (float)tex->getWidth();
	float texHeight = (float)tex->getHeight();

	// Set the sprite’s shader resource view
	sprite.pTexture = tex->getShaderResourceView();

	sprite.TexCoord.x = this->left / texWidth;
	sprite.TexCoord.y = this->top / texHeight;

	int spriteWidth = (this->right - this->left + 1);
	int spriteHeight = (this->bottom - this->top + 1);

	sprite.TexSize.x = spriteWidth / texWidth;
	sprite.TexSize.y = spriteHeight / texHeight;

	sprite.ColorModulate = D3DXCOLOR(1.0f, 1.0f, 1.0f, 1.0f);
	sprite.TextureIndex = 0;

	D3DXMatrixScaling(&this->matScaling, (FLOAT)spriteWidth, (FLOAT)spriteHeight, 1.0f);
}

void CSprite::Draw(float x, float y, float flipX ,float flipY, float rotationAngle)
{
    CGame* g = CGame::GetInstance();
    float cx, cy;
    g->GetCamPos(cx, cy);

    // Floor values to prevent sub-pixel bleeding/jittering
    cx = (FLOAT)floor(cx);
    cy = (FLOAT)floor(cy);

    float finalX = (FLOAT)floor(x);
    float finalY = (FLOAT)floor(y);

    // 1. Scaling/Flipping Matrix
    // Use the flipX parameter: 1 for normal, -1 for mirrored
    D3DXMATRIX matInvert;
    D3DXMatrixScaling(&matInvert,(float)flipX, (float)flipY, 1.0f);

    // 2. Rotation Matrix
    D3DXMATRIX matRotate;
    D3DXMatrixRotationZ(&matRotate, rotationAngle);

    // 3. Translation Matrix (World to Screen Space)
    D3DXMATRIX matTranslation;
    // Calculation: (Object Position - Camera Position)
    // Note: Y is often inverted in screen space depending on your coordinate system setup
    //D3DXMatrixTranslation(&matTranslation, finalX - cx, g->GetBackBufferHeight() - finalY + cy, 0.1f);
    D3DXMatrixTranslation(&matTranslation, finalX - cx, g->GetBackBufferHeight() - finalY + cy, 0.1f);

    // 4. Combine Matrices (SRT Order: Scale -> Rotate -> Translate)
    
    this->sprite.matWorld = matInvert * this->matScaling * matRotate * matTranslation;

    g->GetSpriteHandler()->DrawSpritesImmediate(&sprite, 1, 0, 1);

    // Debug output (Added missing semicolon and parameters)
    
}

void CSprite::Draw_Static(float x, float y, float flipX, float flipY, float rotationAngle)
{
    CGame* g = CGame::GetInstance();

    float finalX = (FLOAT)floor(x);
    float finalY = (FLOAT)floor(y);

    
    D3DXMATRIX matInvert;
    D3DXMatrixScaling(&matInvert, (float)flipX, (float)flipY, 1.0f);

 
    D3DXMATRIX matRotate;
    D3DXMatrixRotationZ(&matRotate, rotationAngle);


    D3DXMATRIX matTranslation;
    D3DXMatrixTranslation(&matTranslation, finalX, g->GetBackBufferHeight() - finalY, 0.1f);

    this->sprite.matWorld = matInvert * this->matScaling * matRotate * matTranslation;

    g->GetSpriteHandler()->DrawSpritesImmediate(&sprite, 1, 0, 1);

   
}