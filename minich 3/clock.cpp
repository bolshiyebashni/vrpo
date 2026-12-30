#include "clock.h"

#include <iostream>
#include <iomanip>
#include <ctime>
#include <windows.h>
#include <conio.h>

using namespace std;

void runClock() {
	system("cls");

	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
	COORD pos = { 2, 1 };

	cout << "------------" << endl;
	cout << "            " << endl;
	cout << "------------" << endl;
	cout << "Нажмите любую клавишу для возврата в меню..." << endl;

	while (!_kbhit()) {
		time_t now = time(0);
		tm t;
		localtime_s(&t, &now);

		SetConsoleCursorPosition(hConsole, pos);

		cout << setfill('0')
			<< setw(2) << t.tm_hour << ":"
			<< setw(2) << t.tm_min << ":"
			<< setw(2) << t.tm_sec;

		Sleep(1000);
	}

	(void)_getch();
	system("cls");
}