#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// global variables that are constant throughout the project.
const int total_halls = 3;
const int total_slots = 4;
const int total_professors = 100;

int professor_ids[total_professors];
string professor_names[total_professors];
string professor_passwords[total_professors];
int professor_count = 0;

string hall_names[total_halls] = {
    "Hall A", "Hall B", "Hall C"};

int hall_capacity[total_halls] = {100, 80, 60};

string slot_times[total_slots] = {
    "8:30", "10:00", "11:30", "1:00"};

int booking[total_halls][total_slots];

// functions for booking.
void saveBookings();
void saveProfessor();
void AppendHistory(int professorIndex, int Hall, int Slot, string action);
int findFreeSlot(int hall, int slot, int professorIndex, int &resultHall, int &resultSlot);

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
        if (booking[i][slot] == professorIndex) // if professor id is written instead of -1
        {
            return true;
        }
    }

    return false;
}

int findFreeSlot(int hall, int slot, int professorIndex, int &resultHall, int &resultSlot)
{
    if (hall >= total_halls) // if all halls are checked return no slots avalaible
    {
        resultHall = -1;
        resultSlot = -1;
        return -1;
    }

    if (slot >= total_slots) // if slot is filled move to next hall
    {
        return findFreeSlot(hall + 1, 0, professorIndex, resultHall, resultSlot);
    }

    if (booking[hall][slot] != -1 ||
        checkProfessorConflict(professorIndex, slot))
    {
        return findFreeSlot(hall, slot + 1, professorIndex, resultHall, resultSlot);
    }

    resultHall = hall;
    resultSlot = slot;

    return 1;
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
    cout << "\nEnter Hall No (1-3): ";

    while (!(cin >> hall))
    {
        cout << "Invalid input! Enter numbers only: ";
        cin.clear();
        cin.ignore(1000, '\n');
    }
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
    cout << "\nEnter Slot No : ";

    while (!(cin >> slot))
    {
        cout << "Invalid input! Enter numbers only: ";
        cin.clear();
        cin.ignore(1000, '\n');
    }

    if (slot < 1 || slot > total_slots)
    {
        cout << "Invalid Slot Number!";
        cout << endl;
        return;
    }

    hall--; // i did this because array start from 0 while normaly we start counting from 1 so subtracting 1 lets in indexing the array easily
    slot--; // i did this because array start from 0 while normaly we start counting from 1 so subtracting 1 lets in indexing the array easily

    bool professorConflict = checkProfessorConflict(professorIndex, slot);
    bool hallOccupied = booking[hall][slot] != -1;
    if (professorConflict)
    {
        cout << "You already have a booking in this time slot!";
        cout << endl;
    }
    if (hallOccupied)
    {
        int booked_by = booking[hall][slot];
        cout << "Sorry! This hall is already occupied." << endl;

        if (booked_by >= 0 && booked_by < professor_count)
        {
            cout << "Booked By: " << professor_names[booked_by] << endl;
            cout << "Professor ID: " << professor_ids[booked_by] << endl;
        }
    }

    // if proessorconflict == yes or hall is occupied then follow recursion
    if (professorConflict || hallOccupied)
    {
        int resultHall = -1;
        int resultSlot = -1;

        // if no slot is free despite searching by recursion
        if (findFreeSlot(0, 0, professorIndex, resultHall, resultSlot) == -1)
        {
            cout << "\nNo alternative slots available!" << endl;
            return;
        }

        // if free slot is avaliable
        cout << "\nAlternative available: " << hall_names[resultHall];
        cout << " at " << slot_times[resultSlot];

        char choice;
        cout << "\nWould you like to book this slot? (y/n): ";
        cin >> choice;
        cin.ignore(1000, '\n');

        while (choice != 'y' && choice != 'Y' && choice != 'n' && choice != 'N')
        {
            cout << "Enter y or n: ";
            cin >> choice;
            cin.ignore(1000, '\n');
        }

        if (choice == 'n' || choice == 'N')
        {
            cout << "\nBooking not made." << endl;
            return;
        }

        hall = resultHall;
        slot = resultSlot;
    }
    booking[hall][slot] = professorIndex;
    saveBookings();
    AppendHistory(professorIndex, hall, slot, "Booked");

    // summary after succesful booking by a user
    cout << endl;
    cout << "Booking Successful!" << endl;
    cout << "Professor: " << professor_names[professorIndex] << endl;
    cout << "Hall: " << hall_names[hall] << endl;
    cout << "Time: " << slot_times[slot] << endl;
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

int main()
{

    return 0;
}