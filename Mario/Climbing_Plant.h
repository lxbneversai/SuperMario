#pragma once

#include "GameObject.h"

#define ID_ANI_VINE_TIP      7700002
#define ID_ANI_VINE_BODY     7700001

#define OBJECT_TYPE_CLIMBING_PLANT  83

#define VINE_CELL_WIDTH   16
#define VINE_CELL_HEIGHT  16

#define VINE_SWAY_AMPLITUDE   2.0f
#define VINE_SWAY_SPEED       0.004f
#define VINE_SWAY_FADE_IN     800.0f

class CClimbingPlant : public CGameObject
{
protected:
    int numSegments;

    bool  isMarioGrabbing;
    DWORD grabStartTime;
    float swayOffset;

public:

    CClimbingPlant(float x, float y, int segments);

    void Render() override;
    void Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects = NULL) override;
    void GetBoundingBox(float& l, float& t, float& r, float& b) override;

    int IsBlocking() override { return 0; }
    int IsCollidable() override { return 1; }

    float GetTotalHeight() const;

    float GetTopY()    const { return y; }
    float GetBottomY() const { return y + GetTotalHeight(); }
    float GetCenterX() const { return x + swayOffset; }

    void NotifyMarioGrabbing();
    void NotifyMarioReleased();
};