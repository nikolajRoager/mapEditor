//
// Created by nikolaj on 12/15/25.
//

#include "uiTexture.h"

uiTexture::uiTexture(const texwrap &tex): myTexture(&tex) {

}

void uiTexture::display(SDL_Renderer *renderer) const {
    myTexture->render(x,y,renderer);
}
