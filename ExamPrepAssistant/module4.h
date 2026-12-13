#pragma once
#include <SFML/Graphics.hpp>
#include <optional>

void handleModule4Event(const std::optional<sf::Event>& event, sf::Vector2f& mouse_pos);
void runModule4(sf::RenderWindow& window, sf::Font& font, sf::Vector2f& mouse_pos);
