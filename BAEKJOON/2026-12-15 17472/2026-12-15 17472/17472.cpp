#include<iostream>
#include<algorithm>
#include<vector>
#include<queue>

using namespace std;

struct Edge
{
	int u, v, cost;

	bool operator<(const Edge& other) const
	{
		return cost < other.cost;
	}
};

struct UnionFind
{
	vector<int> parents;

	UnionFind(int n)
	{
		parents.assign(n + 1, 0);
		for (int i = 1; i <= n; i++)
		{
			parents[i] = i;
		}
	}

	int getRoot(int num)
	{
		if (parents[num] == num) return num;
		return parents[num] = getRoot(parents[num]);
	}

	bool unionParent(int a, int b)
	{
		int root_a = getRoot(a), root_b = getRoot(b);

		if (root_a != root_b)
		{
			if (root_b > root_a) swap(root_a, root_b);

			parents[root_b] = root_a;
			return true;
		}

		return false;
	}
};

const int dy[4] = { -1, 0, 1, 0 };
const int dx[4] = { 0, 1, 0, -1 };

int n, m;
vector<vector<int>> board, dist;

void bfs(int y, int x, int id)
{
	queue<pair<int, int>> q;

	q.push({ y, x });
	dist[y][x] = id;

	while (q.size())
	{
		auto [cy, cx] = q.front();
		q.pop();

		for (int i = 0; i < 4; i++)
		{
			int ny = cy + dy[i], nx = cx + dx[i];

			if (ny < 0 || nx < 0 || ny >= n || nx >= m) continue;
			if (dist[ny][nx] != -1 || board[ny][nx] == 0) continue;

			dist[ny][nx] = id;
			q.push({ ny, nx });
		}
	}
}

pair<int, int> makeEdge(int y, int x, int d)
{
	int now = dist[y][x], cost = 0;
	int ny = y, nx = x;

	while (true)
	{
		ny += dy[d], nx += dx[d];

		if (ny < 0 || nx < 0 || ny >= n || nx >= m) return { -1, -1 };
		if (dist[ny][nx] == now) return { -1, -1 };

		if (dist[ny][nx] != -1)
		{
			if (cost >= 2) return { dist[ny][nx], cost };
			return { -1, -1 };
		}

		cost++;
	}

	return { -1, -1 };
}

int main()
{
	cin >> n >> m;
	board.assign(n, vector<int>(m, 0));
	dist.assign(n, vector<int>(m, -1));

	for (int i = 0; i < n; i++)
	{
		for (int j = 0; j < m; j++)
		{
			cin >> board[i][j];
		}
	}

	int id = 1;
	for (int i = 0; i < n; i++)
	{
		for (int j = 0; j < m; j++)
		{
			if (board[i][j] == 0 || dist[i][j] != -1) continue;

			bfs(i, j, id++);
		}
	}

	vector<Edge> edge;
	for (int i = 0; i < n; i++)
	{
		for (int j = 0; j < m; j++)
		{
			if (dist[i][j] == -1) continue;

			for (int d = 0; d < 4; d++)
			{
				pair<int, int> ed = makeEdge(i, j, d);
				if (ed.first != -1)
				{
					edge.push_back({ dist[i][j], ed.first, ed.second });
				}
			}
		}
	}

	sort(edge.begin(), edge.end());

	int total = id - 1;
	int ret = 0, usedEdges = 0;
	UnionFind uf(total);

	for (const auto& [u, v, c] : edge)
	{
		if (uf.unionParent(u, v))
		{
			ret += c;
			usedEdges++;
		}
	}

	cout << (usedEdges == total - 1 ? ret : -1) << "\n";

	return 0;
}