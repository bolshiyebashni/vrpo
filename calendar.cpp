#include "calendar.h"

#include <array>
#include <cctype>
#include <ctime>
#include <iostream>
#include <stdexcept>
#include <string>

namespace {

bool isLeapYear(int year) {
    return (year % 400 == 0) || (year % 4 == 0 && year % 100 != 0);
}

int daysInMonth(int year, int month) {
    static const std::array<int, 12> days{
        31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2 && isLeapYear(year)) {
        return 29;
    }
    return days[static_cast<std::size_t>(month - 1)];
}

std::string currentDate() {
    const std::time_t now = std::time(nullptr);
    std::tm local{};
#if defined(_WIN32)
    if (localtime_s(&local, &now) != 0) {
        throw std::runtime_error("Не удалось определить текущую дату.");
    }
#else
    if (localtime_r(&now, &local) == nullptr) {
        throw std::runtime_error("Не удалось определить текущую дату.");
    }
#endif
    char buffer[11]{};
    if (std::strftime(buffer, sizeof(buffer), "%Y-%m-%d", &local) == 0) {
        throw std::runtime_error("Не удалось определить текущую дату.");
    }
    return buffer;
}

bool parseDate(const std::string& value, int& year, int& month, int& day) {
    if (value.size() != 10 || value[4] != '-' || value[7] != '-') {
        return false;
    }
    for (std::size_t i = 0; i < value.size(); ++i) {
        if (i == 4 || i == 7) {
            continue;
        }
        if (std::isdigit(static_cast<unsigned char>(value[i])) == 0) {
            return false;
        }
    }

    year = std::stoi(value.substr(0, 4));
    month = std::stoi(value.substr(5, 2));
    day = std::stoi(value.substr(8, 2));
    return year >= 1 && month >= 1 && month <= 12
        && day >= 1 && day <= daysInMonth(year, month);
}

// 0 — воскресенье, 1 — понедельник, ..., 6 — суббота.
int weekdayIndex(int year, int month, int day) {
    static const std::array<int, 12> offsets{0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4};
    if (month < 3) {
        --year;
    }
    int value = (year + year / 4 - year / 100 + year / 400
                 + offsets[static_cast<std::size_t>(month - 1)] + day) % 7;
    if (value < 0) {
        value += 7;
    }
    return value;
}

} // namespace

CalendarInfo getCalendarInfo(const std::string& dateIso) {
    const std::string value = dateIso.empty() ? currentDate() : dateIso;
    int year = 0;
    int month = 0;
    int day = 0;
    if (!parseDate(value, year, month, day)) {
        throw std::invalid_argument("Дата должна быть корректной и иметь формат ГГГГ-ММ-ДД.");
    }

    CalendarInfo info;
    info.date = value;
    info.year = year;
    info.month = month;
    info.day = day;

    static const std::array<std::string, 12> monthNames{
        "январь", "февраль", "март", "апрель", "май", "июнь",
        "июль", "август", "сентябрь", "октябрь", "ноябрь", "декабрь"};
    static const std::array<std::string, 7> weekdayNames{
        "воскресенье", "понедельник", "вторник", "среда",
        "четверг", "пятница", "суббота"};
    static const std::array<int, 12> daysBeforeMonth{
        0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334};

    const bool leap = isLeapYear(year);
    info.monthName = monthNames[static_cast<std::size_t>(month - 1)];
    info.weekday = weekdayNames[static_cast<std::size_t>(weekdayIndex(year, month, day))];
    info.dayOfYear = daysBeforeMonth[static_cast<std::size_t>(month - 1)] + day;
    if (leap && month > 2) {
        ++info.dayOfYear;
    }
    info.daysUntilNewYear = (leap ? 366 : 365) - info.dayOfYear + 1;
    return info;
}

void printCalendar(const std::string& dateIso) {
    const CalendarInfo info = getCalendarInfo(dateIso);
    std::cout << "Дата: " << info.date << '\n'
              << "Год: " << info.year << '\n'
              << "Месяц: " << info.month << " (" << info.monthName << ")\n"
              << "День недели: " << info.weekday << '\n'
              << "Порядковый номер дня в году: " << info.dayOfYear << '\n'
              << "До Нового года: " << info.daysUntilNewYear << " дн.\n";
}
