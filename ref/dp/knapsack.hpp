// Knapsack: dp[c] = best result with capacity c, one row, item by item.
//
// Each item once:       c from high to low, so dp[c - w] is still from before
//                       this item.
// Items reusable:       c from low to high, so dp[c - w] may already use it.
// Count combinations:   items outside, amounts inside. {1,2} = {2,1}
// Count orderings:      amounts outside, items inside. {1,2} != {2,1}
// Cost: O(items * capacity). That is polynomial in the capacity's VALUE, so it
// is useless for capacities like 10^9.
#pragma once
#include "../../leetcode.h"

struct Item {
    int weight, value;
};

int knapsack01(const vector<Item>& items, int capacity) {
    vector<int> dp(capacity + 1);
    for (auto [w, v] : items)
        for (int c = capacity; c >= w; c--) dp[c] = max(dp[c], dp[c - w] + v);
    return dp[capacity];
}

int knapsackUnbounded(const vector<Item>& items, int capacity) {
    vector<int> dp(capacity + 1);
    for (auto [w, v] : items)
        for (int c = w; c <= capacity; c++) dp[c] = max(dp[c], dp[c - w] + v);
    return dp[capacity];
}

// Up to count[i] copies of item i. Bundle the copies as 1, 2, 4, ..., rest:
// every amount up to count[i] can be formed, with only log(count) items.
int knapsackBounded(const vector<Item>& items, const vector<int>& count,
                    int capacity) {
    vector<Item> bundles;
    for (int i = 0; i < (int)items.size(); i++) {
        for (int left = count[i], k = 1; left > 0; k *= 2) {
            int take = min(k, left);
            bundles.push_back({items[i].weight * take, items[i].value * take});
            left -= take;
        }
    }
    return knapsack01(bundles, capacity);
}

// 322. Fewest coins, -1 if impossible.
int coinChange(const vector<int>& coins, int amount) {
    vector<int> dp(amount + 1, amount + 1);  // amount + 1 = impossible
    dp[0] = 0;
    for (int coin : coins)
        for (int c = coin; c <= amount; c++)
            dp[c] = min(dp[c], dp[c - coin] + 1);
    return dp[amount] > amount ? -1 : dp[amount];
}

// 518. Coin Change II: order does not matter.
long long countCombinations(const vector<int>& coins, int amount) {
    vector<long long> dp(amount + 1);
    dp[0] = 1;
    for (int coin : coins)
        for (int c = coin; c <= amount; c++) dp[c] += dp[c - coin];
    return dp[amount];
}

// 377. Combination Sum IV: order matters.
long long countOrderings(const vector<int>& coins, int amount) {
    vector<long long> dp(amount + 1);
    dp[0] = 1;
    for (int c = 1; c <= amount; c++)
        for (int coin : coins)
            if (coin <= c) dp[c] += dp[c - coin];
    return dp[amount];
}
