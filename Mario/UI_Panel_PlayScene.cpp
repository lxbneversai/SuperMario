#include "UI_Panel_PlayScene.h"
#include "Game.h"
#include "debug.h"
#include "Scene.h"
#include "PlayScene.h"
#include <iomanip>
#include <sstream>

UI_Panel_PlayScene* UI_Panel_PlayScene::__instance = nullptr;

UI_Panel_PlayScene* UI_Panel_PlayScene::GetInstance() {
	if (__instance == nullptr) {
		__instance = new UI_Panel_PlayScene();
	}
	return __instance;
}


void UI_Panel_PlayScene::Initialize() {
	x = 0;
	y = 0;
	// Initialize the panel with default elements
	UI_TextBlock* coinText = new UI_TextBlock(10, 10, "COINS");
	UI_TextBlock* lifeText = new UI_TextBlock(144, 10, "LIVES");
	UI_TextBlock* worldText = new UI_TextBlock(260, 10, "WORLD");
	UI_TextBlock* coinCountText = new UI_TextBlock(10, 20, "00000");
	UI_TextBlock* lifeCountText = new UI_TextBlock(144, 20, "03");
	UI_TextBlock* worldCountText = new UI_TextBlock(260, 20, "1");

	this->coinCountText = coinCountText;
	this->lifeCountText = lifeCountText;
	this->worldCountText = worldCountText;

	AddElement(coinText);
	AddElement(lifeText);
	AddElement(worldText);
	AddElement(coinCountText);
	AddElement(lifeCountText);
	AddElement(worldCountText);
}

void UI_Panel_PlayScene::Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects) {
	CGame* g = CGame::GetInstance();
	CScene* currentScene = g->GetCurrentScene();
	CPlayScene* playScene = dynamic_cast<CPlayScene*>(currentScene);

	if (!playScene) {
		DebugOut(L"[ERROR] UI_Panel_PlayScene::Update: Current scene is not a PlayScene.\n");
		return;
	}

	int coinCount = 0;
	g->GetCoinCount(coinCount);
	coinCountText->SetText(FormatInt(coinCount, 5));   

	int lifeCount = 3;
	lifeCountText->SetText(FormatInt(lifeCount, 2));   

	int worldCount = g->GetCurrentSceneId();
	worldCountText->SetText(FormatInt(worldCount, 1)); 
}

void UI_Panel_PlayScene::Render() {
	for (auto element : elements) {
		element->Render();
	}
}

void UI_Panel_PlayScene::GetBoundingBox(float& left, float& top, float& right, float& bottom) {
	left = x;
	top = y;
	right = x + 1; // Assuming the panel width is 320 pixels
	bottom = y + 1; // Assuming the panel height is 240 pixels
}

string UI_Panel_PlayScene::FormatInt(int value, int width) {
	std::ostringstream oss;
	oss << std::setw(width) << std::setfill('0') << value;
	return oss.str();
}



UI_Panel_PlayScene::~UI_Panel_PlayScene() {
	// Clean up dynamically allocated text blocks
	for (auto element : elements) {
		element->IsDeleted();
	}
}

