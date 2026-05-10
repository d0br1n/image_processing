//
// Created by d0br1n on 5/10/26.
//

#include "drawingModule.h"
#include <cmath>

drawingModule::drawingModule(Image &img) : img(img){}

void drawingModule::drawLine(const Point p1, const Point p2, const unsigned char color) {
    int dx = p2.get_x() - p1.get_x();
    int dy = p2.get_y() - p1.get_y();
    unsigned int steps = std::max(std::abs(dx), std::abs(dy));
    float x_inc = dx / static_cast<float>(steps);
    float y_inc = dy / static_cast<float>(steps);
    float x = p1.get_x();
    float y = p1.get_y();
    for (unsigned int i = 0; i <= steps; i++) {
        if (x >= 0 && x < img.width() && y >= 0 && y < img.height()) {
            img.at(static_cast<unsigned int>(std::round(x)), static_cast<unsigned int>(std::round(y))) = color;
        }
        x += x_inc;
        y += y_inc;
    }
}

void drawingModule::drawCircle(const Point center, const unsigned int radius, const unsigned char color) {
    for (int y = center.get_y() - radius; y <= center.get_y() + radius; y++) {
        for (int x = center.get_x() - radius; x <= center.get_x() + radius; x++) {
            if (x >= 0 && x < img.width() && y >= 0 && y < img.height()) {
                double dist = std::sqrt(std::pow(x - center.get_x(), 2) + std::pow(y - center.get_y(), 2));
                if (std::abs(dist - radius) < 0.5) {
                    img.at(static_cast<unsigned int>(x), static_cast<unsigned int>(y)) = color;
                }
            }
        }
    }
}

void drawingModule::drawRectangle(const Point topLeft, const unsigned int width, unsigned int height, const unsigned char color) {
    for (int x = topLeft.get_x(); x < topLeft.get_x() + width; x++) {
        if (x >= 0 && x < img.width()) {
            img.at(static_cast<unsigned int>(x), topLeft.get_y()) = color;
            if (topLeft.get_y() + height - 1 >= 0 && topLeft.get_y() + height - 1 < img.height()) {
                img.at(static_cast<unsigned int>(x), static_cast<unsigned int>(topLeft.get_y() + height - 1)) = color;
            }
        }
    }
    for (int y = topLeft.get_y() + 1; y < topLeft.get_y() + height; y++) {
        if (y >= 0 && y < img.height()) {
            if (topLeft.get_x() >= 0 && topLeft.get_x() < img.width()) {
                img.at(static_cast<unsigned int>(topLeft.get_x()), static_cast<unsigned int>(y)) = color;
            }
            if (topLeft.get_x() + static_cast<int>(width) - 1 >= 0 &&
                topLeft.get_x() + static_cast<int>(width) - 1 < img.width()) {
                img.at(static_cast<unsigned int>(topLeft.get_x() + static_cast<int>(width) - 1),
                       static_cast<unsigned int>(y)) = color;
            }
        }
    }
}

void drawingModule::drawRectangle(const Rectangle rect, const unsigned char color) {
    int x = rect.get_x();
    int y = rect.get_y();
    int w = rect.get_width();
    int h = rect.get_height();
    drawRectangle(Point(x, y), w, h, color);
}
