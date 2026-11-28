#include<iostream>
#include<stack>
#include<unordered_map>
#include<unordered_set>
using namespace std;

#define MAXSIZE  10
#pragma region SequenceList
typedef struct
{
	int data[MAXSIZE];
	int length;
}SqList;
void InitSqList(SqList& L)
{
	for (int i = 0; i < MAXSIZE; i++)
	{
		L.data[i] = 0;
	}
	L.length = 0;
}
void DeleSqList(SqList*& L)
{
	free(L);
}
bool SqListInsert(SqList& L, int pos, int element)
{
	if (pos<1 || pos>L.length+1)
	{
		return false;
	}
	if (L.length >= MAXSIZE)
	{
		return false;
	}
	for (int i = L.length;i >= pos;i--)
	{
		L.data[i] = L.data[i - 1];
	}
	L.data[pos - 1] = element;
	L.length++;
	return true;
}
bool SqListDelete(SqList& L, int pos)
{
	if (pos<1 || pos>L.length)
	{
		return false;
	}
	for (int i = pos;i < L.length;i++)
	{
		L.data[i - 1] = L.data[i];
	}
	L.length--;
	return true;
}
int SqListSelect(const SqList L,int value)
{
	for (int i = 0;i < L.length;i++)
	{
		if (L.data[i] == value)
		{
			return i + 1;
		}
	}
	return -1;
}
void SqListUpdate(SqList& L, int pos, int newValue)
{
	if (pos<1 || pos>L.length)
	{
		return;
	}
	L.data[pos - 1] = newValue;
}
void Show(const SqList L)
{
	for (int i = 0;i < L.length;i++)
	{
		cout << L.data[i] << "\t";
	}
	cout << endl;
}
#pragma region 2010
void ReverseSqList(SqList& L, int left, int right)
{
	if (left < 0 || right >= L.length || left > right)return;
	while (left < right)
	{
		int temp = L.data[left];
		L.data[left] = L.data[right];
		L.data[right] = temp;
		left++, right--;
	}
}
void MoveSqList(SqList& L, int n)
{
	if (n<0 || n>L.length)return;
	ReverseSqList(L, 0, n - 1);
	ReverseSqList(L, n, L.length - 1);
	ReverseSqList(L, 0, L.length - 1);
}
#pragma endregion
#pragma region 2011
int FindingTheMedian(const SqList& L1, const SqList& L2)
{
	if (L1.length == 0 || L2.length == 0)return -1;
	int left1 = 0, right1 = L1.length - 1;
	int left2 = 0, right2 = L2.length - 1;
	while (left1 < right1)
	{
		int mid1 = left1 + (right1 - left1) / 2;
		int mid2 = left2 + (right2 - left2) / 2;
		if (L1.data[mid1] == L2.data[mid2])return L1.data[mid1];
		if (L1.data[mid1] < L2.data[mid2])
		{
			if ((right1 - left1) % 2 == 0)
			{
				left1 = mid1;
				right2 = mid2;
			}
			else
			{
				left1 = mid1 + 1;
				right2 = mid2;
			}
		}
		else
		{
			if ((right1 - left1) % 2 == 0)
			{
				right1 = mid1;
				left2 = mid2;
			}
			else
			{
				right1 = mid1;
				left2 = mid2 + 1;
			}
		}
	}
	return L1.data[left1] < L2.data[left2] ? L1.data[left1] : L2.data[left2];
}
#pragma endregion
#pragma region 2013
int FindingMainNum(const SqList& L) 
{
	if (L.length == 0)return -1;
	int candidate = L.data[0];
	int vote = 1;
	for (int i = 1;i < L.length;i++)
	{
		if (L.data[i] == candidate)vote++;
		else if (--vote == 0)
		{
			candidate = L.data[i];
			vote = 1;
		}
	}
	int count = 0;
	for (int i = 0;i < L.length;i++)
	{
		if (L.data[i] == candidate)count++;
	}
	if (count > L.length / 2)return candidate;
	return -1;
}
#pragma endregion
#pragma region 2018
int FindingMinPositiveInteger(const SqList& L) 
{
	//unordered_map<int, int> map(L.data[0], L.data[L.length - 1]);
	//for (int i = 1;;i++)
	//{
	//	if (!map.count(i))return i;
	//}
	SqList tempSq = L;
	for (int i = 0;i < L.length;i++)
	{
		while (tempSq.data[i] >= 1 && tempSq.data[i] <= tempSq.length && tempSq.data[tempSq.data[i] - 1] != tempSq.data[i])
		{
			std::swap(tempSq.data[tempSq.data[i] - 1], tempSq.data[i]);
		}
	}
	for (int i = 0;i < tempSq.length;i++)
	{
		if (tempSq.data[i] != i + 1)return i + 1;
	}
	return tempSq.length + 1;
}
#pragma endregion
#pragma region 2020
int FindingMinDistance(const SqList& L1, const SqList& L2, const SqList& L3)
{
	int index1 = 0, index2 = 0, index3 = 0;
	int minDistance = INT_MAX;
	while (index1 < L1.length && index2 < L2.length && index3 < L3.length)
	{
		int num1 = L1.data[index1], num2 = L2.data[index2], num3 = L3.data[index3];
		int nowDistance = abs(num1 - num2) + abs(num2 - num3) + abs(num3 - num1);
		if (nowDistance < minDistance)
		{
			minDistance = nowDistance;
		}
		if ( num1 <= num2 && num1 <= num3)
		{
			++index1;
		}
		else if ( num2 <= num1 && num2 <= num3)
		{
			++index2;
		}
		else if ( num3 <= num1 && num3 <= num2)
		{
			++index3;
		}
	}
	return minDistance;
}
#pragma endregion
#pragma region 2025
void culMulMax(int A[], int res[], int n) 
{
	if (n <= 0)return;
	int minNum = A[0], maxNum = A[0];
	for (int i = 1;i < n;i++)
	{
		if (A[i] < minNum)minNum = A[i];
		if (A[i] > maxNum)maxNum = A[i];
	}
	for (int i = 0;i < n;i++)
	{
		if (A[i] >= 0)res[i] = A[i] * maxNum;
		else res[i] = A[i] * minNum;
	}
}
#pragma endregion
#pragma endregion
#pragma region LinkList
typedef struct LNode
{
	int value;
	struct LNode* next;
}LNode, * LinkList;
bool LinkListInsertByPos(LinkList L, int pos,LNode* node)
{
	if (pos < 1)return false;
	LNode* p = L;
	for (int i = 1;i < pos;i++)
	{
		p = p->next;
		if (p == NULL)
		{
			return false;
		}
	}
	node->next = p->next;
	p->next = node;
	return true;
}
bool LinkListInsertBackByValue(LinkList L, int value,LNode* node)
{
	LNode* p = L->next;
	while (p)
	{
		if (p->value != value)
		{
			p = p->next;
		}
		else
		{
			node->next = p->next;
			p->next = node;
			return true;
		}
	}
	return false;
}
bool LinkListInsertForwardByValue(LinkList L, int value, LNode* node)
{
	LNode* p = L;
	while (p->next)
	{
		if (p->next->value != value)
		{
			p = p->next;
		}
		else
		{
			node->next = p->next;
			p->next = node;
			return true;
		}
	}
	return false;
}
LNode* LinkListSelectByPos(LinkList L, int pos)
{
	LNode* p = L;
	if (pos < 1)return NULL;
	for (int i = 0;i < pos;i++)
	{
		p = p->next;
		if (p == NULL)
		{
			return NULL;
		}
	}
	return p;
}
LNode* LinkListSelectByValue(LinkList L, int value)
{
	LNode* p = L->next;
	while (p)
	{
		if (p->value == value)
		{
			return p;
		}
		p = p->next;
	}
	return NULL;
}
int GetLinkListLength(LinkList L)
{
	int length = 0;
	LNode* p = L;
	while (p->next)
	{
		p = p->next;
		length++;
	}
	return length;
}
void LinkListInsertForward(LinkList L,LNode* node)
{
	LinkListInsertByPos(L, 1, node);
}
void LinkListInsertBack(LinkList L, LNode* node)
{
	LNode* p = L;
	while (p->next)
	{
		p = p->next;
	}
	p->next = node;
}
void LinkListReverse(LinkList L)
{
	if (L->next == NULL)return;
	LNode* p = L->next;
	LNode* q;
	while (p->next)
	{
		q = p->next;
		p->next = q->next;
		q->next = L->next;
		L->next = q;
	}
}
#pragma region 2009
LNode* FindTheLastKLNode(const LinkList L,const int k)
{
	if (k < 1 || L->next == NULL)return NULL;
	LNode* fast = L->next, * slow = L->next;
	for (int i = 0;i < k;i++)
	{
		if (fast == NULL)return NULL;
		fast = fast->next;
	}
	while (fast)
	{
		fast = fast->next;
		slow = slow->next;
	}
	return slow;
}
#pragma endregion
#pragma region 2012
LNode* FindCommonSuffix(const LinkList str1,const LinkList str2)
{
	if (str1 == NULL || str2 == NULL) return NULL;
	//unordered_set<LNode*> set;
	//for (LNode* node = str1->next;node != NULL;node = node->next)
	//{
	//	set.insert(node);
	//}
	//for (LNode* node = str2->next;node != NULL;node = node->next)
	//{
	//	if (set.find(node) != set.end())return node;
	//}
	//return NULL;
	LNode* node1 = str1->next, * node2 = str2->next;
	int len1 = 0, len2 = 0;
	for (LNode* node = str1->next;node != NULL;node = node->next)
	{
		len1++;
	}
	for (LNode* node = str2->next;node != NULL;node = node->next)
	{
		len2++;
	}
	if (len1 > len2)
	{
		for (int i = 0;i < len1 - len2;i++)
		{
			node1 = node1->next;
		}
	}
	else if (len2 > len1)
	{
		for (int i = 0;i < len2 - len1;i++)
		{
			node2 = node2->next;
		}
	}
	while (node1 != NULL && node1 != node2)
	{
		node1 = node1->next;
		node2 = node2->next;
	}
	return node1;
}
#pragma endregion
#pragma region 2015
void RemoveTheSameAbs(const LinkList L) 
{
	if (L == NULL || L->next == NULL)return;
	unordered_set<int> set;
	LNode* node = L->next;
	set.insert(abs(node->value));
	node = node->next;
	LNode* pre = L->next;
	while (node)
	{
		if (set.find(abs(node->value)) != set.end())
		{
			pre->next = node->next;
			node = pre->next;
		}
		else
		{
			set.insert(abs(node->value));
			pre = node;
			node = node->next;
		}
	}
}
#pragma endregion
#pragma region 2019
void ResortTheLinkList(LinkList L)
{
	if (L == NULL || L->next == NULL)return;
	LNode* slow = L->next, * fast = L->next;
	while (fast->next && fast->next->next)
	{
		slow = slow->next;
		fast = fast->next->next;
	}
	LinkListReverse(slow);
	LNode* second = slow->next;
	slow->next = NULL;
	LNode* first = L->next;
	while (second)
	{
		LNode* nextfirst = first->next;
		LNode* nextSecond = second->next;
		first->next = second;
		second->next = nextfirst;
		first = nextfirst;
		second = nextSecond;
	}
}
#pragma endregion

#pragma endregion
#pragma region Stack
typedef struct SqStack 
{
	int data[MAXSIZE];
	int top;
}SqStack;
typedef struct LinkStack
{
	LinkList top;
}LinkStack;
void InitSqStack(SqStack& stack)
{
	stack.top = -1;
}
void InitLinkStack(LinkStack& stack)
{
	stack.top = NULL;
}
bool SqStackPush(SqStack& stack,int value)
{
	if (stack.top >= MAXSIZE - 1)return false;
	stack.data[++stack.top] = value;
	return true;
}
void LinkStackPush(LinkStack& stack, LNode* node)
{
	if (node == NULL)return;
	node->next = stack.top;
	stack.top = node;
}
bool SqStackPop(SqStack& stack,int& value)
{
	if (stack.top == -1)return false;
	value = stack.data[stack.top--];
	return true;
}
bool LinkStackPop(LinkStack& stack,LNode* node)
{
	if (stack.top == NULL || node == NULL)return false;
	LNode* top = stack.top;
	node->value = top->value;
	stack.top = top->next;
	free(top);
	return true;
}
bool SqStackIsEmpty(const SqStack& stack)
{
	return stack.top == -1;
}
bool LinkStackIsEmpty(const LinkStack& stack)
{
	return stack.top == NULL;
}
#pragma region 括号匹配问题
bool MatchBraces(const char* braces)
{
	stack<char> s;
	for (int i = 0;braces[i] != '\0';i++)
	{
		if (braces[i] == '{' || braces[i] == '[' || braces[i] == '(')
		{
			s.push(braces[i]);
		}
		else
		{
			if (s.empty())return false;
			else if (braces[i] == '}' && s.top() == '{')s.pop();
			else if (braces[i] == ']' && s.top() == '[')s.pop();
			else if (braces[i] == ')' && s.top() == '(')s.pop();
			else return false;
		}
	}
	return s.empty();
}
#pragma endregion
#pragma region 计算机
int priority(char op) {
	if (op == '+' || op == '-') return 1;
	if (op == '*' || op == '/') return 2;
	return 0;
}
void caculate(stack<int>& nums, stack<char>& ops)
{
	int b = nums.top();nums.pop();
	int a = nums.top();nums.pop();
	char op = ops.top();ops.pop();
	int ret = 0;
	switch (op)
	{
	case '+':
	{
		ret = a + b;
		break;
	}
	case '-':
	{
		ret = a - b;
		break;
	}
	case '*':
	{
		ret = a * b;
		break;
	}
	case '/':
	{
		if (b != 0)ret = a / b;
		break;
	}
	default:
		break;
	}
	nums.push(ret);
}
int Computer(const char* formula) 
{
	if (formula == NULL)return INT_MIN;
	stack<int> nums;
	stack<char> ops;
	int i = 0;
	while (formula[i] != '\0')
	{
		if (formula[i] >= '0' && formula[i] <= '9')
		{
			int num = 0;
			while (formula[i] >= '0' && formula[i] <= '9')
			{
				num = num * 10 + (formula[i++] - '0');
			}
			nums.push(num);
		}
		else if (formula[i] == '+' || formula[i] == '-' || formula[i] == '*' || formula[i] == '/')
		{
			while (!ops.empty() && priority(ops.top()) >= priority(formula[i]))
			{
				if (ops.top() == '/' && nums.top() == '0')return INT_MIN;
				caculate(nums, ops);
			}
			ops.push(formula[i++]);
		}
		else if (formula[i] == '(')
		{
			ops.push(formula[i++]);
		}
		else if (formula[i] == ')')
		{
			while (!ops.empty() && ops.top() != '(')
			{
				if (ops.top() == '/' && nums.top() == '0')return INT_MIN;
				caculate(nums, ops);
			}
			if (ops.empty())return INT_MIN;
			ops.pop();
			i++;
		}
		else return INT_MIN;
	}
	while (!ops.empty())
	{
		if (ops.top() == '(')return INT_MIN;
		if (ops.top() == '/' && nums.top() == '0')return INT_MIN;
		caculate(nums, ops);
	}
	if (nums.size() != 1)return INT_MIN;
	return nums.top();
}
#pragma endregion

#pragma endregion
#pragma region Queue
typedef struct SqQueue 
{
	int front, rear;
	int data[MAXSIZE];
}SqQueue;
void InitSqQueue(SqQueue& queue)
{
	queue.front = 0;
	queue.rear = 0;
}
bool SqQueueEnqueue(SqQueue& queue, int value)
{
	if ((queue.rear + 1) % MAXSIZE == queue.front)return false;
	queue.data[queue.rear] = value;
	queue.rear = (queue.rear + 1) % MAXSIZE;
	return true;
}
bool SqQueueDequeue(SqQueue& queue, int& value)
{
	if (queue.front == queue.rear)return false;
	value = queue.data[queue.front];
	queue.front = (queue.front + 1) % MAXSIZE;
	return true;
}
int GetSqQueueLength(const SqQueue& queue)
{
	return (queue.rear - queue.front + MAXSIZE) % MAXSIZE;
}
typedef struct LinkQueue
{
	LNode* front, * rear;
}LinkQueue;
void InitLinkQueue(LinkQueue& queue)
{
	queue.front = NULL;
	queue.rear = NULL;
}
bool LinkQueueEnqueue(LinkQueue& queue,LNode* node)
{
	if (node == NULL)return false;
	node->next = NULL;
	if (queue.front == NULL)
	{
		queue.front = node;
		queue.rear = queue.front;
		return true;
	}
	queue.rear->next = node;
	queue.rear = node;
	return true;
}
bool LinkQueueDequeue(LinkQueue& queue, int& value)
{
	if (queue.front == NULL)return false;
	LNode* q = queue.front;
	value = q->value;
	queue.front = queue.front->next;
	if (queue.front == NULL)queue.rear = NULL;
	free(q);
	return true;
}
int GetLinkQueueLength(const LinkQueue& queue)
{
	int length = 0;
	LNode* q = queue.front;
	while (q)
	{
		q = q->next;
		length++;
	}
	return length;
}
#pragma endregion
#pragma region KMP
int Index_KMP(string S, string T)
{
	vector<int> next = GetNext(T);
	int i = 0, j = 0;
	while (i < S.length() && j < T.length())
	{
		if (S[i] == T[j])
		{
			i++, j++;
		}
		else if (j == 0)i++;
		else j = next[j - 1];
	}
	if (j >= T.length())
	{
		return i - T.length();
	}
	return 0;
}
vector<int> GetNext(const string& T)
{
	int n = T.size();
	vector<int> next(n, 0);
	int k = 0;
	for (int i = 1; i < n; ++i) 
	{
		while (k > 0 && T[k] != T[i]) k = next[k - 1];
		if (T[k] == T[i]) ++k;
		next[i] = k;
	}
	return next;
}
#pragma endregion

int main()
{
	{
		SqList L;
		InitSqList(L);
		SqListInsert(L, 1, 1);
		SqListInsert(L, 2, 2);
		SqListInsert(L, 3, 3);
		Show(L);
		SqListInsert(L, 4, 5);
		Show(L);
		SqListDelete(L, 2);
		Show(L);
		int pos = SqListSelect(L, 3);
		cout << pos << endl;
		SqListUpdate(L, 2, 10);
		Show(L);
		pos = SqListSelect(L, 3);
		cout << pos << endl;
	}
	{

	}
	return 0;
}