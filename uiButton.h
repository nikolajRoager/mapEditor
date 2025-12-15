//
// Created by nikolaj on 12/15/25.
//

#ifndef MAPEDITOR_UIBUTTON_H
#define MAPEDITOR_UIBUTTON_H
#include "texwrap.h"
#include "uiComponent.h"


class uiButton : public uiComponent {
public:
    uiButton (const texwrap& tex);
    ~uiButton () override = default;

    void display(SDL_Renderer* renderer) const override;
    [[nodiscard]] int getWidth() const override {
        return myTexture.getWidth();
    }
    [[nodiscard]] int getHeight() const override {
        return myTexture.getHeight();
    }

    void update(int mouseX, int mouseY, bool leftMouseClick, bool rightMouseClick) override;

    [[nodiscard]] bool getIsClicked() const {return isClicked;}
private:
    const texwrap& myTexture;
    bool isClicked;
};


#endif //MAPEDITOR_UIBUTTON_H