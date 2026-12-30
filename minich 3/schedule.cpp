#include "schedule.h"
#include <iostream>
#include <iomanip>

std::vector<Lesson> getDefaultSchedule() {
    return {
        {1, "08:00 - 09:35", "ОАиП", "ЛК", "100-3а", "Иванов И.И."},
        {1, "09:50 - 11:25", "ВРПО", "ЛР", "312-1", "Наркевич А.С."},
        {1, "11:40 - 13:15", "Линейная алгебра", "ПЗ", "405-4", "Петров П.П."},

        {2, "09:50 - 11:25", "Математический анализ", "ЛК", "200-3а", "Сидоров С.С."},
        {2, "11:40 - 13:15", "ОАиП", "ЛР", "310-1", "Иванов И.И."},

        {3, "08:00 - 09:35", "Английский язык", "ПЗ", "215-2", "Смирнова Е.В."},
        {3, "09:50 - 11:25", "ВРПО", "ЛК", "100-3а", "Наркевич А.С."},

        {4, "11:40 - 13:15", "Компьютерные языки разметки", "ЛР", "314-1", "Козлов К.К."},
        {4, "13:50 - 15:25", "Физическая культура", "ПЗ", "Спортзал", "Волков В.В."},

        {5, "08:00 - 09:35", "Математический анализ", "ПЗ", "410-4", "Сидоров С.С."},
        {5, "09:50 - 11:25", "Арифметико-логические основы ВС", "ЛК", "200-3а", "Морозов М.М."},

        {6, "09:50 - 11:25", "Белорусский язык", "ПЗ", "302-2", "Лебедева О.Н."}
    };
}

std::string getDayName(int day) {
    switch (day) {
    case 1: return "Понедельник";
    case 2: return "Вторник";
    case 3: return "Среда";
    case 4: return "Четверг";
    case 5: return "Пятница";
    case 6: return "Суббота";
    case 7: return "Воскресенье";
    default: return "Неизвестный день";
    }
}

void printScheduleForDay(const std::vector<Lesson>& schedule, int day) {
    std::cout << "\n================================================================================\n";
    std::cout << " Расписание на: " << getDayName(day) << "\n";
    std::cout << "================================================================================\n";

    if (day == 7) {
        std::cout << " Выходной день. Занятий нет.\n";
        std::cout << "================================================================================\n";
        return;
    }

    bool found = false;
    int pairNumber = 1;

    std::cout << std::left
        << std::setw(4) << "№"
        << std::setw(16) << "Время"
        << std::setw(32) << "Дисциплина"
        << std::setw(6) << "Тип"
        << std::setw(10) << "Ауд."
        << "Преподаватель\n";
    std::cout << "--------------------------------------------------------------------------------\n";

    for (const auto& item : schedule) {
        if (item.day == day) {
            std::cout << std::left
                << std::setw(4) << pairNumber++
                << std::setw(16) << item.time
                << std::setw(32) << item.subject
                << std::setw(6) << item.type
                << std::setw(10) << item.room
                << item.teacher << "\n";
            found = true;
        }
    }

    if (!found) {
        std::cout << " На этот день занятий не запланировано.\n";
    }
    std::cout << "================================================================================\n";
}

void addLesson(std::vector<Lesson>& schedule) {
    Lesson newLesson;
    std::cout << "\nВведите номер дня недели (1-Пн, 2-Вт, 3-Ср, 4-Чт, 5-Пт, 6-Сб): ";
    if (!(std::cin >> newLesson.day) || newLesson.day < 1 || newLesson.day > 6) {
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        std::cout << "Ошибка: некорректный номер дня.\n";
        return;
    }
    std::cin.ignore(10000, '\n');

    std::cout << "Введите время (например, 13:50 - 15:25): ";
    std::getline(std::cin, newLesson.time);

    std::cout << "Введите название дисциплины: ";
    std::getline(std::cin, newLesson.subject);

    std::cout << "Введите тип занятия (ЛК / ПЗ / ЛР): ";
    std::getline(std::cin, newLesson.type);

    std::cout << "Введите аудиторию: ";
    std::getline(std::cin, newLesson.room);

    std::cout << "Введите ФИО преподавателя: ";
    std::getline(std::cin, newLesson.teacher);

    schedule.push_back(newLesson);
    std::cout << "Занятие успешно добавлено!\n";
}
void runSchedule() {
    static std::vector<Lesson> schedule = getDefaultSchedule();
    int choice = -1;

    while (choice != 0) {
        std::cout << "\n--- МЕНЮ: РАСПИСАНИЕ ЗАНЯТИЙ ---\n";
        std::cout << "1. Показать расписание на заданный день недели\n";
        std::cout << "2. Показать расписание на всю неделю\n";
        std::cout << "3. Добавить занятие в расписание\n";
        std::cout << "0. Вернуться в главное меню\n";
        std::cout << "Выберите пункт: ";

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
        else if (choice != 0) {
            std::cout << "Неизвестный пункт меню.\n";
        }
    }
}
