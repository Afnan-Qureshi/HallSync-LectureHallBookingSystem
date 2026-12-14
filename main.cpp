
#include <iostream>
#include <string>
using namespace std;

const int totalHalls = 4;
const int totalTimeSlots = 8;
const int maxProfessors = 100;

string hallNames[totalHalls] = { "Hall A", "Hall B", "Hall C", "Hall D" };

string timeSlots[totalTimeSlots] = {
    "8:00-8:50",
    "9:00-9:50",
    "10:00-10:50",
    "11:00-11:50",
    "12:00-12:50",
    "2:30-3:20",
    "3:30-4:20",
    "4:30-5:20"
};

int professorIDs[maxProfessors] = {101, 102, 103 };
string professorNames[maxProfessors] = {"Ali", "Ahmed", "Sara"};

int professorCount = 3;

int booking[totalHalls][totalTimeSlots];

int main()
{
    for (int i = 0; i < totalHalls; i++)
    {
        for (int j = 0; j < totalTimeSlots; j++)
        {
            booking[i][j] = -1;
        }
    }

    booking[0][1] = 0;
    booking[1][2] = 1;
    booking[2][0] = 2;
    booking[3][4] = 0;

    cout << "Hall booking data initialized successfully.\n";

    return 0;
}
