//
// Created by nikolaj on 12/8/25.
//

#ifndef MAPMOVEMENTDEMO_COUNTRYBALL_H
#define MAPMOVEMENTDEMO_COUNTRYBALL_H
#include "country.h"
#include "mapData.h"


class countryball {
public:
    countryball(const country& _myType, double _x, double _y);

    void display(double screenMinX, double screenMinY, double scale, SDL_Renderer* renderer) const;
    void update(double dt,const mapData& movementPenalties, const mapData& watermap);

    [[nodiscard]] double getX() const { return x; }
    [[nodiscard]] double getY() const { return y; }

    void setTarget(double x, double y) {targetX=x; targetY=y;}
private:
    //Where we are
    double x;
    double y;

    bool inWater;
    //Where we are going
    double targetX;
    double targetY;
    const country& myType;
};


#endif //MAPMOVEMENTDEMO_COUNTRYBALL_H