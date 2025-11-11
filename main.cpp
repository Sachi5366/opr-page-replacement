// optimal_pr.cpp
// Optimal (OPR) Page Replacement Algorithm
// Compile: g++ -std=c++17 optimal_pr.cpp -o optimal_pr
// Run: ./optimal_pr
//
// Interactive program: enter number of frames, number of references, then the reference sequence.
// The program displays frame contents after each reference and prints total faults & hits.

#include <bits/stdc++.h>
using namespace std;

// Find index in frames to replace using Optimal strategy
int findOptimalReplaceIndex(const vector<int>& frames, const vector<int>& refs, int curPos) {
    int n = frames.size();
    int farthestPos = -1;
    int replaceIndex = -1;

    for (int i = 0; i < n; ++i) {
        int page = frames[i];
        int j;
        // Search for next use of page after curPos
        for (j = curPos + 1; j < (int)refs.size(); ++j) {
            if (refs[j] == page) {
                if (j > farthestPos) {
                    farthestPos = j;
                    replaceIndex = i;
                }
                break;
            }
        }
        // If page not found in future, choose it immediately
        if (j == (int)refs.size()) {
            return i; // optimal: not used again -> replace this
        }
    }
    // If all pages are used again, replace the one with farthest next use
    if (replaceIndex == -1) {
        // This can happen if frames empty or refs empty; fallback to 0
        return 0;
    }
    return replaceIndex;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cout << "Optimal Page Replacement (OPR) Simulation\n";
    int framesCount;
    cout << "Enter number of frames: ";
    if (!(cin >> framesCount) || framesCount <= 0) {
        cerr << "Invalid number of frames.\n";
        return 1;
    }

    int refCount;
    cout << "Enter number of page references: ";
    if (!(cin >> refCount) || refCount <= 0) {
        cerr << "Invalid number of references.\n";
        return 1;
    }

    vector<int> refs(refCount);
    cout << "Enter the reference string (space separated):\n";
    for (int i = 0; i < refCount; ++i) cin >> refs[i];

    vector<int> frames;            // current frames (size <= framesCount)
    vector<bool> present(100000, false); // presence boolean (page values assumed non-negative; small memory for common inputs)
    int faults = 0, hits = 0;

    cout << "\nStep-by-step simulation:\n";
    cout << "Ref\tFrames\t\tStatus\n";
    cout << "----------------------------------------\n";

    for (int i = 0; i < refCount; ++i) {
        int page = refs[i];
        // Check hit
        bool isHit = false;
        for (int f : frames) if (f == page) { isHit = true; break; }

        if (isHit) {
            ++hits;
            // print frames
            cout << page << "\t";
            for (int f : frames) {
                cout << f << " ";
            }
            // pad for alignment
            for (int k = framesCount - frames.size(); k > 0; --k) cout << "_ ";
            cout << "\tHit\n";
        } else {
            ++faults;
            // if free frame available, insert at end
            if ((int)frames.size() < framesCount) {
                frames.push_back(page);
            } else {
                // find optimal frame to replace
                int idx = findOptimalReplaceIndex(frames, refs, i);
                frames[idx] = page;
            }
            cout << page << "\t";
            for (int f : frames) cout << f << " ";
            for (int k = framesCount - frames.size(); k > 0; --k) cout << "_ ";
            cout << "\tFault\n";
        }
    }

    cout << "----------------------------------------\n";
    cout << "Total references: " << refCount << "\n";
    cout << "Page faults     : " << faults << "\n";
    cout << "Page hits       : " << hits << "\n";
    double faultRate = (double)faults / refCount * 100.0;
    cout << "Fault rate      : " << fixed << setprecision(2) << faultRate << "%\n";

    return 0;
}
