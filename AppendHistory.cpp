#include <iostream>
#include <fstream>
using namespace std;

//Constants and global variables (Used in Zunnoran's part of program)
const int TotalHalls = 3;
const int TotalSlots = 4;
const int Maxprofessors = 100;

int professorIDs[Maxprofessors];
string professorNames[Maxprofessors];

int professorCount = 0;

string hallNames[TotalHalls] ={"Hall A", "Hall B", "Hall C"};

int hallCapacity[TotalHalls] ={100, 80, 60};

string slotTimes[TotalSlots] ={"8:00", "10:30", "11:30", "12:30"};

//-1 = free, otherwise stores professor ID
int booking[TotalHalls][TotalSlots];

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
    }
    file<<"Professor ID: "<<professorIDs[professorID];
    file<<"| Name: "<<professorNames[professorID];
    file<<"| Hall: "<<hallNames[Hall];
    file<<"| Time: "<<slotTimes[Slot];
    file<<"| Action: "<<action;
    file<<endl;
    file.close();
}

int main(){
    displayBookingHistory();
    return 0;
}