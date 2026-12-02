#include<iostream>
#include<stack>
#include<queue>
using namespace std;

#pragma region BinaryTree
typedef struct TreeNode
{
	int value;
	struct TreeNode* leftTree, * rightTree;
}TreeNode, * TreeRoot;
void PreorderTraversal(TreeRoot root)
{
	if (root == NULL)return;
	PreorderTraversal(root->leftTree);
	visitTreeNode(root);
	PreorderTraversal(root->rightTree);
}
void InorderTraversal(TreeRoot root)
{
	if (root == NULL)return;
	visitTreeNode(root);
	InorderTraversal(root->leftTree);
	InorderTraversal(root->rightTree);
}
void PostorderTraversal(TreeRoot root)
{
	if (root == NULL)return;
	PostorderTraversal(root->leftTree);
	PostorderTraversal(root->rightTree);
	visitTreeNode(root);
}
TreeNode* FindingPreByInorderTraversal(TreeRoot root,TreeNode* node)
{
	if (root == NULL || node == NULL)return;
	stack<TreeNode*> s;
	TreeNode* now = root;
	TreeNode* pre = NULL;
	while (root != NULL || !s.empty())
	{
		while (root != NULL)
		{
			s.push(now);
			now = now->leftTree;
		}
		now = s.top();s.pop();
		if (now == node)return pre;
		pre = now;
		now = now->rightTree;
	}
	return NULL;
}
void visitTreeNode(TreeNode* node)
{
	cout << node->value << " ";
}
void LevelorderTraversal(TreeRoot root)
{
	if (root == NULL)return;
	queue<TreeNode*> q;
	q.push(root);
	while (!q.empty())
	{
		int levelSize = q.size();
		for (int i = 0;i < levelSize;i++)
		{
			TreeNode* node = q.front();
			q.pop();
			cout << node->value << " ";
			if (node->leftTree)q.push(node->leftTree);
			if (node->rightTree)q.push(node->rightTree);
		}
		cout << endl;
	}
}
int GetTreeDepth(TreeRoot root)
{
	if (root == NULL)return 0;
	return 1 + max(GetTreeDepth(root->leftTree), GetTreeDepth(root->rightTree));
}
#pragma endregion
#pragma region ThreadBinaryTree
typedef struct ThreadNode
{
	int value;
	struct ThreadNode* leftNode, * rightNode;
	int ltag = 0, rtag = 0;
}ThreadNode, * ThreadRoot;
void visit(ThreadRoot& root, ThreadNode*& pre)
{
	if (root->leftNode == NULL)
	{
		root->leftNode = pre;
		root->ltag = 1;
	}
	if (pre != NULL && root->rightNode == NULL)
	{
		pre->rightNode = root;
		pre->rtag = 1;
	}
	pre = root;
}
void InorderThread(ThreadRoot root, ThreadNode*& pre)
{
	if (root == NULL)return;
	InorderThread(root->leftNode, pre);
	visit(root, pre);
	InorderThread(root->rightNode, pre);
}
void CreateInThread(ThreadRoot root)
{
	if (root == NULL)return;
	ThreadNode* pre = NULL;
	InorderThread(root, pre);
	pre->rightNode = NULL;
	pre->rtag = 1;
}
void PreorderThread(ThreadRoot root, ThreadNode*& pre)
{
	if (root == NULL)return;
	visit(root, pre);
	if (root->ltag == 0)
	{
		PreorderThread(root->leftNode, pre);
	}
	PreorderThread(root->rightNode, pre);
}
void CreatePreThread(ThreadRoot root)
{
	if (root == NULL)return;
	ThreadNode* pre = NULL;
	PreorderThread(root, pre);
	pre->rightNode = NULL;
	pre->rtag = 1;
}
void PostorderThread(ThreadRoot root, ThreadNode*& pre)
{
	if (root == NULL)return;
	PostorderThread(root->leftNode, pre);
	PostorderThread(root->rightNode, pre);
	visit(root, pre);
}
void CreatePostThread(ThreadRoot root)
{
	if (root == NULL)return;
	ThreadNode* pre = NULL;
	PostorderThread(root, pre);
	pre->rightNode = NULL;
	pre->rtag = 1;
}
ThreadNode* FirstInorder(ThreadNode* node)
{
	while (node->ltag == 0)
	{
		node = node->leftNode;
	}
	return node;
}
ThreadNode* LastInorder(ThreadNode* node)
{
	while (node->rtag == 0)
	{
		node = node->rightNode;
	}
	return node;
}
ThreadNode* InorderFindingNext(ThreadNode* node)
{
	if (node->rtag == 1)return node->rightNode;
	return FirstInorder(node->rightNode);
}
ThreadNode* InorderFindingPre(ThreadNode* node)
{
	if (node->ltag == 1)return node->leftNode;
	return LastInorder(node->leftNode);
}
#pragma endregion
#pragma region 2014
int WPL(TreeRoot root, int level = 1) 
{
	if (root == NULL)return 0;
	if (root->leftTree == NULL && root->rightTree == NULL)
	{
		return root->value * level;
	}
	int leftVal = WPL(root->leftTree, level + 1);
	int rightVal = WPL(root->rightTree, level + 1);
	return leftVal + rightVal;
}
#pragma endregion
#pragma region 2017
void Output(TreeRoot root) 
{
	if (root == NULL) return;
	bool isLeaf = root->rightTree == NULL && root->leftTree == NULL;
	if (!isLeaf)cout << '(';
	Output(root->leftTree);
	cout << root->value;
	Output(root->rightTree);
	if (!isLeaf)cout << ')';
}
#pragma endregion
#pragma region 2022
typedef struct
{
	int SqBiTreeNode[15];
	int ElemNum;
}SqBiTree;
bool isReaserchBiTree(SqBiTree T, int i = 1, int min = INT_MIN, int max = INT_MAX)
{
	if (i > T.ElemNum || T.SqBiTreeNode[i - 1] == -1)return true;
	int val = T.SqBiTreeNode[i - 1];
	if (val <= min || val >= max)return false;
	return isReaserchBiTree(T, 2 * i, min, val) && isReaserchBiTree(T, 2 * i + 1, val, max);
}
#pragma endregion

int main()
{
	return 0;
}