//
// Created by d0br1n on 5/7/26.
//

#include "Image.h"

#include <algorithm>
#include <iostream>
#include <ostream>
#include <sstream>
#include <string>
#include <cctype>
#include <fstream>
#include <limits>

Image::Image() {
    this->m_data = nullptr;
    this->m_height = 0;
    this->m_width = 0;
}

Image::Image(unsigned int w, unsigned int h){
    this->m_width = w;
    this->m_height = h;
    if (w == 0 || h == 0) {
        this->m_data = nullptr;
    } else {
        this->m_data = new unsigned char*[h];
        for (int i = 0; i < h; i++) {
            this->m_data[i] = new unsigned char[w];
            std::fill(this->m_data[i], this->m_data[i] + w, 0);
        }
    }
}

Image::Image(const Image &other) {
    if (!other.m_data) {
        this->m_data = nullptr;
        this->m_width = 0;
        this->m_height = 0;
        return;
    }
    this->m_height = other.m_height;
    this->m_width = other.m_width;
    this->m_data = new unsigned char*[this->m_height];
    for (unsigned int i = 0; i < this->m_height; i++) {
        this->m_data[i] = new unsigned char[this->m_width];
        std::copy(other.m_data[i], other.m_data[i] + this->m_width, this->m_data[i]);
    }
}

Image& Image::operator=(const Image &other) {
    if (this == &other) {
        return *this;
    }
    this->release();
    m_height = other.m_height;
    m_width = other.m_width;
    if (!other.m_data) {
        m_data = nullptr;
        return *this;
    }
    this->m_data = new unsigned char*[this->m_height];
    for (int i = 0; i < this->m_height; i++) {
        this->m_data[i] = new unsigned char[this->m_width];
        std::copy(other.m_data[i], other.m_data[i] + this->m_width, this->m_data[i]);
    }
    return *this;
}

void Image::release() {
    if (this->m_data) {
        for (int i = 0; i < this->m_height; i++) {
            delete[] this->m_data[i];
        }
        delete[] this->m_data;
    }
    this->m_data = nullptr;
    this->m_width = 0;
    this->m_height = 0;
}

Image::~Image() {
    this->release();
}

Size Image::size() const {
    return Size(this->m_width, this->m_height);
}

unsigned int Image::width() const {
    return this->m_width;
}

unsigned int Image::height() const {
    return this->m_height;
}

bool Image::isEmpty() const {
    return (this->m_data == nullptr && this->m_height == 0 && this->m_width == 0);
}

std::ostream &operator<<(std::ostream &os, const Image &img) {
    if (!img.m_data || img.m_width == 0 || img.m_height == 0) {
        os.setstate(std::ios::failbit);
        return os;
    }
    os << "P2\n";
    os << img.m_width << " " << img.m_height << "\n";
    os << 255 << "\n";
    for (unsigned int i = 0; i < img.m_height; i++) {
        for (unsigned int j = 0; j < img.m_width; j++) {
            os << static_cast<int>(img.m_data[i][j]);
            if (j + 1 < img.m_width) {
                os << " ";
            }
        }
        os << "\n";
    }
    return os;
}

std::istream &operator>>(std::istream &is, Image &img) {
    auto readNextToken = [&is](std::string &token) -> bool {
        while (is >> token) {
            if (!token.empty() && token[0] == '#') {
                is.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                continue;
            }
            return true;
        }
        return false;
    };

    unsigned int w, h;
    int max_pixel;
    std::string token;

    if (!readNextToken(token)) {
        std::cerr << "Invalid input" << std::endl;
        return is;
    }
    if (token != "P2") {
        std::cerr << "Invalid magic number" << std::endl;
        return is;
    }
    if (!readNextToken(token)) {
        std::cerr << "Invalid input" << std::endl;
        return is;
    }
    w = static_cast<unsigned int>(std::stoul(token));
    if (!readNextToken(token)) {
        std::cerr << "Invalid input" << std::endl;
        return is;
    }
    h = static_cast<unsigned int>(std::stoul(token));
    if (w == 0 || h == 0) {
        std::cerr << "Invalid size" << std::endl;
        return is;
    }
    if (!readNextToken(token)) {
        std::cerr << "Invalid input" << std::endl;
        return is;
    }
    max_pixel = std::stoi(token);
    if (max_pixel <= 0) {
        std::cerr << "Invalid max pixel" << std::endl;
        return is;
    }

    img = Image(w, h);
    for (unsigned int row = 0; row < h; row++) {
        for (unsigned int col = 0; col < w; col++) {
            if (!readNextToken(token)) {
                std::cerr << "Unexpected end of data" << std::endl;
                return is;
            }
            int pixel = std::stoi(token);
            if (pixel < 0) {
                pixel = 0;
            }
            if (pixel > max_pixel) {
                pixel = max_pixel;
            }
            float scaled = static_cast<float>(pixel) * 255.0f / static_cast<float>(max_pixel);
            img.m_data[row][col] = static_cast<unsigned char>(std::clamp(scaled, 0.0f, 255.0f));
        }
    }
    return is;
}

bool Image::load(std::string filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Failed to open file: " << filename << std::endl;
        return false;
    }
    file >> *this;
    return file.good();
}

bool Image::save(std::string filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Failed to open file: " << filename << std::endl;
        return false;
    }
    file << *this;
    return file.good();
}

Image Image::zeros(unsigned int w, unsigned int h) {
    return Image(w, h);
}

Image Image::ones(unsigned int w, unsigned int h) {
    Image img(w, h);
    for (int i = 0; i < h; i++) {
        for (int j = 0; j < w; j++) {
            img.m_data[i][j] = 1;
        }
    }
    return img;
}

unsigned char &Image::at(unsigned int x, unsigned int y) {
    return this->m_data[y][x];
}

const unsigned char &Image::at(unsigned int x, unsigned int y) const {
    return this->m_data[y][x];
}

unsigned char &Image::at(Point pt) {
    return this->m_data[pt.get_y()][pt.get_x()];
}

unsigned char *Image::row(int y) {
    return this->m_data[y];
}

Image Image::operator+(const Image &other) {
    if (this->isEmpty() || other.isEmpty()) {
        return Image();
    }
    if (this->m_width != other.m_width || this->m_height != other.m_height) {
        std::cerr << "Size mismatch" << std::endl;
        throw std::invalid_argument("Size mismatch");
    }
    Image result(this->m_width, this->m_height);
    for (int i = 0; i < this->m_height; i++) {
        for (int j = 0; j < this->m_width; j++) {
            int sum = static_cast<int>(this->m_data[i][j]) + static_cast<int>(other.m_data[i][j]);
            result.m_data[i][j] = static_cast<unsigned char>(std::min(sum, 255));
        }
    }
    return result;
}

Image Image::operator-(const Image &other) {
    if (this->isEmpty() || other.isEmpty()) {
        return Image();
    }
    if (this->m_width != other.m_width || this->m_height != other.m_height) {
        std::cerr << "Size mismatch" << std::endl;
        throw std::invalid_argument("Size mismatch");
    }
    Image result(this->m_width, this->m_height);
    for (int i = 0; i < this->m_height; i++) {
        for (int j = 0; j < this->m_width; j++) {
            int diff = static_cast<int>(this->m_data[i][j]) - static_cast<int>(other.m_data[i][j]);
            result.m_data[i][j] = static_cast<unsigned char>(std::max(diff, 0));
        }
    }
    return result;
}

Image Image::operator*(double s) {
    if (s < 0) {
        std::cerr << "Invalid scale" << std::endl;
        throw std::invalid_argument("Invalid scale");
    }
    if (this->isEmpty()) {
        return Image();
    }
    Image result(this->m_width, this->m_height);
    for (int i = 0; i < this->m_height; i++) {
        for (int j = 0; j < this->m_width; j++) {
            double scaled = static_cast<double>(this->m_data[i][j]) * s;
            scaled = std::min(scaled, 255.0);
            result.m_data[i][j] = static_cast<unsigned char>(scaled);
        }
    }
    return result;
}

bool Image::getROI(Image &roiImg, Rectangle roiRectangle) {
    if (roiRectangle.get_x() < 0 || roiRectangle.get_y() < 0 ||
        roiRectangle.get_x() + roiRectangle.get_width() > this->m_width ||
        roiRectangle.get_y() + roiRectangle.get_height() > this->m_height) {
        std::cerr << "Invalid ROI" << std::endl;
        return false;
    }
    roiImg = Image(roiRectangle.get_width(), roiRectangle.get_height());
    for (int i = 0; i < roiRectangle.get_height(); i++) {
        for (int j = 0; j < roiRectangle.get_width(); j++) {
            roiImg.m_data[i][j] = this->m_data[roiRectangle.get_y() + i][roiRectangle.get_x() + j];
        }
    }
    return true;
}

bool Image::getROI(Image &roiImg, unsigned int x, unsigned int y, unsigned int w, unsigned int h) {
    return getROI(roiImg, Rectangle(x, y, w, h));
}
