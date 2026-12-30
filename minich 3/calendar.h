#pragma once

#include <string>

struct CalendarInfo {
    std::string date;
    int year = 0;
    int month = 0;
    int day = 0;
    int dayOfYear = 0;
    int daysUntilNewYear = 0;
    std::string monthName;
    std::string weekday;
};

// Пустая строка означает текущую локальную дату.
CalendarInfo getCalendarInfo(const std::string& dateIso = "");
void printCalendar(const std::string& dateIso = "");
