#include "SampleKeyEventHandler.h"

#include "debug.h"
#include "Game.h"

#include "Mario.h"
#include "PlayScene.h"
#include "Scene.h"

void CSampleKeyHandler::OnKeyDown(int KeyCode)
{
	CMario* mario = (CMario*)((LPPLAYSCENE)CGame::GetInstance()->GetCurrentScene())->GetPlayer();
	
	switch (KeyCode)
	{
	case DIK_DOWN:
	case DIK_S:
		if(!mario->IsOnVine())
			mario->SetState(MARIO_STATE_SIT);
		break;
	case DIK_UP:
	case DIK_W:
	case DIK_SPACE:
		mario->SetState(MARIO_STATE_JUMP);
		break;
	case DIK_1:
		mario->SetLevel(MARIO_LEVEL_SMALL);
		break;
	case DIK_2:
		mario->SetLevel(MARIO_LEVEL_BIG);
		break;
	case DIK_0:
		mario->SetState(MARIO_STATE_DIE);
		break;
	case DIK_R: // reset
		CGame::GetInstance()->ReloadScene();
		break;
	case DIK_E:
		mario->ActivateCurrentItem();
		break;
	case DIK_F:
		mario->isInteract = true;
		break;
	}
}

void CSampleKeyHandler::OnKeyUp(int KeyCode)
{
	//DebugOut(L"[INFO] KeyUp: %d\n", KeyCode);
	CMario* mario = (CMario*)((LPPLAYSCENE)CGame::GetInstance()->GetCurrentScene())->GetPlayer();
	
	switch (KeyCode)
	{
	case DIK_UP:
	case DIK_W:
	case DIK_SPACE:
		if (mario != nullptr && !mario->IsOnVine())
			mario->SetState(MARIO_STATE_RELEASE_JUMP);
		break;

	case DIK_S:
	case DIK_DOWN:
		if (mario != nullptr && !mario->IsOnVine())
			mario->SetState(MARIO_STATE_SIT_RELEASE);
		break;
	case DIK_F:
		mario->isInteract = false;
		break;
	}

}

void CSampleKeyHandler::KeyState(BYTE* states)
{
	LPGAME game = CGame::GetInstance();
	CMario* mario = (CMario*)((LPPLAYSCENE)CGame::GetInstance()->GetCurrentScene())->GetPlayer();
	
	if (mario != nullptr && mario->IsOnVine() )
	{
		if (game->IsKeyDown(DIK_UP) || game->IsKeyDown(DIK_W))
		{
			mario->SetState(MARIO_STATE_CLIMBING);
			mario->SetSpeed(0, -MARIO_CLIMB_SPEED);
			return;
		}
		if (game->IsKeyDown(DIK_DOWN) || game->IsKeyDown(DIK_S))
		{
			mario->SetState(MARIO_STATE_CLIMBING);
			mario->SetSpeed(0, MARIO_CLIMB_SPEED);
			return;
		}
		if (mario->GetState() == MARIO_STATE_CLIMBING)
		{
			mario->SetSpeed(0, 0);
			return;
		}
	}

	if (game->IsKeyDown(DIK_W) or game->IsKeyDown(DIK_UP) or game->IsKeyDown(DIK_SPACE))
	{
		mario->SetState(MARIO_STATE_JUMP);
		return;
	}

	if (game->IsKeyDown(DIK_RIGHT) or game->IsKeyDown(DIK_D))
	{
		if (game->IsKeyDown(DIK_LSHIFT))
			mario->SetState(MARIO_STATE_RUNNING_RIGHT);
		else
			mario->SetState(MARIO_STATE_WALKING_RIGHT);
	}
	else if (game->IsKeyDown(DIK_LEFT) or game->IsKeyDown(DIK_A))
	{
		if (game->IsKeyDown(DIK_LSHIFT))
			mario->SetState(MARIO_STATE_RUNNING_LEFT);
		else
			mario->SetState(MARIO_STATE_WALKING_LEFT);
	}
	else
		mario->SetState(MARIO_STATE_IDLE);
}