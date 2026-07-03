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

void conflicts(vector<int> &team, int dev, int *lowerSkill, int *higherSkill, int n)
{
	int x = team.size() - lowerSkill[dev];
	for (int i = 0; i < x; i++)
	{
		if (higherSkill[dev] - higherSkill[i] < x)
		{
			return;
		}
		else
		{
			if (n - dev < x)
			{
				return;
			}
			else
			{
				for (int j = dev + 1; j <= dev + x; j++)
				{
					if (lowerSkill[j] <= team.size() - x)
					{
						return;
					} 
				}
			}
		}
	}
	team.erase(team.begin(), team.begin() + x);
	team.push_back(dev);
}
int getOptimalTeamSize(int lowerSkill_count, int *lowerSkill, int higherSkill_count, int *higherSkill)
{
	int n = lowerSkill_count;
	vector<int> team;
	team.reserve(n);
	for (int dev = 0; dev < n; ++dev)
	{
		if (compatable(dev, lowerSkill, higherSkill, team))
		{
			team.push_back(dev);
		}
		else
		{
			conflicts(team,dev,lowerSkill,higherSkill,lowerSkill_count);//conflict resolution	
		}
		sort(team.begin(),team.end(),[&](int lhs, int rhs) {
			return higherSkill[lhs] < higherSkill[rhs];
		});
	}
	return team.size();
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
