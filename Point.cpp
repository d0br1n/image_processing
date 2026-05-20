//
// Created by d0br1n on 5/7/26.
//

#include "Point.h"

Point::Point() {
    this->x = 0;
    this->y = 0;
}

Point::Point(int x, int y) {
    this->x = x;
    this->y = y;
}

int Point::get_x() const {
    return this->x;
}

int Point::get_y() const {
    return this->y;
}

void Point::set_x(int x) {
    this->x = x;
}

void Point::set_y(int y) {
    this->y = y;
}

Point::~Point() = default;

