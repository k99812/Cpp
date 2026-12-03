#include<iostream>
#include<algorithm>
#include<vector>
#include<string>
#include<queue>

using namespace std;

struct Node
{
	int y, x, g, near;

	bool operator<(const Node& other) const
	{
		if (g == other.g) return near > other.near;
		return g > other.g;
	}
};

const int INF = 1e9;
const int dy[4] = { -1, 0, 1, 0 };
const int dx[4] = { 0, 1, 0, -1 };

int n, m;
vector<string> board;
vector<vector<bool>> near;
pair<int, int> start, flower;

pair<int, int> dijkstra()
{
	priority_queue<Node> pq;
	vector<vector<pair<int, int>>> dist(n, vector<pair<int, int>>(m, { INF, INF }));

	pq.push({ start.first, start.second, 0, 0 });
	dist[start.first][start.second] = { 0, 0 };

	while (pq.size())
	{
		auto [y, x, g, ne] = pq.top();
		pq.pop();

		if (y == flower.first && x == flower.second) return { g, ne };

		pair<int, int> temp = { g, ne };
		if (temp > dist[y][x]) continue;

		for (int i = 0; i < 4; i++)
		{
			int ny = y + dy[i], nx = x + dx[i];

			if (ny < 0 || nx < 0 || ny >= n || nx >= m) continue;

			pair<int, int> nc = { g, ne };
			if (near[ny][nx]) nc.second++;
			else if (board[ny][nx] == 'g') nc.first++;

			if (dist[ny][nx] > nc)
			{
				dist[ny][nx] = nc;
				pq.push({ ny, nx, nc.first, nc.second });
			}
		}
	}

	return { -1, -1 };
}

int main()
{
	cin >> n >> m;
	board.resize(n);
	near.assign(n, vector<bool>(m, false));

	for (int i = 0; i < n; i++)
	{
		cin >> board[i];
		for (int j = 0; j < m; j++)
		{
			if (board[i][j] == 'F') flower = { i, j };
			else if (board[i][j] == 'S') start = { i, j };
		}
	}

	for (int i = 0; i < n; i++)
	{
		for (int j = 0; j < m; j++)
		{
			if (board[i][j] != 'g') continue;

			for (int d = 0; d < 4; d++)
			{
				int ny = i + dy[d], nx = j + dx[d];

				if (ny < 0 || nx < 0 || ny >= n || nx >= m) continue;
				if (board[ny][nx] == '.') near[ny][nx] = true;
			}
		}
	}

	pair<int, int> ret = dijkstra();
	cout << ret.first << " " << ret.second << "\n";

	return 0;
}