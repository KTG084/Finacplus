#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
#include <iomanip>
using namespace std;

class OptimalUnitsFinder {
public:
    struct Result {
        vector<int> units;
        int sum;
        double average;
        bool found;
    };
    
    Result findOptimalUnits(vector<int>& units, int targetCount = 6, int maxSum = 100) {
        Result result;
        result.found = false;
        result.sum = INT_MAX;

        vector<int> combination(targetCount);
        findCombinations(units, combination, 0, 0, targetCount, maxSum, result);

        if (result.found) {
            result.average = static_cast<double>(result.sum) / targetCount;
        }

        return result;
    }

private:
    void findCombinations(vector<int>& units, vector<int>& combination,
                          int start, int index, int targetCount,
                          int maxSum, Result& result) {
        
        if (index == targetCount) {
            int s = 0;
            for (int v : combination) s += v;

            if (s < maxSum && s < result.sum) {
                result.sum = s;
                result.units = combination;
                result.found = true;
            }
            return;
        }

        for (int i = start; i < units.size(); i++) {
            combination[index] = units[i];
            findCombinations(units, combination, i + 1, index + 1,
                             targetCount, maxSum, result);
        }
    }
};

int main() {
    OptimalUnitsFinder finder;

    cout << "=== Test Case 1 ===" << endl;
    vector<int> units1 = {1, 2, 5, 10, 20, 50};
    auto result1 = finder.findOptimalUnits(units1, 6, 100);

    if (result1.found) {
        cout << "Best combination: ";
        for (int u : result1.units) cout << u << " ";
        cout << endl;

        cout << "Sum: " << result1.sum << endl;
        cout << "Average: " << fixed << setprecision(2) << result1.average << endl;

        cout << "\nVerification: ";
        for (int i = 0; i < result1.units.size(); i++) {
            cout << result1.units[i];
            if (i < result1.units.size() - 1) cout << "+";
        }
        cout << " = " << result1.sum << endl;
    } else {
        cout << "No valid combination found!" << endl;
    }

    cout << "\n=== Test Case 2 ===" << endl;
    vector<int> units2 = {1, 2, 3, 5, 8, 10, 15, 20, 25};
    auto result2 = finder.findOptimalUnits(units2, 6, 100);

    if (result2.found) {
        cout << "Best combination: ";
        for (int u : result2.units) cout << u << " ";
        cout << endl;

        cout << "Sum: " << result2.sum << endl;
        cout << "Average: " << fixed << setprecision(2) << result2.average << endl;
    }

    cout << "\n=== Test Case 3 (Problem Example) ===" << endl;
    cout << "Example shows: 1, 2, 5, 10, 20, 50" << endl;
    cout << "1: 1 unit used" << endl;
    cout << "2: 2 units used (1+1)" << endl;
    cout << "3: 1+2 = 2 units used" << endl;
    cout << "4: 2+2 = 2 units used" << endl;
    cout << "98: 1+2+5+20+20+50 = 6 units used" << endl;
    cout << "99: 2+2+5+20+20+50 = 6 units used, AVG = 3.4" << endl;

    vector<int> example = {1, 2, 5, 10, 20, 50};
    cout << "\nSmallest 6 units: ";
    int s = 0;

    for (int u : example) {
        cout << u << " ";
        s += u;
    }

    cout << "\nSum: " << s << endl;
    cout << "Average: " << fixed << setprecision(2) << (double)s / 6 << endl;

    return 0;
}
