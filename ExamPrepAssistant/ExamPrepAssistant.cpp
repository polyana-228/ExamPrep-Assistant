#include <iostream>
#include <string>
#include <SFML/Graphics.hpp>
#include "module1.h"
#include "module2.h"
#include "module3.h"
#include "module4.h"

std::string aside(sf::RenderWindow& window, sf::Font& font, sf::Vector2f& mouse_pos, char module) {
    window.clear(sf::Color(243, 244, 246)); // Заполняем окно цветом

    sf::RectangleShape aside({ 1920 / 4, 1080 }); // Фон aside
    aside.setFillColor(sf::Color::White);

    sf::Text aside_header(font); // Название программы
    aside_header.setString(L"ExamPrep Assistant");
    aside_header.setCharacterSize(24);
    aside_header.setStyle(sf::Text::Bold);
    aside_header.setFillColor(sf::Color::Black);
    aside_header.setPosition({ 10.f, 10.f });

    sf::Text aside_sub_header(font); // Подзаголовок к названию
    aside_sub_header.setString(L"Органайзер подготовки к сессии");
    aside_sub_header.setCharacterSize(18);
    aside_sub_header.setFillColor(sf::Color(175, 160, 158));
    aside_sub_header.setPosition({ 10.f, 50.f });

    sf::RectangleShape hover({ 1920 / 4.f, 48.f }); // Выделяем нужный модуль в aside
    switch(module){
    case 0:
        hover.setPosition({ 0, 100.f });
        break;
    case 1:
        hover.setPosition({ 0, 158.f });
        break;
    case 2:
        hover.setPosition({ 0, 216.f });
        break;
    case 3:
        hover.setPosition({ 0, 274.f });
        break;
    case 4:
        hover.setPosition({ 0, 332.f });
        break;
    }
    hover.setFillColor(sf::Color(229, 231, 235));

    sf::Text module0(font); // Обзор дня
    module0.setString(L"Обзор дня");
    module0.setCharacterSize(18);
    module0.setFillColor(sf::Color::Black);
    module0.setStyle(sf::Text::Bold);
    module0.setPosition({ 10.f, 112.f });
    sf::RectangleShape module0_button({ 1920 / 4.f, 48.f });
    module0_button.setPosition({ 0, 100.f });
    module0_button.setFillColor(sf::Color(245, 245, 245));

    sf::Text module1(font); // Задачи и напоминания
    module1.setString(L"Задачи и напоминания");
    module1.setCharacterSize(18);
    module1.setFillColor(sf::Color::Black);
    module1.setPosition({ 10.f, 170.f });
    sf::RectangleShape module1_button({ 1920 / 4.f, 48.f });
    module1_button.setPosition({ 0, 158.f });
    module1_button.setFillColor(sf::Color(245, 245, 245));

    sf::Text module2(font); // Календарь и таймер
    module2.setString(L"Календарь и таймер");
    module2.setCharacterSize(18);
    module2.setFillColor(sf::Color::Black);
    module2.setPosition({ 10.f, 228.f });
    sf::RectangleShape module2_button({ 1920 / 4.f, 48.f });
    module2_button.setPosition({ 0, 216.f });
    module2_button.setFillColor(sf::Color(245, 245, 245));

    sf::Text module3(font); // Расписание и группа
    module3.setString(L"Расписание и группа");
    module3.setCharacterSize(18);
    module3.setFillColor(sf::Color::Black);
    module3.setPosition({ 10.f, 286.f });
    sf::RectangleShape module3_button({ 1920 / 4.f, 48.f });
    module3_button.setPosition({ 0, 274.f });
    module3_button.setFillColor(sf::Color(245, 245, 245));

    sf::Text module4(font); // Конспекты и конвертер
    module4.setString(L"Конспекты и конвертер");
    module4.setCharacterSize(18);
    module4.setFillColor(sf::Color::Black);
    module4.setPosition({ 10.f, 344.f });
    sf::RectangleShape module4_button({ 1920 / 4.f, 48.f });
    module4_button.setPosition({ 0, 332.f });
    module4_button.setFillColor(sf::Color(245, 245, 245));

    sf::Text info(font); //Инфо
    info.setString(L"Учебный семестр 2026/2027\nГруппа ПИ-8\tЛР №12");
    info.setCharacterSize(12);
    info.setFillColor(sf::Color(100, 100, 100));
    info.setPosition({ 10.f, 1000.f });

    // Здесь рисуются все элементы, порядок важен, т.к. каждый "draw" рисуется на прошлом
    window.draw(aside);
    window.draw(aside_header);
    window.draw(aside_sub_header);
    if (module0_button.getGlobalBounds().contains(mouse_pos)) window.draw(module0_button);
    else if (module1_button.getGlobalBounds().contains(mouse_pos)) window.draw(module1_button);
    else if (module2_button.getGlobalBounds().contains(mouse_pos)) window.draw(module2_button);
    else if (module3_button.getGlobalBounds().contains(mouse_pos)) window.draw(module3_button);
    else if (module4_button.getGlobalBounds().contains(mouse_pos)) window.draw(module4_button);
    window.draw(hover);
    window.draw(module0);
    window.draw(module1);
    window.draw(module2);
    window.draw(module3);
    window.draw(module4);
    window.draw(info);

    //Обработка событий
    if (module0_button.getGlobalBounds().contains(mouse_pos)) return "module0";
    else if (module1_button.getGlobalBounds().contains(mouse_pos)) return "module1";
    else if (module2_button.getGlobalBounds().contains(mouse_pos)) return "module2";
    else if (module3_button.getGlobalBounds().contains(mouse_pos)) return "module3";
    else if (module4_button.getGlobalBounds().contains(mouse_pos)) return "module4";
    else return "";
}

int main() {
    char module = 0; // Переменная, где хранится модуль, где мы находимся 0 - меню, остальные по порядку (char выбран для экономии памяти)
    sf::Vector2u window_size = { 1920, 1080 }; // Установка стандартных размеров окна

    sf::RenderWindow window(sf::VideoMode(window_size), L"ExamPrep Assistant"); // Инициализация окна
    sf::Font font("segoeui.ttf"); // Инициализация шрифта

    std::string button_name = ""; // Мы будем проверять нажата ли n-ная по имени кнопки

    while (window.isOpen()) // Главный цикл
    {
        // Позиция мыши (mapPixelToCoords нужен, если мы будем менять размер окна в ходе выполнения программы)
        sf::Vector2f mouse_pos = window.mapPixelToCoords(sf::Mouse::getPosition(window));

        while (const std::optional event = window.pollEvent()) // Обработка событий (клики, нажатия на кнопки клавиатуры)
        {
            if (event->is<sf::Event::Closed>()) // Обработка выключения программы
                window.close();
            
            if (const auto* mouse = event->getIf<sf::Event::MouseButtonPressed>(); mouse && mouse->button == sf::Mouse::Button::Left) { //Проверяет нажатие ЛКМ
                if (button_name == "module0") module = 0;
                else if (button_name == "module1") module = 1;
                else if (button_name == "module2") module = 2;
                else if (button_name == "module3") module = 3;
                else if (button_name == "module4") module = 4;
            }
        }

        button_name = aside(window, font, mouse_pos, module); // Первым делом рисуем aside т.к. его мы будем использовать для навигации в каждом модуле

        switch (module) {
        case 0:
            menu(window, font); // Рисуем главное меню
            break;
        case 1:
            runModule1();
            break;
        case 2:
            runModule2();
            break;
        case 3:
            runModule3();
            break;
        case 4:
            runModule4();
            break;
        }

        window.display();// Отображает примененные изменения
    }
}
