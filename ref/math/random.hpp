// Randomized building blocks. The usual question is "prove it's uniform".
//
// Use mt19937 and uniform_int_distribution. rand() % n is slightly biased and
// has few bits.
#pragma once
#include "../../leetcode.h"

mt19937 rng(random_device{}());

int randomInt(int lo, int hi) {  // uniform in [lo, hi], both included
    return uniform_int_distribution(lo, hi)(rng);
}

// 384. Fisher-Yates shuffle. Position i gets any of the i + 1 values left,
// so each of the n! orders has probability 1/n * 1/(n-1) * ... * 1.
// Swapping with ANY index instead is a classic bug: n^n equally likely paths
// can't be spread evenly over n! orders.
void shuffleArray(vector<int>& a) {
    for (int i = (int)a.size() - 1; i > 0; i--) swap(a[i], a[randomInt(0, i)]);
}

// 382 / 398. Reservoir sampling: k random items from a stream of unknown
// length. Item number i (from 1) enters with probability k/i. An item inside
// survives step i with probability 1 - k/i * 1/k = (i-1)/i, so after n items
// everyone is in with probability k/n.
vector<int> reservoirSample(const vector<int>& stream, int k) {
    vector<int> res;
    int seen = 0;
    for (int x : stream) {
        seen++;
        if ((int)res.size() < k) res.push_back(x);
        else if (int j = randomInt(0, seen - 1); j < k) res[j] = x;
    }
    return res;
}

// 528. Pick index i with probability weight[i] / total: throw a dart at the
// prefix sums and binary search where it landed. Weights are positive.
struct WeightedPicker {
    vector<int> prefix;

    explicit WeightedPicker(const vector<int>& w) : prefix(w.size()) {
        partial_sum(w.begin(), w.end(), prefix.begin());
    }
    int pick() const {
        int dart = randomInt(1, prefix.back());
        return ranges::lower_bound(prefix, dart) - prefix.begin();
    }
};
