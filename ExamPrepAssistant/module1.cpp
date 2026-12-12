#include <string>
#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <fstream>
#include <ctime>
#include "module1.h"

std::string runModule1(sf::RenderWindow& window, sf::Font& font, sf::Vector2f& mouse_pos, std::string& button_name, std::string action_name) {
    std::vector<std::string> tasks;
    std::ifstream read_tasks_file("tasks.txt");
    if (read_tasks_file.is_open()) {
        std::string task_i;
        while (std::getline(read_tasks_file, task_i)) {
            tasks.push_back(task_i);
        }
    }
    read_tasks_file.close();

    sf::Color Button_color(90, 142, 196);
    
    sf::Text header(font);
    header.setString(L"Задачи и напоминания");
    header.setCharacterSize(36);
    header.setStyle(sf::Text::Bold);
    header.setFillColor(sf::Color::Black);
    header.setPosition({ 450, 40 });

    sf::RectangleShape background({ 1440, 900 });
    background.setFillColor(sf::Color::White);
    background.setPosition({ 440, 110 });

    sf::Text choose_date(font);
    choose_date.setString(L"Выбрать дату");
    choose_date.setCharacterSize(18);
    choose_date.setFillColor(sf::Color::White);
    choose_date.setPosition({ 480, 150 });
    sf::RectangleShape choose_date_button({ 130, 45 });
    choose_date_button.setFillColor(Button_color);
    choose_date_button.setPosition({ 470, 140 });

    if (action_name == "create date for task(module1)") {

    }

    window.draw(header);
    window.draw(background);
    window.draw(choose_date_button);
    window.draw(choose_date);
    return button_name;
}
