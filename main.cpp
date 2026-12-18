#include <iostream>
#include <fstream>
#include <string>
using namespace std;

const int total_halls = 3;
const int total_slots = 4;
const int total_professors = 100;

int professor_ids[total_professors];
string professor_names[total_professors];
string professor_passwords[total_professors];
int professorCount = 0;

string hall_names[total_halls] = {
    "Hall A", "Hall B", "Hall C"};

int hall_capacity[total_halls] = {100, 80, 60};

string slot_times[total_slots] = {
    "8:30", "10:00", "11:30", "1:00"};

int booking[total_halls][total_slots];

// afnan's booking functions
void saveBookings();
void saveProfessor();
void AppendHistory(int professorIndex, int Hall, int Slot, string action);

void initializeHalls()
{
    for (int i = 0; i < total_halls; i++)
    {
        for (int j = 0; j < total_slots; j++)
        {
            booking[i][j] = -1;
        }
    }
}

bool checkProfessorConflict(int professorIndex, int slot)
{
    for (int i = 0; i < total_halls; i++)
    {
        if (booking[i][slot] == professorIndex)
        {
            return true;
        }
    }

    return false;
}

void saveBookings()
{
    ofstream file("bookings.txt");
    if (!file)
    {
        cout << "Error opening bookings.txt!" << endl;
        return;
    }
    for (int i = 0; i < total_halls; i++)
        for (int j = 0; j < total_slots; j++)
        {
            file << booking[i][j] << " ";
            file << endl;
        }
    file.close();

    cout << "Bookings saved successfully!" << endl;
}

void bookHall(int professorIndex)
{
    int hall, slot;
    cout << endl;
    cout << "===== BOOK A HALL =====" << endl;
    cout << endl;
    cout << "Available Halls:" << endl;
    for (int i = 0; i < total_halls; i++)
    {
        cout << i + 1 << ". " << hall_names[i] << " (Capacity: " << hall_capacity[i] << ")";
        cout << endl;
    }
    cout << endl;
    cout << "Enter Hall Number: ";
    cin >> hall;
    if (hall < 1 || hall > total_halls)
    {
        cout << "Invalid Hall Number!";
        cout << endl;
        return;
    }

    cout << endl;
    cout << "Available Time Slots:" << endl;

    for (int i = 0; i < total_slots; i++)
    {
        cout << i + 1 << ". " << slot_times[i];
        cout << endl;
    }
    cout << endl;
    cout << "Enter Slot Number: ";
    cin >> slot;
    if (slot < 1 || slot > total_slots)
    {
        cout << "Invalid Slot Number!";
        cout << endl;
        return;
    }

    hall--; // i did this because array start from 0 while normaly we start counting from 1 so subtracting 1 lets in indexing the array easily
    slot--; // i did this because array start from 0 while normaly we start counting from 1 so subtracting 1 lets in indexing the array easily

    if (checkProfessorConflict(professorIndex, slot))
    {
        cout << "You already have a booking in this time slot!";
        cout << endl;
        return;
    }
    if (booking[hall][slot] != -1)
    {
        int booked_by = booking[hall][slot];
        cout << "Sorry! This hall is already occupied." << endl;
        cout << "Booked By: " << professor_names[booked_by] << endl;
        cout << "Professor ID: " << professor_ids[booked_by] << endl;

        return;
    }

    booking[hall][slot] = professorIndex;
    saveBookings();
    AppendHistory(professorIndex, hall, slot, "Booked");

    cout << endl;
    cout << "Booking Successful!" << endl;
    cout << "Professor: " << professor_names[professorIndex] << endl;
    cout << "Hall: " << hall_names[hall] << endl;
    cout << "Time: " << slot_times[slot] << endl;
}

int findFreeSlot(int hall, int slot)
{
    if (slot >= total_slots)
    {
        return -1;
    }

    if (booking[hall][slot] != -1)
    {
        return findFreeSlot(hall, slot + 1);
    }

    return slot;
}
int findFreeSlotInNewHall(int hall, int slot, int professorIndex, int result[])
{
    if (hall >= total_halls)
    {
        result[0] = -1;
        result[1] = -1;
        return -1;
    }

    if (slot >= total_slots)
    {
        return findFreeSlotInNewHall(hall + 1, 0, professorIndex, result);
    }

    if (booking[hall][slot] != -1 ||
        checkProfessorConflict(professorIndex, slot))
    {
        return findFreeSlotInNewHall(hall, slot + 1, professorIndex, result);
    }

    result[0] = hall;
    result[1] = slot;

    return 1;
}

void loadBookings()
{
    ifstream file("bookings.txt");
    if (!file)
    {
        cout << "No previous bookings found." << endl;
        initializeHalls();
        return;
    }
    for (int i = 0; i < total_halls; i++)
    {
        for (int j = 0; j < total_slots; j++)
        {
            file >> booking[i][j];

            if (file.fail())
            {
                cout << "Error reading booking data!" << endl;
                file.close();
                initializeHalls();
                return;
            }
        }
    }
    file.close();
    cout << "Previous bookings loaded successfully!" << endl;
}
// the end

// haseeb diplay time-table functions 
void initializeBookings() {
    initializeHalls(); //initializing the booking grid.
}

void displayTimetable() {
    cout << "\n\nUNIVERSITY HALL TIMETABLE\n\n";
    cout << "Hall       ";
    // print top row time slots
    for(int j = 0; j < total_slots; j++) {
        cout << slot_times[j] << "     ";
    }
    cout << "\n";

    //outer loop for halls
    for(int i=0;i<total_halls;i++) {
        cout << hall_names[i] << "     ";
        for (int j=0; j<total_slots; j++) {
            if(booking[i][j] == -1) { //-1 means free
                cout << "FREE       ";
            }
            else {
                int profIndex = booking[i][j];
                // check if index is valid
                if(profIndex >= 0 && profIndex < professor_count) {
                    cout << professor_ids[profIndex] << "         ";
                } else {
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
    //loop thru everything, skip empty
    for (int i=0; i<total_halls; i++) {
        for(int j=0;j<total_slots;j++) {
            if(booking[i][j] != -1) {
                int profIndex = booking[i][j];
                if (profIndex >= 0 && profIndex < professor_count) { //make sure prof exists.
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

// the end
int main()
{

    return 0;
}