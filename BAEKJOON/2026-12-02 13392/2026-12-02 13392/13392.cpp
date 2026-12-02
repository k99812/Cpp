#include<iostream>
#include<algorithm>
#include<vector>
#include<string>

using namespace std;

int n;
vector<int> arr, target;
vector<vector<int>> dp;

int dfs(int idx, int rot)
{
	if (idx == n) return 0;

	int& ret = dp[idx][rot];
	if (ret != -1) return ret;

	int cur = (arr[idx] + rot) % 10;

	int left = (target[idx] - cur + 10) % 10;
	int leftCost = left + dfs(idx + 1, (rot + left) % 10);

	int right = (10 - left) % 10;
	int rightCost = right + dfs(idx + 1, rot);

	return ret = min(leftCost, rightCost);
}

int main()
{
	cin >> n;
	arr.assign(n, 0);
	target.assign(n, 0);
	dp.assign(n, vector<int>(10, -1));

	string s;
	cin >> s;
	for (int j = 0; j < n; j++)
	{
		arr[j] = s[j] - '0';
	}

	cin >> s;
	for (int j = 0; j < n; j++)
	{
		target[j] = s[j] - '0';
	}

	cout << dfs(0, 0) << "\n";

	return 0;
}