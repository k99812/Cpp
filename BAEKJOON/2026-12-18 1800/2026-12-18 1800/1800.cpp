#include<iostream>
#include<algorithm>
#include<vector>
#include<queue>

using namespace std;

struct Node
{
	int now, cost;
};

const int INF = 1e9;

int n, p, k;
vector<vector<Node>> graph;

bool bfs(int mid)
{
	vector<int> dist(n + 1, INF);
	deque<int> dq;

	dist[1] = 0;
	dq.push_front(1);

	while (dq.size())
	{
		int now = dq.front();
		dq.pop_front();

		if (now == n) break;

		for (const auto& [next, cost] : graph[now])
		{
			int nc = cost > mid ? 1 : 0;

			if (dist[next] > dist[now] + nc)
			{
				dist[next] = dist[now] + nc;

				if (nc == 1)
				{
					dq.push_back(next);
				}
				else
				{
					dq.push_front(next);
				}
			}
		}
	}

	return dist[n] <= k;
}

int main()
{
	cin >> n >> p >> k;
	graph.assign(n + 1, vector<Node>());

	int max_cost = 0;
	for (int i = 0; i < p; i++)
	{
		int a, b, c;
		cin >> a >> b >> c;

		max_cost = max(max_cost, c);
		graph[a].push_back({ b, c });
		graph[b].push_back({ a, c });
	}

	int left = 0, right = max_cost, ret = -1;

	while (left <= right)
	{
		int mid = left + (right - left) / 2;

		if (bfs(mid))
		{
			ret = mid;
			right = mid - 1;
		}
		else
		{
			left = mid + 1;
		}
	}

	cout << ret << "\n";
	
	return 0;
}