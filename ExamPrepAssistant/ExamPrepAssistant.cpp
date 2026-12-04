#include <SFML/Graphics.hpp>
#include "module1.h"
#include "module2.h"
#include "module3.h"
#include "module4.h"

int main() {
    sf::RenderWindow window(sf::VideoMode({ 200, 200 }), "SFML works!");

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }
        window.clear();
        window.display();
    }
}
