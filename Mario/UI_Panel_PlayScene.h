#pragma once
#include "UI_Panel.h"
#include "UI_Element.h"



class UI_Panel_PlayScene : public UI_Panel
{
private:
	static UI_Panel_PlayScene* __instance;
	string FormatInt(int value, int width);
protected:
	UI_TextBlock* coinCountText;
	UI_TextBlock* lifeCountText;
	UI_TextBlock* worldCountText;
public:
	static UI_Panel_PlayScene* GetInstance(); 
	void Initialize();

	UI_Panel_PlayScene() : UI_Panel(0, 0) {
		coinCountText = nullptr;
		lifeCountText = nullptr;
		worldCountText = nullptr;
	}

	void virtual AddElement(UI_TextBlock* element) { elements.push_back(element); }
	void virtual Update(DWORD dt, vector<LPGAMEOBJECT>*coObjects = NULL);
	void virtual Render();
	void virtual GetBoundingBox(float& left, float& top, float& right, float& bottom);

	~UI_Panel_PlayScene();
};
