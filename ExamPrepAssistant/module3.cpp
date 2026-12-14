#include "module3.h"
#include <vector>
#include <string>

struct Lesson {
    int day;
    sf::String time;
    sf::String type;
    sf::String subject;
    sf::String room;
    bool is_lab;
};

struct Student {
    sf::String name;
    int subgroup;
};

// переменные состояния модуля 3
int selected_day = 0;
int selected_subgroup = 2;

// данные расписания
std::vector<Lesson> schedule_data = {
    // понедельник
    { 0, L"14:40", L"Лекция",       L"Линейная алгебра и ан. геом.", L"200-3а", false },
    { 0, L"16:25", L"ПЗ / Спорт",   L"Физическая культура",          L"Спортзал", false },
    { 0, L"18:00", L"Лаб. работа",  L"Основы алгоритмизации / КЯР",  L"110а-1 / 301-1", true },
    { 0, L"19:35", L"Лаб. работа",  L"Основы программной инженерии", L"206-1 (2 п/г)", true },

    // вторник
    { 1, L"14:40", L"Лекция",       L"Математический анализ",        L"200-3а", false },
    { 1, L"16:25", L"Практ. зан.",  L"АЛОВС (I) / Мат. анализ (II)", L"336-4 / 339-4", false },
    { 1, L"18:00", L"Лекция",       L"Основы алгоритмизации и прогр.", L"200-3а", false },
    { 1, L"19:35", L"Практ. зан.",  L"Белорусский язык",             L"336-4", false },

    // среда
    { 2, L"14:40", L"Практ. зан.",  L"Английский язык",              L"2 общ.", false },
    { 2, L"16:25", L"ПЗ / Спорт",   L"Физическая культура",          L"Спортзал", false },
    { 2, L"18:00", L"Практ. зан.",  L"Линейная алгебра и ан. геом.", L"111-4", false },

    // четверг
    { 3, L"14:40", L"Лекция",       L"Арифм.-лог. основы выч. систем", L"200-3а", false },
    { 3, L"16:25", L"Практ. зан.",  L"Математический анализ",        L"111-4", false },
    { 3, L"18:00", L"Лаб. работа",  L"Основы программной инженерии", L"110а-1 (1 п/г)", true },
    { 3, L"19:35", L"Лаб. работа",  L"Компьютерные языки разметки",  L"324-1 (1 п/г)", true },

    // пятница
    { 4, L"14:40", L"Практ. зан.",  L"Английский язык",              L"215-2 общ.", false },
    { 4, L"16:25", L"Лекция",       L"Математический анализ",        L"200-3а", false },
    { 4, L"18:00", L"Лекция",       L"Компьютерные языки разметки",  L"305-4", false },
    { 4, L"19:35", L"Лаб. работа",  L"Основы алгоритмизации и прогр.", L"204-1 (2 п/г)", true },

    // суббота
    { 5, L"11:25", L"Практ. зан.",  L"Английский язык",              L"221-2 общ.", false },
    { 5, L"13:00", L"Лекция",       L"Основы программной инженерии", L"313-1", false },
};
// список группы
std::vector<Student> group_data = {
    { L"Балгашев Максат Сагитович",    1 },
    { L"Бешанов Даниил Андреевич",   1 },
    { L"Вербило Илья Андреевич",   1 },
    { L"Гречуха Александр Юрьевич",   1 },
    { L"Гриценок Артемий Леонидович",   1 },
    { L"Жеко Руслан Гордеевич",   1 },
    { L"Кан Александр Олегович",   1 },
    { L"Кашкан Дмитрий Денисович",   1 },
    { L"Клевцевич Кирилл Николаевич",   1 },
    { L"Климович Макар Павлович",   1 },
    { L" Кухарев Станислав Сергеевич",   1 },
    { L"Левко Ярослав Кириллович",   1 },
    { L"Лёля Анастасия Михайловна",   1 },
    { L"Каханчик Кирилл Михайлович", 2 },
    { L"Клакевич Михаил Сергеевич",     2 },
    { L"Солоницын Архип Денисович",    1 },
    { L"Матвеев Алексей Викторович",   2 },
    { L"Мороз Дарья Григорьевна",   2 },
     { L"Мпрунга Жереми Катшунга",   2 },
      { L"Орлов Никита Александрович",   2 },
       { L"Пучков Егор Дмитриевич",   2 },
        { L"Пучков Захар Дмитриевич",   2 },
         { L"Пушняков Богдан Артёмович",   2 },
          { L"Садовская Полина Дмитриевна",   2 },
           { L"Сидоров Роман Павлович",   2 },
            { L"Татуйко Михаил Александрович",   2 },
             { L"Храмцов Станислав Сергеевич",   2 },
    { L"Шелепов Тимофей Сергеевич",     2 }
};

// обработка кликов мыши
void handleModule3Event(const std::optional<sf::Event>& event, sf::Vector2f& mouse_pos) {
    if (!event) return;

    if (const auto* mouse = event->getIf<sf::Event::MouseButtonPressed>(); mouse && mouse->button == sf::Mouse::Button::Left) {
        // кнопки дней недели
        for (int i = 0; i < 5; i++) {
            sf::RectangleShape day_btn({ 125.f, 42.f });
            day_btn.setPosition({ 450.f + i * 133.f, 185.f });
            if (day_btn.getGlobalBounds().contains(mouse_pos)) {
                selected_day = i;
            }
        }

        // кнопки выбора подгруппы
        float sub_x[3] = { 1190.f, 1385.f, 1580.f };
        for (int i = 0; i < 3; i++) {
            sf::RectangleShape sub_btn({ 180.f, 42.f });
            sub_btn.setPosition({ sub_x[i], 185.f });
            if (sub_btn.getGlobalBounds().contains(mouse_pos)) {
                selected_subgroup = i;
            }
        }
    }
}

// отрисовка мини-модуля 3 на главном экране (левый нижний блок)
void drawMiniModule3(sf::RenderWindow& window, sf::Font& font) {
    sf::Text m3_title(font);
    m3_title.setString(L"Расписание и группа");
    m3_title.setCharacterSize(22);
    m3_title.setStyle(sf::Text::Bold);
    m3_title.setFillColor(sf::Color(17, 24, 39));
    m3_title.setPosition({ 470.f, 535.f });

    sf::Text m3_desc(font);
    m3_desc.setString(
        L" расписание занятий и экзаменов по дням недели\n"
        L" список группы и очередь на защиту ЛР"
    );
    m3_desc.setCharacterSize(17);
    m3_desc.setLineSpacing(1.5f);
    m3_desc.setFillColor(sf::Color(75, 85, 99));
    m3_desc.setPosition({ 470.f, 590.f });

    sf::RectangleShape m3_badge({ 580.f, 46.f });
    m3_badge.setPosition({ 470.f, 795.f });
    m3_badge.setFillColor(sf::Color(243, 244, 246));

    sf::Text m3_badge_text(font);
    m3_badge_text.setString(L"откройте «Расписание и группа» в меню слева для работы");
    m3_badge_text.setCharacterSize(16);
    m3_badge_text.setFillColor(sf::Color(37, 99, 235));
    m3_badge_text.setPosition({ 488.f, 807.f });

    window.draw(m3_title);
    window.draw(m3_desc);
    window.draw(m3_badge);
    window.draw(m3_badge_text);
}

// отрисовка модуля 3
void runModule3(sf::RenderWindow& window, sf::Font& font, sf::Vector2f& mouse_pos) {
    // заголовок модуля
    sf::Text header(font);
    header.setString(L"Навигатор учебного процесса");
    header.setCharacterSize(36);
    header.setStyle(sf::Text::Bold);
    header.setFillColor(sf::Color(30, 41, 59));
    header.setPosition({ 440.f, 35.f });
    window.draw(header);

    // левая карточка: расписание
    sf::RectangleShape left_card({ 720.f, 900.f });
    left_card.setFillColor(sf::Color::White);
    left_card.setPosition({ 420.f, 100.f });
    window.draw(left_card);

    sf::Text left_title(font);
    left_title.setString(L"Расписание занятий и сессии");
    left_title.setCharacterSize(22);
    left_title.setStyle(sf::Text::Bold);
    left_title.setFillColor(sf::Color(30, 41, 59));
    left_title.setPosition({ 450.f, 125.f });
    window.draw(left_title);

    // кнопки дней недели
    sf::String days[5] = { L"Понедельник", L"Вторник", L"Среда", L"Четверг", L"Пятница" };
    for (int i = 0; i < 5; i++) {
        sf::RectangleShape btn({ 125.f, 42.f });
        btn.setPosition({ 450.f + i * 133.f, 185.f });
        btn.setFillColor(selected_day == i ? sf::Color(37, 99, 235) : sf::Color(243, 244, 246));
        window.draw(btn);

        sf::Text btn_text(font);
        btn_text.setString(days[i]);
        btn_text.setCharacterSize(15);
        btn_text.setFillColor(selected_day == i ? sf::Color::White : sf::Color(55, 65, 81));
        btn_text.setPosition({ 462.f + i * 133.f, 196.f });
        window.draw(btn_text);
    }

    // шапка таблицы расписания
    sf::Text th_time(font, L"Время", 15);
    th_time.setFillColor(sf::Color(107, 114, 128));
    th_time.setPosition({ 450.f, 260.f });
    window.draw(th_time);

    sf::Text th_type(font, L"Тип", 15);
    th_type.setFillColor(sf::Color(107, 114, 128));
    th_type.setPosition({ 540.f, 260.f });
    window.draw(th_type);

    sf::Text th_subj(font, L"Дисциплина", 15);
    th_subj.setFillColor(sf::Color(107, 114, 128));
    th_subj.setPosition({ 710.f, 260.f });
    window.draw(th_subj);

    sf::Text th_room(font, L"Аудитория", 15);
    th_room.setFillColor(sf::Color(107, 114, 128));
    th_room.setPosition({ 1010.f, 260.f });
    window.draw(th_room);

    sf::RectangleShape line1({ 660.f, 1.f });
    line1.setFillColor(sf::Color(229, 231, 235));
    line1.setPosition({ 450.f, 290.f });
    window.draw(line1);

    // вывод пар выбранного дня
    float row_y = 315.f;
    for (const auto& item : schedule_data) {
        if (item.day != selected_day) continue;

        sf::Text t_time(font, item.time, 16);
        t_time.setStyle(sf::Text::Bold);
        t_time.setFillColor(sf::Color(30, 41, 59));
        t_time.setPosition({ 450.f, row_y });
        window.draw(t_time);

        // плашка типа занятия
        sf::RectangleShape badge({ 135.f, 28.f });
        badge.setPosition({ 535.f, row_y - 4.f });
        badge.setFillColor(item.is_lab ? sf::Color(219, 234, 254) : sf::Color(209, 250, 229));
        window.draw(badge);

        sf::Text t_type(font, item.type, 14);
        t_type.setFillColor(item.is_lab ? sf::Color(29, 78, 216) : sf::Color(4, 120, 87));
        t_type.setPosition({ 548.f, row_y });
        window.draw(t_type);

        sf::Text t_subj(font, item.subject, 16);
        t_subj.setFillColor(sf::Color(55, 65, 81));
        t_subj.setPosition({ 710.f, row_y });
        window.draw(t_subj);

        sf::Text t_room(font, item.room, 16);
        t_room.setFillColor(sf::Color(107, 114, 128));
        t_room.setPosition({ 1020.f, row_y });
        window.draw(t_room);

        sf::RectangleShape row_line({ 660.f, 1.f });
        row_line.setFillColor(sf::Color(243, 244, 246));
        row_line.setPosition({ 450.f, row_y + 40.f });
        window.draw(row_line);

        row_y += 65.f;
    }

    // правая карточка: список группы
    sf::RectangleShape right_card({ 720.f, 900.f });
    right_card.setFillColor(sf::Color::White);
    right_card.setPosition({ 1160.f, 100.f });
    window.draw(right_card);

    sf::Text right_title(font);
    right_title.setString(L"Список группы (Очередь на ЛР)");
    right_title.setCharacterSize(22);
    right_title.setStyle(sf::Text::Bold);
    right_title.setFillColor(sf::Color(30, 41, 59));
    right_title.setPosition({ 1190.f, 125.f });
    window.draw(right_title);

    // фильтр подгрупп
    sf::String sub_names[3] = { L"Вся группа (8)", L"1-я подгруппа", L"2-я подгруппа" };
    float sub_x[3] = { 1190.f, 1385.f, 1580.f };

    for (int i = 0; i < 3; i++) {
        sf::RectangleShape btn({ 180.f, 42.f });
        btn.setPosition({ sub_x[i], 185.f });
        btn.setFillColor(selected_subgroup == i ? sf::Color(37, 99, 235) : sf::Color(243, 244, 246));
        window.draw(btn);

        sf::Text btn_text(font);
        btn_text.setString(sub_names[i]);
        btn_text.setCharacterSize(15);
        btn_text.setFillColor(selected_subgroup == i ? sf::Color::White : sf::Color(55, 65, 81));
        btn_text.setPosition({ sub_x[i] + 25.f, 196.f });
        window.draw(btn_text);
    }

    // шапка таблицы очереди
    sf::Text th_num(font, L"№ в очереди", 15);
    th_num.setFillColor(sf::Color(107, 114, 128));
    th_num.setPosition({ 1190.f, 260.f });
    window.draw(th_num);

    sf::Text th_fio(font, L"ФИО студента", 15);
    th_fio.setFillColor(sf::Color(107, 114, 128));
    th_fio.setPosition({ 1340.f, 260.f });
    window.draw(th_fio);

    sf::Text th_sub(font, L"Подгруппа", 15);
    th_sub.setFillColor(sf::Color(107, 114, 128));
    th_sub.setPosition({ 1720.f, 260.f });
    window.draw(th_sub);

    sf::RectangleShape line2({ 660.f, 1.f });
    line2.setFillColor(sf::Color(229, 231, 235));
    line2.setPosition({ 1190.f, 290.f });
    window.draw(line2);

    // вывод списка студентов
       // считаем, сколько человек сейчас нужно вывести
    int visible_count = 0;
    for (const auto& st : group_data) {
        if (selected_subgroup == 0 || st.subgroup == selected_subgroup) {
            visible_count++;
        }
    }

    // подбираем высоту строки и шрифт, чтобы все влезли в карточку (высота области ~660px)
    float row_step = 65.f;
    unsigned int font_size = 16;
    if (visible_count > 10) {
        row_step = 660.f / visible_count;
        if (row_step < 26.f) font_size = 13;
        else if (row_step < 36.f) font_size = 14;
    }

    // вывод списка студентов
    float stud_y = 310.f;
    int queue_index = 1;

    for (const auto& st : group_data) {
        if (selected_subgroup != 0 && st.subgroup != selected_subgroup) continue;

        sf::Text t_num(font, std::to_wstring(queue_index), font_size);
        t_num.setFillColor(sf::Color(107, 114, 128));
        t_num.setPosition({ 1220.f, stud_y });
        window.draw(t_num);

        sf::Text t_fio(font, st.name, font_size);
        t_fio.setFillColor(sf::Color(30, 41, 59));
        t_fio.setPosition({ 1340.f, stud_y });
        window.draw(t_fio);

        sf::String sub_str = (st.subgroup == 1) ? L"1-я подгруппа" : L"2-я подгруппа";
        sf::Text t_sub(font, sub_str, font_size);
        t_sub.setFillColor(sf::Color(107, 114, 128));
        t_sub.setPosition({ 1720.f, stud_y });
        window.draw(t_sub);

        sf::RectangleShape row_line({ 660.f, 1.f });
        row_line.setFillColor(sf::Color(243, 244, 246));
        row_line.setPosition({ 1190.f, stud_y + row_step * 0.72f });
        window.draw(row_line);

        stud_y += row_step;
        queue_index++;
    }
}