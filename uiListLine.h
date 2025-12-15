//
// Created by nikolaj on 12/15/25.
//

#ifndef MAPEDITOR_UILISTLINE_H
#define MAPEDITOR_UILISTLINE_H
#include <memory>
#include <vector>
#include <SDL2/SDL_render.h>

#include "uiComponent.h"


class uiListLine : public uiComponent {
public:
    explicit uiListLine(const std::vector<std::shared_ptr<uiComponent>> components);
    ~uiListLine() override = default;
    void display(SDL_Renderer* renderer) const override;
    ///Update the UI element, by default UI elements do nothing
    void update(int mouseX, int mouseY, bool leftMouseClick, bool rightMouseClick) override;
    [[nodiscard]] int getWidth() const override;
    [[nodiscard]] int getHeight() const override;

    //Setting x and y requires that we update our child components
    void setX(int _x) override;
    void setY(int _y) override;

private:
    std::vector<std::shared_ptr<uiComponent>> childComponents;
};


#endif //MAPEDITOR_UILISTLINE_H