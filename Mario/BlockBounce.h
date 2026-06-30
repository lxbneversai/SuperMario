#pragma once
#include "GameObject.h"

#define BOUNCE_RISE_SPEED   0.08f
#define BOUNCE_PEAK         4.0f
#define BOUNCE_FALL_SPEED   0.06f

enum class BouncePhase { IDLE, RISE, FALL };

struct BlockBounce {
    float        bounceOffsetY = 0.0f;
    BouncePhase  bouncePhase = BouncePhase::IDLE;

    void StartBounce()
    {
        if (bouncePhase != BouncePhase::IDLE) return;
        bouncePhase = BouncePhase::RISE;
        bounceOffsetY = 0.0f;
    }

    void UpdateBounce(DWORD dt)
    {
        if (bouncePhase == BouncePhase::IDLE) return;

        float delta = (float)dt;

        if (bouncePhase == BouncePhase::RISE)
        {
            bounceOffsetY -= BOUNCE_RISE_SPEED * delta;
            if (bounceOffsetY <= -BOUNCE_PEAK)
            {
                bounceOffsetY = -BOUNCE_PEAK;
                bouncePhase = BouncePhase::FALL;
            }
        }
        else if (bouncePhase == BouncePhase::FALL)
        {
            bounceOffsetY += BOUNCE_FALL_SPEED * delta;
            if (bounceOffsetY >= 0.0f)
            {
                bounceOffsetY = 0.0f;
                bouncePhase = BouncePhase::IDLE;
            }
        }
    }
};