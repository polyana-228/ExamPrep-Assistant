#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <optional>

void handleModule2Event(const std::optional<sf::Event>& event, sf::Vector2f& mouse_pos);
std::string runModule2(sf::RenderWindow& window, sf::Font& font, sf::Vector2f& mouse_pos, std::string& button_name, std::string action_name);
