#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

class Segtree
{
public:
    Segtree(int n) : n(n), lazy(4 * n), sums(4 * n), squaredSums(4 * n) {}

    void updateRange(int l, int r)
    {
        updateRange(1, 0, n - 1, l, r);
    }

    int getTreeSqsums()
    {
        return squaredSums[1];
    }
private:
    const int n;
    vector<long> lazy, sums, squaredSums;

    void updateRange(int i, int start, int end, int l, int r)
    {
        propagate(i, start, end);

        if (end < l || r < start) return;

        if (l <= start && end <= r)
        {
            lazy[i] = 1;
            propagate(i, start, end);
            return;
        }

        const int m = start + (end - start) / 2;
        updateRange(i * 2, start, m, l, r);
        updateRange(i * 2 + 1, m + 1, end, l, r);
        sums[i] = sums[i * 2] + sums[i * 2 + 1];
        squaredSums[i] = squaredSums[i * 2] + squaredSums[i * 2 + 1];
    }

    void propagate(int i, int l, int r)
    {
        if (lazy[i] == 0) return;
        const int gap = r - l + 1;

        squaredSums[i] += 2 * lazy[i] * sums[i] + lazy[i] * lazy[i] * gap;
        sums[i] += lazy[i] * gap;
        if (l != r)
        {
            lazy[i * 2] += lazy[i];
            lazy[i * 2 + 1] += lazy[i];
        }
        lazy[i] = 0;
    }
};
class Solution {
public:
    int sumCounts(vector<int>& nums) {
        const int n = nums.size();
        int res = 0;
        unordered_map<int, int> mp;
        Segtree seg(n);

        for (int i = 0; i < n; i++)
        {
            const int l = mp.contains(nums[i]) ? mp[nums[i]] + 1 : 0;
            seg.updateRange(l, i);
            mp[nums[i]] = i;
            res = (res + seg.getTreeSqsums());
        }

        return res;
    }
};

int main()
{
    Solution sol;
    vector<int> nums = {1,2,1};
    sol.sumCounts(nums);
    return 0;
}