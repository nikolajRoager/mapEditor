//
// Created by nikolaj on 12/15/25.
//

#ifndef MAPEDITOR_UICOMPONENT_H
#define MAPEDITOR_UICOMPONENT_H
#include <SDL2/SDL_render.h>

///Base class for all UI components
class uiComponent {
public:
    uiComponent(){x=y=0;};
    virtual ~uiComponent()= default;
    virtual void display(SDL_Renderer* renderer) const=0;
    ///Update the UI element, by default UI elements do nothing
    virtual void update(int mouseX, int mouseY, bool leftMouseClick, bool rightMouseClick)
    {/*base implementation does nothing, components which do stuff must EXPLICITLY overwrite this*/}
    [[nodiscard]] virtual int getWidth() const=0;
    [[nodiscard]] virtual int getHeight() const=0;

    virtual void setX(int _x) {x=_x;}
    virtual void setY(int _y) {y=_y;}
protected:
    ///Top left corner location, will be set by the container or parent component
    int x,y;
};


#endif //MAPEDITOR_UICOMPONENT_H