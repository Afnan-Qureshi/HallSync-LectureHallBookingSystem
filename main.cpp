#include <iostream>
#include <fstream>
#include <string>
using namespace std;

const int total_halls = 3;
const int total_slots = 4;
const int total_professors = 100;
const string adminPassword = "admin123";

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

// afnan booking functions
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

// haseeb display code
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

// irtaza authentication code

int loginProfessor()
{
    int id;
    string password;
    cout << "Enter ID to login: ";
    while (!(cin >> id))
    {
        cout << "Invalid ID! Enter numbers only: ";
        cin.clear();
        cin.ignore(1000, '\n');
    }
    cout << "Enter password to login: ";
    cin >> password;
    for (int i = 0; i <= professor_count - 1; i++)
    {
        if (password == professor_passwords[i] && id == professor_ids[i])
        {
            return i;
        }
    }

    return -1;
}

bool loginAdmin()
{
    string admin_password;
    cout << "Enter password: ";
    cin >> admin_password;
    if (admin_password == adminPassword)
    {
        return true;
    }
    return false;
}

int searchProfessor(int *IDptr, string *Passwordptr, string *Nameptr, int id, string password, string name)
{
    for (int i = 0; i < professor_count; i++)
    {
        if (*(IDptr + i) == id && *(Passwordptr + i) == password && *(Nameptr + i) == name)
        {
            return i;
        }
    }
    return -1;
}

void addProfessor()
{
    int id;
    string password, name;
    if (professor_count >= total_professors)
    {
        cout << "ERROR: Maximum number of professor reached";
        return;
    }
    else
    {
        cout << "Enter professor name: ";
        cin.ignore(1000, '\n');

        do
        {
            getline(cin, name);
            if (name.empty())
                cout << "Name cannot be empty. Enter again: ";

        } while (name.empty());

        cout << "Enter professor password: ";
        cin >> password;

        cout << "Enter professor ID: ";

        while (!(cin >> id) || id <= 0)
        {
            cout << "Invalid ID! Enter Positive numbers only: ";
            cin.clear();
            cin.ignore(1000, '\n');
        }

        for (int i = 0; i <= professor_count - 1; i++)
        {
            if (professor_ids[i] == id)
            {
                cout << "id already present,cannot use inputted id";
                return;
            }
        }
        professor_names[professor_count] = name;
        professor_passwords[professor_count] = password;
        professor_ids[professor_count] = id;
        professor_count++;
        saveProfessor();
    }
}

void removeProfessor()
{
    if (professor_count <= 0)
    {
        cout << "ERROR: No professors left to remove";
        return;
    }
    else
    {
        string password, name;
        int id;
        cout << "Enter professor name: ";
        cin.ignore(1000, '\n');

        do
        {
            getline(cin, name);

            if (name.empty())
                cout << "Name cannot be empty. Enter again: ";

        } while (name.empty());

        cout << "Enter professor ID: ";

        while (!(cin >> id))
        {
            cout << "Invalid ID! Enter numbers only: ";
            cin.clear();
            cin.ignore(1000, '\n');
        }

        int removedIndex = -1;
        for (int i = 0; i < professor_count; i++)
        {
            if (name == professor_names[i] && id == professor_ids[i])
            {
                removedIndex = i;
                break;
            }
        }
        if (removedIndex == -1)
        {
            cout << "ERROR: cannot remove";
            return;
        }

        // Update booking matrix before shifting professor records.
        for (int i = 0; i < total_halls; i++)
        {
            for (int j = 0; j < total_slots; j++)
            {
                if (booking[i][j] == removedIndex)
                {
                    AppendHistory(removedIndex, i, j, "Cancelled");
                    booking[i][j] = -1;
                }
                else if (booking[i][j] > removedIndex)
                {
                    booking[i][j]--;
                }
            }
        }

        // Shift professor records.
        for (int j = removedIndex; j < professor_count - 1; j++)
        {
            professor_ids[j] = professor_ids[j + 1];
            professor_names[j] = professor_names[j + 1];
            professor_passwords[j] = professor_passwords[j + 1];
        }
        professor_count--;

        saveProfessor();
        saveBookings();
        cout << "\nProfessor removed successfully!" << endl;
    }
}

void displayProfessor(string *Nameptr)
{
    for (int i = 0; i < professor_count; i++)
    {
        cout << "Name: " << *(Nameptr + i) << " | ID: " << professor_ids[i] << endl;
    }
}

void saveProfessor()
{
    ofstream outfile("professors.txt");
    if (outfile.is_open())
    {
        for (int i = 0; i < professor_count; i++)
        {
            outfile << professor_ids[i] << endl;
            outfile << professor_names[i] << endl;
            outfile << professor_passwords[i] << endl;
        }
    }
    outfile.close();
}

void loadProfessor()
{
    int id;
    string name, password;
    professor_count = 0;
    ifstream infile("professors.txt");
    if (!infile)
    {
        cout << "No previous professor records found.\n";
        return;
    }
    while (professor_count < total_professors && infile >> id)
    {
        infile.ignore(1000, '\n');
        if (!getline(infile, name) || !getline(infile, password))
        {
            break;
        }
        professor_ids[professor_count] = id;
        professor_names[professor_count] = name;
        professor_passwords[professor_count] = password;
        professor_count++;
    }
    infile.close();
}

// Zunnoran's Booking and Hall Cancelling

void DisplaymyHalls(int ProfessorID)
{
    bool flag = 0;
    cout << "\n======MY HALLS======\n";
    for (int i = 0; i <= total_halls - 1; i++)
    { // rows
        for (int j = 0; j <= total_slots - 1; j++)
        { // columns
            if (booking[i][j] == ProfessorID)
            {
                cout << "\nHall: " << hall_names[i];
                cout << "\nTime: " << slot_times[j];
                flag = 1;
            }
        }
    }
    if (flag == 0)
    {
        cout << "\nNo Halls Booked";
    }
}

void CancelmyBooking(int ProfessorID)
{
    char choice;
    bool flag = false;
    for (int i = 0; i < total_halls; i++)
    {
        for (int j = 0; j < total_slots; j++)
        {
            if (booking[i][j] == ProfessorID)
            {
                flag = true;
                cout << "\nBooking found at " << hall_names[i] << " At " << slot_times[j];
                cout << "\nWould you like to cancel (y/n)? ";
                cin >> choice;
                while (choice != 'y' && choice != 'Y' && choice != 'n' && choice != 'N')
                {
                    cout << "\nEnter correct value: ";
                    cin >> choice;
                }
                if (choice == 'y' || choice == 'Y')
                {
                    AppendHistory(ProfessorID, i, j, "Cancelled");
                    booking[i][j] = -1;
                    saveBookings();
                    cout << "\nCancelled!\n";
                }
                return;
            }
        }
    }

    if (!flag)
    {
        cout << "\nNo Bookings found";
    }
    else
    {
        cout << "\nNo booking cancelled.";
    }
}

void IsHallFree(int Hall, int Slot)
{
    if (Hall < 1 || Hall > total_halls || Slot < 1 || Slot > total_slots)
    {
        cout << "\nInvalid Hall or Slot!\n";
        return;
    }
    Hall--;
    Slot--;
    if (booking[Hall][Slot] == -1)
    {
        cout << "\nHall is free!\n";
    }
    else
    {
        cout << "\nHall is occupied";
    }
}

void displayBookingHistory()
{
    string line;
    ifstream file("history.txt"); // File Name
    if (!file)
    {
        cout << "\nNo History Found"; // No file created
        return;
    }
    while (!file.eof())
    { // Reads the entire file and outputs, leaves random lines if any in file
        getline(file, line);
        if (line == "")
        {
            continue;
        }
        cout << line << endl;
    }
    file.close();
}

void AppendHistory(int professorID, int Hall, int Slot, string action)
{
    ofstream file("history.txt", ios::app); // Opening in append mode, so it doesnt create a new file with same name
    if (!file)
    {
        cout << "\nError Opening File\n";
        return;
    }
    file << "Professor ID: " << professor_ids[professorID];
    file << "| Name: " << professor_names[professorID];
    file << "| Hall: " << hall_names[Hall];
    file << "| Time: " << slot_times[Slot];
    file << "| Action: " << action;
    file << endl;
    file.close();
}

void AdminCancel()
{
    char choice;
    int Slot, Hall;
    cout << "\nEnter Hall (slot 1-3): ";
    cin >> Hall;
    while (Hall < 1 || Hall > 3)
    { // Invalid Hall is chosen
        cout << "\nIncorrect Hall chosen!";
        cout << "\nEnter Hall (1-3): ";
        cin >> Hall;
    }
    cout << "Enter Time Slot (slot 1-4): ";
    cin >> Slot;
    while (Slot < 1 || Slot > 4)
    { // Invalid Time slot is chosen
        cout << "\nIncorrect Time Slot chosen!";
        cout << "\nEnter Time Slot (1-4): ";
        cin >> Slot;
    }
    if (booking[Hall - 1][Slot - 1] != -1)
    {
        cout << "\nBooking Found!";
        cout << "\nWould you like to cancel? (y/n)";
        cin >> choice;
        do
        { // Invalid choice
            if (choice != 'y' && choice != 'Y' && choice != 'n' && choice != 'N')
            {
                cout << "\nError, Input correct value: ";
                cin >> choice;
            }
        } while (choice != 'y' && choice != 'Y' && choice != 'n' && choice != 'N');
        if (choice == 'y' || choice == 'Y')
        {
            int professorIndex = booking[Hall - 1][Slot - 1];
            booking[Hall - 1][Slot - 1] = -1;
            saveBookings();
            cout << "\nBooking Removed";
            AppendHistory(professorIndex, Hall - 1, Slot - 1, "Cancelled");
        }
    }
    else
    {
        cout << "\nNo Booking found under that given hall and time slot";
    }
}

bool MeetsCapacity(const int *hallcapacities, int hall, int minimumCapacity)
{
    if (*(hallcapacities + hall) >= minimumCapacity)
    {
        return 1; // Sufficient Space
    }
    else
    {
        return 0; // Not enough space required
    }
}

void SearchFreeHalls()
{
    int count = 0;
    cout << "\n======FREE HALLS======" << endl;
    for (int i = 0; i <= total_halls - 1; i++)
    {
        for (int j = 0; j <= total_slots - 1; j++)
        {
            if (booking[i][j] == -1)
            {
                cout << hall_names[i];
                cout << "| " << slot_times[j] << endl;
                count++;
            }
        }
    }
    if (count == 0)
    {
        cout << "\nNo free halls!";
    }
    else
    {
        cout << "\nTotal free halls: " << count;
    }
}

/// menu display for the program

void adminMenu()
{
    int choice;

    do
    {
        cout << "\n========== ADMIN MENU ==========\n";
        cout << "1. Add Professor\n";
        cout << "2. Remove Professor\n";
        cout << "3. Display All Professors\n";
        cout << "4. Display Hall Timetable\n";
        cout << "5. Display All Bookings\n";
        cout << "6. Search Free Halls\n";
        cout << "7. Cancel Any Booking\n";
        cout << "8. View Booking History\n";
        cout << "9. Check Hall Availability\n";
        cout << "0. Logout\n";

        cout << "\nEnter your choice: ";

        while (!(cin >> choice))
        {
            cout << "Invalid input! Enter numbers only: ";
            cin.clear();
            cin.ignore(1000, '\n');
        }

        switch (choice)
        {
        case 1:
            addProfessor();
            break;

        case 2:
            removeProfessor();
            break;

        case 3:
            displayProfessor(professor_names);
            break;

        case 4:
            displayTimetable();
            break;

        case 5:
            displayAllBookings();
            break;

        case 6:
            SearchFreeHalls();
            break;

        case 7:
            AdminCancel();
            break;

        case 8:
            displayBookingHistory();
            break;

        case 9:
        {
            int hall, slot;

            cout << "\nEnter Hall No (1-3): ";

            while (!(cin >> hall))
            {
                cout << "Invalid input! Enter numbers only: ";
                cin.clear();
                cin.ignore(1000, '\n');
            }
            cout << "\nEnter Slot No : ";

            while (!(cin >> slot))
            {
                cout << "Invalid input! Enter numbers only: ";
                cin.clear();
                cin.ignore(1000, '\n');
            }

            IsHallFree(hall, slot);
            break;
        }

        case 0:
            cout << "\nAdmin logged out.\n";
            break;

        default:
            cout << "\nInvalid choice! Try again.\n";
        }

    } while (choice != 0);
}

void professorMenu(int professorIndex)
{
    int choice;

    do
    {
        cout << "\n========== PROFESSOR MENU ==========\n";
        cout << "1. Book a Hall\n";
        cout << "2. View My Bookings\n";
        cout << "3. Cancel My Booking\n";
        cout << "4. View Hall Timetable\n";
        cout << "5. Search Free Halls\n";
        cout << "0. Logout\n";

        cout << "\nEnter your choice: ";

        while (!(cin >> choice))
        {
            cout << "Invalid input! Enter numbers only: ";
            cin.clear();
            cin.ignore(1000, '\n');
        }

        switch (choice)
        {
        case 1:
            bookHall(professorIndex);
            break;

        case 2:
            DisplaymyHalls(professorIndex);
            break;

        case 3:
            CancelmyBooking(professorIndex);
            break;

        case 4:
            displayTimetable();
            break;

        case 5:
            SearchFreeHalls();
            break;

        case 0:
            cout << "\nProfessor logged out.\n";
            break;

        default:
            cout << "\nInvalid choice! Try again.\n";
        }

    } while (choice != 0);
}

int main()
{
    int choice;

    loadProfessor();
    loadBookings();
    do
    {
        cout << "\n====================================\n";
        cout << "       HALLSYNC BOOKING SYSTEM\n";
        cout << "====================================\n";

        cout << "1. Admin Login\n";
        cout << "2. Professor Login\n";
        cout << "0. Exit Program\n";
        cout << "\nEnter Your choice:  ";

        while (!(cin >> choice))
        {
            cout << "Invalid input! Enter numbers only: ";
            cin.clear();
            cin.ignore(1000, '\n');
        }

        switch (choice)
        {
        case 1:
            if (loginAdmin())
            {
                cout << "\nAdmin Login Successful!\n";
                adminMenu();
            }
            else
            {
                cout << "\nIncorrect Admin Password!\n";
            }
            break;

        case 2:
        {
            int professorIndex = loginProfessor();

            if (professorIndex != -1)
            {
                cout << "\nProfessor Login Successful!\n";
                cout << "Welcome, " << professor_names[professorIndex] << "!\n";
                professorMenu(professorIndex);
            }
            else
            {
                cout << "\nInvalid ID or Password!\n";
            }
            break;
        }

        case 0:
            cout << "\nThank you for using HallSync!\n";
            break;

        default:
            cout << "\nInvalid choice! Try again.\n";
        }

    } while (choice != 0);

    return 0;
}