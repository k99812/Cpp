#include<iostream>
#include<algorithm>
#include<vector>
#include<string>

using namespace std;

const int n = 10;
const int INF = 1e9;
const int dy[5] = { 0, -1, 1, 0, 0 };
const int dx[5] = { 0, 0, 0, -1, 1 };

vector<string> board(n, "");

void press(vector<string>& grid, int y, int x)
{
	for (int i = 0; i < 5; i++)
	{
		int ny = y + dy[i], nx = x + dx[i];
		if (ny < 0 || nx < 0 || ny >= n || nx >= n) continue;

		grid[ny][nx] = grid[ny][nx] == 'O' ? '#' : 'O';
	}
}

int main()
{
	for (int i = 0; i < n; i++)
	{
		cin >> board[i];
	}

	int ret = INF;

	for (int bit = 0; bit < (1 << n); bit++)
	{
		vector<string> temp = board;
		int cnt = 0;

		for (int c = 0; c < n; c++)
		{
			if (bit & (1 << c))
			{
				press(temp, 0, c);
				cnt++;
			}
		}

		for (int r = 1; r < n; r++)
		{
			for (int c = 0; c < n; c++)
			{
				if (temp[r - 1][c] == 'O')
				{
					press(temp, r, c);
					cnt++;
				}
			}
		}

		bool allOff = true;
		for (int c = 0; c < n; c++)
		{
			if (temp[n - 1][c] == 'O')
			{
				allOff = false;
				break;
			}
		}

		if (allOff)
		{
			ret = min(ret, cnt);
		}
	}

	cout << (ret == INF ? -1 : ret) << "\n";

	return 0;
}