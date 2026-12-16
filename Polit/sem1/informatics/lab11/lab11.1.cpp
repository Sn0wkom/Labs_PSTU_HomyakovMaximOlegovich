#include <iostream>

using namespace std;

//1. ОДНОНАПРАВЛЕННЫЙ СПИСОК
class List
{
public:
	List()
	{
		size = 0;
		head = nullptr;
	}

	~List()
	{
		clear();
	}

	int get_size() { return size; }

	void print()
	{
		if (head == nullptr)
		{
			cout << "Список пуст" << endl;
			return;
		}
		Node* current = head;
		while (current != nullptr)
		{
			cout << current->data << " -> ";
			current = current->next;
		}
		cout << "NULL" << endl;
	}

	// 2. Добавление в начало, конец и по индексу
	void push_front(int data)
	{
		head = new Node(data, head);
		size++;
	}

	void push_back(int data)
	{
		if (head == nullptr)
		{
			head = new Node(data);
		}
		else
		{
			Node* current = this->head;
			while (current->next != nullptr)
			{
				current = current->next;
			}
			current->next = new Node(data);
		}
		size++;
	}

	void insert_at(int index, int data)
	{
		if (index <= 0 || head == nullptr)
		{
			push_front(data);
			return;
		}
		if (index >= size)
		{
			push_back(data);
			return;
		}
		Node* previous = this->head;
		for (int i = 0; i < index - 1; i++)
		{
			previous = previous->next;
		}
		previous->next = new Node(data, previous->next);
		size++;
	}

	// 3. Добавление перед и после заданного элемента
	void insert_after(int target, int data)
	{
		Node* current = head;
		while (current != nullptr && current->data != target)
		{
			current = current->next;
		}
		if (current != nullptr)
		{
			current->next = new Node(data, current->next);
			size++;
		}
	}

	void insert_before(int target, int data)
	{
		if (head == nullptr) return;
		if (head->data == target)
		{
			push_front(data);
			return;
		}
		Node* current = head;
		while (current->next != nullptr && current->next->data != target)
		{
			current = current->next;
		}
		if (current->next != nullptr)
		{
			current->next = new Node(data, current->next);
			size++;
		}
	}

	// Удаление из начала и по индексу
	void pop_front()
	{
		if (head == nullptr) return;
		Node* temp = head;
		head = head->next;
		delete temp;
		size--;
	}

	void remove_at(int index)
	{
		if (index < 0 || index >= size || head == nullptr) return;
		if (index == 0)
		{
			pop_front();
			return;
		}
		Node* previous = this->head;
		for (int i = 0; i < index - 1; i++)
		{
			previous = previous->next;
		}
		Node* toDelete = previous->next;
		previous->next = toDelete->next;
		delete toDelete;
		size--;
	}

	// 4. Добавление и удаление k элементов начиная с индекса
	void insert_k_at(int index, int k, int start_val)
	{
		for (int i = 0; i < k; i++)
		{
			insert_at(index + i, start_val + i);
		}
	}

	void remove_k_at(int index, int k)
	{
		for (int i = 0; i < k; i++)
		{
			if (index >= size) break;
			remove_at(index);
		}
	}

	// 6. Сортировка методом вставки (по возрастанию)
	void insertion_sort()
	{
		Node* sorted = nullptr;
		Node* current = head;
		while (current != nullptr)
		{
			Node* next = current->next;
			if (sorted == nullptr || sorted->data >= current->data)
			{
				current->next = sorted;
				sorted = current;
			}
			else
			{
				Node* s = sorted;
				while (s->next != nullptr && s->next->data < current->data)
				{
					s = s->next;
				}
				current->next = s->next;
				s->next = current;
			}
			current = next;
		}
		head = sorted;
	}

	// 7. Удвоение списка
	void duplicate()
	{
		int orig_size = size;
		Node* current = head;
		for (int i = 0; i < orig_size; i++)
		{
			push_back(current->data);
			current = current->next;
		}
	}

	int& operator[](const int index)
	{
		int i = 0;
		Node* current = this->head;
		while (current != nullptr)
		{
			if (i == index)
				return current->data;
			current = current->next;
			i++;
		}
		throw out_of_range("Индекс вне диапазона");
	}

	void clear()
	{
		while (size)
			pop_front();
	}

private:
	class Node
	{
	public:
		Node* next;
		int data;
		Node(int data = int(), Node* next = nullptr)
		{
			this->data = data;
			this->next = next;
		}
	};

	int size;
	Node* head;
};

//ДВУНАПРАВЛЕННЫЙ СПИСОК
class DList
{
public:
	DList()
	{
		size = 0;
		head = nullptr;
		tail = nullptr;
	}

	~DList()
	{
		clear();
	}

	int get_size() { return size; }

	void print()
	{
		if (head == nullptr)
		{
			cout << "Список пуст" << endl;
			return;
		}
		Node* current = head;
		cout << "NULL <-> ";
		while (current != nullptr)
		{
			cout << current->data << " <-> ";
			current = current->next;
		}
		cout << "NULL" << endl;
	}

	// 2. Добавление в начало, конец и по индексу
	void push_front(int data)
	{
		Node* newNode = new Node(data, head, nullptr);
		if (head != nullptr)
			head->prev = newNode;
		else
			tail = newNode;
		head = newNode;
		size++;
	}

	void push_back(int data)
	{
		Node* newNode = new Node(data, nullptr, tail);
		if (tail != nullptr)
			tail->next = newNode;
		else
			head = newNode;
		tail = newNode;
		size++;
	}

	void insert_at(int index, int data)
	{
		if (index <= 0 || head == nullptr)
		{
			push_front(data);
			return;
		}
		if (index >= size)
		{
			push_back(data);
			return;
		}
		Node* current = head;
		for (int i = 0; i < index; i++)
		{
			current = current->next;
		}
		Node* newNode = new Node(data, current, current->prev);
		current->prev->next = newNode;
		current->prev = newNode;
		size++;
	}

	// 3. Добавление перед и после заданного элемента
	void insert_after(int target, int data)
	{
		Node* current = head;
		while (current != nullptr && current->data != target)
		{
			current = current->next;
		}
		if (current == nullptr) return;
		if (current == tail)
		{
			push_back(data);
			return;
		}
		Node* newNode = new Node(data, current->next, current);
		current->next->prev = newNode;
		current->next = newNode;
		size++;
	}

	void insert_before(int target, int data)
	{
		Node* current = head;
		while (current != nullptr && current->data != target)
		{
			current = current->next;
		}
		if (current == nullptr) return;
		if (current == head)
		{
			push_front(data);
			return;
		}
		Node* newNode = new Node(data, current, current->prev);
		current->prev->next = newNode;
		current->prev = newNode;
		size++;
	}

	// Удаление из начала и по индексу
	void pop_front()
	{
		if (head == nullptr) return;
		Node* temp = head;
		head = head->next;
		if (head != nullptr)
			head->prev = nullptr;
		else
			tail = nullptr;
		delete temp;
		size--;
	}

	void remove_at(int index)
	{
		if (index < 0 || index >= size || head == nullptr) return;
		if (index == 0)
		{
			pop_front();
			return;
		}
		Node* current = head;
		for (int i = 0; i < index; i++)
		{
			current = current->next;
		}
		if (current->prev != nullptr)
			current->prev->next = current->next;
		if (current->next != nullptr)
			current->next->prev = current->prev;
		else
			tail = current->prev;
		delete current;
		size--;
	}

	// 4. Добавление и удаление k элементов начиная с индекса
	void insert_k_at(int index, int k, int start_val)
	{
		for (int i = 0; i < k; i++)
		{
			insert_at(index + i, start_val + i);
		}
	}

	void remove_k_at(int index, int k)
	{
		for (int i = 0; i < k; i++)
		{
			if (index >= size) break;
			remove_at(index);
		}
	}

	// 6. Сортировка методом вставки (по возрастанию)
	void insertion_sort()
	{
		if (head == nullptr || head->next == nullptr) return;
		Node* current = head->next;
		while (current != nullptr)
		{
			Node* nextNode = current->next;
			int key = current->data;
			Node* scan = current->prev;
			while (scan != nullptr && scan->data > key)
			{
				scan->next->data = scan->data;
				scan = scan->prev;
			}
			if (scan == nullptr)
				head->data = key;
			else
				scan->next->data = key;
			current = nextNode;
		}
	}

	// 7. Удвоение списка
	void duplicate()
	{
		int orig_size = size;
		Node* current = head;
		for (int i = 0; i < orig_size; i++)
		{
			push_back(current->data);
			current = current->next;
		}
	}

	int& operator[](const int index)
	{
		int i = 0;
		Node* current = this->head;
		while (current != nullptr)
		{
			if (i == index)
				return current->data;
			current = current->next;
			i++;
		}
		throw out_of_range("Индекс вне диапазона");
	}

	void clear()
	{
		while (size)
			pop_front();
	}

private:
	class Node
	{
	public:
		Node* next;
		Node* prev;
		int data;
		Node(int data = int(), Node* next = nullptr, Node* prev = nullptr)
		{
			this->data = data;
			this->next = next;
			this->prev = prev;
		}
	};

	int size;
	Node* head;
	Node* tail;
};

int main()
{
	setlocale(LC_ALL, "RU");

	cout << "ОДНОНАПРАВЛЕННЫЙ СПИСОК" << endl;
	List lst;
	lst.push_back(30);
	lst.push_back(10);
	lst.push_back(40);
	cout << "Исходный список (размер " << lst.get_size() << "): ";
	lst.print();

	lst.push_front(5);
	lst.push_back(50);
	lst.insert_at(2, 20);
	cout << "После вставки в начало(5), конец(50) и по индексу 2(20): ";
	lst.print();

	lst.insert_before(20, 15);
	lst.insert_after(20, 25);
	cout << "После вставки до 20(15) и после 20(25): ";
	lst.print();

	lst.insert_k_at(3, 2, 90);
	cout << "После добавления 2 элементов с индекса 3: ";
	lst.print();

	lst.remove_k_at(3, 2);
	cout << "После удаления 2 элементов с индекса 3: ";
	lst.print();

	lst.insertion_sort();
	cout << "После сортировки вставками: ";
	lst.print();

	lst.duplicate();
	cout << "После удвоения списка (размер " << lst.get_size() << "): ";
	lst.print();


	cout << "\nДВУНАПРАВЛЕННЫЙ СПИСОК" << endl;
	DList dlst;
	dlst.push_back(30);
	dlst.push_back(10);
	dlst.push_back(40);
	cout << "Исходный список (размер " << dlst.get_size() << "): ";
	dlst.print();

	dlst.push_front(5);
	dlst.push_back(50);
	dlst.insert_at(2, 20);
	cout << "После вставки в начало(5), конец(50) и по индексу 2(20): ";
	dlst.print();

	dlst.insert_before(20, 15);
	dlst.insert_after(20, 25);
	cout << "После вставки до 20(15) и после 20(25): ";
	dlst.print();

	dlst.insert_k_at(3, 2, 90);
	cout << "После добавления 2 элементов с индекса 3: ";
	dlst.print();
	dlst.remove_k_at(3, 2);
	cout << "После удаления 2 элементов с индекса 3: ";
	dlst.print();
	dlst.insertion_sort();
	cout << "После сортировки вставками: ";
	dlst.print();
	dlst.duplicate();
	cout << "После удвоения списка (размер " << dlst.get_size() << "): ";
	dlst.print();

	return 0;
}