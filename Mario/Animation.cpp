#include "Animation.h"
#include "debug.h"

void CAnimation::Add(int spriteId, DWORD time)
{
	int t = time;
	if (time == 0) t = this->defaultTime;

	LPSPRITE sprite = CSprites::GetInstance()->Get(spriteId);
	if (sprite == NULL)
		DebugOut(L"[ERROR] Sprite ID %d not found!\n", spriteId);

	LPANIMATION_FRAME frame = new CAnimationFrame(sprite, t);
	frames.push_back(frame);
}

bool CAnimation::Render(float x, float y,float flipX,float flipY, float rotationAngle)
{
	ULONGLONG now = GetTickCount64();
	if (currentFrame == -1)
	{
		currentFrame = 0;
		lastFrameTime = now;
	}
	else
	{
		DWORD t = frames[currentFrame]->GetTime();
		if (now - lastFrameTime > t)
		{
			isSwitchFrame = true;
			currentFrame++;
			lastFrameTime = now;
			if (currentFrame == frames.size()) currentFrame = 0;
		}
		else
		{
			isSwitchFrame = false;
		}

	}

	frames[currentFrame]->GetSprite()->Draw(x, y, flipX,flipY, rotationAngle);

	return currentFrame == frames.size() - 1;
}



bool CAnimation::IsSwitchFrame() {
	return isSwitchFrame;
}