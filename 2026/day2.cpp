#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <iterator>
#include <algorithm>


using namespace std;

vector<char> waypoint_order({
    'r', 'o', 'y', 'g', 'b', 'v'
});

map<char, int> distFromR;
map<char, int> distFromO;
map<char, int> distFromY;
map<char, int> distFromG;
map<char, int> distFromB;
map<char, int> distFromV;

vector<map<char, int> *> maps({
    &distFromR,
    &distFromO,
    &distFromY,
    &distFromG,
    &distFromB,
    &distFromV
});


string test_program = "rybryb";


int waypoint_to_idx(char waypoint) {
    switch(waypoint) {
        case 'r':
            return 0;
        case 'o':
            return 1;
        case 'y':
            return 2;
        case 'g':
            return 3;
        case 'b':
            return 4;
        case 'v':
            return 5;
        default:
            return -1; // Should never be reached
    }

    return -1; // should never be reached
}


void init_distance_maps()
{

    for (int i = 0; i < waypoint_order.size(); i++) {
        char c = waypoint_order[i];
        map<char, int>* mapToInit = maps[i];

        for (int j = 0; j < waypoint_order.size(); j++) {
            int distance = waypoint_to_idx(waypoint_order[j]) - waypoint_to_idx(c);
            if (distance < 0) {
                distance += waypoint_order.size();
            }

            if (i == j) {
                distance = waypoint_order.size();
            }

            mapToInit->insert({
                waypoint_order[j],
                distance
            });
        }
    }
}


int get_distance(char from, char to) {
    return (*maps[waypoint_to_idx(from)])[to];
}


char get_max_choice(char from, map<char, int> countRemaining) {
    int max_distance = 0;
    char max_char = '0'; // this should never be returned
    for (int i = 0; i < waypoint_order.size(); i++) {
        char to = waypoint_order[i];
        bool valid = false;
        for (int j = 0; j < waypoint_order.size(); j++) {
            if (countRemaining[to] > 0) {
                valid = true;
            }
        }

        if (!valid) {
            continue;
        }

        int distance = get_distance(from, to);
        if (distance > max_distance) {
            max_distance = distance;
            max_char = to;
        }
    }

    return max_char;
}


int main()
{
    string line;
    ifstream myfile("input.txt");
    int total_distance = 0;

    init_distance_maps();

    if (!myfile.is_open()) {
        return -1;
    }
    
    getline(myfile, line);

    char currentChar = waypoint_order[0];
    int currentIdx = 0;
    
    while (currentIdx < line.length()) {
        total_distance += get_distance(currentChar, line[currentIdx]);
        currentChar = line[currentIdx];
        currentIdx++;
    }

    cout << "Total distance (P1): " << total_distance << endl;

    map<char, int> program_char_counts;

    for (const char& c : waypoint_order) {
        program_char_counts.insert({c, 0});
    }
    for (const char& c : line) {
        program_char_counts[c] += 1;
    }

    string newProgram;
    int new_distance = 0;
    currentChar = waypoint_order[0];

    int num_used = 0;
    while (num_used < line.length()) {
        char currentChoiceChar = get_max_choice(currentChar, program_char_counts);
        int distance = get_distance(currentChar, currentChoiceChar);

        currentChar = currentChoiceChar;
        program_char_counts[currentChar] -= 1;
        new_distance += distance;
        num_used++;
    }

    cout << "Total distance (P2): " << new_distance << endl;

    return 0;
}