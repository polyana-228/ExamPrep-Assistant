#include <string>
#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <fstream>
#include <ctime>
#include "module1.h"

// переменные состояния для ввода и напоминаний
sf::String m1_new_task = L"";
bool m1_task_focus = false;

// выбранная дата и состояние всплывающего календаря
bool m1_cal_open = false;
bool m1_date_init = false;
int m1_sel_d = 1, m1_sel_m = 1, m1_sel_y = 2026;
int m1_view_m = 1, m1_view_y = 2026;

std::vector<sf::String> m1_reminders = {
    L"Возьмите зачетную книжку и студенческий билет.",
    L"Подготовьте распечатанный отчет по лабораторной работе."
};
sf::String m1_new_rem = L"";
bool m1_rem_focus = false;

// количество дней в месяце
int getDaysInMonth(int m, int y) {
    if (m == 2) {
        bool leap = (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
        return leap ? 29 : 28;
    }
    if (m == 4 || m == 6 || m == 9 || m == 11) return 30;
    return 31;
}

// день недели первого числа месяца (0 - пн, 6 - вс)
int getFirstWeekday(int m, int y) {
    std::tm t{};
    t.tm_mday = 1;
    t.tm_mon = m - 1;
    t.tm_year = y - 1900;
    t.tm_hour = 12;
    std::mktime(&t);
    return (t.tm_wday == 0) ? 6 : (t.tm_wday - 1);
}

// ввод текста с клавиатуры
void handleModule1Event(const std::optional<sf::Event>& event, sf::Vector2f& mouse_pos) {
    if (!event) return;

    sf::RectangleShape task_input({ 460.f, 42.f });
    task_input.setPosition({ 470.f, 210.f });

    sf::RectangleShape rem_input({ 440.f, 42.f });
    rem_input.setPosition({ 1180.f, 210.f });

    if (const auto* mouse = event->getIf<sf::Event::MouseButtonPressed>(); mouse && mouse->button == sf::Mouse::Button::Left) {
        if (!m1_cal_open) {
            m1_task_focus = task_input.getGlobalBounds().contains(mouse_pos);
            m1_rem_focus = rem_input.getGlobalBounds().contains(mouse_pos);
        }
    }

    if (const auto* text_ev = event->getIf<sf::Event::TextEntered>()) {
        char32_t code = text_ev->unicode;
        if (m1_task_focus) {
            if (code == 8 && !m1_new_task.isEmpty()) m1_new_task.erase(m1_new_task.getSize() - 1, 1);
            else if (code >= 32 && m1_new_task.getSize() < 40) m1_new_task += code;
        }
        else if (m1_rem_focus) {
            if (code == 8 && !m1_new_rem.isEmpty()) m1_new_rem.erase(m1_new_rem.getSize() - 1, 1);
            else if (code >= 32 && m1_new_rem.getSize() < 55) m1_new_rem += code;
        }
    }
}

std::string runModule1(sf::RenderWindow& window, sf::Font& font, sf::Vector2f& mouse_pos, std::string& button_name, std::string action_name) {
    std::vector<std::string> tasks;
    std::ifstream read_tasks_file("tasks.txt");
    if (read_tasks_file.is_open()) {
        std::string task_i;
        while (std::getline(read_tasks_file, task_i)) {
            if (!task_i.empty()) tasks.push_back(task_i);
        }
    }
    read_tasks_file.close();

    // текущая дата системы
    std::time_t now = std::time(nullptr);
    std::tm tm_now{};
    localtime_s(&tm_now, &now);
    int cur_d = tm_now.tm_mday;
    int cur_m = tm_now.tm_mon + 1;
    int cur_y = tm_now.tm_year + 1900;

    if (!m1_date_init) {
        m1_sel_d = cur_d; m1_sel_m = cur_m; m1_sel_y = cur_y;
        m1_view_m = cur_m; m1_view_y = cur_y;
        m1_date_init = true;
    }

    sf::Color Button_color(90, 142, 196);
    std::string active_btn = "";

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

    if (choose_date_button.getGlobalBounds().contains(mouse_pos)) {
        active_btn = "create date for task(module1)";
    }

    if (action_name == "create date for task(module1)") {
        m1_cal_open = !m1_cal_open;
        if (m1_cal_open) {
            m1_view_m = m1_sel_m;
            m1_view_y = m1_sel_y;
        }
    }

    window.draw(header);
    window.draw(background);
    window.draw(choose_date_button);
    window.draw(choose_date);

    // строка выбранной даты
    std::string date_str = (m1_sel_d < 10 ? "0" : "") + std::to_string(m1_sel_d) + "." +
        (m1_sel_m < 10 ? "0" : "") + std::to_string(m1_sel_m) + "." +
        std::to_string(m1_sel_y);

    sf::RectangleShape date_box({ 165.f, 45.f });
    date_box.setPosition({ 615.f, 140.f });
    date_box.setFillColor(sf::Color(243, 244, 246));
    window.draw(date_box);

    sf::Text date_label(font, L"Дата: " + sf::String(date_str), 17);
    date_label.setFillColor(sf::Color(55, 65, 81));
    date_label.setPosition({ 628.f, 151.f });
    window.draw(date_label);

    // разделитель колонок
    sf::RectangleShape divider({ 2.f, 840.f });
    divider.setPosition({ 1145.f, 140.f });
    divider.setFillColor(sf::Color(243, 244, 246));
    window.draw(divider);

    // поле ввода новой задачи
    sf::RectangleShape task_input({ 460.f, 42.f });
    task_input.setPosition({ 470.f, 210.f });
    task_input.setFillColor(sf::Color(249, 250, 251));
    task_input.setOutlineThickness(2.f);
    task_input.setOutlineColor(m1_task_focus ? Button_color : sf::Color(209, 213, 219));
    window.draw(task_input);

    sf::Text task_in_txt(font);
    task_in_txt.setCharacterSize(16);
    task_in_txt.setPosition({ 482.f, 220.f });
    if (m1_new_task.isEmpty()) {
        task_in_txt.setString(L"Введите новую задачу...");
        task_in_txt.setFillColor(sf::Color(156, 163, 175));
    }
    else {
        task_in_txt.setString(m1_new_task);
        task_in_txt.setFillColor(sf::Color::Black);
    }
    window.draw(task_in_txt);

    // кнопка добавить задачу
    sf::RectangleShape add_btn({ 165.f, 42.f });
    add_btn.setPosition({ 945.f, 210.f });
    add_btn.setFillColor(Button_color);
    window.draw(add_btn);

    sf::Text add_lbl(font, L"Добавить", 17);
    add_lbl.setFillColor(sf::Color::White);
    add_lbl.setPosition({ 990.f, 220.f });
    window.draw(add_lbl);

    if (!m1_cal_open && add_btn.getGlobalBounds().contains(mouse_pos)) active_btn = "add_task(module1)";
    if (action_name == "add_task(module1)" && !m1_new_task.isEmpty()) {
        auto utf8 = m1_new_task.toUtf8();
        std::string utf8_str(utf8.begin(), utf8.end());
        tasks.push_back("[ ] [" + date_str + "] " + utf8_str);

        std::ofstream write_file("tasks.txt");
        for (const auto& t : tasks) write_file << t << "\n";
        write_file.close();
        m1_new_task.clear();
    }

    // вывод списка задач
    float ty = 280.f;
    for (size_t i = 0; i < tasks.size() && i < 11; i++) {
        bool done = (tasks[i].size() >= 3 && tasks[i].substr(0, 3) == "[v]");
        std::string clean_str = tasks[i];
        if (clean_str.size() >= 4 && (clean_str.substr(0, 3) == "[ ]" || clean_str.substr(0, 3) == "[v]")) {
            clean_str = clean_str.substr(4);
        }

        sf::RectangleShape check_box({ 22.f, 22.f });
        check_box.setPosition({ 470.f, ty + 6.f });
        check_box.setOutlineThickness(2.f);
        check_box.setFillColor(done ? Button_color : sf::Color::White);
        check_box.setOutlineColor(done ? Button_color : sf::Color(156, 163, 175));
        window.draw(check_box);

        sf::Text task_lbl(font, sf::String::fromUtf8(clean_str.begin(), clean_str.end()), 16);
        task_lbl.setPosition({ 505.f, ty + 6.f });
        task_lbl.setFillColor(done ? sf::Color(156, 163, 175) : sf::Color::Black);
        if (done) task_lbl.setStyle(sf::Text::StrikeThrough);
        window.draw(task_lbl);

        sf::RectangleShape del_btn({ 85.f, 34.f });
        del_btn.setPosition({ 1025.f, ty });
        del_btn.setFillColor(sf::Color(243, 244, 246));
        window.draw(del_btn);

        sf::Text del_lbl(font, L"Удалить", 15);
        del_lbl.setFillColor(sf::Color(107, 114, 128));
        del_lbl.setPosition({ 1038.f, ty + 6.f });
        window.draw(del_lbl);

        std::string tog_act = "toggle_task_" + std::to_string(i);
        std::string del_act = "delete_task_" + std::to_string(i);

        if (!m1_cal_open) {
            if (del_btn.getGlobalBounds().contains(mouse_pos)) active_btn = del_act;
            else if (check_box.getGlobalBounds().contains(mouse_pos)) active_btn = tog_act;
        }

        if (action_name == del_act) {
            tasks.erase(tasks.begin() + i);
            std::ofstream write_file("tasks.txt");
            for (const auto& t : tasks) write_file << t << "\n";
            write_file.close();
            break;
        }
        else if (action_name == tog_act) {
            if (done) tasks[i] = "[ ]" + tasks[i].substr(3);
            else if (tasks[i].size() >= 3 && tasks[i].substr(0, 3) == "[ ]") tasks[i] = "[v]" + tasks[i].substr(3);
            else tasks[i] = "[v] " + tasks[i];

            std::ofstream write_file("tasks.txt");
            for (const auto& t : tasks) write_file << t << "\n";
            write_file.close();
            break;
        }

        sf::RectangleShape line({ 640.f, 1.f });
        line.setPosition({ 470.f, ty + 44.f });
        line.setFillColor(sf::Color(243, 244, 246));
        window.draw(line);

        ty += 56.f;
    }

    // правая часть: контекстные напоминания
    sf::Text rem_title(font, L"Контекстные напоминания", 22);
    rem_title.setStyle(sf::Text::Bold);
    rem_title.setFillColor(sf::Color::Black);
    rem_title.setPosition({ 1180.f, 145.f });
    window.draw(rem_title);

    sf::RectangleShape rem_input({ 440.f, 42.f });
    rem_input.setPosition({ 1180.f, 210.f });
    rem_input.setFillColor(sf::Color(249, 250, 251));
    rem_input.setOutlineThickness(2.f);
    rem_input.setOutlineColor(m1_rem_focus ? Button_color : sf::Color(209, 213, 219));
    window.draw(rem_input);
    sf::Text rem_in_txt(font);
    rem_in_txt.setCharacterSize(16);
    rem_in_txt.setPosition({ 1192.f, 220.f });
    if (m1_new_rem.isEmpty()) {
        rem_in_txt.setString(L"Свое напоминание...");
        rem_in_txt.setFillColor(sf::Color(156, 163, 175));
    }
    else {
        rem_in_txt.setString(m1_new_rem);
        rem_in_txt.setFillColor(sf::Color::Black);
    }
    window.draw(rem_in_txt);
    sf::RectangleShape add_rem_btn({ 205.f, 42.f });
    add_rem_btn.setPosition({ 1635.f, 210.f });
    add_rem_btn.setFillColor(Button_color);
    window.draw(add_rem_btn);
    sf::Text add_rem_lbl(font, L"Создать", 17);
    add_rem_lbl.setFillColor(sf::Color::White);
    add_rem_lbl.setPosition({ 1705.f, 220.f });
    window.draw(add_rem_lbl);
    if (add_rem_btn.getGlobalBounds().contains(mouse_pos)) active_btn = "add_rem(module1)";
    if (action_name == "add_rem(module1)" && !m1_new_rem.isEmpty() && m1_reminders.size() < 6) {
        m1_reminders.push_back(m1_new_rem);
        m1_new_rem.clear();
    }
    // вывод карточек напоминаний
    float ry = 280.f;
    for (size_t i = 0; i < m1_reminders.size(); i++) {
        sf::RectangleShape card({ 660.f, 82.f });
        card.setPosition({ 1180.f, ry });
        card.setFillColor(sf::Color(254, 252, 232));
        card.setOutlineThickness(1.f);
        card.setOutlineColor(sf::Color(253, 224, 71));
        window.draw(card);
        sf::RectangleShape strip({ 5.f, 82.f });
        strip.setPosition({ 1180.f, ry });
        strip.setFillColor(sf::Color(234, 179, 8));
        window.draw(strip);
        sf::Text r_txt(font, m1_reminders[i], 16);
        r_txt.setFillColor(sf::Color(133, 77, 14));
        r_txt.setPosition({ 1205.f, ry + 29.f });
        window.draw(r_txt);
        sf::RectangleShape rem_del({ 75.f, 34.f });
        rem_del.setPosition({ 1750.f, ry + 24.f });
        rem_del.setFillColor(sf::Color::Transparent);
        window.draw(rem_del);
        sf::Text rem_del_lbl(font, L"Убрать", 15);
        rem_del_lbl.setFillColor(sf::Color(161, 98, 7));
        rem_del_lbl.setPosition({ 1758.f, ry + 29.f });
        window.draw(rem_del_lbl);
        std::string del_rem_act = "del_rem_" + std::to_string(i);
        if (rem_del.getGlobalBounds().contains(mouse_pos)) active_btn = del_rem_act;
        if (action_name == del_rem_act) {
            m1_reminders.erase(m1_reminders.begin() + i);
            break;
        }
        ry += 100.f;
    }
    // всплывающий календарик поверх окна (если открыт)
    if (m1_cal_open) {
        sf::RectangleShape cal_bg({ 336.f, 360.f });
        cal_bg.setPosition({ 470.f, 195.f });
        cal_bg.setFillColor(sf::Color::White);
        cal_bg.setOutlineThickness(2.f);
        cal_bg.setOutlineColor(sf::Color(209, 213, 219));
        window.draw(cal_bg);
        // кнопки переключения месяца
        sf::RectangleShape prev_m({ 36.f, 34.f });
        prev_m.setPosition({ 485.f, 208.f });
        prev_m.setFillColor(sf::Color(243, 244, 246));
        window.draw(prev_m);
        sf::Text prev_m_txt(font, L"<", 16);
        prev_m_txt.setFillColor(sf::Color::Black);
        prev_m_txt.setPosition({ 497.f, 214.f });
        window.draw(prev_m_txt);
        sf::RectangleShape next_m({ 36.f, 34.f });
        next_m.setPosition({ 755.f, 208.f });
        next_m.setFillColor(sf::Color(243, 244, 246));
        window.draw(next_m);
        sf::Text next_m_txt(font, L">", 16);
        next_m_txt.setFillColor(sf::Color::Black);
        next_m_txt.setPosition({ 767.f, 214.f });
        window.draw(next_m_txt);
        if (prev_m.getGlobalBounds().contains(mouse_pos)) active_btn = "cal_prev_m";
        if (next_m.getGlobalBounds().contains(mouse_pos)) active_btn = "cal_next_m";
        if (action_name == "cal_prev_m") {
            // не даем листать раньше текущего месяца
            if (m1_view_y > cur_y || (m1_view_y == cur_y && m1_view_m > cur_m)) {
                m1_view_m--;
                if (m1_view_m < 1) { m1_view_m = 12; m1_view_y--; }
            }
        }
        else if (action_name == "cal_next_m") {
            m1_view_m++;
            if (m1_view_m > 12) { m1_view_m = 1; m1_view_y++; }
        }
        sf::String m_names[12] = { L"Январь", L"Февраль", L"Март", L"Апрель", L"Май", L"Июнь", L"Июль", L"Август", L"Сентябрь", L"Октябрь", L"Ноябрь", L"Декабрь" };
        sf::Text cal_hdr(font, m_names[m1_view_m - 1] + L" " + std::to_wstring(m1_view_y), 17);
        cal_hdr.setStyle(sf::Text::Bold);
        cal_hdr.setFillColor(sf::Color(30, 41, 59));
        cal_hdr.setPosition({ 565.f, 214.f });
        window.draw(cal_hdr);
        // дни недели
        sf::String wd[7] = { L"Пн", L"Вт", L"Ср", L"Чт", L"Пт", L"Сб", L"Вс" };
        for (int i = 0; i < 7; i++) {
            sf::Text w_txt(font, wd[i], 14);
            w_txt.setFillColor(sf::Color(107, 114, 128));
            w_txt.setPosition({ 494.f + i * 44.f, 255.f });
            window.draw(w_txt);
        }
        // сетка чисел месяца
        int first_wd = getFirstWeekday(m1_view_m, m1_view_y);
        int days_cnt = getDaysInMonth(m1_view_m, m1_view_y);
        for (int d = 1; d <= days_cnt; d++) {
            int cell = first_wd + d - 1;
            int col = cell % 7;
            int row = cell / 7;
            float cx = 485.f + col * 44.f;
            float cy = 285.f + row * 42.f;
            // проверка, прошла ли дата
            bool is_past = false;
            if (m1_view_y < cur_y) is_past = true;
            else if (m1_view_y == cur_y && m1_view_m < cur_m) is_past = true;
            else if (m1_view_y == cur_y && m1_view_m == cur_m && d < cur_d) is_past = true;
            bool is_selected = (d == m1_sel_d && m1_view_m == m1_sel_m && m1_view_y == m1_sel_y);
            sf::RectangleShape day_cell({ 38.f, 36.f });
            day_cell.setPosition({ cx, cy });
            if (is_selected) day_cell.setFillColor(Button_color);
            else if (is_past) day_cell.setFillColor(sf::Color(249, 250, 251));
            else day_cell.setFillColor(sf::Color(243, 244, 246));
            window.draw(day_cell);
            sf::Text d_txt(font, std::to_wstring(d), 15);
            if (is_selected) d_txt.setFillColor(sf::Color::White);
            else if (is_past) d_txt.setFillColor(sf::Color(209, 213, 219));
            else d_txt.setFillColor(sf::Color(30, 41, 59));
            d_txt.setPosition({ cx + (d < 10 ? 14.f : 10.f), cy + 8.f });
            window.draw(d_txt);
            if (!is_past) {
                std::string pick_id = "cal_pick_" + std::to_string(d);
                if (day_cell.getGlobalBounds().contains(mouse_pos)) active_btn = pick_id;
                if (action_name == pick_id) {
                    m1_sel_d = d;
                    m1_sel_m = m1_view_m;
                    m1_sel_y = m1_view_y;
                    m1_cal_open = false;
                }
            }
        }
    }
    return active_btn;
}