#include "Item.h"
#include "CFireStraight.h"
#include "CFireBounce.h"

void Sword::Activate(LPGAMEOBJECT user)
{
	if (!CanActivate()) return;

	float user_x, user_y;
	int user_nx;

	user->GetPosition(user_x, user_y);
	user->GetDirection(user_nx);



	CSlash* slash = new CSlash(user_x + user_nx * 75, user_y, user_nx, Attack_ani_up_or_down);


	if (CPlayScene* playscene = dynamic_cast<CPlayScene*>(CGame::GetInstance()->GetCurrentScene())) {
		playscene->AddObject(slash);
		Attack_ani_up_or_down = -Attack_ani_up_or_down;
	}
	else
	{
		DebugOut(L"[ERROR] Mario cannot find current scene!\n");
		return;
	}
	Item::Activate(user);
}


void FirePower::Activate(LPGAMEOBJECT user)
{
	if (!CanActivate()) return;
	float user_x, user_y;
	int user_nx;
	user->GetPosition(user_x, user_y);
	user->GetDirection(user_nx);
	CFireStraight* fire = new CFireStraight(user_x, user_y, user_nx);
	if (CPlayScene* playscene = dynamic_cast<CPlayScene*>(CGame::GetInstance()->GetCurrentScene())) {
		playscene->AddObject(fire);
	}
	else
	{
		DebugOut(L"[ERROR] Mario cannot find current scene!\n");
		return;
	}
	Item::Activate(user);
}
