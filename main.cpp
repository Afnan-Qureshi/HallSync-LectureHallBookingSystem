#include <iostream>
#include <fstream>
using namespace std;

//Constants and global variables
const int total_halls = 3;
const int total_slots = 4;
const int total_professors = 100;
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

    
//-1 = free, otherwise stores professor ID
int booking[total_halls][total_slots];


void DisplaymyHalls(int ProfessorID){
    bool flag = 0;
    cout<<"\n======MY HALLS======\n";
    for (int i = 0; i <= total_halls - 1; i++){ // rows
        for (int j = 0; j <= total_slots - 1; j++){ // columns
            if (booking[i][j] == ProfessorID){
                cout<<"\nHall: "<<hall_names[i];
                cout<<"\nTime: "<<slot_times[j];
                flag = 1;
            }
        }
    }
    if (flag == 0){
        cout<<"\nNo Halls Booked";
    }
}

void CancelmyBooking(int ProfessorID){
    char choice;
    bool flag = false;
    for (int i = 0; i < total_halls; i++){
        for (int j = 0; j < total_slots; j++){
            if (booking[i][j] == ProfessorID){
                flag = true;
                cout<<"\nBooking found at "<<hall_names[i]<<" At "<<slot_times[j];
                cout<<"\nWould you like to cancel (y/n)? ";
                cin>>choice;
                while (choice != 'y' && choice != 'Y' && choice != 'n' && choice != 'N'){
                    cout<<"\nEnter correct value: ";
                    cin>>choice;
                }
                if (choice == 'y' || choice == 'Y'){
                    AppendHistory(ProfessorID, i, j, "Cancelled");
                    booking[i][j] = -1;
                    saveBookings();
                    cout << "\nCancelled!\n";
                }
                return;
            }
        }
    }

    if (!flag){
        cout<<"\nNo Bookings found";
    }
    else{
        cout << "\nNo booking cancelled.";
    }
}

void IsHallFree(int Hall, int Slot){
    if(Hall < 1 || Hall > total_halls || Slot < 1 || Slot > total_slots){
        cout<<"\nInvalid Hall or Slot!\n";
        return;
    }
    Hall--;
    Slot--;
    if(booking[Hall][Slot] == -1){
        cout<<"\nHall is free!\n";
    }else{
        cout<<"\nHall is occupied";
    }
}

void displayBookingHistory(){
    string line;
    ifstream file("history.txt"); //File Name
    if(!file){
        cout<<"\nNo History Found"; //No file created
        return;
    }
    while(!file.eof()){ //Reads the entire file and outputs, leaves random lines if any in file
        getline(file, line);
        if(line == ""){
            continue;
        }
        cout<<line<<endl;
    }
    file.close();
}

void AppendHistory(int professorID, int Hall, int Slot, string action){
    ofstream file("history.txt", ios::app); //Opening in append mode, so it doesnt create a new file with same name
    if(!file){
        cout<<"\nError Opening File\n";
        return;
    }
    file<<"Professor ID: "<<professor_ids[professorID];
    file<<"| Name: "<<professor_names[professorID];
    file<<"| Hall: "<<hall_names[Hall];
    file<<"| Time: "<<slot_times[Slot];
    file<<"| Action: "<<action;
    file<<endl;
    file.close();
}

void AdminCancel(){
    char choice;
    int Slot, Hall;
    cout<<"\nEnter Hall (slot 1-3): "; cin>>Hall;
    while (Hall < 1 || Hall > 3){ //Invalid Hall is chosen
        cout << "\nIncorrect Hall chosen!";
        cout << "\nEnter Hall (1-3): ";
        cin >> Hall;
    }
    cout<<"Enter Time Slot (slot 1-4): "; cin>>Slot;
    while (Slot < 1 || Slot > 4){ //Invalid Time slot is chosen
        cout << "\nIncorrect Time Slot chosen!";
        cout << "\nEnter Time Slot (1-4): ";
        cin >> Slot;
    }
    if(booking[Hall-1][Slot-1] != -1){
        cout<<"\nBooking Found!";
        cout<<"\nWould you like to cancel? (y/n)"; cin>>choice;
        do{ //Invalid choice
            if(choice != 'y' && choice != 'Y' && choice != 'n' && choice != 'N'){
            cout<<"\nError, Input correct value: "; cin>>choice;
            }
        }while(choice != 'y' && choice != 'Y' && choice != 'n' && choice != 'N');
        if(choice == 'y' || choice == 'Y'){
            int professorIndex = booking[Hall-1][Slot-1];
            booking[Hall-1][Slot-1] = -1;
            saveBookings();
            cout<<"\nBooking Removed";
            AppendHistory(professorIndex, Hall-1, Slot-1, "Cancelled");
        }
    }else{
        cout<<"\nNo Booking found under that given hall and time slot";
    }
}

bool MeetsCapacity(const int* hallcapacities, int hall, int minimumCapacity){
    if (*(hallcapacities + hall) >= minimumCapacity){
        return 1; //Sufficient Space
    }else{
        return 0;//Not enough space required
    }
}

void SearchFreeHalls(){
    int count = 0;
    cout<<"\n======FREE HALLS======";
    for(int i = 0; i <= total_halls -1; i++){
        for(int j = 0; j <= total_slots -1; j++){
            if(booking[i][j] == -1){
                cout<<hall_names[i];
                cout<<"| "<<slot_times[j]<<endl;
                count++;
            }
        }
    }
    if(count == 0){
        cout<<"\nNo free halls!";
    }else{
        cout<<"\nTotal free halls: "<<count;
    }
}

int main(){
    return 0;
}