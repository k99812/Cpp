#include<iostream>
#include<algorithm>
#include<vector>
#include<iomanip>

using namespace std;

struct Edge
{
	int u, v, cost;
};

const int INF = 1e9;

int n, m;
vector<vector<int>> dist;
vector<Edge> edges;

int main()
{
	cin >> n >> m;
	dist.assign(n + 1, vector<int>(n + 1, INF));

	for (int i = 1; i <= n; i++)
	{
		dist[i][i] = 0;
	}

	edges.reserve(m);
	for (int i = 0; i < m; i++)
	{
		int u, v, cost;
		cin >> u >> v >> cost;

		dist[u][v] = min(dist[u][v], cost);
		dist[v][u] = min(dist[v][u], cost);
		edges.push_back({ u, v, cost });
	}

	for (int k = 1; k <= n; k++)
	{
		for (int i = 1; i <= n; i++)
		{
			for (int j = 1; j <= n; j++)
			{
				dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
			}
		}
	}

	int ret = INF;
	for (int i = 1; i <= n; i++)
	{
		int max_time = 0;
		for (const auto& [u, v, cost] : edges)
		{
			int time = dist[i][u] + dist[i][v] + cost;
			max_time = max(max_time, time);
		}

		ret = min(ret, max_time);
	}
	
	cout << fixed << setprecision(1) << (ret / 2.0) << "\n";

	return 0;
}