#pragma once
#include <string>
#include <vector>

struct Lesson {
    int day;                // 1 - Пн, 2 - Вт, 3 - Ср, 4 - Чт, 5 - Пт, 6 - Сб
    std::string time;       // Время пары
    std::string subject;    // Название дисциплины
    std::string type;       // Тип (ЛК / ПЗ / ЛР)
    std::string room;       // Аудитория
    std::string teacher;    // Преподаватель
};

std::vector<Lesson> getDefaultSchedule();
std::string getDayName(int day);
void printScheduleForDay(const std::vector<Lesson>& schedule, int day);
void addLesson(std::vector<Lesson>& schedule);
void runSchedule();
