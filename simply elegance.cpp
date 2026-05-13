#include <iostream>
#include <iomanip>
#include <ctime>
#include <windows.h>
#include <conio.h>   

using namespace std;


int sw_sec = 0, sw_min = 0, sw_hour = 0;
bool running = false;


int alarmHour = 7;
int alarmMin = 0;
bool alarmSet = false;

void displayClock() {
    time_t now = time(0);
    tm *ltm = localtime(&now);

    string days[] = {"Sunday","Monday","Tuesday","Wednesday",
                     "Thursday","Friday","Saturday"};

    
    int hour = ltm->tm_hour % 12;
    if (hour == 0) hour = 12;
    string ampm = (ltm->tm_hour >= 12) ? "PM" : "AM";

    cout << "====== ELEGANCE IN TIME ======" << endl;
    cout << "Time: "
         << setw(2) << setfill('0') << hour << ":"
         << setw(2) << setfill('0') << ltm->tm_min << ":"
         << setw(2) << setfill('0') << ltm->tm_sec
         << " " << ampm << endl;

    cout << "Day: " << days[ltm->tm_wday] << endl;

    cout << "Date: "
         << setw(2) << setfill('0') << ltm->tm_mday << "/"
         << setw(2) << setfill('0') << ltm->tm_mon + 1 << "/"
         << 1900 + ltm->tm_year << endl;

    
    if (alarmSet && ltm->tm_hour == alarmHour && ltm->tm_min == alarmMin) {
        cout << "\n? ALARM! Time reached!\n";
        Beep(1000, 500);
        alarmSet = false;
    }
}

void updateStopwatch() {
    if (running) {
        sw_sec++;
        if (sw_sec >= 60) {
            sw_sec = 0;
            sw_min++;
        }
        if (sw_min >= 60) {
            sw_min = 0;
            sw_hour++;
        }
    }

    cout << "\nStopwatch: "
         << setw(2) << setfill('0') << sw_hour << ":"
         << setw(2) << setfill('0') << sw_min << ":"
         << setw(2) << setfill('0') << sw_sec << endl;
}

int main() {

    char choice;

    while (true) {
        system("cls");

        displayClock();
        updateStopwatch();

        cout << "\nControls:\n";
        cout << "1 - Start Stopwatch\n";
        cout << "2 - Stop Stopwatch\n";
        cout << "3 - Reset Stopwatch\n";
        cout << "4 - Set Alarm\n";
        cout << "Q - Quit\n";

        
        if (_kbhit()) {
            choice = _getch();

            switch (choice) {
            case '1': running = true; break;
            case '2': running = false; break;
            case '3':
                running = false;
                sw_sec = sw_min = sw_hour = 0;
                break;

            case '4':
                cout << "\nEnter alarm hour (0-23): ";
                cin >> alarmHour;
                cout << "Enter alarm minute (0-59): ";
                cin >> alarmMin;
                alarmSet = true;
                break;

            case 'q':
            case 'Q':
                return 0;
            }
        }

        Sleep(1000);
    }

    return 0;
}
