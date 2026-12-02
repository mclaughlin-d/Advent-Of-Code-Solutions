#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <iterator>
#include <algorithm>


using namespace std;

map<int, int> valuesToCounts;

int main()
{
    string line;

    ifstream myfile("input.txt");
    if (myfile.is_open()) {
        while(getline(myfile, line)) {
            int value = stoi(line);

            if (valuesToCounts.find(value) == valuesToCounts.end()) {
                valuesToCounts.insert({value, 1});
            } else {
                valuesToCounts[value] += 1;
            }
        }
    }

    vector<pair<int, int>> v(valuesToCounts.begin(), valuesToCounts.end());
    sort(
        v.begin(),
        v.end(),
        [](auto a, auto b) {
            return a.second < b.second;
        }
    );

    auto top = v.back();
    int result = 1;
    for (int i = 0; i < 3; i++) {
        result *= top.first;
        v.pop_back();
        top = v.back();
    }
    cout << "Result (P1): " << result << endl;

    result = 1;
    for (int i = 0; i < 3; i++) {
        result *= v[i].first;
    }
    cout << "Result (P2): " << result << endl;

    return 0;
}