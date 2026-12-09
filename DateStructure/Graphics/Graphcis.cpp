#include<iostream>
#include<vector>
#include<queue>
using namespace std;

#define MAXV 10

#pragma region Graphics
typedef struct {
	int numVertices,numEdges;
	char VerticesList[MAXV];
	bool VerticesBoolList[MAXV];
	bool Edge[MAXV][MAXV];
}Graphics;

bool Adjacent(const Graphics* G, const char A, const char B)
{
	int row = -1, col = -1;
	for (int i = 0;i < MAXV;i++)
	{
		if (G->VerticesBoolList[i] == false)continue;
		if (G->VerticesList[i] == A)row = i;
		if (G->VerticesList[i] == B)col = i;
	}
	if (row == -1 || col == -1)return false;
	return G->Edge[row][col] == 1;
}

vector<pair<char, char>> Neighbors(const Graphics* G, const char A)
{
	vector<pair<char, char>> ret;
	for (int i = 0;i < MAXV;i++)
	{
		if (G->VerticesBoolList[i] == false)continue;
		if (G->VerticesList[i] == A)
		{
			for (int j = 0;j < MAXV;j++)
			{
				if (G->VerticesBoolList[j] == false)continue;
				if (G->Edge[i][j] == 1)
				{
					ret.push_back({ A, G->VerticesList[j] });
				}
			}
			break;
		}
	}
	return ret;
}

void InsertVertice(Graphics* G,const char A)
{
	for (int i = 0;i < MAXV;i++)
	{
		if (G->VerticesBoolList[i] == false)
		{
			G->VerticesBoolList[i] = true;
			G->numVertices++;
			G->VerticesList[i] = A;
			for (int j = 0;j < MAXV;j++)
			{
				G->Edge[i][j] = 0;
				G->Edge[j][i] = 0;
			}
			break;
		}
	}
}

void DeleteVertice(Graphics* G,const char A)
{
	for (int i = 0;i < MAXV;i++)
	{
		if (G->VerticesBoolList[i] == false)continue;
		if (G->VerticesList[i] == A)
		{
			G->VerticesBoolList[i] = false;
			G->numVertices--;
			for (int j = 0;j < MAXV;j++)
			{
				if (G->Edge[i][j])
				{
					G->Edge[i][j] = 0;
					G->Edge[j][i] = 0;
					G->numEdges--;
				}
			}
			break;
		}
	}
}

bool AddEdge(Graphics* G, const char A, const char B)
{
	int row = -1, col = -1;
	for (int i = 0; i < MAXV; i++) {
		if (!G->VerticesBoolList[i]) continue;
		if (G->VerticesList[i] == A) row = i;
		if (G->VerticesList[i] == B) col = i;
	}
	if (row == -1 || col == -1) return false;
	if (G->Edge[row][col]) return false;
	G->Edge[row][col] = 1;
	G->Edge[col][row] = 1;
	G->numEdges++;
	return true;
}

bool RemoveEdge(Graphics* G, const char A, const char B)
{
	int row = -1, col = -1;
	for (int i = 0; i < MAXV; i++) {
		if (!G->VerticesBoolList[i]) continue;
		if (G->VerticesList[i] == A) row = i;
		if (G->VerticesList[i] == B) col = i;
	}
	if (row == -1 || col == -1) return false;
	if (!G->Edge[row][col]) return false;
	G->Edge[row][col] = 0;
	G->Edge[col][row] = 0;
	G->numEdges--;
	return true;
}

int FirstNeighbor(const Graphics* G, const char A)
{
	for (int i = 0;i < MAXV;i++)
	{
		if (!G->VerticesBoolList[i])continue;
		if (G->VerticesList[i] == A)
		{
			for (int j = 0;j < MAXV;j++)
			{
				if (!G->VerticesBoolList[j])continue;
				if (G->Edge[i][j])return j;
			}
			return -1;
		}
	}
	return -1;
}

int NextNeighbor(const Graphics* G, const char A, const char B)
{
	bool hasFindPre = false;
	for (int i = 0;i < MAXV;i++)
	{
		if (!G->VerticesBoolList[i])continue;
		if (G->VerticesList[i] == A)
		{
			for (int j = 0;j < MAXV;j++)
			{
				if (!G->VerticesBoolList[j])continue;
				if (hasFindPre)
				{
					if (G->Edge[i][j])return j;
				}
				if (G->VerticesList[j] == B)hasFindPre = true;
			}
			return -1;
		}
	}
	return -1;
}

void BFS(const Graphics* G,const char A)
{
	bool visited[MAXV] = { false };
	for (int i = 0;i < MAXV;i++)
	{
		if (!G->VerticesBoolList[i])continue;
		if (G->VerticesList[i] == A)
		{
			queue<char> q;
			visited[i] = true;
			q.push(G->VerticesList[i]);
			while(!q.empty())
			{
				char c = q.front();
				q.pop();
				cout << c << ' ';
				for (int neighbor = FirstNeighbor(G, c);neighbor >= 0;neighbor = NextNeighbor(G, c, G->VerticesList[neighbor]))
				{
					if (!visited[neighbor])
					{
						visited[neighbor] = true;
						q.push(G->VerticesList[neighbor]);
					}
				}
			}
			return;
		}
	}
}

static void DFSVisit(const Graphics* G, int i, bool visited[MAXV]) 
{
	visited[i] = true;
	cout << G->VerticesList[i] << ' ';
	for (int nb = FirstNeighbor(G, G->VerticesList[i]); nb >= 0;nb = NextNeighbor(G, G->VerticesList[i], G->VerticesList[nb]))
	{
		if (!visited[nb]) DFSVisit(G, nb, visited);
	}
}
void DFS(const Graphics* G, const char A) 
{
	bool visited[MAXV] = { false };
	for (int i = 0; i < MAXV; i++) {
		if (G->VerticesBoolList[i] && G->VerticesList[i] == A) 
		{
			DFSVisit(G, i, visited);
			return;
		}
	}
}
#pragma endregion

int main()
{

}