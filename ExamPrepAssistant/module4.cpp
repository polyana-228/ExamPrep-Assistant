#include <iostream>
#include "module4.h"
#include <string>
#include <fstream>
#include <cmath>

// переменные состояния модуля 4
sf::String note_text = L"";
bool note_active = true;
sf::String note_status = L"готово к работе";

std::string calc_display = "0";
double first_num = 0.0;
char current_op = 0;
bool clear_next = false;

// убираем лишние нули после точки в числе
std::string cleanNumber(double num) {
    std::string str = std::to_string(num);
    while (str.find('.') != std::string::npos && (str.back() == '0' || str.back() == '.')) {
        char last = str.back();
        str.pop_back();
        if (last == '.') break;
    }
    return str;
}

// расчет базовых операций + - * /
void calculateResult() {
    if (calc_display == "Error" || calc_display == "-" || calc_display == ".") {
        calc_display = "Error";
        return;
    }

    double second_num = std::stod(calc_display);
    double result = second_num;

    if (current_op == '+') result = first_num + second_num;
    else if (current_op == '-') result = first_num - second_num;
    else if (current_op == '*') result = first_num * second_num;
    else if (current_op == '/') {
        if (second_num == 0.0) {
            calc_display = "Error";
            current_op = 0;
            return;
        }
        result = first_num / second_num;
    }

    calc_display = cleanNumber(result);
    current_op = 0;
}

// обработка нажатия на кнопку калькулятора
void pressButton(std::string btn) {
    if (calc_display == "Error" && btn != "C") {
        calc_display = "0";
    }

    if (btn == "C") {
        calc_display = "0";
        first_num = 0.0;
        current_op = 0;
        clear_next = false;
    }
    else if (btn == "<-") {
        if (!clear_next && calc_display.size() > 1) calc_display.pop_back();
        else calc_display = "0";
    }
    else if (btn == "0" || btn == "1" || btn == "2" || btn == "3" || btn == "4" ||
        btn == "5" || btn == "6" || btn == "7" || btn == "8" || btn == "9" || btn == ".") {
        if (clear_next) {
            if (btn == ".") calc_display = "0.";
            else calc_display = btn;
            clear_next = false;
        }
        else {
            if (btn == "." && calc_display.find('.') != std::string::npos) return;
            if (calc_display == "0" && btn != ".") calc_display = btn;
            else if (calc_display.size() < 15) calc_display += btn;
        }
    }
    else if (btn == "+" || btn == "-" || btn == "*" || btn == "/") {
        if (current_op != 0 && !clear_next) {
            calculateResult();
        }
        first_num = std::stod(calc_display);
        current_op = btn[0];
        clear_next = true;
    }
    else if (btn == "=") {
        if (current_op != 0) {
            calculateResult();
            clear_next = true;
        }
    }
    else {
        // инженерные функции
        double val = std::stod(calc_display);

        if (btn == "sin") val = std::sin(val);
        else if (btn == "cos") val = std::cos(val);
        else if (btn == "sqrt") {
            if (val < 0) {
                calc_display = "Error";
                return;
            }
            val = std::sqrt(val);
        }
        else if (btn == "x^2") val = val * val;
        else if (btn == "ln") {
            if (val <= 0) {
                calc_display = "Error";
                return;
            }
            val = std::log(val);
        }
        else if (btn == "pi") val = 3.14159265359;

        calc_display = cleanNumber(val);
        clear_next = true;
    }
}

// обработка событий клавиатуры и мыши
void handleModule4Event(const std::optional<sf::Event>& event, sf::Vector2f& mouse_pos) {
    if (!event) return;

    // области кнопок и поля ввода
    sf::RectangleShape note_box({ 660.f, 680.f });
    note_box.setPosition({ 450.f, 190.f });

    sf::RectangleShape btn_save({ 205.f, 48.f });
    btn_save.setPosition({ 450.f, 920.f });

    sf::RectangleShape btn_load({ 235.f, 48.f });
    btn_load.setPosition({ 670.f, 920.f });

    sf::RectangleShape btn_clear({ 145.f, 48.f });
    btn_clear.setPosition({ 920.f, 920.f });

    // проверка нажатия левой кнопки мыши
    if (const auto* mouse = event->getIf<sf::Event::MouseButtonPressed>(); mouse && mouse->button == sf::Mouse::Button::Left) {
        if (note_box.getGlobalBounds().contains(mouse_pos)) note_active = true;
        else note_active = false;

        // кнопка сохранить
        if (btn_save.getGlobalBounds().contains(mouse_pos)) {
            std::ofstream file("note.txt");
            if (file.is_open()) {
                auto utf8 = note_text.toUtf8();
                for (size_t i = 0; i < utf8.size(); i++) {
                    file << static_cast<char>(utf8[i]);
                }
                file.close();
                note_status = L"сохранено ";
            }
            else {
                note_status = L"ошибка сохранения";
            }
        }
        // кнопка открыть
        else if (btn_load.getGlobalBounds().contains(mouse_pos)) {
            std::ifstream file("note.txt");
            if (file.is_open()) {
                std::string content = "";
                std::string line = "";
                while (std::getline(file, line)) {
                    if (!content.empty()) content += "\n";
                    content += line;
                }
                file.close();
                note_text = sf::String::fromUtf8(content.begin(), content.end());
                note_status = L"загружено из note.txt";
            }
            else {
                note_status = L"файл note.txt не найден";
            }
        }
        // кнопка очистить
        else if (btn_clear.getGlobalBounds().contains(mouse_pos)) {
            note_text.clear();
            note_status = L"текст очищен";
        }

        // проверка клика по кнопкам калькулятора
        std::string names[6][4] = {
            { "sin",  "cos",  "sqrt", "C"  },
            { "x^2",  "ln",   "pi",   "<-" },
            { "7",    "8",    "9",    "/"  },
            { "4",    "5",    "6",    "*"  },
            { "1",    "2",    "3",    "-"  },
            { "0",    ".",    "=",    "+"  }
        };

        for (int r = 0; r < 6; r++) {
            for (int c = 0; c < 4; c++) {
                sf::RectangleShape b({ 155.f, 95.f });
                b.setPosition({ 1190.f + c * 168.f, 310.f + r * 108.f });
                if (b.getGlobalBounds().contains(mouse_pos)) {
                    pressButton(names[r][c]);
                }
            }
        }
    }

    // ввод текста в блокнот
    if (note_active) {
        if (const auto* text_ev = event->getIf<sf::Event::TextEntered>()) {
            char32_t code = text_ev->unicode;
            if (code == 8) {
                if (!note_text.isEmpty()) note_text.erase(note_text.getSize() - 1, 1);
            }
            else if (code == 13) {
                note_text += L'\n';
            }
            else if (code >= 32) {
                note_text += code;
            }
        }
    }
}

// отрисовка модуля 4
void runModule4(sf::RenderWindow& window, sf::Font& font, sf::Vector2f& mouse_pos) {
    // заголовок модуля
    sf::Text header(font);
    header.setString(L"конспекты и инженерный калькулятор");
    header.setCharacterSize(36);
    header.setStyle(sf::Text::Bold);
    header.setFillColor(sf::Color::Black);
    header.setPosition({ 440.f, 35.f });
    window.draw(header);

    // левая карточка: заметки
    sf::RectangleShape left_card({ 720.f, 900.f });
    left_card.setFillColor(sf::Color::White);
    left_card.setPosition({ 420.f, 100.f });
    window.draw(left_card);

    sf::Text left_title(font);
    left_title.setString(L"блокнот конспектов");
    left_title.setCharacterSize(22);
    left_title.setStyle(sf::Text::Bold);
    left_title.setFillColor(sf::Color::Black);
    left_title.setPosition({ 450.f, 125.f });
    window.draw(left_title);

    // поле ввода заметок
    sf::RectangleShape note_box({ 660.f, 680.f });
    note_box.setPosition({ 450.f, 190.f });
    note_box.setFillColor(sf::Color(249, 250, 251));
    note_box.setOutlineThickness(2.f);
    if (note_active) note_box.setOutlineColor(sf::Color(37, 99, 235));
    else note_box.setOutlineColor(sf::Color(209, 213, 219));
    window.draw(note_box);

    // текст внутри поля заметок
    sf::Text note_display(font);
    note_display.setCharacterSize(18);
    note_display.setPosition({ 465.f, 205.f });
    if (note_text.isEmpty()) {
        note_display.setString(L"кликните сюда и введите конспект...");
        note_display.setFillColor(sf::Color(156, 163, 175));
    }
    else {
        sf::String shown = note_text;
        if (note_active) shown += L"|";
        note_display.setString(shown);
        note_display.setFillColor(sf::Color::Black);
    }
    window.draw(note_display);

    // счетчик символов и статус
    sf::Text stats(font);
    stats.setString(L"символов: " + std::to_wstring(note_text.getSize()) + L"   |   " + note_status);
    stats.setCharacterSize(15);
    stats.setFillColor(sf::Color(100, 100, 100));
    stats.setPosition({ 450.f, 882.f });
    window.draw(stats);

    // кнопка сохранить
    sf::RectangleShape btn_save({ 205.f, 48.f });
    btn_save.setPosition({ 450.f, 920.f });
    if (btn_save.getGlobalBounds().contains(mouse_pos)) btn_save.setFillColor(sf::Color(29, 78, 216));
    else btn_save.setFillColor(sf::Color(37, 99, 235));
    window.draw(btn_save);

    sf::Text text_save(font);
    text_save.setString(L"сохранить");
    text_save.setCharacterSize(16);
    text_save.setStyle(sf::Text::Bold);
    text_save.setFillColor(sf::Color::White);
    text_save.setPosition({ 485.f, 933.f });
    window.draw(text_save);

    // кнопка открыть
    sf::RectangleShape btn_load({ 235.f, 48.f });
    btn_load.setPosition({ 670.f, 920.f });
    if (btn_load.getGlobalBounds().contains(mouse_pos)) btn_load.setFillColor(sf::Color(229, 231, 235));
    else btn_load.setFillColor(sf::Color(243, 244, 246));
    btn_load.setOutlineThickness(1.f);
    btn_load.setOutlineColor(sf::Color(209, 213, 219));
    window.draw(btn_load);

    sf::Text text_load(font);
    text_load.setString(L"открыть ");
    text_load.setCharacterSize(16);
    text_load.setStyle(sf::Text::Bold);
    text_load.setFillColor(sf::Color(31, 41, 55));
    text_load.setPosition({ 715.f, 933.f });
    window.draw(text_load);

    // кнопка очистить
    sf::RectangleShape btn_clear({ 145.f, 48.f });
    btn_clear.setPosition({ 920.f, 920.f });
    if (btn_clear.getGlobalBounds().contains(mouse_pos)) btn_clear.setFillColor(sf::Color(254, 202, 202));
    else btn_clear.setFillColor(sf::Color(254, 226, 226));
    window.draw(btn_clear);

    sf::Text text_clear(font);
    text_clear.setString(L"очистить");
    text_clear.setCharacterSize(16);
    text_clear.setStyle(sf::Text::Bold);
    text_clear.setFillColor(sf::Color(185, 28, 28));
    text_clear.setPosition({ 952.f, 933.f });
    window.draw(text_clear);

    // правая карточка: инженерный калькулятор
    sf::RectangleShape right_card({ 720.f, 900.f });
    right_card.setFillColor(sf::Color::White);
    right_card.setPosition({ 1160.f, 100.f });
    window.draw(right_card);

    sf::Text right_title(font);
    right_title.setString(L"инженерный калькулятор");
    right_title.setCharacterSize(22);
    right_title.setStyle(sf::Text::Bold);
    right_title.setFillColor(sf::Color::Black);
    right_title.setPosition({ 1190.f, 125.f });
    window.draw(right_title);

    // экран калькулятора
    sf::RectangleShape calc_box({ 659.f, 95.f });
    calc_box.setPosition({ 1190.f, 190.f });
    calc_box.setFillColor(sf::Color(249, 250, 251));
    calc_box.setOutlineThickness(2.f);
    calc_box.setOutlineColor(sf::Color(209, 213, 219));
    window.draw(calc_box);

    sf::Text display_text(font);
    display_text.setString(calc_display);
    display_text.setCharacterSize(36);
    display_text.setStyle(sf::Text::Bold);
    display_text.setFillColor(sf::Color::Black);
    sf::FloatRect disp_bounds = display_text.getLocalBounds();
    display_text.setPosition({ 1825.f - disp_bounds.size.x, 215.f });
    window.draw(display_text);

    // сетка кнопок калькулятора
    std::string names[6][4] = {
        { "sin", "cos", "sqrt", "C" },
        { "x^2", "ln", "pi", "<-" },
        { "7", "8", "9", "/" },
        { "4", "5", "6", "*" },
        { "1", "2", "3", "-" },
        { "0", ".", "=", "+" }
    };

    for (int r = 0; r < 6; r++) {
        for (int c = 0; c < 4; c++) {
            sf::RectangleShape b({ 155.f, 95.f });
            b.setPosition({ 1190.f + c * 168.f, 310.f + r * 108.f });
            bool hovered = b.getGlobalBounds().contains(mouse_pos);

            if (names[r][c] == "=") {
                b.setFillColor(hovered ? sf::Color(29, 78, 216) : sf::Color(37, 99, 235));
            }
            else if (names[r][c] == "C" || names[r][c] == "<-") {
                b.setFillColor(hovered ? sf::Color(254, 202, 202) : sf::Color(254, 226, 226));
            }
            else if (r < 2 || c == 3) {
                b.setFillColor(hovered ? sf::Color(229, 231, 235) : sf::Color(243, 244, 246));
            }
            else {
                b.setFillColor(hovered ? sf::Color(243, 244, 246) : sf::Color::White);
            }

            b.setOutlineThickness(1.f);
            b.setOutlineColor(sf::Color(209, 213, 219));
            window.draw(b);

            sf::Text btn_label(font);
            btn_label.setString(names[r][c]);
            btn_label.setCharacterSize(22);
            btn_label.setStyle(sf::Text::Bold);

            if (names[r][c] == "=") btn_label.setFillColor(sf::Color::White);
            else if (names[r][c] == "C" || names[r][c] == "<-") btn_label.setFillColor(sf::Color(185, 28, 28));
            else btn_label.setFillColor(sf::Color(31, 41, 55));

            sf::FloatRect lbl_bounds = btn_label.getLocalBounds();
            btn_label.setPosition({
                1190.f + c * 168.f + (155.f - lbl_bounds.size.x) / 2.f - lbl_bounds.position.x,
                310.f + r * 108.f + (95.f - lbl_bounds.size.y) / 2.f - lbl_bounds.position.y
                });
            window.draw(btn_label);
        }
    }
}
