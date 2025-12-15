//
// Created by nikolaj on 12/15/25.
//

#ifndef MAPEDITOR_UITEXTBLOCK_H
#define MAPEDITOR_UITEXTBLOCK_H
#include <string>

#include "texwrap.h"
#include "uiComponent.h"


class uiTextLine : public uiComponent {
public:
    uiTextLine(const std::string& text,SDL_Renderer* renderer,TTF_Font* font);
    ~uiTextLine() override = default;

    void display(SDL_Renderer* renderer) const override;
    [[nodiscard]] int getWidth() const override {
        return textTexture.getWidth();
    }
    [[nodiscard]] int getHeight() const override {
        return textTexture.getHeight();
    }

    void setText(const std::string& newText,SDL_Renderer* renderer,TTF_Font* font) {
        textTexture=texwrap(newText,renderer,font);
    }
private:
    texwrap textTexture;
};


#endif //MAPEDITOR_UITEXTBLOCK_H