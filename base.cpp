//
// Created by nikolaj on 12/14/25.
//

#include "base.h"

base::base(int _owner, int _myId, const std::string &_name, const std::string &_provinceName, double _x, double _y) {
    owner = _owner;
    myId = _myId;
    x = _x;
    y = _y;
    income = 10;
    core=owner;
    name = _name;
    provinceName = _provinceName;
}

void base::display(const texwrap &baseTexture, const std::vector<base>& bases, const std::vector<country> &countries, double screenMinX, double screenMinY, double scale, SDL_Renderer *renderer) const {

    int xScreen = x*scale-screenMinX;
    int yScreen = y*scale-screenMinY;
    baseTexture.render(xScreen,yScreen,countries[owner].getRed(),countries[owner].getGreen(),countries[owner].getBlue(), renderer,scale,true,true);

    for (int n : neighbours) {
        if (n>myId && n < bases.size()) {
            int theirXScreen = bases[n].getX()*scale-screenMinX;
            int theirYScreen = bases[n].getY()*scale-screenMinY;

            SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
            SDL_RenderDrawLine(renderer,xScreen,yScreen,theirXScreen,theirYScreen);

        }
    }
}

bool base::isSelected (const texwrap& baseTexture, int mouseX, int mouseY,int screenMinX, int screenMinY, double scale) const {

    int xScreen = x*scale-screenMinX;
    int yScreen = y*scale-screenMinY;

    return (mouseX>xScreen-baseTexture.getWidth()/2 && mouseX<xScreen+baseTexture.getWidth()/2 && mouseY<yScreen && mouseY>yScreen-baseTexture.getHeight());
}

void base::addNeighbour(int newNeighbour) {
    neighbours.insert(newNeighbour);
}
