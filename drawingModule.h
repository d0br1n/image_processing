//
// Created by d0br1n on 5/10/26.
//

#pragma once
#ifndef IMAGE_PROCESSING_DRAWINGMODULE_H
#define IMAGE_PROCESSING_DRAWINGMODULE_H
#include "Image.h"


class drawingModule {
private:
    Image &img;
public:
    drawingModule(Image &img);
    void drawLine(Point p1, Point p2, unsigned char color);
    void drawRectangle(Point topLeft, unsigned int width, unsigned int height, unsigned char color);
    void drawRectangle(Rectangle rect, unsigned char color);
    void drawCircle(Point center, unsigned int radius, unsigned char color);
};



#endif //IMAGE_PROCESSING_DRAWINGMODULE_H
