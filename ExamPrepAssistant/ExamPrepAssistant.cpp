#include <SFML/Graphics.hpp>
#include "module1.h"
#include "module2.h"
#include "module3.h"
#include "module4.h"

void menu(sf::RenderWindow& window, sf::Font& font, int window_height = 720) {
    window.clear(sf::Color(243, 244, 246));
    sf::RectangleShape aside({ 1920 / 4, 1080 });
    aside.setFillColor(sf::Color::White);
    sf::Text aside_header(font);
    aside_header.setString(L"ExamPrep Assistant");
    aside_header.setCharacterSize(24);
    aside_header.setStyle(sf::Text::Bold);
    aside_header.setFillColor(sf::Color::Black);
    aside_header.setPosition({ 10.f, 10.f });
    sf::Text aside_sub_header(font);
    aside_sub_header.setString(L"Органайзер подготовки к сессии");
    aside_sub_header.setCharacterSize(18);
    aside_sub_header.setFillColor(sf::Color(175, 160, 158));
    aside_sub_header.setPosition({ 10.f, 50.f });
    sf::RectangleShape hover({ 1920 / 4.f, 48.f });
    hover.setFillColor(sf::Color(229, 231, 235));
    hover.setPosition({ 0, 100.f });
    sf::Text module0(font);
    module0.setString(L"Обзор дня");
    module0.setCharacterSize(18);
    module0.setFillColor(sf::Color::Black);
    module0.setStyle(sf::Text::Bold);
    module0.setPosition({ 10.f, 112.f });
    sf::Text module1(font);
    module1.setString(L"Задачи и напоминания");
    module1.setCharacterSize(18);
    module1.setFillColor(sf::Color::Black);
    module1.setPosition({ 10.f, 170.f });
    sf::Text module2(font);
    module2.setString(L"Календарь и таймер");
    module2.setCharacterSize(18);
    module2.setFillColor(sf::Color::Black);
    module2.setPosition({ 10.f, 228.f });
    sf::Text module3(font);
    module3.setString(L"Расписание и группа");
    module3.setCharacterSize(18);
    module3.setFillColor(sf::Color::Black);
    module3.setPosition({ 10.f, 286.f });
    sf::Text module4(font);
    module4.setString(L"Конспекты и конвертер");
    module4.setCharacterSize(18);
    module4.setFillColor(sf::Color::Black);
    module4.setPosition({ 10.f, 344.f });
    sf::Text info(font);
    info.setString(L"Учебный семестр 2026/2027\nГруппа ПИ-8\tЛР №12");
    info.setCharacterSize(12);
    info.setFillColor(sf::Color(100, 100, 100));
    info.setPosition({ 10.f, 1000.f });
    window.draw(aside);
    window.draw(aside_header);
    window.draw(aside_sub_header);
    window.draw(hover);
    window.draw(module0);
    window.draw(module1);
    window.draw(module2);
    window.draw(module3);
    window.draw(module4);
    window.draw(info);
}

int main() {
    char module = 0; //Переменная, где хранится модуль, где мы находимся 0 - меню, остальные по порядку (char выбран для экономии памяти)
    sf::Vector2u window_size = { 1920, 1080 }; //Установка стандартных размеров окна

    sf::RenderWindow window(sf::VideoMode(window_size), L"ExamPrep Assistant"); //Инициализация окна
    sf::Font font("segoeui.ttf"); //Инициализация шрифта

    while (window.isOpen()) //Главный цикл
    {
        while (const std::optional event = window.pollEvent()) //Обработка событий (клики, нажатия на кнопки клавиатуры)
        {
            if (event->is<sf::Event::Closed>()) //Обработка выключения программы
                window.close();
        }
        
        switch (module) {
        case 0:
            menu(window, font);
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
        window.display();//Отображает примененные изменения
    }
}
