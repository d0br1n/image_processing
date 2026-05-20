//
// Created by d0br1n on 5/7/26.
//

#include "Size.h"

Size::Size() {
    this->width = 0;
    this->height = 0;
}

Size::Size(unsigned int w, unsigned int h) {
    this->width = w;
    this->height = h;
}

bool Size::operator==(const Size &other) const {
    return (this->width * this->height == other.width * other.height);
}

bool Size::operator>(const Size &other) const {
    return (this->width * this->height > other.width * other.height);
}

bool Size::operator<(const Size &other) const {
    return (this->width * this->height < other.width * other.height);
}

bool Size::operator>=(const Size &other) const {
    return (this->width * this->height >= other.width * other.height);
}

bool Size::operator<=(const Size &other) const {
    return (this->width * this->height <= other.width * other.height);
}

unsigned int Size::get_width() const {
    return this->width;
}

unsigned int Size::get_height() const {
    return this->height;
}

void Size::set_width(unsigned int w) {
    this->width = w;
}

void Size::set_height(unsigned int h) {
    this->height = h;
}

Size::~Size() = default;
