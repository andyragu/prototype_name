#include <iostream>
#include <math.h>
#include <SFML/Graphics.hpp>


typedef struct {
    float x, y;
} vector2;

vector2 randomGradient(int ix, int iy) {
    // No precomputed gradients mean this works for any number of grid coordinates
    const unsigned w = 8 * sizeof(unsigned);
    const unsigned s = w / 2;
    unsigned a = ix, b = iy;
    a *= 3284157443;

    b ^= a << s | a >> w - s;
    b *= 1911520717;

    a ^= b << s | b >> w - s;
    a *= 2048419325;
    float random = a * (3.14159265 / ~(~0u >> 1)); // in [0, 2*Pi]

    // Create the vector from the angle
    vector2 v;
    v.x = sin(random);
    v.y = cos(random);

    return v;
}

float dotGridGradient(int ix, int iy, float x, float y) {
    vector2 gradient = randomGradient(ix, iy);

    float dx = x - (float)ix;
    float dy = y - (float)iy;

    return (dx * gradient.x + dy * gradient.y);
}

float interpolate(float a0, float a1, float w) {
    return (a1 - a0) * (3.0 - w * 2.0) * w * w + a0;
}


float perlin(float x, float y) {
    int x0 = (int)x;
    int y0 = (int)y;
    int x1 = x0 + 1;
    int y1 = y0 + 1;                             

    float sx = x - (float)x0;
    float sy = y - (float)y0;

    float n0 = dotGridGradient(x0, y0, x, y);
    float n1 = dotGridGradient(x1, y0, x, y);
    float ix0 = interpolate(n0, n1, sx);

    n0 = dotGridGradient(x0, y1, x, y);
    n1 = dotGridGradient(x1, y1, x, y);
    float ix1 = interpolate(n0, n1, sx);
    
    float value = interpolate(ix0, ix1, sy);

    return value;
}

int main()
{
    const int windowWidth = 1920;
    const int windowHeight = 1080;

    sf::RenderWindow window(sf::VideoMode({ windowWidth, windowHeight }, 32), "Perlin");

    std::uint8_t* pixels = new std::uint8_t[windowWidth * windowHeight * 4];

    const int GRID_SIZE = 400;

    for (int x = 0; x < windowWidth; x++) {

        for (int y = 0; y < windowHeight; y++) {

            int index = (y * windowWidth + x) * 4;

            float val = 0;

            float freq = 1;
            float amp = 1;

            for (int i = 0; i < 12; i++) {

                val += perlin(x * freq / GRID_SIZE, y * freq / GRID_SIZE) * amp;

                freq *= 2;
                amp /= 2;

            }

            val *= 1.2;

            if (val > 1.0f) val = 1.0f; 
            else if (val < -1.0f) val = -1.0f;

            int color = (int)(((val + 1.0f) * 0.5f) * 255);

            pixels[index] = color;
            pixels[index + 1] = color;
            pixels[index + 2] = color;
            pixels[index + 3] = 255;
        }
    }

    sf::Texture texture;

    texture.resize({ windowWidth, windowHeight });
    texture.update(pixels);

    sf::Sprite sprite(texture);

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            };
        }

        window.clear();
        window.draw(sprite);

        window.display();
    }
}