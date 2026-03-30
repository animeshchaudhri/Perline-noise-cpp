#include <SFML/Graphics.hpp>
#include <SFML/Graphics/Image.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <cmath>
#include <vector>
#include <iostream>

class Unitvector
{
    double x;
    double y;

public:
    Unitvector(double x, double y)
    {
        this->x = x;
        this->y = y;
    }
    void print()
    {
        std::cout << x << " " << y << " ";
    }
    double x_value()
    {
        return this->x;
    }
    double y_value()
    {
        return this->y;
    }
};

double mydirtyhasher(unsigned int seed, int x, int y)
{
    uint32_t n = seed * 374761393U + (uint32_t)x;
    n = n + (uint32_t)y * 805306457;

    n = (n ^ (n >> 13)) * 1274126177U;
    n = n ^ (n >> 16);

    return (double)(n & 0x7FFFFFFF) / 4294967295.0;
}

Unitvector randome_unit_vector(unsigned int seed, int x, int y)
{
    double hash = mydirtyhasher(seed, x, y);
    double angle = hash * 2 * 3.14;

    Unitvector uPtr = Unitvector(cos(angle), sin(angle));

    return uPtr;
}

int main()
{
    const int cellSize = 32;
    const int gradSize = 2000 / cellSize + 1;
    const unsigned int seed = 23224;
    sf::RenderWindow window(sf::VideoMode({2000, 2000}), "SFML works!");

    sf::Image image({2000, 2000}, sf::Color::Blue);

    std::vector<std::vector<Unitvector>> radomevectorMatrix;
    for (unsigned int i = 0; i < gradSize; i++)
    {
        std::vector<Unitvector> temp;
        for (unsigned int j = 0; j < gradSize; j++)
        {
            Unitvector Newvector = randome_unit_vector(676767, i, j);
            temp.push_back(Newvector);
        }
        radomevectorMatrix.push_back(temp);
    }
    for (unsigned int i = 0; i < 2000; i++)
    {
        for (unsigned int j = 0; j < 2000; j++)
        {

            sf::Color color = image.getPixel({j, i});

            int gx = i / cellSize;
            int gy = j / cellSize;

            if (gx >= gradSize - 1)
                gx = gradSize - 2;
            if (gy >= gradSize - 1)
                gy = gradSize - 2;

            double lx = (i % cellSize) / (double)cellSize;
            double ly = (j % cellSize) / (double)cellSize;

            Unitvector g00 = radomevectorMatrix[gx][gy];
            Unitvector g10 = radomevectorMatrix[gx + 1][gy];
            Unitvector g01 = radomevectorMatrix[gx][gy + 1];
            Unitvector g11 = radomevectorMatrix[gx + 1][gy + 1];

            double d00 = g00.x_value() * lx + g00.y_value() * ly;
            double d10 = g10.x_value() * (lx - 1) + g10.y_value() * ly;
            double d01 = g01.x_value() * lx + g01.y_value() * (ly - 1);
            double d11 = g11.x_value() * (lx - 1) + g11.y_value() * (ly - 1);

            double u = lx * lx * lx * (lx * (lx * 6 - 15) + 10);
            ;
            double v = ly * ly * ly * (ly * (ly * 6 - 15) + 10);
            ;

            double top = d00 + u * (d10 - d00);
            double bottom = d01 + u * (d11 - d01);
            double value = top + v * (bottom - top);

            
            int brightness = (int)((value + 1.0) * 127.5);
            brightness = std::max(0, std::min(255, brightness));
            color.r = color.b = color.g = brightness;
            color.a = 255;
            image.setPixel({i, j}, color);
        }
    }
    sf::Texture texture(image, true);

    sf::Sprite sprite(texture);

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        window.clear();
        window.draw(sprite);
        window.display();
    }
}
