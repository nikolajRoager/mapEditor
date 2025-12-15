//
// Created by nikolaj on 12/15/25.
//

#include "uiTextLine.h"

void uiTextLine::display(SDL_Renderer* renderer) const {
    textTexture.render(x+2,y+2,0,0,0,renderer);
    textTexture.render(x,y,renderer);
}

uiTextLine::uiTextLine(const std::string& text,SDL_Renderer* renderer,TTF_Font* font):textTexture(text,renderer,font) {

}

