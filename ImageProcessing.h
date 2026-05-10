//
// Created by d0br1n on 5/10/26.
//

#pragma once
#ifndef IMAGE_PROCESSING_IMAGEPROCESSING_H
#define IMAGE_PROCESSING_IMAGEPROCESSING_H
#include "Image.h"
#include <vector>

typedef float (*ScalingFunction)(float);

inline float meanBlurScale(float sum) {
    return sum * (1.0f / 9.0f);
}
inline float gaussianBlurScale(float sum) {
    return sum * (1.0f / 16.0f);
}
inline float identityScale(float sum) {
    return sum;
}

class ImageProcessing {
public:
    virtual ~ImageProcessing();
    virtual void process(const Image &src, Image &dst) = 0;
};

class BrightnessContrast : public ImageProcessing {
private:
    float alpha; //contrast
    float beta; // brightness

public:
    BrightnessContrast();
    BrightnessContrast(float alpha, float beta);
    void process(const Image &src, Image &dst) override;
};

class GammaCorrection : public ImageProcessing {
private:
    float gamma;

public:
    GammaCorrection(float gamma);
    void process(const Image &src, Image &dst) override;
};

class ImageConvolution : public ImageProcessing {
private:
    std::vector<std::vector<float>> kernel;
    unsigned int kw, kh;
    ScalingFunction scaler;
public:
    ImageConvolution(const std::vector<std::vector<float>> &kernel, ScalingFunction s);
    void process(const Image &src, Image &dst) override;
};






#endif //IMAGE_PROCESSING_IMAGEPROCESSING_H
