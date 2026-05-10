//
// Created by d0br1n on 5/7/26.
//

#pragma once
#ifndef IMAGE_PROCESSING_IMAGE_H
#define IMAGE_PROCESSING_IMAGE_H
#include <string>
#include "Size.h"
#include "Rectangle.h"
#include "Point.h"


class Image {
public:
    //constructors
    Image();
    Image(unsigned int w, unsigned int h);
    Image(const Image &other);
    ~Image();

    //operators
    Image &operator=(const Image &other);
    Image operator+(const Image &other);
    Image operator-(const Image &other);
    Image operator*(double s);

    //methods
    bool load(std::string filename);
    bool save(std::string filename) const;
    bool getROI(Image &roiImg, Rectangle roiRectangle);
    bool getROI(Image &other, unsigned int x, unsigned int y, unsigned int w, unsigned int h);
    bool isEmpty() const;

    Size size() const;
    unsigned int width() const;
    unsigned int height() const;

    unsigned char &at(unsigned int x, unsigned int y);
    unsigned char &at(Point pt);

    const unsigned char &at(unsigned int x, unsigned int y) const;

    unsigned char *row(int y);

    void release();

    friend std::ostream &operator<<(std::ostream &os, const Image &img);
    friend std::istream &operator>>(std::istream &is, Image &img);
    static Image zeros(unsigned int w, unsigned int h);
    static Image ones(unsigned int w, unsigned int h);

private:
    unsigned char **m_data;
    unsigned int m_width;
    unsigned int m_height;
};



#endif //IMAGE_PROCESSING_IMAGE_H
