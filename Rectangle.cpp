//
// Created by d0br1n on 5/7/26.
//

#include "Rectangle.h"

Rectangle::Rectangle() {
    this->x = 0;
    this->y = 0;
    this->w = 0;
    this->h = 0;
}

Rectangle::Rectangle(int x, int y, unsigned int w, unsigned int h) {
    this->x = x;
    this->y = y;
    this->w = w;
    this->h = h;
}

Rectangle::~Rectangle() = default;

Rectangle Rectangle::operator&(const Rectangle &other) {
    Rectangle r;
    if (this->x < other.x) {
        r.x = this->x;
    } else {
        r.x = other.x;
    }
    if (this->y < other.y) {
        r.y = this->y;
    } else {
        r.y = other.y;
    }
    if (this->w < other.w) {
        r.w = this->w;
    }
    if (this->h < other.h) {
        r.h = this->h;
    }
    return r;
}

Rectangle Rectangle::operator|(const Rectangle &other) {
    Rectangle r;
    if (this->x > other.x) {
        r.x = this->x;
    } else {
        r.x = other.x;
    }
    if (this->y > other.y) {
        r.y = this->y;
    } else {
        r.y = other.y;
    }
    if (this->w > other.w) {
        r.w = this->w;
    } else {
        r.w = other.w;
    }
    if (this->h > other.h) {
        r.h = this->h;
    } else {
        r.h = other.h;
    }
    return r;
}

int Rectangle::get_x() const {
    return this->x;
}

int Rectangle::get_y() const {
    return this->y;
}

unsigned int Rectangle::get_width() const {
    return this->w;
}

unsigned int Rectangle::get_height() const {
    return this->h;
}

void Rectangle::set_x(int x) {
    this->x = x;
}

void Rectangle::set_y(int y) {
    this->y = y;
}

void Rectangle::set_width(unsigned int w) {
    this->w = w;
}

void Rectangle::set_height(unsigned int h) {
    this->h = h;
}

Rectangle Rectangle::operator+(const Point &point) {
    this->x += point.get_x();
    this->y += point.get_y();
    return *this;
}

Rectangle Rectangle::operator-(const Point &point) {
    this->x -= point.get_x();
    this->y -= point.get_y();
    return *this;
}
