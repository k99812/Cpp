#include<iostream>
#include<algorithm>
#include<vector>
#include<queue>

using namespace std;

typedef long long ll;

struct Node
{
	int now, cnt;
	ll dist;

	bool operator<(const Node& other) const
	{
		return dist > other.dist;
	}
};

const ll INF = 1e18;

int n, m, k;
vector<vector<pair<int, int>>> graph;

ll dijkstra()
{
	priority_queue<Node> pq;
	vector<vector<ll>> dist(n + 1, vector<ll>(k + 1, INF));

	pq.push({ 1, 0, 0 });
	dist[1][0] = 0;

	while (pq.size())
	{
		auto [now, now_cnt, now_dist] = pq.top();
		pq.pop();

		if (now_dist > dist[now][now_cnt]) continue;
		if (now == n) return now_dist;

		for (const auto& [next, next_dist] : graph[now])
		{
			if (dist[next][now_cnt] > dist[now][now_cnt] + next_dist)
			{
				dist[next][now_cnt] = dist[now][now_cnt] + next_dist;
				pq.push({ next, now_cnt, dist[next][now_cnt] });
			}

			int next_cnt = now_cnt + 1;
			if (next_cnt <= k && dist[next][next_cnt] > dist[now][now_cnt])
			{
				dist[next][next_cnt] = dist[now][now_cnt];
				pq.push({ next, next_cnt, dist[next][next_cnt] });
			}
		}
	}

	return -1;
}

int main()
{
	cin >> n >> m >> k;
	graph.assign(n + 1, vector<pair<int, int>>());

	for (int i = 0; i < m; i++)
	{
		int a, b, c;
		cin >> a >> b >> c;

		graph[a].push_back({ b, c });
		graph[b].push_back({ a, c });
	}

	cout << dijkstra() << "\n";

	return 0;
}