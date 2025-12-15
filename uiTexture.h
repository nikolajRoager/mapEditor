//
// Created by nikolaj on 12/15/25.
//

#ifndef MAPEDITOR_UITEXTURE_H
#define MAPEDITOR_UITEXTURE_H
#include "texwrap.h"
#include "uiComponent.h"


class uiTexture : public uiComponent{
public:

    uiTexture(const texwrap& tex);
    ~uiTexture() override = default;

    void display(SDL_Renderer* renderer) const override;
    [[nodiscard]] int getWidth() const override {
        return myTexture->getWidth();
    }
    [[nodiscard]] int getHeight() const override {
        return myTexture->getHeight();
    }

    void setTexture(const texwrap& tex) {
        myTexture=&tex;
    }
private:
    const texwrap* myTexture;
};


#endif //MAPEDITOR_UITEXTURE_H