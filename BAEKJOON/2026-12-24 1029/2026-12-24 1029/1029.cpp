#include<iostream>
#include<algorithm>
#include<vector>
#include<string>
#include<bitset>

using namespace std;

const int INF = 1e9;

int n;
vector<vector<int>> cost, dp;

int dfs(int now, int bit)
{
	if (bit == 1 && now == 0) return 0;
	if (now == 0) return INF;

	int& ret = dp[now][bit];
	if (ret != -1) return ret;

	ret = INF;
	int prev = bit ^ (1 << now);

	for (int p = 0; p < n; p++)
	{
		if (!(prev & (1 << p))) continue;

		int prevPrice = dfs(p, prev);
		if (prevPrice <= cost[p][now]) 
		{
			ret = min(ret, cost[p][now]);
		}
	}

	return ret;
}

int main()
{
	cin >> n;
	dp.assign(n, vector<int>(1 << n, -1));
	cost.assign(n, vector<int>(n, 0));

	for (int i = 0; i < n; i++)
	{
		string str;
		cin >> str;

		for (int j = 0; j < n; j++)
		{
			cost[i][j] = str[j] - '0';
		}
	}

	int ret = 1;
	for (int bit = 1; bit < (1 << n); bit += 2)
	{
		int bits = bitset<15>(bit).count();
		if (bits <= ret) continue;

		for (int now = 1; now < n; now++)
		{
			if (!(bit & (1 << now))) continue;

			if (dfs(now, bit) < INF)
			{
				ret = bits;
				break;
			}
		}
	}

	cout << ret << "\n";

	return 0;
}