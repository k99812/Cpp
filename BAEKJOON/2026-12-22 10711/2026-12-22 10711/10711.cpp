#include<iostream>
#include<algorithm>
#include<vector>
#include<string>
#include<queue>

using namespace std;

const int dy[8] = { -1, -1, -1, 0, 1, 1, 1, 0 };
const int dx[8] = { -1, 0, 1, 1, 1, 0, -1, -1 };

int n, m;
vector<string> board;

int bfs()
{
	queue<pair<int, int>> q;

	for (int i = 0; i < n; i++)
	{
		for (int j = 0; j < m; j++)
		{
			if (board[i][j] == '.') q.push({ i, j });
		}
	}

	int ret = 0;
	while (q.size())
	{
		int size = q.size();

		while (size--)
		{
			auto [y, x] = q.front();
			q.pop();

			for (int i = 0; i < 8; i++)
			{
				int ny = y + dy[i], nx = x + dx[i];

				if (ny < 0 || nx < 0 || ny >= n || nx >= m) continue;
				if (board[ny][nx] == '.') continue;

				if (--board[ny][nx] == '0')
				{
					board[ny][nx] = '.';
					q.push({ ny, nx });
				}
			}
		}

		if (!q.empty()) ret++;
	}

	return ret;
}

int main()
{
	cin >> n >> m;
	board.assign(n, "");

	for (int i = 0; i < n; i++)
	{
		cin >> board[i];
	}

	cout << bfs() << "\n";

	return 0;
}