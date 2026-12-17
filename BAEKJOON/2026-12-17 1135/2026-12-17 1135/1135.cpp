#include<iostream>
#include<algorithm>
#include<vector>

using namespace std;

int n;
vector<vector<int>> tree;

int dfs(int now)
{
    vector<int> times;
    for (int next : tree[now])
    {
        times.push_back({ dfs(next) });
    }

    sort(times.begin(), times.end(), 
        [](const int& a, const int& b)
        {
            return a > b;
        });

    int maxTime = 0;
    for (int i = 0; i < times.size(); i++)
    {
        maxTime = max(maxTime, times[i] + i + 1);
    }

    return maxTime;
}

int main()
{
    cin >> n;
    tree.assign(n, vector<int>());

    for (int i = 0; i < n; i++)
    {
        int parent;
        cin >> parent;
        if (parent != -1)
        {
            tree[parent].push_back(i);
        }
    }

    cout << dfs(0) << "\n";

	return 0;
}