//
// Created by nikolaj on 12/15/25.
//

#include "uiContainer.h"

#include <iostream>

#include "uiTextLine.h"

#define COMPONENT_SPACING 10

void uiContainer::recalcWidthHeight() {
    //Width and height must be divisible by the tile size of the background
    height = 0;
    width = 0;
    for (const auto& component : components) {
        width = std::max(width, component->getWidth());
        height += component->getHeight()+COMPONENT_SPACING;
    }
    if (height%tilesize!=0) {
        height =height+ tilesize-height%tilesize;
    }
    if (width%tilesize!=0) {
        width =width + tilesize-width%tilesize;
    }
}


void uiContainer::update(int mouseX, int mouseY, int windowWidth, int windowHeight, bool leftMouseClick, bool rightMouseClick) {

    //Recalc, since the width/height of UI components may have changed
    recalcWidthHeight();
    //First, update the x and y location of the components, keep in mind the window may have been rescaled

    switch (myAlignment) {
        case LEFT:
            x=0;
            y=otherCoordinate;
        break;
        case RIGHT:
            x=windowWidth-width;
            y=otherCoordinate;
        break;
        case TOP:
            x=otherCoordinate;
            y=0;
        break;
        case BOTTOM:
            x=otherCoordinate;
            y=windowHeight-height;
        break;
    }

    //Check if we are mouse-overing
    isMouseOver=(mouseX>x && mouseX<x+width && mouseY>y && mouseY<y+height);


    int Y = y;
    //Having now drawn the background, the time has come to draw the components
    for (const auto& component : components) {
        component->setX(x);
        component->setY(Y);
        Y+=component->getHeight()+COMPONENT_SPACING;

        component->update(mouseX,mouseY,leftMouseClick,rightMouseClick);
    }

}


void uiContainer::display(SDL_Renderer *renderer, int windowWidth, int windowHeight) const {


    //Draw background tiles
    int nTilesWidth = width/tilesize;
    int nTilesHeight = height/tilesize;
    for (int tileX = 0; tileX < nTilesWidth; ++tileX) {
        for (int tileY = 0; tileY < nTilesHeight; ++tileY) {

            if (tileY == 0 ) {
                if (tileX == 0)
                    background.render(x+tileX*tilesize,y+tileY*tilesize,renderer,1,false,false,false,9,0);
                else if (tileX+1 == nTilesWidth)
                    background.render(x+tileX*tilesize,y+tileY*tilesize,renderer,1,false,false,false,9,2);
                else
                    background.render(x+tileX*tilesize,y+tileY*tilesize,renderer,1,false,false,false,9,1);
            }
            else if (tileY+1 == nTilesHeight) {
                if (tileX == 0)
                    background.render(x+tileX*tilesize,y+tileY*tilesize,renderer,1,false,false,false,9,6);
                else if (tileX+1 == nTilesWidth)
                    background.render(x+tileX*tilesize,y+tileY*tilesize,renderer,1,false,false,false,9,8);
                else
                    background.render(x+tileX*tilesize,y+tileY*tilesize,renderer,1,false,false,false,9,7);

            }
            else {
                if (tileX == 0)
                    background.render(x+tileX*tilesize,y+tileY*tilesize,renderer,1,false,false,false,9,3);
                else if (tileX+1 == nTilesWidth)
                    background.render(x+tileX*tilesize,y+tileY*tilesize,renderer,1,false,false,false,9,5);
                else
                    background.render(x+tileX*tilesize,y+tileY*tilesize,renderer,1,false,false,false,9,4);
            }
        }
    }
    for (const auto& component : components) {
        component->display(renderer);
    }
}

uiContainer::uiContainer(alignment align, int _otherCoordinate, const texwrap &_background): background(_background) {
    myAlignment=align;
    otherCoordinate=_otherCoordinate;

    //Will be fixed after first update
    x=y=0;
    width=height=0;
    tilesize=background.getHeight();
    recalcWidthHeight();

}

void uiContainer::addComponent(const std::shared_ptr<uiComponent>& component) {
    components.push_back(component);
    recalcWidthHeight();
}

void uiContainer::addTextLine(const std::string& text,SDL_Renderer* renderer,TTF_Font* font) {
    auto textblockPointer =std::make_shared<uiTextLine>(text,renderer,font);
    components.push_back(textblockPointer);
    recalcWidthHeight();
}
