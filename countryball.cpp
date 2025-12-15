//
// Created by nikolaj on 12/8/25.
//

#include "countryball.h"

#include <cmath>
#include <iostream>

countryball::countryball(const country &_myType, double _x, double _y): myType(_myType), x(_x), y(_y), targetX(_x), targetY(_y) {
    inWater=false;
}

void countryball::update(double dt,const mapData& movementPenalties, const mapData& watermap) {
    double deltaX = targetX - x;
    double deltaY = targetY - y;
    double delta = sqrt(deltaX * deltaX + deltaY * deltaY);

    if (delta>1e-6) {
        //TODO, reduce speed based on movement penalty
        unsigned char penalty = movementPenalties.getValue(x,y);
        //Linearly interpolate between full speed and quarter speed
        double penaltyFactor = (1.0-penalty/255.0)+0.25*penalty/255.0;
        double speed = myType.getSpeed()*penaltyFactor;

        double vx = speed * deltaX / delta;
        double vy = speed * deltaY / delta;

        x += vx * dt;
        y += vy * dt;

        inWater=watermap.getValue(x,y)>128;
    }
}



void countryball::display(double screenMinX, double screenMinY, double scale, SDL_Renderer* renderer) const {

    myType.display(x,y,inWater,screenMinX,screenMinY,scale,renderer);
}
