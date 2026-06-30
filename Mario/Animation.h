#pragma once

#include <Windows.h>
#include <unordered_map>

#include "Sprites.h"
#include "AnimationFrame.h"

using namespace std;

class CAnimation
{
	ULONGLONG lastFrameTime;
	int defaultTime;
	int currentFrame;
	vector<LPANIMATION_FRAME> frames;
	bool isSwitchFrame = false;
public:
	CAnimation(int defaultTime = 100) { this->defaultTime = defaultTime; lastFrameTime = -1; currentFrame = -1; }
	void Add(int spriteId, DWORD time = 0);
	bool Render(float x, float y, float flipX = 1,float flipY = 1, float rotationAngle = 0.0f);

	bool IsSwitchFrame();
	int GetCurrentFrame() { return currentFrame; }
	int GetFrameCount() { return frames.size(); }

};

typedef CAnimation* LPANIMATION;