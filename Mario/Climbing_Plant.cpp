#include "Climbing_Plant.h"
#include "Animations.h"
#include "Game.h"
#include "debug.h"

#include <math.h>

CClimbingPlant::CClimbingPlant(float x, float y, int segments)
    : CGameObject(x, y)
{
    numSegments = max(0, segments);
    isMarioGrabbing = false;
    grabStartTime = 0;
    swayOffset = 0.0f;
}

void CClimbingPlant::NotifyMarioGrabbing()
{
    if (!isMarioGrabbing)
    {
        isMarioGrabbing = true;
        grabStartTime = GetTickCount64();
    }
}

void CClimbingPlant::NotifyMarioReleased()
{
    isMarioGrabbing = false;
    grabStartTime = 0;
}

void CClimbingPlant::Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects)
{
    DWORD now = GetTickCount64();

    if (isMarioGrabbing)
    {
        float elapsed = (float)(now - grabStartTime);
        float fadeIn = min(elapsed / VINE_SWAY_FADE_IN, 1.0f);
        float amplitude = VINE_SWAY_AMPLITUDE * fadeIn;

        swayOffset = amplitude * sinf(now * VINE_SWAY_SPEED);
    }
    else
    {
        swayOffset *= 0.85f;
        if (fabsf(swayOffset) < 0.05f) swayOffset = 0.0f;
    }
}

void CClimbingPlant::Render()
{
    CAnimations* animations = CAnimations::GetInstance();

    float drawX = x;
    float drawY = y;

    for (int i = 0; i < numSegments; i++)
    {
        animations->Get(ID_ANI_VINE_BODY)->Render(drawX, drawY);
        drawY += VINE_CELL_HEIGHT;
    }

    animations->Get(ID_ANI_VINE_TIP)->Render(drawX, drawY);
}

void CClimbingPlant::GetBoundingBox(float& l, float& t, float& r, float& b)
{
    l = x - VINE_CELL_WIDTH / 2.0f;
    t = y - VINE_CELL_HEIGHT / 2.0f;
    r = l + VINE_CELL_WIDTH;
    b = t + GetTotalHeight();
}

float CClimbingPlant::GetTotalHeight() const
{
    return (float)(1 + numSegments) * VINE_CELL_HEIGHT;
}