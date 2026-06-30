#include "Collision.h"
#include "GameObject.h"

#include "debug.h"

#define BLOCK_PUSH_FACTOR 0.01f
#define COL_EPSILON 0.0001f

CCollision* CCollision::__instance = NULL;

int CCollisionEvent::WasCollided() {
	return
		t >= 0.0f && t <= 1.0f && obj->IsDirectionColliable(nx, ny) == 1;
}

CCollision* CCollision::GetInstance()
{
	if (__instance == NULL) __instance = new CCollision();
	return __instance;
}

/*
	SweptAABB 
*/
void CCollision::SweptAABB(
	float ml, float mt, float mr, float mb,
	float dx, float dy,
	float sl, float st, float sr, float sb,
	float& t, float& nx, float& ny)
{

	float dx_entry, dx_exit, tx_entry, tx_exit;
	float dy_entry, dy_exit, ty_entry, ty_exit;

	float t_entry;
	float t_exit;

	t = -1.0f;			// no collision
	nx = ny = 0;

	//
	// Broad-phase test 
	//

	float bl = dx > 0 ? ml : ml + dx;
	float bt = dy > 0 ? mt : mt + dy;
	float br = dx > 0 ? mr + dx : mr;
	float bb = dy > 0 ? mb + dy : mb;

	if (br < sl || bl > sr || bb < st || bt > sb) return;


	if (dx == 0 && dy == 0) return;		// moving object is not moving > obvious no collision

	if (dx > 0)
	{
		dx_entry = sl - mr;
		dx_exit = sr - ml;
	}
	else if (dx < 0)
	{
		dx_entry = sr - ml;
		dx_exit = sl - mr;
	}


	if (dy > 0)
	{
		dy_entry = st - mb;
		dy_exit = sb - mt;
	}
	else if (dy < 0)
	{
		dy_entry = sb - mt;
		dy_exit = st - mb;
	}

	if (dx == 0)
	{
		tx_entry = -9999999.0f;
		tx_exit = 99999999.0f;
	}
	else
	{
		tx_entry = dx_entry / dx;
		tx_exit = dx_exit / dx;
	}

	if (dy == 0)
	{
		ty_entry = -99999999999.0f;
		ty_exit = 99999999999.0f;
	}
	else
	{
		ty_entry = dy_entry / dy;
		ty_exit = dy_exit / dy;
	}


	if ((tx_entry < 0.0f && ty_entry < 0.0f) || tx_entry > 1.0f || ty_entry > 1.0f) return;

	t_entry = max(tx_entry, ty_entry);
	t_exit = min(tx_exit, ty_exit);

	if (t_entry > t_exit) return;

	t = t_entry;

	if (tx_entry > ty_entry)
	{
		ny = 0.0f;
		dx > 0 ? nx = -1.0f : nx = 1.0f;
	}
	else
	{
		nx = 0.0f;
		dy > 0 ? ny = -1.0f : ny = 1.0f;
	}

}

/*
	Extension of original SweptAABB to deal with two moving objects
*/
LPCOLLISIONEVENT CCollision::SweptAABB(LPGAMEOBJECT objSrc, DWORD dt, LPGAMEOBJECT objDest)
{
	float sl, st, sr, sb;		// static object bbox
	float ml, mt, mr, mb;		// moving object bbox
	float t, nx, ny;

	float mvx, mvy;
	objSrc->GetSpeed(mvx, mvy);
	float mdx = mvx * dt;
	float mdy = mvy * dt;

	float svx, svy;
	objDest->GetSpeed(svx, svy);
	float sdx = svx * dt;
	float sdy = svy * dt;

	//
	// NOTE: new m speed = original m speed - collide object speed
	// 
	float dx = mdx - sdx;
	float dy = mdy - sdy;

	objSrc->GetBoundingBox(ml, mt, mr, mb);
	objDest->GetBoundingBox(sl, st, sr, sb);

	if (SweptAABB(ml, mt, mr, mb, sl, st, sr, sb))
	{
		return new CCollisionEvent(
			0.0f,
			0.0f,
			0.0f,
			dx,
			dy,
			objDest,
			objSrc
		);
	}

	SweptAABB(
		ml, mt, mr, mb,
		dx, dy,
		sl, st, sr, sb,
		t, nx, ny
	);

	CCollisionEvent* e = new CCollisionEvent(t, nx, ny, dx, dy, objDest, objSrc);
	return e;
}
/*
	A helper of AABB to detect if an object is already inside another abject
*/
bool CCollision::SweptAABB(
	float ml, float mt, float mr, float mb,
	float sl, float st, float sr, float sb)
{
	return !(mr <= sl || ml >= sr || mb <= st || mt >= sb);
}





/*
	Calculate potential collisions with the list of colliable objects

	coObjects: the list of colliable objects
	coEvents: list of potential collisions
*/
void CCollision::Scan(LPGAMEOBJECT objSrc, DWORD dt, vector<LPGAMEOBJECT>* objDests, vector<LPCOLLISIONEVENT>& coEvents)
{
	for (UINT i = 0; i < objDests->size(); i++)
	{
		LPCOLLISIONEVENT e = SweptAABB(objSrc, dt, objDests->at(i));

		if (e->WasCollided()==1)
			coEvents.push_back(e);
		else
			delete e;
	}

	//std::sort(coEvents.begin(), coEvents.end(), CCollisionEvent::compare);
}


void CCollision::Filter(
	LPGAMEOBJECT objSrc,
	vector<LPCOLLISIONEVENT>& coEvents,
	vector<LPCOLLISIONEVENT>& colX, 
	vector<LPCOLLISIONEVENT>& colY, 
	float& min_tx, float& min_ty,
	int filterBlock,
	int filterX, // if filterX = 0 => ignore collision events on x
	int filterY)  //if filterY = 0 => ignore collision events on y
{
	min_tx = 1.0f;
	min_ty = 1.0f;

	bool multColX = true, multcolY = true;

	// 1. Find the earliest collision time for each axis
	for (UINT i = 0; i < coEvents.size(); i++)
	{
		LPCOLLISIONEVENT e = coEvents[i];
		if (e->isDeleted) continue;
		if (e->obj->IsDeleted()) continue;
		if (filterBlock && e->obj->IsBlocking() == 0) continue;

		if (e->nx != 0 && e->t < min_tx) min_tx = e->t;
		if (e->ny != 0 && e->t < min_ty) min_ty = e->t;
	}

	// 2. Collect ALL events that happen at that minimum time
	for (UINT i = 0; i < coEvents.size(); i++)
	{
		LPCOLLISIONEVENT e = coEvents[i];
		if (e->isDeleted) continue;
		if (e->obj->IsDeleted()) continue;
		if (filterBlock && e->obj->IsBlocking() == 0) continue;

		
		

		if (e->nx != 0 && e->t == min_tx && multColX) {
			colX.push_back(e);
			//multColX = false;
		}

		if (e->ny != 0 && e->t == min_ty && multcolY) {
			colY.push_back(e);
			//multcolY = false;
		}
	}

	
}


/*
*  Simple/Sample collision framework 
*  NOTE: Student might need to improve this based on game logic 
*/
void CCollision::Process(LPGAMEOBJECT objSrc, DWORD dt, vector<LPGAMEOBJECT>* coObjects,bool objSrc_isPushable)
{
	vector<LPCOLLISIONEVENT> coEvents;
	vector<LPCOLLISIONEVENT> colX;
	vector<LPCOLLISIONEVENT> colY;

	coEvents.clear();

	if (objSrc->IsCollidable())
	{
		Scan(objSrc, dt, coObjects, coEvents);
	}

	if (coEvents.size() == 0)
	{
		objSrc->OnNoCollision(dt);
	}
	else
	{
		float min_tx, min_ty;
		Filter(objSrc, coEvents, colX, colY, min_tx, min_ty);

		float x, y, vx, vy, dx, dy;
		objSrc->GetPosition(x, y);
		objSrc->GetSpeed(vx, vy);
		dx = vx * dt;
		dy = vy * dt;

		if (colX.size() > 0 && colY.size() > 0)
		{
			if (min_tx < min_ty) // Collision on X first
			{
				if(objSrc_isPushable) x += min_tx * dx + colX[0]->nx * BLOCK_PUSH_FACTOR;
				objSrc->SetPosition(x, y);

				for (LPCOLLISIONEVENT COL_EVENT_X : colX)
					objSrc->OnCollisionWith(COL_EVENT_X);

				vector<LPCOLLISIONEVENT> colY_other;

				// Check again if there is true collision on Y after X correction
				for (LPCOLLISIONEVENT COL_EVENT_Y : colY) {
					COL_EVENT_Y->isDeleted = true;
					coEvents.push_back(SweptAABB(objSrc, dt, COL_EVENT_Y->obj));
				}

				// Re-filter on Y only
				Filter(objSrc, coEvents, colX, colY_other, min_tx, min_ty, 1, 0, 1);

				if (colY_other.size() > 0)
				{
					y += colY_other[0]->t * dy + colY_other[0]->ny * BLOCK_PUSH_FACTOR;
					// Resolve all simultaneous Y hits after correction
					for (auto& eY : colY_other) objSrc->OnCollisionWith(eY);
				}
				else
				{
					y += dy;
				}
			}
			else // Collision on Y first (Keeping this logic similar to X)
			{
				if (objSrc_isPushable) y += min_ty * dy + colY[0]->ny * BLOCK_PUSH_FACTOR;
				objSrc->SetPosition(x, y);

				for (LPCOLLISIONEVENT COL_EVENT_Y : colY)
					objSrc->OnCollisionWith(COL_EVENT_Y);

				vector<LPCOLLISIONEVENT> colX_other;

				// Check again if there is true collision on X after Y correction
				for (LPCOLLISIONEVENT COL_EVENT_X : colX) {
					COL_EVENT_X->isDeleted = true;
					coEvents.push_back(SweptAABB(objSrc, dt, COL_EVENT_X->obj));
				}

				// Re-filter on X only
				Filter(objSrc, coEvents, colX_other, colY, min_tx, min_ty, 1, 1, 0);

				if (colX_other.size() > 0)
				{
					x += colX_other[0]->t * dx + colX_other[0]->nx * BLOCK_PUSH_FACTOR;
					// Resolve all simultaneous X hits after correction
					for (auto& eX : colX_other) objSrc->OnCollisionWith(eX);
				}
				else
				{
					x += dx;
				}
			}
		}
		else if (colX.size() > 0)
		{
			x += min_tx * dx + colX[0]->nx * BLOCK_PUSH_FACTOR;
			y += dy;
			for (auto& eX : colX) objSrc->OnCollisionWith(eX);
		}
		else if (colY.size() > 0)
		{
			x += dx;
			y += min_ty * dy + colY[0]->ny * BLOCK_PUSH_FACTOR;
			for (auto& eY : colY) objSrc->OnCollisionWith(eY);
		}
		else
		{
			x += dx;
			y += dy;
		}

		objSrc->SetPosition(x, y);
	}

	// Scan triggers (non-blocking)
	for (UINT i = 0; i < coEvents.size(); i++)
	{
		LPCOLLISIONEVENT e = coEvents[i];
		if (e->isDeleted) continue;
		if (e->obj->IsBlocking()) continue;

		objSrc->OnCollisionWith(e);
	}

	for (UINT i = 0; i < coEvents.size(); i++) delete coEvents[i];
}