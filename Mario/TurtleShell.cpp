#include "TurtleShell.h"
#include "debug.h"
#include "Enemy.h"

CTurtleShell::CTurtleShell(float x, float y) : CEnemyDropItem(x, y) {
	this->vx = 0;
	this->vy = 0;
	this->ax = 0;
	this->ay = SHELLTURTLE_GRAVITY;
	die_start = -1;

	SetState(SHELLTURTLE_STATE_WALKING);
}

void CTurtleShell::GetBoundingBox(float& left, float& top, float& right, float& bottom)
{
	left = x - SHELLTURTLE_BBOX_WIDTH / 2;
	top = y - SHELLTURTLE_BBOX_HEIGHT / 2;
	right = left + SHELLTURTLE_BBOX_WIDTH;
	bottom = top + SHELLTURTLE_BBOX_HEIGHT;
}

void CTurtleShell::Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects)
{
	vy += ay * dt;
	vx *= 0.995f;  // giảm tốc dần mỗi frame

	if (abs(vx) < 0.001f) vx = 0;  // dừng hẳn khi quá chậm

	if ((state == SHELLTURTLE_STATE_DIE) && (GetTickCount64() - die_start > SHELLTURTLE_DIE_TIMEOUT))
	{
		DebugOut(L">>> TurtleShell DIE >>> \n");
		isDeleted = true;
		return;
	}
	CGameObject::Update(dt, coObjects);
	CCollision::GetInstance()->Process(this, dt, coObjects);
}

void CTurtleShell::Render()
{
	int aniId = ID_ANI_TURTLE_DIE;

	CAnimations::GetInstance()->Get(aniId)->Render(x, y);
	//RenderBoundingBox();
}

void CTurtleShell::OnNoCollision(DWORD dt)
{
	x += vx * dt;
	y += vy * dt;
}

void CTurtleShell::OnCollisionWith(LPCOLLISIONEVENT e)
{
	if (abs(vx) > 0.01f)
	{
		// chamj enemy
		CEnemy* enemy = dynamic_cast<CEnemy*>(e->obj);
		if (enemy != nullptr)
		{
			enemy->OnStomp();
			vx *= 0.75f; // Giảm tốc sau khi đụng enemy

			Damage_Amount++;
			if (Damage_Amount >= 5) // sau 5 lần đụng enemy thì dừng hẳn
			{
				SetState(SHELLTURTLE_STATE_DIE);
			}

			return;
		}

		// chạm shell khác
		CTurtleShell* otherShell = dynamic_cast<CTurtleShell*>(e->obj);
		if (otherShell != nullptr)
		{
			// Shell đang bay chạm shell đứng yên (đẩy shell kia đi, mình dừng)
			if (abs(otherShell->vx) < 0.01f)
			{
				if (vx > 0)
				{
					otherShell->x += 1; // đẩy ra xa nhau để tránh va chạm liên tục
					otherShell->Push(1);
				}
				else
				{
					otherShell->x -= 1; // đẩy ra xa nhau để tránh va chạm liên tục
					otherShell->Push(-1);
				}
				vx = 0;
			}
			else
			{
				// Cả 2 đang bay (đổi hướng nhau)
				vx = -vx;
			}
			return;
		}
	}

	if (!e->obj->IsBlocking()) return;
	if (e->ny != 0) vy = 0;
	if (e->nx != 0) vx = -vx; // đổi hướng khi va chạm ngang
}

void CTurtleShell::SetState(int state)
{
	CGameObject::SetState(state);
	switch (state)
	{
	case SHELLTURTLE_STATE_DIE:
		vy += 0.4;
		break;
	case SHELLTURTLE_STATE_WALKING:
		break;
	}
}







void CTurtleShell::Push(int direction)
{
	vx += direction * 0.15f;
}