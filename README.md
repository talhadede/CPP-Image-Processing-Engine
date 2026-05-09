# CPP-Image-Processing-Engine
A custom-built, memory-efficient image processing and steganography library written in C++.

## 📸 Visual Results & Demonstrations

Here are the actual results of the custom spatial domain filters and matrix operations implemented entirely from scratch in C++:

### 1. Gaussian Smoothing Filter
| Original Image | Gaussian Filter Applied |
| :---: | :---: |
| <img src="puppy.png" width="300"/> | <img src="gaussian_filtered_puppy_21_2.000000.png" width="300"/> |

### 2. Mean (Average) Filter
| Original Image | Mean Filter Applied (3x3 Kernel) |
| :---: | :---: |
| <img src="creep.jpg" width="300"/> | <img src="mean_filtered_creep_3x3.jpg" width="300"/> |

### 3. Image Matrix Mathematics (Operator Overloading)
Demonstrating pixel-by-pixel addition and subtraction using custom `GrayscaleImage` operators (`+`, `-`):

| Operation | Result |
| :---: | :---: |
| **Addition** (Flowers + Puppy) | <img src="added_flowers_puppy.png" width="300"/> |
| **Subtraction** (Puppy - Flowers) | <img src="subtracted_puppy_flowers.png" width="300"/> |

*(Note: All manipulations are processed via custom 2D dynamic memory matrices. No external image processing libraries like OpenCV were used.)*
