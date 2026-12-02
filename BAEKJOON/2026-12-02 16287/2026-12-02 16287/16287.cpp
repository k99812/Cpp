#include<iostream>
#include<algorithm>
#include<vector>

using namespace std;

const int MAX_SUM = 400000;

int n, w;
vector<int> arr;
bool dp[MAX_SUM + 1];

int main()
{
	cin >> w >> n;
	arr.assign(n, 0);

	for (int i = 0; i < n; i++)
	{
		cin >> arr[i];
	}

	for (int i = 0; i < n; i++)
	{
		for (int j = i + 1; j < n; j++)
		{
			int target = w - arr[i] - arr[j];
			if (target >= 0 && target <= MAX_SUM && dp[target])
			{
				cout << "YES\n";
				return 0;
			}
		}

		for (int k = 0; k < i; k++)
		{
			dp[arr[k] + arr[i]] = true;
		}
	}

	cout << "NO\n";

	return 0;
}