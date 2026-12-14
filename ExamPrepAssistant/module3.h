#pragma once
#include <SFML/Graphics.hpp>
#include <optional>

void handleModule3Event(const std::optional<sf::Event>& event, sf::Vector2f& mouse_pos);
void runModule3(sf::RenderWindow& window, sf::Font& font, sf::Vector2f& mouse_pos);
void drawMiniModule3(sf::RenderWindow& window, sf::Font& font);
