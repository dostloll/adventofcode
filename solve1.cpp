#include <bits/stdc++.h>
using namespace std;

struct Range {
    unsigned long long start, end;
};

int main() {
    vector<Range> ranges;
    unsigned long long a, b;
    while (cin >> a) {
        char dash;
        cin >> dash >> b;
        ranges.push_back({a, b});
    }

    // Sort by start
    sort(ranges.begin(), ranges.end(), [](Range &x, Range &y){ return x.start < y.start; });

    vector<Range> merged;
    for (auto &r : ranges) {
        if (!merged.empty() && merged.back().end >= r.start - 1) {
            merged.back().end = max(merged.back().end, r.end);
        } else {
            merged.push_back(r);
        }
    }

    unsigned long long total = 0;
    for (auto &r : merged) {
        total += r.end - r.start + 1;
    }

    cout << total << "\n";
}

