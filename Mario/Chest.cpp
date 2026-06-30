#include "Chest.h"
#include "Coin.h"
#include "Goomba.h"
#include "Mario.h"
#include "Game.h"
#include "PlayScene.h"

void CChest::Render()
{
	CAnimations* animations = CAnimations::GetInstance();
	float renderY = y + bounce.bounceOffsetY;
	//RenderBoundingBox();

	switch (state) {
	case CHEST_STATE_CLOSED:
		animations->Get(ID_ANI_CHEST_CLOSED)->Render(x, renderY);
		break;
	case CHEST_STATE_OPEN:
		animations->Get(ID_ANI_CHEST_OPEN)->Render(x, renderY);
		break;
	default:
		animations->Get(ID_ANI_CHEST_CLOSED)->Render(x, renderY);
	}
}

void CChest::Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects)
{
	bounce.UpdateBounce(dt);
	if (!pendingSpawn) return;
	pendingSpawn = false;

	CPlayScene* playscene = dynamic_cast<CPlayScene*>(CGame::GetInstance()->GetCurrentScene());
	if (playscene == NULL)
	{
		DebugOut(L"[ERROR] Chest cannot find current scene when activating!\n");
		return;
	}

	switch (itemType)
	{
	case CHEST_ITEM_COIN:
	{
		CFrameCoin* coin = new CFrameCoin(x, y);
		playscene->AddObject(coin);
		if (CMario* mario = dynamic_cast<CMario*>(playscene->GetPlayer()))
			mario->CoinIncrease();
		else DebugOut(L"[ERROR] Chest cannot find player when activating!\n");
		break;
	}
	case CHEST_ITEM_GOOMBA:
		playscene->AddObject(new CGoomba(x, y - CHEST_BBOX_HEIGHT * 2.0f, 1));
		break;
	}
}

void CChest::GetBoundingBox(float& l, float& t, float& r, float& b)
{
	l = x - CHEST_BBOX_WIDTH / 2;
	t = y - CHEST_BBOX_HEIGHT / 2;
	r = l + CHEST_BBOX_WIDTH;
	b = t + CHEST_BBOX_HEIGHT;
}

void CChest::Activate()
{
	if (activated) return;
	activated = true;

	SetState(CHEST_STATE_OPEN);
	pendingSpawn = true;
}