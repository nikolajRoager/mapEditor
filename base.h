//
// Created by nikolaj on 12/14/25.
//

#ifndef MAPEDITOR_BASE_H
#define MAPEDITOR_BASE_H
#include <set>
#include <vector>
#include <SDL2/SDL_render.h>

#include "country.h"
#include "texwrap.h"


class base {
public:
    base(int _owner,double _x, double _y);
    void display(const texwrap& baseTexture, const std::vector<country>& countries,double screenMinX, double screenMinY, double scale, SDL_Renderer* renderer) const;
private:
    ///Who currently controls the base and the province
    int owner;
    ///Who can access 100% of this base and province resources
    std::set<int> cores;
    ///Location
    double x,y;
    ///Monthly income in millions of Euros
    int income;
};


#endif //MAPEDITOR_BASE_H