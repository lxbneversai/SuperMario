#pragma once
#include "Game.h"
#include "Textures.h"
#include "Scene.h"
#include "GameObject.h"
#include "Brick.h"
#include "Mario.h"
#include "Goomba.h"

//#include "Koopas.h"
class UI_Panel;

class CPlayScene : public CScene
{
protected:
	// A play scene has to have player, right? 
	//maybe
	LPGAMEOBJECT player;

	vector<LPGAMEOBJECT> objects;

	float player_last_position_x;
	float player_last_position_y;

	UI_Panel* ui_panel;

	void _ParseSection_SPRITES(string line);
	void _ParseSection_ANIMATIONS(string line);

	void _ParseSection_ASSETS(string line);
	void _ParseSection_OBJECTS(string line, bool is_debug_reload = false);

	void LoadAssets(LPCWSTR assetFile);

	void _ParseSection_CAMERA(string line);
	float cam_right_limit;

public:
	CPlayScene(int id, LPCWSTR filePath);

	virtual void Load(bool is_debug_reload = false);
	virtual void Update(DWORD dt);
	virtual void Render();
	virtual void Unload();

	void CaptureLastPostision() { player->GetPosition(player_last_position_x, player_last_position_y); }

	void AddObject(LPGAMEOBJECT obj) { objects.push_back(obj); }
	LPGAMEOBJECT GetPlayer() { return player; }

	void Clear();
	void PurgeDeletedObjects();

	static bool IsGameObjectDeleted(const LPGAMEOBJECT& o);
};

typedef CPlayScene* LPPLAYSCENE;