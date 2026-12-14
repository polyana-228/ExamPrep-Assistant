#include <iostream>
#include <string>
#include <SFML/Graphics.hpp>
#include "module1.h"
#include "module2.h"
#include "module3.h"
#include "module4.h"

std::string aside(sf::RenderWindow& window, sf::Font& font, sf::Vector2f& mouse_pos, char module) {
    window.clear(sf::Color(243, 244, 246)); // Заполняем окно цветом
    sf::Color hover_color(245, 245, 245);
    
    // Aside
    sf::RectangleShape aside({ 384, 1080 });
    aside.setFillColor(sf::Color::White);

    // Задачи и напоминания
    sf::Text aside_header(font);
    aside_header.setString(L"ExamPrep Assistant");
    aside_header.setCharacterSize(24);
    aside_header.setStyle(sf::Text::Bold);
    aside_header.setFillColor(sf::Color::Black);
    aside_header.setPosition({ 10.f, 10.f });

    // Задачи и напоминания
    sf::Text aside_sub_header(font);
    aside_sub_header.setString(L"Органайзер подготовки к сессии");
    aside_sub_header.setCharacterSize(18);
    aside_sub_header.setFillColor(sf::Color(175, 160, 158));
    aside_sub_header.setPosition({ 10.f, 50.f });

    // Задачи и напоминания
    sf::RectangleShape hover({ 384, 48.f });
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

    // Задачи и напоминания
    sf::Text module0(font);
    module0.setString(L"Обзор модулей");
    module0.setCharacterSize(18);
    module0.setFillColor(sf::Color::Black);
    if(module == 0) module0.setStyle(sf::Text::Bold);
    module0.setPosition({ 10.f, 112.f });
    sf::RectangleShape module0_button({ 384, 48.f });
    module0_button.setPosition({ 0, 100.f });
    module0_button.setFillColor(hover_color);

    // Задачи и напоминания
    sf::Text module1(font);
    module1.setString(L"Задачи и напоминания");
    module1.setCharacterSize(18);
    module1.setFillColor(sf::Color::Black);
    if (module == 1) module1.setStyle(sf::Text::Bold);
    module1.setPosition({ 10.f, 170.f });
    sf::RectangleShape module1_button({ 384, 48.f });
    module1_button.setPosition({ 0, 158.f });
    module1_button.setFillColor(hover_color);

    // Календарь и таймер
    sf::Text module2(font);
    module2.setString(L"Календарь и таймер");
    module2.setCharacterSize(18);
    module2.setFillColor(sf::Color::Black);
    if (module == 2) module2.setStyle(sf::Text::Bold);
    module2.setPosition({ 10.f, 228.f });
    sf::RectangleShape module2_button({ 384, 48.f });
    module2_button.setPosition({ 0, 216.f });
    module2_button.setFillColor(hover_color);

    // Расписание и группа
    sf::Text module3(font);
    module3.setString(L"Расписание и группа");
    module3.setCharacterSize(18);
    module3.setFillColor(sf::Color::Black);
    if (module == 3) module3.setStyle(sf::Text::Bold);
    module3.setPosition({ 10.f, 286.f });
    sf::RectangleShape module3_button({ 384, 48.f });
    module3_button.setPosition({ 0, 274.f });
    module3_button.setFillColor(hover_color);

    // Конспекты и конвертер
    sf::Text module4(font);
    module4.setString(L"Конспекты и конвертер");
    module4.setCharacterSize(18);
    module4.setFillColor(sf::Color::Black);
    if (module == 4) module4.setStyle(sf::Text::Bold);
    module4.setPosition({ 10.f, 344.f });
    sf::RectangleShape module4_button({ 384, 48.f });
    module4_button.setPosition({ 0, 332.f });
    module4_button.setFillColor(hover_color);
    
    //Инфо
    sf::Text info(font);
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

    // Обработка событий
    if (module0_button.getGlobalBounds().contains(mouse_pos)) return "module0";
    else if (module1_button.getGlobalBounds().contains(mouse_pos)) return "module1";
    else if (module2_button.getGlobalBounds().contains(mouse_pos)) return "module2";
    else if (module3_button.getGlobalBounds().contains(mouse_pos)) return "module3";
    else if (module4_button.getGlobalBounds().contains(mouse_pos)) return "module4";
    else return "";
}

void menu(sf::RenderWindow& window, sf::Font& font, sf::Vector2f& mouse_pos) {
    // Заголовок
    sf::Text header(font);
    header.setString(L"Обзор дня");
    header.setCharacterSize(36);
    header.setStyle(sf::Text::Bold);
    header.setFillColor(sf::Color::Black);
    header.setPosition({ 450, 40 });

    // Фон 1 мини-модуля
    sf::RectangleShape mini_module1({ 640, 360 });
    mini_module1.setFillColor(sf::Color::White);
    mini_module1.setPosition({ 440, 110 });

    // Фон 2 мини-модуля
    sf::RectangleShape mini_module2({ 640, 360 });
    mini_module2.setFillColor(sf::Color::White);
    mini_module2.setPosition({ 1120, 110 });

    // Фон 3 мини-модуля
    sf::RectangleShape mini_module3({ 640, 360 }); 
    mini_module3.setFillColor(sf::Color::White);
    mini_module3.setPosition({ 440, 510 });


    // Фон 4 мини-модуля
    sf::RectangleShape mini_module4({ 640, 360 });
    mini_module4.setFillColor(sf::Color::White);
    mini_module4.setPosition({ 1120, 510 });

    window.draw(header);
    window.draw(mini_module1);
    window.draw(mini_module2);
    window.draw(mini_module3);
    window.draw(mini_module4);
    // содержимое 1 мини-модуля (левый верхний блок)
    sf::Text m1_title(font);
    m1_title.setString(L"Задачи и напоминания");
    m1_title.setCharacterSize(22);
    m1_title.setStyle(sf::Text::Bold);
    m1_title.setFillColor(sf::Color(17, 24, 39));
    m1_title.setPosition({ 470.f, 135.f });

    sf::Text m1_desc(font);
    m1_desc.setString(
        L" План подготовки к сессии и выбор даты задач\n"
        L" Контекстные напоминания перед экзаменом"
    );
    m1_desc.setCharacterSize(17);
    m1_desc.setLineSpacing(1.5f);
    m1_desc.setFillColor(sf::Color(75, 85, 99));
    m1_desc.setPosition({ 470.f, 190.f });

    sf::RectangleShape m1_badge({ 580.f, 46.f });
    m1_badge.setPosition({ 470.f, 395.f });
    m1_badge.setFillColor(sf::Color(243, 244, 246));

    sf::Text m1_badge_text(font);
    m1_badge_text.setString(L"Откройте «Задачи и напоминания» в меню слева для работы");
    m1_badge_text.setCharacterSize(16);
    m1_badge_text.setFillColor(sf::Color(37, 99, 235));
    m1_badge_text.setPosition({ 488.f, 407.f });

    window.draw(m1_title);
    window.draw(m1_desc);
    window.draw(m1_badge);
    window.draw(m1_badge_text);
    // содержимое 2 мини-модуля (правый верхний блок)
    sf::Text m2_title(font);
    m2_title.setString(L"Календарь и таймер");
    m2_title.setCharacterSize(22);
    m2_title.setStyle(sf::Text::Bold);
    m2_title.setFillColor(sf::Color(17, 24, 39));
    m2_title.setPosition({ 1150.f, 135.f });

    sf::Text m2_desc(font);
    m2_desc.setString(
        L" Анализатор даты и задачи из Модуля 1 на выбранный день\n"
        L" Таймер фокусировки (Pomodoro)"
    );
    m2_desc.setCharacterSize(17);
    m2_desc.setLineSpacing(1.5f);
    m2_desc.setFillColor(sf::Color(75, 85, 99));
    m2_desc.setPosition({ 1150.f, 190.f });

    sf::RectangleShape m2_badge({ 580.f, 46.f });
    m2_badge.setPosition({ 1150.f, 395.f });
    m2_badge.setFillColor(sf::Color(243, 244, 246));

    sf::Text m2_badge_text(font);
    m2_badge_text.setString(L"Откройте «Календарь и таймер» в меню слева для работы");
    m2_badge_text.setCharacterSize(16);
    m2_badge_text.setFillColor(sf::Color(37, 99, 235));
    m2_badge_text.setPosition({ 1168.f, 407.f });

    window.draw(m2_title);
    window.draw(m2_desc);
    window.draw(m2_badge);
    window.draw(m2_badge_text);


    // содержимое 3 мини-модуля (левый нижний блок)
    sf::Text m3_title(font);
    m3_title.setString(L"Расписание и группа");
    m3_title.setCharacterSize(22);
    m3_title.setStyle(sf::Text::Bold);
    m3_title.setFillColor(sf::Color(17, 24, 39));
    m3_title.setPosition({ 470.f, 535.f });

    sf::Text m3_desc(font);
    m3_desc.setString(
        L" Расписание занятий и экзаменов по дням недели\n"
        L" Список группы и очередь на защиту ЛР"
    );
    m3_desc.setCharacterSize(17);
    m3_desc.setLineSpacing(1.5f);
    m3_desc.setFillColor(sf::Color(75, 85, 99));
    m3_desc.setPosition({ 470.f, 590.f });

    sf::RectangleShape m3_badge({ 580.f, 46.f });
    m3_badge.setPosition({ 470.f, 795.f });
    m3_badge.setFillColor(sf::Color(243, 244, 246));

    sf::Text m3_badge_text(font);
    m3_badge_text.setString(L"Откройте «Расписание и группа» в меню слева для работы");
    m3_badge_text.setCharacterSize(16);
    m3_badge_text.setFillColor(sf::Color(37, 99, 235));
    m3_badge_text.setPosition({ 488.f, 807.f });

    window.draw(m3_title);
    window.draw(m3_desc);
    window.draw(m3_badge);
    window.draw(m3_badge_text);

    //содержимое 4 мини-модуля (правый нижний блок)
    sf::Text m4_title(font);
    m4_title.setString(L"Конспекты и калькулятор ");
    m4_title.setCharacterSize(22);
    m4_title.setStyle(sf::Text::Bold);
    m4_title.setFillColor(sf::Color(17, 24, 39));
    m4_title.setPosition({ 1150.f, 535.f });

    sf::Text m4_desc(font);
    m4_desc.setString(
        L" Блокнот для записи экзаменационных билетов и формул\n"
        L" Инженерный калькулятор"
    );
    m4_desc.setCharacterSize(17);
    m4_desc.setLineSpacing(1.5f);
    m4_desc.setFillColor(sf::Color(75, 85, 99));
    m4_desc.setPosition({ 1150.f, 590.f });

    // Плашка-подсказка снизу карточки
    sf::RectangleShape m4_badge({ 580.f, 46.f });
    m4_badge.setPosition({ 1150.f, 795.f });
    m4_badge.setFillColor(sf::Color(243, 244, 246));

    sf::Text m4_badge_text(font);
    m4_badge_text.setString(L"Откройте «Конспекты и конвертер» в меню слева для работы");
    m4_badge_text.setCharacterSize(16);
    m4_badge_text.setFillColor(sf::Color(37, 99, 235));
    m4_badge_text.setPosition({ 1168.f, 807.f });

    window.draw(m4_title);
    window.draw(m4_desc);
    window.draw(m4_badge);
    window.draw(m4_badge_text);

}

int main() {
    char module = 0; // Переменная, где хранится модуль, где мы находимся 0 - меню, остальные по порядку (char выбран для экономии памяти)
    sf::Vector2u window_size = { 1920, 1080 }; // Установка стандартных размеров окна

    sf::RenderWindow window(sf::VideoMode(window_size), L"ExamPrep Assistant"); // Инициализация окна
    sf::Font font("segoeui.ttf"); // Инициализация шрифта

    std::string button_name = ""; // Мы будем проверять нажата ли n-ная по имени кнопки
    std::string action_name = ""; // Будем передавать в функции что делать

    while (window.isOpen()) // Главный цикл
    {
        // Позиция мыши (mapPixelToCoords нужен, если мы будем менять размер окна в ходе выполнения программы)
        sf::Vector2f mouse_pos = window.mapPixelToCoords(sf::Mouse::getPosition(window));
        action_name = ""; // сбрасываем действие перед проверкой событий

        while (const std::optional event = window.pollEvent()) // Обработка событий (клики, нажатия на кнопки клавиатуры)
        {
            if (event->is<sf::Event::Closed>()) // Обработка выключения программы
                window.close();

            if (const auto* mouse = event->getIf<sf::Event::MouseButtonPressed>(); mouse && mouse->button == sf::Mouse::Button::Left) { // Проверяем нажатие ЛКМ
                action_name = button_name; // передаем имя нажатой кнопки в модули

                if (button_name == "module0") module = 0;
                else if (button_name == "module1") module = 1;
                else if (button_name == "module2") module = 2;
                else if (button_name == "module3") module = 3;
                else if (button_name == "module4") module = 4;
            }
            if (module == 1) handleModule1Event(event, mouse_pos);
            if (module == 2) handleModule2Event(event, mouse_pos);
            if (module == 3) handleModule3Event(event, mouse_pos);
            if (module == 4) handleModule4Event(event, mouse_pos);
        }

        button_name = aside(window, font, mouse_pos, module); // Первым делом рисуем aside т.к. его мы будем использовать для навигации в каждом модуле

        std::string mod_btn = "";
        switch (module) {
        case 0:
            menu(window, font, mouse_pos); // Рисуем главное меню
            break;
        case 1:
            mod_btn = runModule1(window, font, mouse_pos, button_name, action_name);
            if (!mod_btn.empty()) button_name = mod_btn;
            break;
        case 2:
            mod_btn = runModule2(window, font, mouse_pos, button_name, action_name);
            if (!mod_btn.empty()) button_name = mod_btn;
            break;
        case 3:
            runModule3(window, font, mouse_pos);
            break;
        case 4:
            runModule4(window, font, mouse_pos);
            break;
        }

        window.display(); // Отображает примененные изменения
    }
}