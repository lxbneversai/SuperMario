#include "Question_Block.h"
#include "Coin.h"
#include "Game.h"
#include "PlayScene.h"
#include "Flower.h"


void CQuestion_Block::Render()
{
    CAnimations* animations = CAnimations::GetInstance();
    //RenderBoundingBox();
    float renderY = y + bounce.bounceOffsetY;
    switch (state) {
    case QUESTION_BLOCK_STATE_ACTIVE:
        animations->Get(ID_ANI_QUESTION_BLOCK_RAINBOW_ACTIVE)->Render(x, renderY);
        break;
    case QUESTION_BLOCK_STATE_INACTIVE:
        animations->Get(ID_ANI_QUESTION_BLOCK_INACTIVE)->Render(x, renderY);
        break;
    default:
        animations->Get(ID_ANI_QUESTION_BLOCK_ACTIVE)->Render(x, renderY);
    }
}

void CQuestion_Block::GetBoundingBox(float& l, float& t, float& r, float& b)
{
    l = x - QUESTION_BLOCK_BBOX_WIDTH / 2;
    t = y - QUESTION_BLOCK_BBOX_HEIGHT / 2;
    r = l + QUESTION_BLOCK_BBOX_WIDTH;
    b = t + QUESTION_BLOCK_BBOX_HEIGHT;
}

void CQuestion_Block::Activate()
{
    if (activationCount > 0) {
        activationCount--;
        if (activationCount == 0) {
            SetState(QUESTION_BLOCK_STATE_INACTIVE);
        }
    }
    else return;

	CPlayScene* playscene = dynamic_cast<CPlayScene*>(CGame::GetInstance()->GetCurrentScene());
    if(playscene == NULL) {
        DebugOut(L"[ERROR] Question Block cannot find current scene when activating!\n");
        return;
	}

	CMario* mario = dynamic_cast<CMario*>(playscene->GetPlayer());
    if(mario == NULL) {
        DebugOut(L"[ERROR] Question Block cannot find player when activating!\n");
		return;
	}

    if (itemType == OBJECT_TYPE_FLOWER) {
        CFlower* flower = new CFlower(x, y,FLOWER_STATE_SPAWN);
        playscene->AddObject(flower);
    }
    else if(itemType == OBJECT_TYPE_COIN) {
        CFrameCoin* coin = new CFrameCoin(x, y - QUESTION_BLOCK_BBOX_HEIGHT);
        playscene->AddObject(coin);
        mario->CoinIncrease();
	}
}