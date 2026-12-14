#include<iostream>
#include<algorithm>
#include<vector>

using namespace std;

typedef long long ll;

int a, b;

ll countOnes(ll x)
{
	if (x <= 0) return 0;

	ll total = x + 1;
	ll ret = 0;

	for (ll bit = 1; bit <= x; bit <<= 1)
	{
		ll period = bit << 1; // 2^(k + 1)
		ll fullCycles = total / period;
		ll rem = total % period;

		ret += fullCycles * bit;
		if (rem > bit)
		{
			ret += rem - bit;
		}
	}

	return ret;
}

int main()
{
	ll a, b;
	cin >> a >> b;

	cout << countOnes(b) - countOnes(a - 1) << "\n";

	return 0;
}