#include<iostream>
#include<algorithm>
#include<vector>

using namespace std;

struct Node
{
	int h, c;

	bool operator<(const Node& other) const
	{
		if (h == other.h) return c < other.c;
		return h < other.h;
	}
};

int n, s;
vector<Node> arr;
vector<int> dp;

int main()
{
	cin >> n >> s;
	arr.assign(n + 1, {});
	dp.assign(n + 1, 0);

	for (int i = 1; i <= n; i++)
	{
		cin >> arr[i].h >> arr[i].c;
	}
	
	sort(arr.begin() + 1, arr.end());

	int left = 0;
	for (int right = 1; right <= n; right++)
	{
		while (left + 1 < right && arr[left + 1].h <= arr[right].h - s)
		{
			left++;
		}

		dp[right] = max(dp[right - 1], dp[left] + arr[right].c);
	}

	cout << dp[n] << "\n";

	return 0;
}