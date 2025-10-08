#include <iostream>
#include <vector>

using namespace std;

vector<pair<int, int>> sequenceThinning(const vector<pair<int, int>>& inputSequence, int n)
{
    if (n <= 2)
    {
        throw invalid_argument("n must be greater than 2");
    }

    if (inputSequence.empty())
    {
        throw invalid_argument("Input sequence cannot be empty");
    }

    vector<pair<int, int>> resultSequence;

    int startSubsequence = 1; // counter of the number of characters in the current subsequence

    for (int i = 0; i < inputSequence.size(); i++)
    {
        // adding the first or last element of the sequence
        if (i == 0 || i == inputSequence.size() - 1)
        {
            resultSequence.push_back(inputSequence[i]);
        }
        // processing the rest
        else
        {
            // adding the last element to the subsequences
            if (inputSequence[i + 1].second != inputSequence[i].second)
            {
                resultSequence.push_back(inputSequence[i]);
            }
            // adding the first element to the subsequences
            else if (inputSequence[i].second != inputSequence[i - 1].second)
            {
                resultSequence.push_back(inputSequence[i]);
                startSubsequence = 1; // new sub-sequence, the counter is being reset
            }
            else
            {
                // if the sequence continues, process every n-th
                if (startSubsequence % n == 0)
                {
                    resultSequence.push_back(inputSequence[i]);
                }
            }
        }
        startSubsequence++;
    }
    return resultSequence;
}

void printSequence(const vector<pair<int, int>>& inputSequence)
{
    for (const auto& p : inputSequence)
    {
        cout << "(" << p.first << ", " << p.second << ") ";
    }
    cout << endl;
}

int main() 
{

    vector<pair<int, int>> inputSequence = {
        {1, 10}, {2, 11}, {3, 11}, {4, 11}, {5, 11},
        {6, 10}, {7, 11}, {8, 11}, {9, 11}, {10, 11}, {11, 10}
    };

    cout << "Input Sequence:" << endl;
    printSequence(inputSequence);

    try 
    {
        vector<pair<int, int>> result3 = sequenceThinning(inputSequence, 3);
        cout << "\nThe result for n = 3:" << endl;
        printSequence(result3);
    }
    catch (const invalid_argument& e) 
    {
        cerr << "Error for n=3: " << e.what() << endl;
    }

    try 
    {
        vector<pair<int, int>> result4 = sequenceThinning(inputSequence, 4);
        cout << "\nThe result for n = 4:" << endl;
        printSequence(result4);
    }
    catch (const invalid_argument& e) 
    {
        cerr << "Error for n=4: " << e.what() << endl;
    }

    // handling erroneous scenarios
    try 
    {
        auto emptyResult = sequenceThinning({}, 3); // empty sequence
    }
    catch (const invalid_argument& e) 
    {
        cerr << "\nError with empty sequence: " << e.what() << endl;
    }

    try 
    {
        auto invalidN = sequenceThinning(inputSequence, 1); // n <= 2
    }
    catch (const invalid_argument& e) 
    {
        cerr << "Error with invalid n: " << e.what() << endl;
    }

    return 0;
}