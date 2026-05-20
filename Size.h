//
// Created by d0br1n on 5/7/26.
//

#pragma once
#ifndef IMAGE_PROCESSING_SIZE_H
#define IMAGE_PROCESSING_SIZE_H



class Size {
private:
    unsigned int width;
    unsigned int height;

public:
    //constructors
    Size();
    Size(unsigned int w, unsigned int h);
    ~Size();

    //operators
    bool operator==(const Size &other) const;
    bool operator>(const Size &other) const;
    bool operator<(const Size &other) const;
    bool operator>=(const Size &other) const;
    bool operator<=(const Size &other) const;

    //methods
    unsigned int get_width() const;
    unsigned int get_height() const;
    void set_width(unsigned int w);
    void set_height(unsigned int h);


};



#endif //IMAGE_PROCESSING_SIZE_H
