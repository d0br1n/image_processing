//
// Created by d0br1n on 5/10/26.
//

#include "ImageProcessing.h"
#include <algorithm>
#include <cmath>
#include <math.h>

BrightnessContrast::BrightnessContrast() {
    this->alpha = 1.0f;
    this->beta = 0.0f;
}

BrightnessContrast::BrightnessContrast(float alpha, float beta) {
    this->alpha = alpha;
    this->beta = beta;
}

void BrightnessContrast::process(const Image &src, Image &dst){
    for (int i = 0; i < src.size().get_height(); i++) {
        for (int j = 0; j < src.size().get_width(); j++) {
            unsigned char srcPixel = src.at(j, i);
            float result = alpha * srcPixel + beta;
            if (result < 0) {
                result = 0;
            }
            if (result > 255) {
                result = 255;
            }
            dst.at(j, i) = static_cast<unsigned char>(result);
        }
    }
}

GammaCorrection::GammaCorrection(float gamma) {
    this->gamma = gamma;
}

void GammaCorrection::process(const Image &src, Image &dst) {
    for (int i = 0; i < src.size().get_height(); i++) {
        for (int j = 0; j < src.size().get_width(); j++) {
            unsigned char srcPixel = src.at(j, i);
            float normalized = srcPixel / 255.0f;
            float corrected = pow(normalized, gamma) * 255.0f;
            corrected = std::clamp(corrected, 0.0f, 255.0f);
            dst.at(j, i) = static_cast<unsigned char>(corrected);
        }
    }
}

ImageConvolution::ImageConvolution(const std::vector<std::vector<float>> &kernel, ScalingFunction s) {
    this->kernel = kernel;
    this->scaler = s;
    this->kh = kernel.size();
    this->kw = kernel[0].size();
}

void ImageConvolution::process(const Image &src, Image &dst) {
    int ker_offset_x = kw/2;
    int ker_offset_y = kh/2;

    for (int i = 0; i < src.size().get_height(); i++) {
        for (int j = 0; j < src.size().get_width(); j++) {
            float sum = 0.0f;
            for (int v = 0; v < kh; v++) {
                for (int u = 0; u < kw; u++) {
                    int srcX = j - u + ker_offset_x;
                    int srcY = i - v + ker_offset_y;
                    if (srcX >= 0 && srcX < src.size().get_width() && srcY >= 0 && srcY < src.size().get_height()) {
                        sum += kernel[v][u] * static_cast<float>(src.at(srcX, srcY));
                    }
                }
            }
            float scaledValue = scaler(sum);

            dst.at(j, i) = static_cast<unsigned char>(std::clamp(scaledValue, 0.0f, 255.0f));
        }
    }
}

ImageProcessing::~ImageProcessing() = default;

