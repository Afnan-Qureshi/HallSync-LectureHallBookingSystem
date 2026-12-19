#include <iostream>
#include <string>
using namespace std;

void initializeBookings()
{
    initializeHalls(); // initializing the booking grid.
}

void displayTimetable()
{
    cout << "\n\nUNIVERSITY HALL TIMETABLE\n\n";
    cout << "Hall       ";
    // print top row time slots
    for (int j = 0; j < total_slots; j++)
    {
        cout << slot_times[j] << "     ";
    }
    cout << "\n";

    // outer loop for halls
    for (int i = 0; i < total_halls; i++)
    {
        cout << hall_names[i] << "     ";
        for (int j = 0; j < total_slots; j++)
        {
            if (booking[i][j] == -1)
            { //-1 means free
                cout << "FREE       ";
            }
            else
            {
                int profIndex = booking[i][j];
                // check if index is valid
                if (profIndex >= 0 && profIndex < professor_count)
                {
                    cout << professor_ids[profIndex] << "         ";
                }
                else
                {
                    cout << "Invalid booking ";
                }
            }
        }
        cout << "\n";
    }
}

void displayAllBookings()
{
    cout << "\n\nALL HALL BOOKINGS\n\n";
    // loop thru everything, skip empty
    for (int i = 0; i < total_halls; i++)
    {
        for (int j = 0; j < total_slots; j++)
        {
            if (booking[i][j] != -1)
            {
                int profIndex = booking[i][j];
                if (profIndex >= 0 && profIndex < professor_count)
                { // make sure prof exists.
                    cout << "Hall: " << hall_names[i] << "\n";
                    cout << "Time: " << slot_times[j] << endl;
                    cout << "Professor: " << professor_names[profIndex] << "\n";
                    cout << "Professor ID: " << professor_ids[profIndex] << endl;
                    cout << "--------------------------\n";
                }
            }
        }
    }
}


int main() {
    
    return 0;
}