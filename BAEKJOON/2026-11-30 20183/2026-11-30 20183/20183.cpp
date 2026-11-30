#include<iostream>
#include<algorithm>
#include<vector>
#include<queue>

using namespace std;

typedef long long ll;

struct Edge
{
	int to, cost;
};

struct Node
{
	int now;
	ll cost;

	bool operator<(const Node& other) const
	{
		return cost > other.cost;
	}
};

const ll INF = 1e18;

int n, m, a, b;
ll c;
vector<vector<Edge>> graph;
vector<ll> dist;

bool go(int mid)
{
	dist.assign(n + 1, INF);
	priority_queue<Node> pq;

	dist[a] = 0;
	pq.push({ a, 0 });

	while (pq.size())
	{
		auto [now, cost] = pq.top();
		pq.pop();

		if (cost > dist[now]) continue;
		if (now == b) return true;

		for (const auto& [next, nc] : graph[now])
		{
			if (nc > mid) continue;

			ll next_cost = cost + nc;
			if (next_cost > c) continue;

			if (dist[next] > next_cost)
			{
				dist[next] = next_cost;
				pq.push({ next, next_cost });
			}
		}
	}

	return false;
}

int main()
{
	cin >> n >> m >> a >> b >> c;

	graph.assign(n + 1, vector<Edge>());

	vector<int> weights;
	weights.reserve(m);

	for (int i = 0; i < m; i++)
	{
		int from, to, cost;
		cin >> from >> to >> cost;

		graph[from].push_back({ to, cost });
		graph[to].push_back({ from, cost });
		weights.push_back(cost);
	}

	sort(weights.begin(), weights.end());
	weights.erase(unique(weights.begin(), weights.end()), weights.end());

	int left = 0, right = (int)weights.size() - 1, ret = -1;
	while (left <= right)
	{
		int mid = left + (right - left) / 2;
		if (go(weights[mid]))
		{
			ret = weights[mid];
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