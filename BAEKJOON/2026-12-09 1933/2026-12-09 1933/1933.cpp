#include<iostream>
#include<algorithm>
#include<vector>
#include<set>

using namespace std;

int n;
vector<pair<int, int>> event;
multiset<int> ms;

int main()
{
	cin >> n;

	for (int i = 0; i < n; i++)
	{
		int l, h, r;
		cin >> l >> h >> r;

		event.push_back({ l, h });
		event.push_back({ r, -h });
	}

	sort(event.begin(), event.end());
	ms.insert(0);

	int i = 0, m = event.size();
	int prevH = 0;

	while (i < m)
	{
		int curX = event[i].first;

		while (i < m && event[i].first == curX)
		{
			int h = event[i].second;
			if (h > 0)
			{
				ms.insert(h);
			}
			else
			{
				ms.erase(ms.find(-h));
			}
			i++;
		}

		int curH = *ms.rbegin();
		if (prevH != curH)
		{
			cout << curX << " " << curH << " ";
			prevH = curH;
		}
	}

	cout << "\n";

	return 0;
}