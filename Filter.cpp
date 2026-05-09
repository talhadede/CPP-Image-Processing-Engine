#include "Filter.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <vector>
#include <numeric>
#include <math.h>

// Mean Filter
void Filter::apply_mean_filter(GrayscaleImage &image, int kernelSize) {
    // TODO: Your code goes here.
    // 1. Copy the original image for reference.
    // 2. For each pixel, calculate the mean value of its neighbors using a kernel.
    // 3. Update each pixel with the computed mean.
    GrayscaleImage tempImage(image);
    int offset = kernelSize / 2;
    int count = kernelSize * kernelSize;
    for (int y = 0; y < tempImage.get_height(); y++) {
        for (int x = 0; x < tempImage.get_width(); x++) {
            int sum = 0;

            for (int ky = -offset; ky <= offset; ky++) {
                for (int kx = -offset; kx <= offset; kx++) {
                    if (kx + x >= 0 && ky + y >= 0 && ky + y < image.get_height() && kx + x < image.get_width()) {
                        sum += image.get_pixel(y + ky, x + kx);
                    }
                }
            }
            int meanValue = sum / count;
            tempImage.set_pixel(y, x, meanValue);
        }
    }
    for (int y = 0; y < tempImage.get_height(); y++) {
        for (int x = 0; x < tempImage.get_width(); x++) {
            image.set_pixel(y, x, tempImage.get_pixel(y, x));
        }
    }
}

// Gaussian Smoothing Filter
void Filter::apply_gaussian_smoothing(GrayscaleImage &image, int kernelSize, double sigma) {
    // TODO: Your code goes here.
    // 1. Create a Gaussian kernel based on the given sigma value.
    int halfSize = kernelSize / 2;
    std::vector<std::vector<double> > kernel(kernelSize, std::vector<double>(kernelSize));
    double sum = 0.0;

    for (int y = -halfSize; y <= halfSize; ++y) {
        for (int x = -halfSize; x <= halfSize; ++x) {
            double exponent = -(x * x + y * y) / (2 * sigma * sigma);
            kernel[y + halfSize][x + halfSize] = std::exp(exponent) / (2 * M_PI * sigma * sigma);
            sum += kernel[y + halfSize][x + halfSize];
        }
    }
    // 2. Normalize the kernel to ensure it sums to 1.
    for (int y = 0; y < kernelSize; ++y) {
        for (int x = 0; x < kernelSize; ++x) {
            kernel[y][x] /= sum;
        }
    }
    // 3. For each pixel, compute the weighted sum using the kernel.
    GrayscaleImage tempImage(image);
    for (int y = 0; y < image.get_height(); ++y) {
        for (int x = 0; x < image.get_width(); ++x) {
            double newValue = 0.0;

            for (int ky = -halfSize; ky <= halfSize; ++ky) {
                for (int kx = -halfSize; kx <= halfSize; ++kx) {
                    if (y + ky < 0 || y + ky >= image.get_height() || x + kx < 0 || x + kx >= image.get_width()) {
                        continue;
                    }
                    int pixelValue = image.get_pixel(y + ky, x + kx);
                    newValue += pixelValue * kernel[ky + halfSize][kx + halfSize];
                }
            }

            tempImage.set_pixel(y, x, static_cast<int>(newValue));
        }
    }
    for (int y = 0; y < image.get_height(); ++y) {
        for (int x = 0; x < image.get_width(); ++x) {
            image.set_pixel(y, x, tempImage.get_pixel(y, x));
        }
    }
}

// Unsharp Masking Filter
void Filter::apply_unsharp_mask(GrayscaleImage &image, int kernelSize, double amount) {
    // TODO: Your code goes here.
    // 1. Blur the image using Gaussian smoothing, use the default sigma given in the header.
    GrayscaleImage blurredImage = image;
    double sigma = 1.0;
    apply_gaussian_smoothing(blurredImage, kernelSize, sigma);
    // 2. For each pixel, apply the unsharp mask formula: original + amount * (original - blurred).
    for (int y = 0; y < image.get_height(); ++y) {
        for (int x = 0; x < image.get_width(); ++x) {
            int originalPixel = image.get_pixel(x, y);
            int blurredPixel = blurredImage.get_pixel(x, y);

            int sharpenedPixel = static_cast<int>(originalPixel + amount * (originalPixel - blurredPixel));
            // 3. Clip values to ensure they are within a valid range [0-255]. //
            if (sharpenedPixel > 255) {
                sharpenedPixel = 255;
            }
            if (sharpenedPixel < 0) {
                sharpenedPixel = 0;
            }

            image.set_pixel(x, y, sharpenedPixel);
        }
    }
}
