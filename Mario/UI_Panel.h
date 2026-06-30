#pragma once
#include <vector>
#include "UI_Element.h"

class UI_Panel : public CGameObject
{
protected:
	vector<UI_TextBlock*> elements;
public:
	UI_Panel(float x, float y) : CGameObject(x, y) {}
	void virtual AddElement(UI_TextBlock* element) { elements.push_back(element); }
	void virtual Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects = NULL) ;
	void virtual Render();

};


