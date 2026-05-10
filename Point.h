//
// Created by d0br1n on 5/7/26.
//

#pragma once
#ifndef IMAGE_PROCESSING_POINT_H
#define IMAGE_PROCESSING_POINT_H



class Point {
private:
    int x;
    int y;
public:
    //constructors
    Point();
    Point(int x, int y);
    ~Point();

    //methods
    int get_x() const;
    int get_y() const;
    void set_x(int x);
    void set_y(int y);
};



#endif //IMAGE_PROCESSING_POINT_H
