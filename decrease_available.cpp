
#include <iostream>
#include <vector>
using namespace std;

bool isSafe(int n, int m,
            vector<vector<int>> alloc,
            vector<vector<int>> need,
            vector<int> avail) {

    vector<int> work = avail;
    vector<bool> finish(n, false);
    vector<int> safeSeq;

    int count = 0;

    while (count < n) {
        bool found = false;

        for (int i = 0; i < n; i++) {

            if (!finish[i]) {
                bool canFinish = true;

                for (int j = 0; j < m; j++) {
                    if (need[i][j] > work[j]) {
                        canFinish = false;
                        break;
                    }
                }

                if (canFinish) {
                    for (int j = 0; j < m; j++)
                        work[j] += alloc[i][j];

                    finish[i] = true;
                    safeSeq.push_back(i);
                    count++;
                    found = true;
                }
            }
        }

        if (!found)
            return false;
    }

    cout << "\nSafe Sequence: ";

    for (int i = 0; i < n; i++)
        cout << "P" << safeSeq[i] << " ";

    return true;
}

int main() {
    int n, m;

    cout << "Enter number of processes: ";
    cin >> n;

    cout << "Enter number of resource types: ";
    cin >> m;

    vector<vector<int>> alloc(n, vector<int>(m));
    vector<vector<int>> max(n, vector<int>(m));
    vector<vector<int>> need(n, vector<int>(m));

    vector<int> avail(m), removed(m);

    cout << "\nEnter Allocation Matrix:\n";
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            cin >> alloc[i][j];

    cout << "\nEnter Max Matrix:\n";
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            cin >> max[i][j];

    cout << "\nEnter Available Resources:\n";
    for (int j = 0; j < m; j++)
        cin >> avail[j];

    cout << "\nEnter Resources to Remove:\n";
    for (int j = 0; j < m; j++)
        cin >> removed[j];

    // Calculate Need
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {

            if (alloc[i][j] > max[i][j] ||
                avail[j] < 0 || removed[j] < 0) {
                cout << "Invalid input!";
                return 1;
            }

            need[i][j] = max[i][j] - alloc[i][j];
        }
    }

    // Check whether resources can be removed
    for (int j = 0; j < m; j++) {

        if (removed[j] > avail[j]) {
            cout << "\nCannot remove resources!";
            cout << "\nNot enough available resources.";
            return 0;
        }
    }

    // Decrease Available
    for (int j = 0; j < m; j++)
        avail[j] -= removed[j];

    cout << "\nNew Available Resources: ";

    for (int j = 0; j < m; j++)
        cout << avail[j] << " ";

    cout << "\n";

    // Check system safety
    if (isSafe(n, m, alloc, need, avail))
        cout << "\nResource removal is SAFE.";
    else
        cout << "\nResource removal is UNSAFE. Reject removal.";

    return 0;
}
