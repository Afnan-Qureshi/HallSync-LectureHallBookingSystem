#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// global variables that are constant throughout the project.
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

int loginProfessor(){
    int id;
    string password;
    cout<<"Enter id to login: ";
    cin>>id;
    cout<<"Enter password to login: ";
    cin>>password;
    for(int i = 0;i <= professor_count-1;i++){
        if(password == professor_passwords[i] && id == professor_ids[i]){
            return i;
        }
    }

    return -1;

}

bool loginAdmin(){
    string admin_password;
    cout<<"Enter password";
    cin>>admin_password;
    if(admin_password == adminPassword){
        return true;
    }
    return false;
}

int searchProfessor(int* IDptr,string* Passwordptr,string* Nameptr,int id,string password,string name){
    for(int i = 0;i < professor_count;i++){
        if(*(IDptr + i) == id && *(Passwordptr + i) == password && *(Nameptr + i) == name){
            return i;
        }     
    }
    return -1;
}

void addProfessor(){
    int id;
    string password,name;
    if(professor_count >= total_professors){
        cout<<"ERROR: Maximum number of professor reached";
        return;
    }
    else{
        cout<<"Enter professor name: ";
        cin>>name;
        cout<<"enter professor password: ";
        cin>>password;
        cout<<"enter professor id: ";
        cin>>id;
        for(int i = 0;i <= professor_count - 1;i++){
            if(professor_ids[i] == id){
                cout<<"id already present,cannot use inputted id";
                return;
            }
        }
        professor_names[professor_count] = name;
        professor_passwords[professor_count] = password;
        professor_ids[professor_count] = id;
        professor_count++;    
    }    
                    
}

void removeProfessor(){
    if(professor_count <= 0){
        cout<<"ERROR: No professors left to remove";
        return;
    }
    else{
        string password,name;
        int id;
        cout<<"enter name of professor: ";
        cin>>name;
        cout<<"enter password of professor: ";
        cin>>password;
        cout<<"enter id of professor: ";
        cin>>id;
        int removedIndex = -1;
        for(int i = 0;i < professor_count;i++){
            if(name == professor_names[i] && password == professor_passwords[i] && id == professor_ids[i]){
                removedIndex = i;
                break;
            }
        }    
        if(removedIndex == -1){
            cout<<"ERROR: cannot remove";
            return;
        }
        for(int j = removedIndex;j < professor_count -1;j++){
            professor_ids[j] = professor_ids[j + 1];
            professor_names[j] = professor_names[j + 1];
            professor_passwords[j] = professor_passwords[j + 1];
        }
        professor_count--;
    }
}

void displayProfessor(string* Nameptr){
    for(int i = 0;i < professor_count;i++){
        cout<<*(Nameptr + i)<<endl;
    }
}

void saveProfessor(){
    ofstream outfile("professors.txt");
    if(outfile.is_open()){
        for(int i = 0; i < professor_count;i++){
            outfile<<professor_ids[i]<<" ";
            outfile<<professor_names[i]<<" ";
            outfile<<professor_passwords[i]<<endl;
        }
    }
    outfile.close();
}

void loadProfessor(){
    int id;
    string name,password;
    professor_count = 0;
    ifstream infile("professors.txt");
    while(professor_count < total_professors && infile>>id>>name>>password){
        professor_ids[professor_count] = id;
        professor_names[professor_count] = name;
        professor_passwords[professor_count] = password;
        professor_count++;
    }
    infile.close();
}


int main()
{

    return 0;
}