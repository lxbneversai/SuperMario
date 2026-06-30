#pragma once
#include "GameObject.h"
#include <string>


#define ID_UI_TYPE_TEXTBLOCK 10
#define ID_TEXTSPRITE_HEADER 22200

class UI_TextBlock : public CGameObject
{
	string text;
public:
	UI_TextBlock(float x, float y, string text) : CGameObject(x, y) { this->text = text; }

	int IsCollidable() override { return 0; }
	int IsBlocking() override { return 0; }

	void SetText(string text) { this->text = text; }
	void GetText(string& text) { text = this->text; }
	void GetBoundingBox(float& left, float& top, float& right, float& bottom) override {
		left = x;
		top = y;
		right = x + text.length() * 8; // Assuming each character is 8 pixels wide
		bottom = y + 8; // Assuming the height of the text block is 16 pixels
	}

	void Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects = NULL) {};
	void Render();
};

