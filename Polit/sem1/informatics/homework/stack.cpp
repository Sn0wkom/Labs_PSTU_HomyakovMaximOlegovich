#include <iostream>

using namespace std;

struct Node
{
	int data;
	Node* next;
};

class stack
{
	Node* top_stack = nullptr;

public:
	~stack()
	{
		while (!empty())
			pop();
	}

	void push(int data)
	{
		top_stack = new Node{ data,top_stack };
	}

	bool empty() const { return top_stack == nullptr; }

	void pop()
	{
		if (empty()) return;
		Node* cur = top_stack;
		top_stack = top_stack->next;
		delete cur;
	}
	
	int top() const { return top_stack->data; }

	void print() const
	{
		cout << "stack:";
		for (Node* head = top_stack; head != nullptr; head = head->next)
			cout << head->data << " ";
		cout << endl;
	}
};

int cath(stack& st, int index)
{
	int current = st.top();
	st.pop();

	if (index == 1)
		return current;

	int targ = cath(st, index - 1);

	st.push(current);
	return targ;
}

void jang(stack& st)
{
	int numb = cath(st, 3);
	st.push(numb);
}

int main() 
{
	setlocale(LC_ALL, "ru");

	stack st;

	st.push(10);
	st.push(20);
	st.push(30);
	st.push(40);

	cout << "До:    ";
	st.print();

	jang(st);

	cout << "После: ";
	st.print();

	return 0;
}