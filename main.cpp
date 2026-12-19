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

int main()
{

    return 0;
}