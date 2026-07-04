#include <bits/stdc++.h>
using namespace std;

bool compatable(int dev_to_add, const int *lowerSkill, const int *higherSkill, const vector<int> &team)
{
	//1. Can the dev be added to the existing team?
	if (lowerSkill[dev_to_add] < team.size())
	{
		return false;
	}
	//2. Can every existing member tolerate this new addition?
	for (int i = 0; i < team.size(); ++i)
	{
		int dev = team[i]; //developer_ID
		int remaining_devs = team.size() - i; //includes dev_to_add bc of zero-based indexing
		if (remaining_devs > higherSkill[dev]) 
		{
			return false;
		} 
	}
	return true;
}

int getOptimalTeamSize(int lowerSkill_count, int *lowerSkill, int higherSkill_count, int *higherSkill)
{
	int n = lowerSkill_count;
	int dp[n+1][n+1]= {0}; 
	// Let dp[i][j] be the maximum number of devs we can pick from the suffix (i..n) assuming we have added j devs from the prefix
	for (int i = n -1; i >= 0; i--)
	{
		for (int j = 0; j <= i; j++)
		{
			int add = 0;
			if (j <= lowerSkill[i])
			{
				add = 1 + min(dp[i+1][j+1],higherSkill[i]);
			}
			int skip = dp[i+1][j]; //skip
			dp[i][j] = max(add,skip);
		}
	
		
	}
	return dp[0][0];
}

int main()
{
	int tests;
	cin >> tests;
	for (int i = 0; i < tests; i++)
	{
		int n;
		cin >> n;
		int lower[n] = {0};
		int higher[n] = {0};
		for (int j = 0; j < n; j++)
		{
			cin >> higher[j]; 
			cin >> lower[j];
		}
		int res = getOptimalTeamSize(n,lower,n,higher);
		cout << res << endl;
	}
}
