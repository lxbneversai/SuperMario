#include "DeathCount.h"
#include "Sprites.h"
#include "Mario.h"

void CDeathCount::Render()
{
    int deaths = CMario::totalDeaths;

    int digits[6]; int count = 0;
    int tmp = deaths;
    if (tmp == 0) { digits[count++] = 0; }
    else { while (tmp > 0) { digits[count++] = tmp % 10; tmp /= 10; } }

    int digitW = 10;
    float totalW = count * digitW;

    CSprites::GetInstance()->Get(900000)->Draw(x - totalW / 2.0f - 8, y);

    float startX = x - totalW / 2.0f + digitW / 2.0f;
    for (int i = count - 1; i >= 0; i--)
    {
        CSprites::GetInstance()->Get(900001 + digits[i])->Draw(startX, y);
        startX += digitW;
    }
}