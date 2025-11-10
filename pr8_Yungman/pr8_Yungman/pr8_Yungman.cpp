// pr8_Yungman.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <Windows.h>

const int trassa = 5;

volatile int win = 0;
volatile bool finish = false;
volatile int* positions;

int countturtles = 0;

DWORD WINAPI Turtles(LPVOID iNum)
{
    int mesto = (int)(intptr_t)iNum;
    srand(GetCurrentThreadId() + (int)time(NULL));
    while (positions[mesto] < trassa && !finish)
    {
        int hod = rand() % 3;
        positions[mesto] += hod;
        Sleep(rand() % 2000 + 1000);
        if (positions[mesto] > trassa)
        {
            positions[mesto] = trassa;
        }
        if (positions[mesto] >= trassa && !finish)
        {
            finish = true;
            win = mesto;
        }
    }
    return 0;
}

int main()
{
    setlocale(0, "rus");
    std::cout << "Введите количество черепах: ";
    std::cin >> countturtles;

    positions = new int[countturtles];
    for (int i = 0; i < countturtles; i++)
    {
        positions[i] = 0;
    }

    HANDLE* hThread = new HANDLE[countturtles];
    DWORD* IDThread = new DWORD[countturtles];

    for (int i = 0; i < countturtles; i++)
    {
        hThread[i] = CreateThread(NULL, 0, Turtles, (void*)i, 0, &IDThread[i]);
        if (hThread[i] == NULL)
        {
            return GetLastError();
        }
    }
    while (!finish)
    {
        system("cls");
        for (int i = 0; i < trassa; i++)
        {
            if (i == 0 || i == trassa - 1)
            {
                std::cout << "#";
            }
            else
            {
                bool turtle = false;
                for (int t = 0; t < countturtles; t++)
                {
                    if (positions[t] == i)
                    {
                        std::cout << t;
                        turtle = true;
                        break;
                    }
                }
                if (!turtle)
                {
                    std::cout << ".";
                }
            }
        }
        std::cout << std::endl;
        for (int j = 0; j < countturtles; j++)
        {
            std::cout << "Черепаха " << j << " на позиции " << positions[j] << std::endl;
        }

        Sleep(300);
    }

    WaitForMultipleObjects(countturtles, hThread, TRUE, INFINITE);

    std::cout << "Конец" << std::endl;
    std::cout << "Победила черепаха номер " << win << std::endl;

    for (int i = 0; i < countturtles; i++)
    {
        CloseHandle(hThread[i]);
    }

    delete[] positions;
    delete[] hThread;
    delete[] IDThread;

    return 0;
    
}
