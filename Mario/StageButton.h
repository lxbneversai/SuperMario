#pragma once

#include "GameObject.h"

class CStageButton : public CGameObject
{
	int stage;

public:
	CStageButton(float x, float y, int stage);

	void Render();
	void Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects) {}
	void GetBoundingBox(float& l, float& t, float& r, float& b);

	int GetStage() { return stage; }
};