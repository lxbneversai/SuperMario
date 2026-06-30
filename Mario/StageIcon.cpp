#include "StageIcon.h"
#include "Sprites.h"
#include "Mario.h"

void CStageIcon::Render()
{
    int sceneId = CMario::lastStageId;
    if (sceneId < 1 || sceneId > 6) return;

    CSprites::GetInstance()->Get(910000 + sceneId)->Draw(x, y);
}