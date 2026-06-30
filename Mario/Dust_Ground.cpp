#include "Dust_Ground.h"

void CDustGround::Render()
{
    CSprites* s = CSprites::GetInstance();

    for (int row = 0; row < height; row++)
    {
        float yy = y + row * DGROUND_CELL_H;

        int sprL, sprM, sprR;

        if (flip == 0)
        {
            if (row == 0)
            {
                sprL = ID_SPRITE_DGROUND_TL;
                sprM = ID_SPRITE_DGROUND_TM;
                sprR = ID_SPRITE_DGROUND_TR;
            }
            else if (row == height - 1)
            {
                sprL = ID_SPRITE_DGROUND_BL;
                sprM = ID_SPRITE_DGROUND_BM;
                sprR = ID_SPRITE_DGROUND_BR;
            }
            else
            {
                sprL = ID_SPRITE_DGROUND_ML;
                sprM = ID_SPRITE_DGROUND_MM;
                sprR = ID_SPRITE_DGROUND_MR;
            }
        }
        else
        {
            if (row == 0)
            {
                sprL = ID_SPRITE_DGROUND_TL;
                sprM = ID_SPRITE_DGROUND_TM;
                sprR = ID_SPRITE_DGROUND_TR;
            }
            else if (row == height - 1)
            {
                sprL = ID_SPRITE_DGROUND_BL;
                sprM = ID_SPRITE_DGROUND_BM;
                sprR = ID_SPRITE_DGROUND_BR;
            }
            else
            {
                sprL = ID_SPRITE_DGROUND_ML;
                sprM = ID_SPRITE_DGROUND_MM;
                sprR = ID_SPRITE_DGROUND_MR;
            }
        }

        float xx = x;

        s->Get(sprL)->Draw(xx, yy);
        xx += DGROUND_CELL_W;

        for (int col = 1; col < length - 1; col++)
        {
            s->Get(sprM)->Draw(xx, yy);
            xx += DGROUND_CELL_W;
        }

        if (length > 1)
            s->Get(sprR)->Draw(xx, yy);
    }
    // RenderBoundingBox();
}

void CDustGround::GetBoundingBox(float& l, float& t, float& r, float& b)
{
    l = x - DGROUND_CELL_W / 2.0f;
    t = y - DGROUND_CELL_H / 2.0f;
    r = l + DGROUND_CELL_W * length;
    b = t + DGROUND_CELL_H * height;
}