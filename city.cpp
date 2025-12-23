//
// Created by nikolaj on 12/14/25.
//

#include "city.h"

#include <iostream>

city::city(int _owner, int _myId, const std::string &_name, const std::string &_provinceName, double _x, double _y) {
    owner = _owner;
    myId = _myId;
    x = _x;
    y = _y;
    income = 10;
    core=owner;
    name = _name;
    provinceName = _provinceName;
}

city::city(int _owner, int _core, int _myId, const std::string &_name, const std::string &_provinceName, double _x, double _y, int _income, const std::set<int> &_neighbours) {
    owner = _owner;
    core = _core;
    myId = _myId;
    x = _x;
    y = _y;
    income = _income;
    name = _name;
    provinceName = _provinceName;
    neighbours = _neighbours;
}


void city::display(const texwrap &baseTexture, const texwrap& coreTexture, const std::vector<city>& bases, const std::vector<country> &countries, double screenMinX, double screenMinY, int screenWidthPx, int screenHeightPx, double scale, SDL_Renderer *renderer) const {

    int xScreen = x*scale-screenMinX;
    int yScreen = y*scale-screenMinY;

    if (xScreen+coreTexture.getWidth()>0 && xScreen <= screenWidthPx+coreTexture.getWidth() && yScreen>0 && yScreen <= screenHeightPx+coreTexture.getHeight())
    {

        double thisScale = std::min(scale,1.0);
        coreTexture.render(xScreen,yScreen,countries[core].getRed(),countries[core].getGreen(),countries[core].getBlue(), renderer,thisScale,true,true);
       // baseTexture.render(xScreen,yScreen,countries[owner].getRed(),countries[owner].getGreen(),countries[owner].getBlue(), renderer,thisScale,true,true);

        countries[owner].getFlag().render(xScreen-thisScale*(coreTexture.getWidth()/2-3),yScreen-thisScale*coreTexture.getHeight(),renderer,thisScale);

        for (int n : neighbours) {
            if (n < bases.size()) {
                int theirXScreen = bases[n].getX()*scale-screenMinX;
                int theirYScreen = bases[n].getY()*scale-screenMinY;

                SDL_SetRenderDrawColor(renderer, 64, 0, 0, 64);
                SDL_RenderDrawLine(renderer,xScreen,yScreen,theirXScreen,theirYScreen);

            }
        }
    }
}

bool city::isSelected (const texwrap& baseTexture, int mouseX, int mouseY,int screenMinX, int screenMinY, double scale) const {

    int xScreen = x*scale-screenMinX;
    int yScreen = y*scale-screenMinY;

    return (mouseX>xScreen-baseTexture.getWidth()/2 && mouseX<xScreen+baseTexture.getWidth()/2 && mouseY<yScreen && mouseY>yScreen-baseTexture.getHeight());
}

void city::addNeighbour(int newNeighbour) {
    neighbours.insert(newNeighbour);
}
