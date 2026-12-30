#include <iostream>
#include <chrono>
#include <thread>
#include <iomanip>
#include <Windows.h>

#include "timer.h"

void startTimer() {
    int seconds;

    std::cout << "Введите секунды: ";
    std::cin >> seconds;

    for (int i = seconds; i > 0; i--) {
        std::cout << "\r"<< std::setw(3) << i;

        Sleep(1000);
    }

    std::cout << "\nВремя вышло!" << std::endl;

}