//
// Created by nikolaj on 12/15/25.
//

#ifndef MAPEDITOR_UICONTAINER_H
#define MAPEDITOR_UICONTAINER_H
#include <vector>

#include "texwrap.h"
#include "uiComponent.h"


class uiContainer {
public:
    enum alignment {LEFT, RIGHT, TOP, BOTTOM};

    uiContainer(alignment align, int _otherCoordinate, const texwrap& background);
    void display(SDL_Renderer* renderer, int windowWidth, int windowHeight) const;

    void addComponent(const std::shared_ptr<uiComponent>& component);
    void addTextLine(const std::string& text,SDL_Renderer* renderer,TTF_Font* font);

    void update(int mouseX, int mouseY,int windowWidth, int windowHeight, bool leftMouseClick, bool rightMouseClick);

    [[nodiscard]] bool getIsMouseOver() const {return isMouseOver;}
private:
    bool isMouseOver;

    void recalcWidthHeight();

    ///The coordinate which is not fixed by alignment, y if left-right aligned, x if top-bottom aligned
    int otherCoordinate;
    int tilesize;

    ///topleft coordinate, will be actively recalculated every update
    int x,y;
    ///will be actively recalculated every update
    int width,height;

    alignment myAlignment;

    const texwrap& background;

    std::vector<std::shared_ptr<uiComponent>> components;
};


#endif //MAPEDITOR_UICONTAINER_H