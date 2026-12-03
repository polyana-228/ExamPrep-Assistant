#include <iostream>
#include <windows.h>
#include "module1.h"
#include "module2.h"
#include "module3.h"
#include "module4.h"

using namespace std;

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int choice;
    do {
        cout << "\n=== ExamPrep Assistant ===" << endl;
        cout << "1. тайм-менеджмент и контроль задач (Модуль 1)" << endl;
        cout << "2. календарь дедлайнов и таймер (Модуль 2)" << endl;
        cout << "3. навигатор учебного процесса (Модуль 3)" << endl;
        cout << "4. база знаний и вычислитель (Модуль 4)" << endl;
        cout << "0. выход" << endl;
        cout << "Выберите пункт меню: ";
        cin >> choice;

        switch (choice) {
        case 1: runModule1(); break;
        case 2: runModule2(); break;
        case 3: runModule3(); break;
        case 4: runModule4(); break;
        case 0: cout << "выход из программы.\n"; break;
        default: cout << "ошибка\n";
        }
    } while (choice != 0);

    return 0;
}
