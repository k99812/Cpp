#include<iostream>
#include<algorithm>
#include<vector>
#include<string>
#include<queue>

using namespace std;

struct Node
{
	int y, x, dir;
};

const int dy[4] = { -1, 0, 1, 0 };
const int dx[4] = { 0, 1, 0, -1 };

int n;
vector<string> board;

bool canPlace(int y, int x, int dir)
{
	for (int k = -1; k <= 1; k++)
	{
		int ny = y + (dir == 1 ? k : 0);
		int nx = x + (dir == 0 ? k : 0);

		if (ny < 0 || nx < 0 || ny >= n || nx >= n) return false;
		if (board[ny][nx] == '1') return false;
	}
	return true;
}

bool canTurn(int y, int x)
{
	for (int r = y - 1; r <= y + 1; r++)
	{
		for (int c = x - 1; c <= x + 1; c++)
		{
			if (r < 0 || c < 0 || r >= n || c >= n) return false;
			if (board[r][c] == '1') return false;
		}
	}
	return true;
}

int bfs(const Node& start, const Node& end)
{
	queue<Node> q;
	vector<vector<vector<int>>> dist(n, vector<vector<int>>(n, vector<int>(2, -1)));

	q.push(start);
	dist[start.y][start.x][start.dir] = 0;

	while (q.size())
	{
		auto [y, x, dir] = q.front();
		q.pop();

		if (y == end.y && x == end.x && dir == end.dir)
		{
			return dist[y][x][dir];
		}

		for (int i = 0; i < 4; i++)
		{
			int ny = y + dy[i], nx = x + dx[i];

			if (!canPlace(ny, nx, dir)) continue;
			if (dist[ny][nx][dir] != -1) continue;

			dist[ny][nx][dir] = dist[y][x][dir] + 1;
			q.push({ ny, nx, dir });
		}

		int ndir = 1 - dir;
		if (dist[y][x][ndir] == -1 && canTurn(y, x))
		{
			dist[y][x][ndir] = dist[y][x][dir] + 1;
			q.push({ y, x, ndir });
		}
	}

	return 0;
}

int main()
{
	cin >> n;
	board.assign(n, "");
	
	vector<pair<int, int>> b, e;
	for (int i = 0; i < n; i++)
	{
		cin >> board[i];

		for (int j = 0; j < n; j++)
		{
			if (board[i][j] == 'B') b.push_back({ i, j });
			else if (board[i][j] == 'E') e.push_back({ i, j });
		}
	}

	Node start = { b[1].first, b[1].second, (b[0].second == b[1].second ? 1 : 0) };
	Node end = { e[1].first, e[1].second, (e[0].second == e[1].second ? 1 : 0) };

	cout << bfs(start, end) << "\n";

	return 0;
}