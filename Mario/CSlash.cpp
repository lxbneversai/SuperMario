#include "CSlash.h"
#include "Enemy.h"



void CSlash::Render() {
	CAnimations* animations = CAnimations::GetInstance();
	onLoop = animations->Get(ID_ANI_SLASH)->Render(render_x, render_y, nx, ny);
	RenderBoundingBox();
}

void CSlash::Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects) {

	if (onLoop) {
		isDeleted = true;
	}

	render_x = x;
	render_y = ny == 1 ? y : y - SLASH_INVERSE_OFFSET;

	CCollision::GetInstance()->Process(this, dt, coObjects);
}


void CSlash::GetBoundingBox(float& l, float& t, float& r, float& b) {
	l = x - SLASH_BBOX_WIDTH / 2;
	t = y - SLASH_BBOX_HEIGHT / 2;
	r = l + SLASH_BBOX_WIDTH;
	b = t + SLASH_BBOX_HEIGHT;
}




void CSlash::OnCollisionWith(LPCOLLISIONEVENT e)
{
    if (hasHit) return;

    CEnemy* enemy = dynamic_cast<CEnemy*>(e->obj);
    if (enemy == nullptr) return;

    if (enemy->GetState() != ENEMY_STATE_DIE)
    {
        enemy->OnStomp();
        hasHit = true;
    }
}