//
// Created by d0br1n on 5/7/26.
//

#pragma once
#ifndef IMAGE_PROCESSING_RECTANGLE_H
#define IMAGE_PROCESSING_RECTANGLE_H
#include "Point.h"


class Rectangle {
private:
    int x;
    int y;
    unsigned int w;
    unsigned int h;

public:
    //constructors
    Rectangle();
    Rectangle(int x, int y, unsigned int w, unsigned int h);
    ~Rectangle();

    //operators
    Rectangle operator&(const Rectangle &other);
    Rectangle operator|(const Rectangle &other);
    Rectangle operator+(const Point &point);
    Rectangle operator-(const Point &point);

    //methods
    int get_x() const;
    int get_y() const;
    unsigned int get_width() const;
    unsigned int get_height() const;
    void set_x(int x);
    void set_y(int y);
    void set_width(unsigned int w);
    void set_height(unsigned int h);
};



#endif //IMAGE_PROCESSING_RECTANGLE_H
