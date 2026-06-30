#include "UI_Panel.h"


void UI_Panel::Update(DWORD dt, vector<LPGAMEOBJECT>* coObjects) {
	for (auto element : elements) {
		element->Update(dt, coObjects);
	}
}

void UI_Panel::Render() {
	for (auto element : elements) {
		element->Render();
	}
}