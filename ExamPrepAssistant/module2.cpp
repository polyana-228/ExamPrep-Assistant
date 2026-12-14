#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <fstream>
#include <ctime>
#include "module2.h"

// переменные состояния модуля 2
int m2_day_offset = 0;
int m2_timer_sec = 25 * 60;
bool m2_timer_run = false;
int m2_done_sessions = 0;
sf::Clock m2_clock;
sf::String m2_custom_min = L"";
bool m2_min_focus = false;

std::wstring pad2(int v) {
    return (v < 10 ? L"0" : L"") + std::to_wstring(v);
}

// перевод даты формата ДД.ММ.ГГГГ в time_t
bool parseTaskDate(const std::string& str, std::time_t& out_time) {
    size_t pos = str.find("[");
    if (pos != std::string::npos && pos + 11 < str.size() && str[pos + 11] == ']') {
        std::string d_str = str.substr(pos + 1, 10);
        if (d_str[2] == '.' && d_str[5] == '.') {
            std::tm tm_val{};
            tm_val.tm_mday = std::stoi(d_str.substr(0, 2));
            tm_val.tm_mon = std::stoi(d_str.substr(3, 2)) - 1;
            tm_val.tm_year = std::stoi(d_str.substr(6, 4)) - 1900;
            tm_val.tm_hour = 12;
            out_time = std::mktime(&tm_val);
            return out_time != -1;
        }
    }
    return false;
}

// ввод минут с клавиатуры
void handleModule2Event(const std::optional<sf::Event>& event, sf::Vector2f& mouse_pos) {
    if (!event) return;

    sf::RectangleShape min_box({ 460.f, 44.f });
    min_box.setPosition({ 1180.f, 595.f });

    if (const auto* mouse = event->getIf<sf::Event::MouseButtonPressed>(); mouse && mouse->button == sf::Mouse::Button::Left) {
        m2_min_focus = min_box.getGlobalBounds().contains(mouse_pos);
    }

    if (m2_min_focus) {
        if (const auto* text_ev = event->getIf<sf::Event::TextEntered>()) {
            char32_t code = text_ev->unicode;
            if (code == 8 && !m2_custom_min.isEmpty()) m2_custom_min.erase(m2_custom_min.getSize() - 1, 1);
            else if (code >= '0' && code <= '9' && m2_custom_min.getSize() < 3) m2_custom_min += code;
        }
    }
}

std::string runModule2(sf::RenderWindow& window, sf::Font& font, sf::Vector2f& mouse_pos, std::string& button_name, std::string action_name) {
    sf::Color Button_color(90, 142, 196);
    std::string active_btn = "";

    // обновление таймера раз в секунду
    if (m2_timer_run && m2_clock.getElapsedTime().asSeconds() >= 1.f) {
        m2_clock.restart();
        if (m2_timer_sec > 0) {
            m2_timer_sec--;
            if (m2_timer_sec == 0) {
                m2_timer_run = false;
                m2_done_sessions++;
            }
        }
    }

    // чтение задач из общего файла 1-го модуля
    std::vector<std::string> tasks;
    std::ifstream in("tasks.txt");
    if (in.is_open()) {
        std::string line;
        while (std::getline(in, line)) {
            if (!line.empty()) tasks.push_back(line);
        }
        in.close();
    }

    // заголовок
    sf::Text header(font, L"Календарь и таймер", 36);
    header.setStyle(sf::Text::Bold);
    header.setFillColor(sf::Color::Black);
    header.setPosition({ 450.f, 40.f });
    window.draw(header);

    // общая белая подложка
    sf::RectangleShape background({ 1440.f, 900.f });
    background.setFillColor(sf::Color::White);
    background.setPosition({ 440.f, 110.f });
    window.draw(background);

    sf::RectangleShape divider({ 2.f, 840.f });
    divider.setPosition({ 1145.f, 140.f });
    divider.setFillColor(sf::Color(243, 244, 246));
    window.draw(divider);

    // левая часть
    sf::Text left_title(font, L"Анализатор даты и задач", 22);
    left_title.setStyle(sf::Text::Bold);
    left_title.setFillColor(sf::Color::Black);
    left_title.setPosition({ 470.f, 145.f });
    window.draw(left_title);

    std::time_t now_raw = std::time(nullptr);
    std::time_t sel_raw = now_raw + static_cast<std::time_t>(m2_day_offset) * 86400;
    std::tm tm_sel{};
    localtime_s(&tm_sel, &sel_raw);

    int year = tm_sel.tm_year + 1900;
    int month = tm_sel.tm_mon;
    int day = tm_sel.tm_mday;
    int wday = tm_sel.tm_wday;
    int yday = tm_sel.tm_yday + 1;

    std::string sel_date_str = (day < 10 ? "0" : "") + std::to_string(day) + "." +
        (month + 1 < 10 ? "0" : "") + std::to_string(month + 1) + "." +
        std::to_string(year);

    // строка выбранной даты и кнопки переключения дней
    sf::RectangleShape date_box({ 410.f, 44.f });
    date_box.setPosition({ 470.f, 205.f });
    date_box.setFillColor(sf::Color(249, 250, 251));
    date_box.setOutlineThickness(1.f);
    date_box.setOutlineColor(sf::Color(209, 213, 219));
    window.draw(date_box);

    sf::Text date_lbl(font, L"Дата: " + sf::String(sel_date_str), 18);
    date_lbl.setStyle(sf::Text::Bold);
    date_lbl.setFillColor(sf::Color(30, 41, 59));
    date_lbl.setPosition({ 490.f, 215.f });
    window.draw(date_lbl);

    sf::RectangleShape prev_btn({ 105.f, 44.f });
    prev_btn.setPosition({ 895.f, 205.f });
    prev_btn.setFillColor(sf::Color(243, 244, 246));
    window.draw(prev_btn);

    sf::Text prev_txt(font, L"< День", 16);
    prev_txt.setFillColor(sf::Color(55, 65, 81));
    prev_txt.setPosition({ 920.f, 216.f });
    window.draw(prev_txt);

    sf::RectangleShape next_btn({ 105.f, 44.f });
    next_btn.setPosition({ 1010.f, 205.f });
    next_btn.setFillColor(sf::Color(243, 244, 246));
    window.draw(next_btn);

    sf::Text next_txt(font, L"День >", 16);
    next_txt.setFillColor(sf::Color(55, 65, 81));
    next_txt.setPosition({ 1035.f, 216.f });
    window.draw(next_txt);

    if (prev_btn.getGlobalBounds().contains(mouse_pos)) active_btn = "prev_day_m2";
    else if (next_btn.getGlobalBounds().contains(mouse_pos)) active_btn = "next_day_m2";

    if (action_name == "prev_day_m2") m2_day_offset--;
    else if (action_name == "next_day_m2") m2_day_offset++;

    // карточки параметров даты
    sf::String months[12] = { L"Январь", L"Февраль", L"Март", L"Апрель", L"Май", L"Июнь", L"Июль", L"Август", L"Сентябрь", L"Октябрь", L"Ноябрь", L"Декабрь" };
    sf::String weekdays[7] = { L"Воскресенье", L"Понедельник", L"Вторник", L"Среда", L"Четверг", L"Пятница", L"Суббота" };

    sf::String info_titles[2] = { L"День недели и месяц", L"Порядковый номер дня" };
    sf::String info_vals[2] = { weekdays[wday] + L", " + months[month], std::to_wstring(yday) + L"-й день " + std::to_wstring(year) + L" г." };

    for (int i = 0; i < 2; i++) {
        sf::RectangleShape card({ 312.f, 88.f });
        card.setPosition({ 470.f + i * 332.f, 270.f });
        card.setFillColor(sf::Color(249, 250, 251));
        card.setOutlineThickness(1.f);
        card.setOutlineColor(sf::Color(229, 231, 235));
        window.draw(card);

        sf::Text t1(font, info_titles[i], 14);
        t1.setFillColor(sf::Color(107, 114, 128));
        t1.setPosition({ 488.f + i * 332.f, 284.f });
        window.draw(t1);

        sf::Text t2(font, info_vals[i], 18);
        t2.setStyle(sf::Text::Bold);
        t2.setFillColor(sf::Color(30, 41, 59));
        t2.setPosition({ 488.f + i * 332.f, 314.f });
        window.draw(t2);
    }

    // поиск ближайшей невыполненной задачи с датой из tasks.txt
    int min_days_left = 9999;
    std::string nearest_task_name = "";

    for (const auto& t : tasks) {
        if (t.size() >= 3 && t.substr(0, 3) == "[v]") continue;
        // пропускаем первый "[ ] " и ищем "[ДД.ММ.ГГГГ]"
        std::string tail = (t.size() > 4) ? t.substr(4) : t;
        std::time_t t_date = 0;
        if (parseTaskDate(tail, t_date)) {
            int diff = static_cast<int>((t_date - now_raw) / 86400);
            if (diff >= 0 && diff < min_days_left) {
                min_days_left = diff;
                nearest_task_name = (tail.size() > 13) ? tail.substr(13) : tail;
            }
        }
    }

    // плашка обратного отсчета до ближайшего дедлайна из Модуля 1
    sf::RectangleShape dl_card({ 645.f, 115.f });
    dl_card.setPosition({ 470.f, 380.f });
    dl_card.setFillColor(sf::Color(239, 246, 255));
    dl_card.setOutlineThickness(1.f);
    dl_card.setOutlineColor(sf::Color(191, 219, 254));
    window.draw(dl_card);

    if (min_days_left != 9999) {
        sf::Text dl_lbl(font, L"Ближайшая задача: " + sf::String::fromUtf8(nearest_task_name.begin(), nearest_task_name.end()), 15);
        dl_lbl.setFillColor(sf::Color(55, 65, 81));
        dl_lbl.setPosition({ 490.f, 395.f });
        window.draw(dl_lbl);

        sf::String left_str = (min_days_left == 0) ? L"Сегодня!" : (L"Осталось: " + std::to_wstring(min_days_left) + L" дн.");
        sf::Text dl_val(font, left_str, 32);
        dl_val.setStyle(sf::Text::Bold);
        dl_val.setFillColor(Button_color);
        dl_val.setPosition({ 490.f, 430.f });
        window.draw(dl_val);
    }
    else {
        sf::Text dl_lbl(font, L"Активных задач пока нет", 16);
        dl_lbl.setFillColor(sf::Color(107, 114, 128));
        dl_lbl.setPosition({ 490.f, 425.f });
        window.draw(dl_lbl);
    }

    // вывод задач на выбранную в календаре дату
    sf::Text day_tasks_hdr(font, L"Запланировано на " + sf::String(sel_date_str) + L" (из tasks):", 18);
    day_tasks_hdr.setStyle(sf::Text::Bold);
    day_tasks_hdr.setFillColor(sf::Color(30, 41, 59));
    day_tasks_hdr.setPosition({ 470.f, 520.f });
    window.draw(day_tasks_hdr);

    float dy = 565.f;
    int shown = 0;
    for (size_t i = 0; i < tasks.size() && shown < 6; i++) {
        if (tasks[i].find("[" + sel_date_str + "]") == std::string::npos) continue;

        bool done = (tasks[i].size() >= 3 && tasks[i].substr(0, 3) == "[v]");
        std::string clean = tasks[i];
        size_t bracket_end = clean.find("] ", 4);
        if (bracket_end != std::string::npos) clean = clean.substr(bracket_end + 2);

        sf::RectangleShape cb({ 20.f, 20.f });
        cb.setPosition({ 470.f, dy + 4.f });
        cb.setOutlineThickness(2.f);
        cb.setFillColor(done ? Button_color : sf::Color::White);
        cb.setOutlineColor(done ? Button_color : sf::Color(156, 163, 175));
        window.draw(cb);
        sf::Text t_txt(font, sf::String::fromUtf8(clean.begin(), clean.end()), 16);
        t_txt.setPosition({ 502.f, dy + 3.f });
        t_txt.setFillColor(done ? sf::Color(156, 163, 175) : sf::Color::Black);
        if (done) t_txt.setStyle(sf::Text::StrikeThrough);
        window.draw(t_txt);
        // можно отметить задачу выполненной прямо из 2-го модуля
        std::string tog_id = "m2_tog_task_" + std::to_string(i);
        if (cb.getGlobalBounds().contains(mouse_pos)) active_btn = tog_id;
        if (action_name == tog_id) {
            if (done) tasks[i] = "[ ]" + tasks[i].substr(3);
            else tasks[i] = "[v]" + tasks[i].substr(3);
            std::ofstream out("tasks.txt");
            for (const auto& item : tasks) out << item << "\n";
            out.close();
            break;
        }
        dy += 44.f;
        shown++;
    }
    if (shown == 0) {
        sf::Text empty_txt(font, L"На эту дату задач нет. Добавьте их в Модуле 1.", 16);
        empty_txt.setFillColor(sf::Color(156, 163, 175));
        empty_txt.setPosition({ 470.f, 565.f });
        window.draw(empty_txt);
    }
    //правая часть
    sf::Text right_title(font, L"Таймер самостоятельной подготовки", 22);
    right_title.setStyle(sf::Text::Bold);
    right_title.setFillColor(sf::Color::Black);
    right_title.setPosition({ 1180.f, 145.f });
    window.draw(right_title);
    sf::RectangleShape timer_card({ 660.f, 355.f });
    timer_card.setPosition({ 1180.f, 205.f });
    timer_card.setFillColor(sf::Color(249, 250, 251));
    timer_card.setOutlineThickness(1.f);
    timer_card.setOutlineColor(sf::Color(229, 231, 235));
    window.draw(timer_card);
    sf::Text pomo_lbl(font, L"РЕЖИМ ФОКУСИРОВКИ (POMODORO)", 15);
    pomo_lbl.setStyle(sf::Text::Bold);
    pomo_lbl.setFillColor(sf::Color(217, 119, 6));
    pomo_lbl.setPosition({ 1375.f, 228.f });
    window.draw(pomo_lbl);
    std::wstring clock_str = pad2(m2_timer_sec / 60) + L":" + pad2(m2_timer_sec % 60);
    sf::Text clock_txt(font, clock_str, 76);
    clock_txt.setStyle(sf::Text::Bold);
    clock_txt.setFillColor(sf::Color(30, 41, 59));
    clock_txt.setPosition({ 1410.f, 260.f });
    window.draw(clock_txt);
    sf::Text sess_txt(font, L"Завершено интервалов сегодня: " + std::to_wstring(m2_done_sessions), 15);
    sess_txt.setFillColor(sf::Color(107, 114, 128));
    sess_txt.setPosition({ 1395.f, 360.f });
    window.draw(sess_txt);
    // кнопки управления таймером
    sf::RectangleShape start_btn({ 140.f, 46.f });
    start_btn.setPosition({ 1215.f, 410.f });
    start_btn.setFillColor(Button_color);
    window.draw(start_btn);
    sf::Text start_lbl(font, L"Старт", 16);
    start_lbl.setStyle(sf::Text::Bold);
    start_lbl.setFillColor(sf::Color::White);
    start_lbl.setPosition({ 1262.f, 422.f });
    window.draw(start_lbl);
    if (start_btn.getGlobalBounds().contains(mouse_pos)) active_btn = "m2_start";
    if (action_name == "m2_start" && m2_timer_sec > 0) {
        m2_timer_run = true;
        m2_clock.restart();
    }
    sf::String btn_names[4] = { L"Пауза", L"Учеба 25м", L"Отдых 5м", L"Отдых 15м" };
    std::string btn_ids[4] = { "m2_pause", "m2_p25", "m2_p5", "m2_p15" };
    float bx[4] = { 1370.f, 1520.f, 1680.f, 1440.f };
    float by[4] = { 410.f, 410.f, 410.f, 472.f };
    float bw[4] = { 135.f, 145.f, 135.f, 145.f };
    for (int i = 0; i < 4; i++) {
        sf::RectangleShape b({ bw[i], 46.f });
        b.setPosition({ bx[i], by[i] });
        b.setFillColor(sf::Color::White);
        b.setOutlineThickness(1.f);
        b.setOutlineColor(sf::Color(209, 213, 219));
        window.draw(b);
        sf::Text lbl(font, btn_names[i], 15);
        lbl.setFillColor(sf::Color(55, 65, 81));
        lbl.setPosition({ bx[i] + 30.f, by[i] + 12.f });
        window.draw(lbl);
        if (b.getGlobalBounds().contains(mouse_pos)) active_btn = btn_ids[i];
    }
    if (action_name == "m2_pause") m2_timer_run = false;
    else if (action_name == "m2_p25") { m2_timer_run = false; m2_timer_sec = 25 * 60; }
    else if (action_name == "m2_p5") { m2_timer_run = false; m2_timer_sec = 5 * 60; }
    else if (action_name == "m2_p15") { m2_timer_run = false; m2_timer_sec = 15 * 60; }
    // ввод своего интервала
    sf::Text min_hint(font, L"Задать свой интервал (в минутах):", 15);
    min_hint.setFillColor(sf::Color(107, 114, 128));
    min_hint.setPosition({ 1180.f, 565.f });
    window.draw(min_hint);
    sf::RectangleShape min_box({ 460.f, 44.f });
    min_box.setPosition({ 1180.f, 595.f });
    min_box.setFillColor(sf::Color(249, 250, 251));
    min_box.setOutlineThickness(2.f);
    min_box.setOutlineColor(m2_min_focus ? Button_color : sf::Color(209, 213, 219));
    window.draw(min_box);
    sf::Text min_txt(font);
    min_txt.setCharacterSize(16);
    min_txt.setPosition({ 1195.f, 606.f });
    if (m2_custom_min.isEmpty()) {
        min_txt.setString(L"Например: 45");
        min_txt.setFillColor(sf::Color(156, 163, 175));
    }
    else {
        min_txt.setString(m2_custom_min);
        min_txt.setFillColor(sf::Color::Black);
    }
    window.draw(min_txt);
    sf::RectangleShape set_btn({ 185.f, 44.f });
    set_btn.setPosition({ 1655.f, 595.f });
    set_btn.setFillColor(sf::Color(243, 244, 246));
    window.draw(set_btn);
    sf::Text set_lbl(font, L"Установить", 16);
    set_lbl.setFillColor(sf::Color(30, 41, 59));
    set_lbl.setPosition({ 1705.f, 606.f });
    window.draw(set_lbl);
    if (set_btn.getGlobalBounds().contains(mouse_pos)) active_btn = "m2_set_custom";
    if (action_name == "m2_set_custom" && !m2_custom_min.isEmpty()) {
        int m = std::stoi(m2_custom_min.toWideString());
        if (m > 0 && m <= 180) {
            m2_timer_run = false;
            m2_timer_sec = m * 60;
            m2_custom_min.clear();
        }
    }
    // кнопка записи отработанной сессии в задачи Модуля 1
    sf::RectangleShape log_btn({ 660.f, 46.f });
    log_btn.setPosition({ 1180.f, 675.f });
    log_btn.setFillColor(Button_color);
    window.draw(log_btn);
    sf::Text log_lbl(font, L"Записать выполненную сессию подготовки в задачи", 16);
    log_lbl.setFillColor(sf::Color::White);
    log_lbl.setPosition({ 1255.f, 687.f });
    window.draw(log_lbl);
    if (log_btn.getGlobalBounds().contains(mouse_pos)) active_btn = "m2_log_session";
    if (action_name == "m2_log_session") {
        std::ofstream out("tasks.txt", std::ios::app);
        if (out.is_open()) {
            out << "[v] [" << sel_date_str << "] Сессия подготовки по таймеру (" << m2_done_sessions << ")\n";
            out.close();
        }
    }
    return active_btn;
}