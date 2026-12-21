#include<iostream>
#include<algorithm>
#include<vector>
#include<queue>

using namespace std;

typedef long long ll;

const ll INF = 1e18;

int main()
{
	int n, d;
	cin >> n >> d;
	
	vector<ll> arr(n);
	for (int i = 0; i < n; i++)
	{
		cin >> arr[i];
	}

	vector<ll> dp(n);
	deque<int> dq;
	ll ret = -INF;

	for (int i = 0; i < n; i++)
	{
		while (dq.size() && i - dq.front() > d)
		{
			dq.pop_front();
		}

		dp[i] = arr[i];
		if (dq.size() && dp[dq.front()] > 0)
		{
			dp[i] += dp[dq.front()];
		}

		while (dq.size() && dp[dq.back()] <= dp[i])
		{
			dq.pop_back();
		}
		dq.push_back(i);

		ret = max(ret, dp[i]);
	}

	cout << ret << "\n";

	return 0;
}