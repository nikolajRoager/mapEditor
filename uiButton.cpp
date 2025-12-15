//
// Created by nikolaj on 12/15/25.
//

#include "uiButton.h"

uiButton::uiButton(const texwrap &tex): myTexture(tex) {
    isClicked = false;
}

void uiButton::display(SDL_Renderer *renderer) const {
    myTexture.render(x,y,renderer);
}

void uiButton::update(int mouseX, int mouseY, bool leftMouseClick, bool rightMouseClick) {
    if ((leftMouseClick || rightMouseClick) && mouseX > x && mouseX < x + myTexture.getWidth() && mouseY > y && mouseY < y + myTexture.getHeight()) {
        isClicked = true;
    }
    else
        isClicked = false;
}


