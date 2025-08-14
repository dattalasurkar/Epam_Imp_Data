#include <iostream>
#include <vector>
using namespace std;

int LIS( int i, int prevInd, vector<int>& input, int n, vector<vector<int>>& dp)
{
	if (i == n) return 0;

	if (dp[i][prevInd + 1] != -1)
		return dp[i][prevInd + 1];

	int len = LIS(i + 1, prevInd, input, n, dp);
	if (prevInd == -1 || input[i] > input[prevInd])
		len = max(len, 1 + LIS(i + 1, i, input, n, dp));

	return dp[i][prevInd+1] = len;
}
int main()
{

	vector<int> input = { 5, 4, 11, 1, 16, 8 };
	int n = input.size();
	vector<vector<int>> dp(n + 1, vector<int>(n + 1, -1));
	cout <<"Recursion output : "<< LIS(0, -1, input, n, dp) <<endl;

	vector<int> curr(n + 1, 0), next(n + 1, 0);

	//Tabulation Code
	for (int i = n - 1; i >= 0; i--)
	{
		for (int prevInd = i - 1; prevInd >= -1; prevInd--)
		{
			int len = next[prevInd+1];
			if (prevInd == -1 || input[i] > input[prevInd])
				len = max(len, 1 + next[i + 1]);

			curr[prevInd + 1] = len;
		}
		next = curr;
	}
	cout<<"Tabulation output : "<< curr[-1 + 1] <<endl;


	//Printing the LIS sequence

	vector<int> lisCount(n, 1);
	vector<int> lisIndexes(n);

	for (int i = 0; i < n; i++)
	{
		lisIndexes[i] = i;
	}

	int maxi = INT_MIN;
	int lastInd = 0;
	for (int i = 0; i < n; i++)
	{
		for (int prev = 0; prev < i; prev++)
		{
			if (input[prev] < input[i] && 1 + lisCount[prev] > lisCount[i])
			{
				lisCount[i] = 1+ lisCount[prev];
				lisIndexes[i] = prev;
			}
		}
		if (lisCount[i] < maxi)
		{
			maxi = lisCount[i];
			lastInd = i;
		}
		
	}

	
	vector<int> lisSeq;
	cout << "lisCount :" << maxi <<endl;
	do 
	{
		lisSeq.push_back(input[lastInd]);
		lastInd = lisIndexes[lastInd];
	} while (lastInd != lisIndexes[lastInd]);

	reverse(lisSeq.begin(), lisSeq.end());
	for (auto val : lisSeq)
	{
		cout << val << " ";
	}

	getchar();
	return 0;
} 