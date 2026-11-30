#include<iostream>
#include<algorithm>
#include<vector>
#include<queue>
#include<string>

using namespace std;

struct Node
{
	int y, x, h;

	bool operator<(const Node& other) const
	{
		return h > other.h;
	}
};

const int dy[4] = { -1, 0, 1, 0 };
const int dx[4] = { 0, 1, 0, -1 };

int n, m;
vector<vector<int>> board;

int bfs(priority_queue<Node>& pq, vector<vector<int>>& dist)
{
	int ret = 0;
	while (pq.size())
	{
		auto [y, x, h] = pq.top();
		pq.pop();

		for (int i = 0; i < 4; i++)
		{
			int ny = y + dy[i], nx = x + dx[i];
			
			if (ny < 0 || nx < 0 || ny >= n || nx >= m) continue;
			if (dist[ny][nx] != -1) continue;

			int nh = board[ny][nx];
			int diff = h - nh;

			if (h > nh)
			{
				ret += diff;
				nh = h;
			}

			dist[ny][nx] = diff < 0 ? 0 : diff;
			pq.push({ ny, nx, nh });
		}
	}

	return ret;
}

int main()
{
	cin >> n >> m;

	priority_queue<Node> pq;
	board.assign(n, vector<int>(m, 0));
	vector<vector<int>> dist(n, vector<int>(m, -1));

	for (int i = 0; i < n; i++)
	{
		string s;
		cin >> s;

		for (int j = 0; j < m; j++)
		{
			board[i][j] = s[j] - '0';

			if (i == 0 || j == 0 || i == n - 1 || j == m - 1)
			{
				dist[i][j] = 0;
				pq.push({ i, j, board[i][j] });
			}
		}
	}

	cout << bfs(pq, dist) << "\n";

	return 0;
}