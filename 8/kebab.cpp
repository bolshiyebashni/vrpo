#include <iostream>
#include <windows.h>
#include "schedule.h"

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    std::vector<Lesson> schedule = getDefaultSchedule();
    int choice = -1;

    while (choice != 0) {
        std::cout << "\n--- МЕНЮ: РАСПИСАНИЕ ЗАНЯТИЙ ---\n";
        std::cout << "1. Показать расписание на заданный день недели\n";
        std::cout << "2. Показать расписание на всю неделю\n";
        std::cout << "3. Добавить занятие в расписание\n";
        std::cout << "0. Выход\n";
        std::cout << "Выберите пункт меню: ";

        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Ошибка ввода! Введите число от 0 до 3.\n";
            choice = -1;
            continue;
        }

        if (choice == 1) {
            int day;
            std::cout << "Введите номер дня недели (1-Пн, 2-Вт, 3-Ср, 4-Чт, 5-Пт, 6-Сб, 7-Вс): ";
            if (!(std::cin >> day) || day < 1 || day > 7) {
                std::cin.clear();
                std::cin.ignore(10000, '\n');
                std::cout << "Ошибка: введите число от 1 до 7.\n";
            }
            else {
                printScheduleForDay(schedule, day);
            }
        }
        else if (choice == 2) {
            for (int d = 1; d <= 6; ++d) {
                printScheduleForDay(schedule, d);
            }
        }
        else if (choice == 3) {
            addLesson(schedule);
        }
        else if (choice == 0) {
            std::cout << "Выход из программы.\n";
        }
        else {
            std::cout << "Неизвестный пункт меню.\n";
        }
    }

    return 0;
}
