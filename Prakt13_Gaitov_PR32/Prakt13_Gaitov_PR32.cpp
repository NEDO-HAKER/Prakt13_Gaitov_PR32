#include <iostream>
#include <windows.h>
#include <conio.h>

using namespace std;

struct Process {
    DWORD id;
    HANDLE hProcess;
    HANDLE hThread;
    char priority_name[20];
    DWORD priority;
    DWORD time_start;
    DWORD time_end;
    int place;
};

Process processes[5];
int _count = 0;

bool Equals(const char* a, const char* b) {
    int i = 0;
    while (a[i] && b[i] && a[i] == b[i]) i++;
    return a[i] == b[i];
}

void Copy(char* a, const char* b) {
    int i = 0;
    while (b[i]) {
        a[i] = b[i];
        i++;
    }
    a[i] = '\0';
}

const char* ParseName(int x) {
    switch (x) {
    case 1: return "IDLE"; break;
    case 2: return "BELOW_NORMAL"; break;
    case 3: return "NORMAL"; break;
    case 4: return "ABOVE_NORMAL"; break;
    case 5: return "HIGH"; break;
    default: return "NORMAL"; break;
    }
}

DWORD ParsePriority(int x) {
    switch (x) {
    case 1: return IDLE_PRIORITY_CLASS; break;
    case 2: return BELOW_NORMAL_PRIORITY_CLASS; break;
    case 3: return NORMAL_PRIORITY_CLASS; break;
    case 4: return ABOVE_NORMAL_PRIORITY_CLASS; break;
    case 5: return HIGH_PRIORITY_CLASS; break;
    default: return NORMAL_PRIORITY_CLASS; break;
    }
}

void InputPriority() {
    for (int i = 0; i < _count; i++) {
        int x;
        cout << "Приоритет для процесса " << i + 1 << " (1-IDLE, 2-BELOW_NORMAL, 3-NORMAL, 4-ABOVE_NORMAL, 5-HIGH): "; cin >> x;
        Copy(processes[i].priority_name, ParseName(x));
        processes[i].priority = ParsePriority(x);
    }
}

int main() 
{
    setlocale(LC_ALL, "Russian");



    cout << "Введите количество процессов (2-5): "; cin >> _count;

    if (_count < 2 || _count > 5) {
        cout << "Ошибка: количество должно быть от 2 до 5" << endl;
        _getch();
        return 1;
    }

    wchar_t app[] = L"C:\\Users\\Алена\\source\\repos\\Prakt13_Gaitov_PR32\\x64\\Debug\\process.exe";
    wchar_t param[300];

    cout << "Введите диапазона (2 числа): "; wcin.ignore(); wcin.getline(param, 300);

    InputPriority();

    cout << endl << "Запуск гонки" << endl;
    for (int i = 0; i < _count; i++) {
        DWORD _Start = GetTickCount();

        STARTUPINFO si;
        PROCESS_INFORMATION pi;
        ZeroMemory(&si, sizeof(STARTUPINFO));
        si.cb = sizeof(STARTUPINFO);
            
        if (!CreateProcess(app, param, NULL, NULL, FALSE, processes[i].priority, NULL, NULL, &si, &pi)) {
            cout << "Ошибка запуска процесса " << i + 1 << endl;
            _getch();
            return 1;
        }

        SetProcessAffinityMask(pi.hProcess, 1);

        processes[i].id = pi.dwProcessId;
        processes[i].hProcess = pi.hProcess;
        processes[i].hThread = pi.hThread;
        processes[i].time_start = _Start;
        processes[i].place = 0;

        //DWORD new_priority = processes[i].priority;
        //if (SetPriorityClass(processes[i].hProcess, new_priority)) processes[i].priority = new_priority;
        //else cout << "Ошибка при задании приоритета" << endl;
    }

    bool racing = true;

    while (racing) {
        cout << endl << "Статус процессов" << endl;
        for (int i = 0; i < _count; i++) {
            DWORD res = WaitForSingleObject(processes[i].hProcess, 0);
            const char* state;
            if (res == WAIT_TIMEOUT) state = "Выполняется";
            else state = "Завершен";
            cout << "№" << i + 1 << " | PID: " << processes[i].id << " | Приоритет: " << processes[i].priority_name << " | Состояние: " << state << endl;
        }

        int vibor;

        cout << "\nЗакончить работу с гонкой - 1" << endl;
        cout << "Изменить приоритет - 2" << endl;
        cout << "Выбор: ";
        cin >> vibor;

        if (vibor == 1) racing = false;
        else if (vibor == 2) {
            int id;
            int x;
            cout << "Индекс процесса (1-" << _count << "): "; cin >> id;
            cout << "Новый приоритет (1-IDLE, 2-BELOW_NORMAL, 3-NORMAL, 4-ABOVE_NORMAL, 5-HIGH): "; cin >> x;
            if (id >= 1 && id <= _count) {
                DWORD new_priority = ParsePriority(x);
                if (SetPriorityClass(processes[id - 1].hProcess, new_priority)) {
                    processes[id - 1].priority = new_priority;
                    Copy(processes[id - 1].priority_name, ParseName(x));
                    cout << "Приоритет изменён" << endl;
                }
                else cout << "Ошибка изменения приоритета" << endl;
            }
            else cout << "Неверный индекс" << endl;
        }
        else cout << "Неверный выбор" << endl;
    }

    bool finished[5] = { false };
    int finished_count = 0;

    while (finished_count < _count) {
        for (int i = 0; i < _count; i++) {
            if (!finished[i]) {
                DWORD res = WaitForSingleObject(processes[i].hProcess, 0);
                if (res != WAIT_TIMEOUT) {
                    processes[i].time_end = GetTickCount();
                    finished[i] = true;
                    finished_count++;
                }
            }
        }
    }
    
    for (int i = 0; i < _count; i++) {
        int place = 1;
        for (int j = 0; j < _count; j++) {
            if (i != j && processes[j].time_end < processes[i].time_end) place++;
        }
        processes[i].place = place;
    }
    cout << endl << "Результаты гонки" << endl;
    for (int place = 1; place <= _count; place++) {
        for (int i = 0; i < _count; i++) {
            if (processes[i].place == place) {
                DWORD time = processes[i].time_end - processes[i].time_start;
                cout << "Место " << place << ": PID - " << processes[i].id << " Приоритет - " << processes[i].priority_name << " Время - " << time << "мс" << endl;
            }
        }
    }

    for (int i = 0; i < _count; i++) {
        CloseHandle(processes[i].hProcess);
        CloseHandle(processes[i].hThread);
    }

    _getch();
    return 0;
}