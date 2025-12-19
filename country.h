//
// Created by nikolaj on 12/8/25.
//

#ifndef MAPMOVEMENTDEMO_COUNTRYBALLTYPE_H
#define MAPMOVEMENTDEMO_COUNTRYBALLTYPE_H

#include <string>
#include <filesystem>
#include <SDL2/SDL_render.h>

#include "texwrap.h"

namespace fs = std::filesystem;

class country {
public:
    country(const fs::path& path, const texwrap& _ballInWater, SDL_Renderer* renderer);
    void display(double x, double y, bool inWater, double screenMinX, double screenMinY, double scale, SDL_Renderer* renderer) const;

    [[nodiscard]] double getSpeed() const {return speed;}


    [[nodiscard]] unsigned char getRed() const {return red;}
    [[nodiscard]] unsigned char getGreen() const {return green;}
    [[nodiscard]] unsigned char getBlue() const {return blue;}
    [[nodiscard]] const texwrap& getFlag () const {return flag;}

    [[nodiscard]] const std::string& getName() const {return name;}

    //country(country&& tex) noexcept ;
    //country& operator=(country&& other) noexcept ;

private:
    ///E.g. Denmark
    std::string name;


    ///Map colour
    unsigned char red, green, blue;

    ///E.g Danish
    std::string genitive;
    texwrap texture;
    texwrap flag;
    const texwrap& ballInWater;

    double speed;
};


#endif //MAPMOVEMENTDEMO_COUNTRYBALLTYPE_H