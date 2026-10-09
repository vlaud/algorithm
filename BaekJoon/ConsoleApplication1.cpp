#include <iostream>
#include <vector>

using namespace std;
class Sol
{
public:
	static inline int MAXX = 5e6;
	static inline vector<int> primes = []()
		{
			vector<int> nums(MAXX, 1);
			nums[0] = nums[1] = 0;

			for (int i = 4; i < MAXX; i += 2) nums[i] = 0;
			for (int i = 3; i * i < MAXX; i += 2)
			{
				if (!nums[i]) continue;

				int j = i * i;
				while (j < MAXX)
				{
					nums[j] = 0;
					j += i * 2;
				}
			}

			for (int i = 3; i < MAXX; i++) nums[i] += nums[i - 1];
			return nums;
		}();
	int countPrimes(int n)
	{
		if (n < 3) return 0;
		return primes[n - 1];
	}
private:
};
int main()
{
	Sol sol;
	int n;
	cin >> n;
	cout << sol.countPrimes(n);
	return 0;
}