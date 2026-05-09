#include "Crypto.h"
#include "GrayscaleImage.h"


// Extract the least significant bits (LSBs) from SecretImage, calculating x, y based on message length
std::vector<int> Crypto::extract_LSBits(SecretImage &secret_image, int message_length) {
    std::vector<int> LSB_array;
    // TODO: Your code goes here.

    // 1. Reconstruct the SecretImage to a GrayscaleImage.
    // 2. Calculate the image dimensions.
    // 3. Determine the total bits required based on message length.
    // 4. Ensure the image has enough pixels; if not, throw an error.
    // 5. Calculate the starting pixel from the message_length knowing that  
    //    the last LSB to extract is in the last pixel of the image.
    // 6. Extract LSBs from the image pixels and return the result.

    GrayscaleImage reconstructedImage = secret_image.reconstruct();

    int width = reconstructedImage.get_width();
    int height = reconstructedImage.get_height();

    int total_bits_needed = message_length * 7;

    if (width * height < total_bits_needed) {
        throw std::runtime_error("The image does not contain enough pixels to hold the message.");
    }

    int start_pixel = (width * height) - total_bits_needed;

    for (int i = 0; i < total_bits_needed; ++i) {
        int pixelIndex = start_pixel + i;
        int y = pixelIndex % width;
        int x = pixelIndex / width;

        int pixelValue = reconstructedImage.get_pixel(y, x);
        int LSB = pixelValue & 1;
        LSB_array.push_back(LSB);
    }
    return LSB_array;
}


// Decrypt message by converting LSB array into ASCII characters
std::string Crypto::decrypt_message(const std::vector<int> &LSB_array) {
    std::string message;
    // TODO: Your code goes here.

    // 1. Verify that the LSB array size is a multiple of 7, else throw an error.
    // 2. Convert each group of 7 bits into an ASCII character.
    // 3. Collect the characters to form the decrypted message.
    // 4. Return the resulting message.
    if (LSB_array.size() % 7 != 0) {
        throw std::runtime_error("The LSB array size is not a multiple of 7, cannot convert to ASCII characters.");
    }

    for (size_t i = 0; i < LSB_array.size(); i += 7) {
        int ascii_value = 0;

        for (int j = 0; j < 7; ++j) {
            ascii_value = (ascii_value << 1) | LSB_array[i + j];
        }

        message.push_back(static_cast<char>(ascii_value));
    }
    return message;
}

// Encrypt message by converting ASCII characters into LSBs
std::vector<int> Crypto::encrypt_message(const std::string &message) {
    std::vector<int> LSB_array;
    // TODO: Your code goes here.

    // 1. Convert each character of the message into a 7-bit binary representation.
    //    You can use std::bitset.
    // 2. Collect the bits into the LSB array.
    // 3. Return the array of bits.
    for (char ch: message) {
        std::bitset<7> bits(static_cast<unsigned long>(ch));

        for (int i = 6; i >= 0; --i) {
            LSB_array.push_back(bits[i]);
        }
    }

    return LSB_array;
}

// Embed LSB array into GrayscaleImage starting from the last bit of the image
SecretImage Crypto::embed_LSBits(GrayscaleImage &image, const std::vector<int> &LSB_array) {
    SecretImage secret_image(nullptr);
    // TODO: Your code goes here.

    // 1. Ensure the image has enough pixels to store the LSB array, else throw an error.
    // 2. Find the starting pixel based on the message length knowing that  
    //    the last LSB to embed should end up in the last pixel of the image.
    // 3. Iterate over the image pixels, embedding LSBs from the array.
    // 4. Return a SecretImage object constructed from the given GrayscaleImage 
    //    with the embedded message.
    int totalPixels = image.get_width() * image.get_height();
    if (LSB_array.size() > totalPixels) {
        throw std::runtime_error("Not enough pixels for message!");
    }

    int startPixelIndex = totalPixels - LSB_array.size();
    int bitIndex = 0;

    for (int y = 0; y < image.get_height(); ++y) {
        for (int x = 0; x < image.get_width(); ++x) {
            int currentPixelIndex = y * image.get_width() + x;
            if (currentPixelIndex >= startPixelIndex && bitIndex < LSB_array.size()) {
                int pixelValue = image.get_pixel(y, x);

                pixelValue = (pixelValue & ~1) | LSB_array[bitIndex];
                image.set_pixel(y, x, pixelValue);
                ++bitIndex;
            }
        }
    }

    return secret_image;
}
