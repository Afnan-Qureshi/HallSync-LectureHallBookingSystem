#include <iostream>
#include <fstream>
#include <string>

using namespace std;
// declaration of global variables,constants and arrays
const int TOTAL_HALLS = 3;
const int TOTAL_SLOTS = 4;
const int MAX_PROFESSORS = 100;
const string Adminpassword ="admin123";

int professorIDs[MAX_PROFESSORS];
string professorNames[MAX_PROFESSORS];
string professorPasswords[MAX_PROFESSORS];
int professorCount = 0;

string hallNames[TOTAL_HALLS] = {"Hall A", "Hall B", "Hall C"};
int hallCapacity[TOTAL_HALLS] = {100, 80, 60};
string slotTimes[TOTAL_SLOTS] = {"8:30", "10:00", "11:30", "1:00"};

// -1 means FREE; otherwise store a professor array index
int booking[TOTAL_HALLS][TOTAL_SLOTS];

int loginProfessor(){
    int id;
    string password;
    cout<<"Enter id to login: ";
    cin>>id;
    cout<<"Enter password to login: ";
    cin>>password;
    for(int i = 0;i <= professorCount-1;i++){
        if(password == professorPasswords[i] && id == professorIDs[i]){
            return i;
        }
    }

    return -1;

}

bool loginAdmin(){
    string admin_password;
    cout<<"Enter password";
    cin>>admin_password;
    if(admin_password == Adminpassword){
        return true;
    }
    return false;
}
