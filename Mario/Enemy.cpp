#include "Enemy.h"
#include "debug.h"
#include "Brick.h"
#include "Platform.h"
#include "Pipe.h"

void CEnemy::OnStomp()
{
	Health--;
	if (Health <= 0)
	{
		SetState(ENEMY_STATE_DIE);
	}

	/*vx += HuongDix * KnockbackSpeedX;*/ // Đẩy ngược hướng khi bị stomp
	vy += -KnockbackSpeedY; // Đẩy lên một chút khi bị stomp
}

bool CEnemy::IsGroundAhead(vector<LPGAMEOBJECT>* coObjects)
{
    float checkX;
    float checkY;

    if (vx > 0)
        checkX = x + BBOX_WIDTH / 2 + 2;
    else
        checkX = x - BBOX_WIDTH / 2 - 2;

    checkY = y + BBOX_HEIGHT / 2 + 4;

    for (auto obj : *coObjects)
    {
        if (!obj->IsBlocking())
            continue;

        float l, t, r, b;
        obj->GetBoundingBox(l, t, r, b);

        if (checkX >= l && checkX <= r &&
            checkY >= t && checkY <= b)
        {
            return true;
        }
    }

    return false;
}