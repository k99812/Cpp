#include<iostream>
#include<algorithm>
#include<vector>
#include<queue>
  
using namespace std;

struct Node
{
	int now, cost;

	bool operator<(const Node& other) const
	{
		return cost > other.cost;
	}
};

const int INF = 1e9;

int n, m;
vector<int> dist, parent;
vector<vector<Node>> graph;

int dijkstra(int blockU = -1, int blockV = -1)
{
	priority_queue<Node> pq;
	dist.assign(n + 1, INF);

	bool record = (blockU == -1);
	if (record)
	{
		parent.assign(n + 1, 0);
		parent[1] = 1;
	}

	dist[1] = 0;
	pq.push({ 1, 0 });

	while (pq.size())
	{
		auto [now, now_cost] = pq.top();
		pq.pop();

		if (now_cost > dist[now]) continue;
		if (now == n) return now_cost;

		for (const auto& [next, next_cost] : graph[now])
		{
			if ((now == blockU && next == blockV) || (now == blockV && next == blockU)) continue;

			if (dist[next] > dist[now] + next_cost)
			{
				parent[next] = now;
				dist[next] = dist[now] + next_cost;
				pq.push({ next, dist[next] });
			}
		}
	}

	return dist[n];
}

int main()
{
	cin >> n >> m;
	graph.assign(n + 1, vector<Node>());

	for (int i = 0; i < m; i++)
	{
		int a, b, c;
		cin >> a >> b >> c;

		graph[a].push_back({ b, c });
		graph[b].push_back({ a, c });
	}

	int origin = dijkstra();

	vector<pair<int, int>> path;
	for (int cur = n; cur != 1; cur = parent[cur])
	{
		path.push_back({ parent[cur], cur });
	}

	int ret = 0;
	for (const auto& [u, v] : path)
	{
		int dist = dijkstra(u, v);
		if (dist == INF)
		{
			cout << -1 << "\n";
			return 0;
		}

		ret = max(ret, dist - origin);
	}

	cout << ret << "\n";

	return 0;
}