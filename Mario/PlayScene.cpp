#include <fstream>
#include <sstream>
#include "AssetIDs.h"

#include "PlayScene.h"
#include "Utils.h"
#include "Textures.h"
#include "Sprites.h"

#include "Portal.h"
#include "Coin.h"
#include "Platform.h"
#include "Question_Block.h"
#include "CWeaponRock.h"
#include "Pipe.h"
#include "Yellow_Brick.h"
#include "Chest.h"
#include "Cloud.h"
#include "Ice_Brick.h"
#include "Flower.h"
#include "Break_Brick.h"
#include "FlyTurtle_Float.h"

#include "MarioFont.h"
#include "PlayButton.h"
#include "Dust_Ground.h"
#include "Fly_Wood.h"
#include "Cloud_Single.h"
#include "StageButton.h"
#include "TitleStage.h"
#include "BackButton.h"
#include "Music_Brick.h"
#include "Spike.h"
#include "Climbing_Plant.h"
#include "StageIcon.h"
#include "DeathCount.h"
#include "Skull.h"
#include "Background.h"
#include "GameOverTitle.h"
#include "MarioDie.h"
#include "Key.h"

#include "SampleKeyEventHandler.h"


#include "UI_Panel_PlayScene.h"


#include "Goomba.h"
#include "Turtle.h"
#include "FlyTurtle.h"
#include "ShootingBoombarangTurtle.h"
#include "FlyTurtle_Float.h"
#include "BossSpawner.h"
#include "Boss.h"

using namespace std;




#define SCENE_SECTION_UNKNOWN -1
#define SCENE_SECTION_ASSETS	1
#define SCENE_SECTION_OBJECTS	2

#define ASSETS_SECTION_UNKNOWN -1
#define ASSETS_SECTION_SPRITES 1
#define ASSETS_SECTION_ANIMATIONS 2

#define MAX_SCENE_LINE 1024

#define SCENE_SECTION_CAMERA 3


CPlayScene::CPlayScene(int id, LPCWSTR filePath) :
	CScene(id, filePath)
{
	ui_panel = UI_Panel_PlayScene::GetInstance();

	player = NULL;
	key_handler = new CSampleKeyHandler(this);

	cam_right_limit = 999999.0f; // mac dinh cam bien phai cuc lon
}


void CPlayScene::_ParseSection_SPRITES(string line)
{
	istringstream iss(line);
	vector<string> tokens;
	string temp;

	while (iss >> temp)
		tokens.push_back(temp);

	if (tokens.size() < 6) return; // skip invalid lines

	int ID = atoi(tokens[0].c_str());
	int l = atoi(tokens[1].c_str());
	int t = atoi(tokens[2].c_str());
	int r = atoi(tokens[3].c_str());
	int b = atoi(tokens[4].c_str());
	int texID = atoi(tokens[5].c_str());

	LPTEXTURE tex = CTextures::GetInstance()->Get(texID);
	if (tex == NULL)
	{
		DebugOut(L"[ERROR] Texture ID %d not found!\n", texID);
		return;
	}

	CSprites::GetInstance()->Add(ID, l, t, r, b, tex);
}

void CPlayScene::_ParseSection_ASSETS(string line)
{
	vector<string> tokens = split(line);

	if (tokens.size() < 1) return;

	wstring path = ToWSTR(tokens[0]);

	LoadAssets(path.c_str());
}

void CPlayScene::_ParseSection_ANIMATIONS(string line)
{
	istringstream iss(line);
	vector<string> tokens;
	string temp;

	while (iss >> temp)
		tokens.push_back(temp);

	if (tokens.size() < 3) return; // skip invalid lines - an animation must at least has 1 frame and 1 frame time

	DebugOut(L"--> %s\n", ToWSTR(line).c_str());

	LPANIMATION ani = new CAnimation();

	int ani_id = atoi(tokens[0].c_str());
	for (int i = 1; i < tokens.size(); i += 2)	// why i+=2 ?  sprite_id | frame_time  
	{
		int sprite_id = atoi(tokens[i].c_str());
		int frame_time = atoi(tokens[i + 1].c_str());
		ani->Add(sprite_id, frame_time);
	}

	CAnimations::GetInstance()->Add(ani_id, ani);
}

/*
	Parse a line in section [OBJECTS]
*/
void CPlayScene::_ParseSection_OBJECTS(string line, bool is_debug_reload)
{
	istringstream iss(line);
	vector<string> tokens;
	string temp;

	while (iss >> temp)
		tokens.push_back(temp);

	// skip invalid lines - an object set must have at least id, x, y
	if (tokens.size() < 2) return;

	int object_type = atoi(tokens[0].c_str());
	float x = (float)atof(tokens[1].c_str());
	float y = (float)atof(tokens[2].c_str());

	CGameObject* obj = NULL;

	switch (object_type)
	{
	case OBJECT_TYPE_MARIO:
		if (player != NULL)
		{
			DebugOut(L"[ERROR] MARIO object was created before!\n");
			return;
		}

		if (is_debug_reload) {
			obj = new CMario(player_last_position_x, player_last_position_y);
			player = (CMario*)obj;

			DebugOut(L"[INFO] Player object has been created at last reload!\n");
			break;
		}
		else {
			obj = new CMario(x, y);
			player = (CMario*)obj;

			DebugOut(L"[INFO] Player object has been created!\n");
			break;
		}



	case OBJECT_TYPE_BRICK: obj = new CBrick(x, y); break;
	case OBJECT_TYPE_COIN: obj = new CCoin(x, y); break;
	case OBJECT_TYPE_YELLOW_BRICK: obj = new CYellowBrick(x, y); break;
	case OBJECT_TYPE_ICE_BRICK: obj = new CIceBrick(x, y); break;
	case OBJECT_TYPE_FLOWER: obj = new CFlower(x, y, FLOWER_STATE_SPAWN); break;
	case OBJECT_TYPE_BREAK_BRICK: obj = new CBreakBrick(x, y); break;
	case OBJECT_TYPE_CLOUDSINGLE: obj = new CCloudSingle(x, y); break;
	case OBJECT_TYPE_MUSIC_BRICK: obj = new CMusicBrick(x, y); break;
	case OBJECT_TYPE_SKULL: obj = new CSkull(x, y); break;
	case OBJECT_TYPE_KEY: obj = new CKey(x, y); break;

	case OBJECT_TYPE_STAGEICON:
	{
		obj = new CStageIcon(x, y);
		break;
	}
	case OBJECT_TYPE_DEATHCOUNT:
	{
		obj = new CDeathCount(x, y);
		break;
	}

	case OBJECT_TYPE_SPIKE:
	{
		float minX = x;
		float maxX = x;
		if (tokens.size() >= 5)
		{
			minX = (float)atof(tokens[3].c_str());
			maxX = (float)atof(tokens[4].c_str());
		}
		obj = new CSpike(x, y, minX, maxX);
		break;
	}

	case OBJECT_TYPE_FLYWOOD:
	{
		int length = atoi(tokens[3].c_str());
		obj = new CFlyWood(x, y, length);
		break;
	}
	case OBJECT_TYPE_CLOUD:
	{
		int length = atoi(tokens[3].c_str());
		obj = new CCloud(x, y, length);
		break;
	}

	case OBJECT_TYPE_PIPE:
	{
		int height = atoi(tokens[3].c_str());
		obj = new CPipe(x, y, height);
		break;
	}

	case OBJECT_TYPE_CHEST:
	{
		int itemType = atoi(tokens[3].c_str());
		obj = new CChest(x, y, itemType);
		break;
	}

	case OBJECT_TYPE_DUSTGROUND:
	{
		int length = atoi(tokens[3].c_str());
		int height = atoi(tokens[4].c_str());
		int flip = (tokens.size() > 5) ? atoi(tokens[5].c_str()) : 0;
		obj = new CDustGround(x, y, length, height, flip);
		break;
	}

	case OBJECT_TYPE_PLATFORM:
	{
		float cell_width = (float)atof(tokens[3].c_str());
		float cell_height = (float)atof(tokens[4].c_str());
		int length = atoi(tokens[5].c_str());
		int sprite_begin = atoi(tokens[6].c_str());
		int sprite_middle = atoi(tokens[7].c_str());
		int sprite_end = atoi(tokens[8].c_str());

		obj = new CPlatform(
			x, y,
			cell_width, cell_height, length,
			sprite_begin, sprite_middle, sprite_end
		);

		break;
	}
	case OBJECT_TYPE_QUESTION_BLOCK:
	{
		int activationCount = atoi(tokens[3].c_str());
		int type = atoi(tokens[4].c_str());
		obj = new CQuestion_Block(x, y, activationCount, type);
		break;
	}
	case OBJECT_TYPE_WEAPON_ROCK: obj = new CWeaponRock(x, y); break;

	case OBJECT_TYPE_PORTAL:
	{
		float r = (float)atof(tokens[3].c_str());
		float b = (float)atof(tokens[4].c_str());
		int scene_id = atoi(tokens[5].c_str());
		obj = new CPortal(x, y, r, b, scene_id);
		break;
	}



	case OBJECT_TYPE_GOOMBA:
	{
		float HuongDix = (float)atof(tokens[3].c_str());

		bool dropKey = false;

		if (tokens.size() > 4)
			dropKey = atoi(tokens[4].c_str());

		obj = new CGoomba(x, y, HuongDix, dropKey);
		break;
	}

	case OBJECT_TYPE_TURTLE:
	{
		float HuongDix = (float)atof(tokens[3].c_str());
		obj = new CTurtle(x, y, HuongDix);
		break;
	}

	case OBJECT_TYPE_FLYTURTLE:
	{
		//float HuongDix = (float)atof(tokens[3].c_str());
		//obj = new CFlyTurtle(x, y, HuongDix);
		//break;

		float HuongDix = (tokens.size() > 3) ? (float)atof(tokens[3].c_str()) : 1.0f; // fallback an toàn nếu thiếu token
		obj = new CFlyTurtle(x, y, HuongDix);
		break;
	}
	case OBJECT_TYPE_FLYTURTLE_FLOAT: 
	{
		float HuongDix = (tokens.size() > 3) ? (float)atof(tokens[3].c_str()) : 1.0f; // fallback an toàn nếu thiếu token
		obj = new CFlyTurtle_Float(x, y, HuongDix);
		break;
	}

	case OBJECT_TYPE_SHOOTINGBOOMBARANGTURTLE:
	{
		float HuongDix = (float)atof(tokens[3].c_str());
		obj = new CShootingBoombarangTurtle(x, y, HuongDix);
		break;
	}

	case OBJECT_TYPE_BOSS_SPAWNER: obj = new CBossSpawner(x, y); break;
	case OBJECT_TYPE_BOSS:
	{
		float HuongDix = (float)atof(tokens[3].c_str());
		obj = new CBoss(x, y, HuongDix);
		break;
	}





	case OBJECT_TYPE_MARIOFONT:
	{
		obj = new CMarioFont(x, y);
		break;
	}
	case OBJECT_TYPE_PLAYBUTTON:
	{
		obj = new CPlayButton(x, y);
		break;
	}

	case OBJECT_TYPE_STAGEBUTTON:
	{
		int stage = atoi(tokens[3].c_str());
		obj = new CStageButton(x, y, stage);
		break;
	}
	case OBJECT_TYPE_TITLESTAGE:
	{
		obj = new CTitleStage(x, y);
		break;
	}
	case OBJECT_TYPE_BACKBUTTON:
	{
		obj = new CBackButton(x, y);
		break;
	}

	case OBJECT_TYPE_CLIMBING_PLANT:
	{
		int segments = atoi(tokens[3].c_str());
		obj = new CClimbingPlant(x, y, segments);
		break;
	}
	case OBJECT_TYPE_BACKGROUND:
	{
		obj = new CBackground(x, y);
		break;
	}
	case OBJECT_TYPE_BRICK_FACTORY:
	{
		int right = atoi(tokens[3].c_str());
		int bottom = atoi(tokens[4].c_str());

		int current_x = (int)x;
		int current_y = (int)y;

		while (current_x <= right)
		{
			while (current_y <= bottom)
			{
				CBrick* brick = new CBrick(current_x, current_y);
				objects.push_back(brick);
				current_y += BRICK_BBOX_HEIGHT;
			}
			current_y = (int)y; // reset y to top
			current_x += BRICK_BBOX_WIDTH;
		}
	}
	case OBJECT_TYPE_GAMEOVERTITLE:
	{
		obj = new CGameOverTitle(x, y);
		break;
	}
	case OBJECT_TYPE_MARIODIE:
	{
		obj = new CMarioDie(x, y);
		break;
	}
	default:
		DebugOut(L"[ERROR] Invalid object type: %d\n", object_type);
		return;
	}

	// General object setup
	//obj->SetPosition(x, y);


	objects.push_back(obj);
}

void CPlayScene::LoadAssets(LPCWSTR assetFile)
{
	DebugOut(L"[INFO] Start loading assets from : %s \n", assetFile);

	ifstream f;
	f.open(assetFile);

	int section = ASSETS_SECTION_UNKNOWN;

	char str[MAX_SCENE_LINE];
	while (f.getline(str, MAX_SCENE_LINE))
	{
		string line(str);

		if (line[0] == '#') continue;	// skip comment lines	

		if (line == "[SPRITES]") { section = ASSETS_SECTION_SPRITES; continue; };
		if (line == "[ANIMATIONS]") { section = ASSETS_SECTION_ANIMATIONS; continue; };
		if (line[0] == '[') { section = SCENE_SECTION_UNKNOWN; continue; }

		//
		// data section
		//
		switch (section)
		{
		case ASSETS_SECTION_SPRITES: _ParseSection_SPRITES(line); break;
		case ASSETS_SECTION_ANIMATIONS: _ParseSection_ANIMATIONS(line); break;
		}
	}

	f.close();

	DebugOut(L"[INFO] Done loading assets from %s\n", assetFile);
}

void CPlayScene::Load(bool is_debug_reload)
{
	DebugOut(L"[INFO] Start loading scene from : %s \n", sceneFilePath);

	ifstream f;
	f.open(sceneFilePath);

	// current resource section flag
	int section = SCENE_SECTION_UNKNOWN;

	if (is_debug_reload) {
		DebugOut(L"[DEBUG] Player last position: %f, %f\n", player_last_position_x, player_last_position_y);
	}

	char str[MAX_SCENE_LINE];
	while (f.getline(str, MAX_SCENE_LINE))
	{
		string line(str);

		if (line[0] == '#') continue;	// skip comment lines	
		if (line == "[ASSETS]") { section = SCENE_SECTION_ASSETS; continue; };
		if (line == "[OBJECTS]") { section = SCENE_SECTION_OBJECTS; continue; };
		if (line == "[CAMERA]")
		{
			section = SCENE_SECTION_CAMERA;
			continue;
		}
		if (line[0] == '[') { section = SCENE_SECTION_UNKNOWN; continue; }

		//
		// data section
		//
		switch (section)
		{
		case SCENE_SECTION_ASSETS: _ParseSection_ASSETS(line); break;
		case SCENE_SECTION_OBJECTS: _ParseSection_OBJECTS(line, is_debug_reload); break;
		case SCENE_SECTION_CAMERA: _ParseSection_CAMERA(line); break;
		}
	}

	f.close();

	DebugOut(L"[INFO] Done loading scene  %s\n", sceneFilePath);
}

void CPlayScene::Update(DWORD dt)
{



	// We know that Mario is the first object in the list hence we won't add him into the colliable object list
	// TO-DO: This is a "dirty" way, need a more organized way 

	vector<LPGAMEOBJECT> coObjects;
	for (size_t i = 1; i < objects.size(); i++)
	{
		coObjects.push_back(objects[i]);
	}

	for (size_t i = 0; i < objects.size(); i++)
	{
		objects[i]->Update(dt, &coObjects);
		//DebugOut(L"[INFO] Updating object % d\n", i);
	}





	// skip the rest if scene was already unloaded (Mario::Update might trigger PlayScene::Unload)
	if (player == NULL)
	{
		return;
	}
	// Update camera to follow mario
	if (id == 0 || id == 7 || id == 8)//intro and stage
	{
		CGame::GetInstance()->SetCamPos(0, 0);
		return;
	}
	float cx, cy;
	player->GetPosition(cx, cy);

	CGame* game = CGame::GetInstance();
	float screenW = (float)game->GetBackBufferWidth();
	float screenH = (float)game->GetBackBufferHeight();

	cx -= screenW / 2;
	if (cx < 0) cx = 0;

	float maxCamX = cam_right_limit - screenW;
	if (cx > maxCamX) cx = maxCamX;

	bool followCamY = (id == 1 || id == 2 || id == 3 || id == 4 || id == 5);

	if (!followCamY) CGame::GetInstance()->SetCamPos(cx, 0.0f);
	else {
		float newCamY = cy - screenH + screenH / 2.0f;
		if (newCamY > 0) newCamY = 0.0f;
		CGame::GetInstance()->SetCamPos(cx, newCamY);
	}

	ui_panel->Update(dt);

	PurgeDeletedObjects();
}

void CPlayScene::Render()
{
	if (CGame::GetInstance()->GetCurrentSceneId() == 8)
	{
		LPTEXTURE black = CTextures::GetInstance()->Get(-200);
		RECT r = { 0,0,1,1 };
		CGame::GetInstance()->Draw(160, 120, black, &r, 1.0f, 320, 240);
	}

	// Background
	for (int i = objects.size() - 1; i >= 0; i--)
	{
		if (dynamic_cast<CBackground*>(objects[i]) != nullptr)
			objects[i]->Render();
	}

	// Brick
	for (int i = objects.size() - 1; i >= 0; i--)
	{
		if (dynamic_cast<CBrick*>(objects[i]) != nullptr)
			objects[i]->Render();
	}

	// Các object còn lại
	for (int i = objects.size() - 1; i >= 0; i--)
	{
		if (dynamic_cast<CBackground*>(objects[i]) == nullptr &&
			dynamic_cast<CBrick*>(objects[i]) == nullptr &&
			dynamic_cast<CMusicBrick*>(objects[i]) == nullptr)
		{
			objects[i]->Render();
		}
	}

	// Music Brick luôn trên cùng
	for (int i = objects.size() - 1; i >= 0; i--)
	{
		if (dynamic_cast<CMusicBrick*>(objects[i]) != nullptr)
			objects[i]->Render();
	}

	if (id == 1 || id == 2 || id == 3 || id == 4 || id == 5 || id == 6)
		ui_panel->Render();
}

/*
*	Clear all objects from this scene
*/
void CPlayScene::Clear()
{
	vector<LPGAMEOBJECT>::iterator it;
	for (it = objects.begin(); it != objects.end(); it++)
	{
		delete (*it);
	}
	objects.clear();
}

/*
	Unload scene

	TODO: Beside objects, we need to clean up sprites, animations and textures as well

*/
void CPlayScene::Unload()
{
	for (int i = 0; i < objects.size(); i++)
		delete objects[i];

	objects.clear();
	player = NULL;

	DebugOut(L"[INFO] Scene %d unloaded! \n", id);
}

bool CPlayScene::IsGameObjectDeleted(const LPGAMEOBJECT& o) { return o == NULL; }

void CPlayScene::PurgeDeletedObjects()
{
	vector<LPGAMEOBJECT>::iterator it;
	for (it = objects.begin(); it != objects.end(); it++)
	{
		LPGAMEOBJECT o = *it;
		if (o->IsDeleted())
		{
			delete o;
			*it = NULL;
		}
	}

	// NOTE: remove_if will swap all deleted items to the end of the vector
	// then simply trim the vector, this is much more efficient than deleting individual items
	objects.erase(
		std::remove_if(objects.begin(), objects.end(), CPlayScene::IsGameObjectDeleted),
		objects.end());
}

// Ham set bien phai cho Camera
void CPlayScene::_ParseSection_CAMERA(string line)
{
	istringstream iss(line);
	iss >> cam_right_limit;
}