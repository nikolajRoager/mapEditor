//
// Created by nikolaj on 12/15/25.
//

#include "uiListLine.h"

void uiListLine::display(SDL_Renderer *renderer) const {
    for (const auto& childComponent : childComponents) {
        childComponent->display(renderer);
    }
}

int uiListLine::getHeight() const {
    int height = 0;
    for (const auto& childComponent : childComponents) {
        height = std::max(height, childComponent->getHeight());
    }
    return height;
}

int uiListLine::getWidth() const {
    int width = 0;
    for (const auto& childComponent : childComponents) {
        width += childComponent->getWidth();
    }
    return width;
}

uiListLine::uiListLine(const std::vector<std::shared_ptr<uiComponent> > components) {
    childComponents = components;
}

void uiListLine::setX(int _x) {
    x=_x;
    int X = x;
    for (const auto& childComponent : childComponents) {
        childComponent->setX(X);
        X += childComponent->getWidth();
    }
}

void uiListLine::setY(int _y) {
    y=_y;
    for (const auto& childComponent : childComponents) {
        childComponent->setY(_y);
    }
}

void uiListLine::update(int mouseX, int mouseY, bool leftMouseClick, bool rightMouseClick) {
    for (const auto& childComponent : childComponents) {
        childComponent->update(mouseX, mouseY, leftMouseClick, rightMouseClick);
    }
}
