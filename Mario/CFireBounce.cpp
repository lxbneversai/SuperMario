#include "CFireBounce.h"

#include "CFireStraight.h"
#include "CSlash.h"
#include "Enemy.h"





void CFireBounce::Render() {


	CAnimations* animations = CAnimations::GetInstance();

	int currentFrame = animations->Get(ID_ANI_FIRE_STRAIGHT)->GetCurrentFrame();


	switch (currentFrame) {
	case 0:
		render_nx = 1;
		render_ny = 1;
		break;
	case 1:
		render_nx = 1;
		render_ny = 1;
		break;
	case 2:
		render_nx = 1;
		render_ny = -1;
		break;
	case 3:
		render_nx = -1;
		render_ny = 1;
		break;

	}

	animations->Get(ID_ANI_FIRE_STRAIGHT)->Render(x, y, render_nx, render_ny);
	DebugOut(L"FireStraight: %d, %d\n", nx, ny);
	//RenderBoundingBox();
}

void CFireBounce::Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects) {

	if (GetTickCount64() - despawn_timer > FIRE_STRAIGHT_DESPAWN_TIME) {
		isDeleted = true;
		return;
	}

	vy += ay * dt;

	x += FIRE_STRAIGHT_SPEED * nx * dt;
	y += vy * dt;


	CCollision::GetInstance()->Process(this, dt, coObjects);

	DebugOut(L"FireBounce: %f, %f\n", vy, ay);
}


void CFireBounce::GetBoundingBox(float& l, float& t, float& r, float& b) {
	l = x - FIRE_STRAIGHT_BBOX_WIDTH / 2;
	t = y - FIRE_STRAIGHT_BBOX_HEIGHT / 2;
	r = l + FIRE_STRAIGHT_BBOX_WIDTH;
	b = t + FIRE_STRAIGHT_BBOX_HEIGHT;
}




void CFireBounce::OnCollisionWith(LPCOLLISIONEVENT e)
{
	if (hasHit) return;

	

	CEnemy* enemy = dynamic_cast<CEnemy*>(e->obj);

	if (enemy != nullptr && enemy->GetState() != ENEMY_STATE_DIE)
	{
		enemy->OnStomp();
		hasHit = true;
		isDeleted = true;
		return;
	}

	if (e->obj->IsBlocking() && e->ny < 0) {
		vy = -FIRE_BOUNCE_BOUNCYNESS_VELOCITY;
	}
	else if (e->obj->IsBlocking() && e->nx != 0) {
		nx = -nx;
		bounce_counter++;
	}

	
}

