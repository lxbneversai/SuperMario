#include "UI_Element.h"

void UI_TextBlock::Render() {
	int x_pointer = x;
	for(char c : text) {
		int spriteId = ID_TEXTSPRITE_HEADER + c;
		CSprites::GetInstance()->Get(spriteId)->Draw_Static(x_pointer, y);
		x_pointer += 8; // Move to the right for the next character
	}
}
