//
// Created by nikolaj on 12/14/25.
//

#include "base.h"

base::base(int _owner, double _x, double _y) {
    owner = _owner;
    x = _x;
    y = _y;
    income = 10;
    cores.insert(owner);
}

void base::display(const texwrap &baseTexture, const std::vector<country> &countries, double screenMinX, double screenMinY, double scale, SDL_Renderer *renderer) const {

    int xScreen = x*scale-screenMinX;
    int yScreen = y*scale-screenMinY;
    baseTexture.render(xScreen,yScreen,countries[owner].getRed(),countries[owner].getGreen(),countries[owner].getBlue(), renderer,scale,true,true);
}

