#include <bits/stdc++.h>
using namespace std;

using int64 = long long;

vector<pair<int64,int64>> mergeIntervals(vector<pair<int64,int64>> &intervals) {
    if (intervals.empty()) return {};

    sort(intervals.begin(), intervals.end());
    vector<pair<int64,int64>> merged;
    merged.push_back(intervals[0]);

    for (int i = 1; i < intervals.size(); i++) {
        auto &last = merged.back();
        auto &cur  = intervals[i];

        if (cur.first <= last.second + 1) { 
            // Overlapping or touching → merge
            last.second = max(last.second, cur.second);
        } else {
            merged.push_back(cur);
        }
    }
    return merged;
}

bool isFresh(const vector<pair<int64,int64>> &intervals, int64 x) {
    int lo = 0, hi = intervals.size() - 1;

    while (lo <= hi) {
        int mid = (lo + hi) / 2;

        if (x < intervals[mid].first) hi = mid - 1;
        else if (x > intervals[mid].second) lo = mid + 1;
        else return true; // inside range
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<pair<int64,int64>> ranges;
    vector<int64> ids;

    string line;

    // ---- READ RANGES UNTIL BLANK LINE ----
    while (true) {
        if (!getline(cin, line)) break;    // EOF
        if (line.size() == 0) break;       // blank line → stop reading ranges

        long long a, b;
        char dash;
        stringstream ss(line);
        ss >> a >> dash >> b;
        ranges.push_back({a, b});
    }

    while (true) {
        if (!getline(cin, line)) break;
        if (line.size() == 0) continue;
        ids.push_back(stoll(line));
    }

    auto merged = mergeIntervals(ranges);

    long long freshCount = 0;
    for (auto x : ids) {
        if (isFresh(merged, x)) freshCount++;
    }

    cout << freshCount << "\n";
    return 0;
}

