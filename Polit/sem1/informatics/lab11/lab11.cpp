#include <iostream>
#include <string>

using namespace std;

class SinglyList {
private:
    struct Node {
        int data;
        Node* next;
        Node(int val) : data(val), next(nullptr) {}
    };

    Node* head;
    int size;

public:
    SinglyList() : head(nullptr), size(0) {}
    ~SinglyList() { clear(); }

    int get_size() const { return size; }

    void print(const string& msg = "") const {
        if (!msg.empty()) cout << msg << ": ";
        if (!head) {
            cout << "[пусто]" << endl;
            return;
        }
        Node* curr = head;
        while (curr) {
            cout << curr->data << (curr->next ? " -> " : "");
            curr = curr->next;
        }
        cout << endl;
    }

    void push_front(int val) {
        Node* newNode = new Node(val);
        newNode->next = head;
        head = newNode;
        size++;
    }

    void push_back(int val) {
        Node* newNode = new Node(val);
        if (!head) {
            head = newNode;
        }
        else {
            Node* curr = head;
            while (curr->next) curr = curr->next;
            curr->next = newNode;
        }
        size++;
    }

    void insert_at(int index, int val) {
        if (index < 0 || index > size) {
            cout << "Ошибка: некорректный индекс " << index << endl;
            return;
        }
        if (index == 0) {
            push_front(val);
            return;
        }
        Node* curr = head;
        for (int i = 0; i < index - 1; ++i) curr = curr->next;
        Node* newNode = new Node(val);
        newNode->next = curr->next;
        curr->next = newNode;
        size++;
    }

    void insert_before(int target, int val) {
        if (!head) return;
        if (head->data == target) {
            push_front(val);
            return;
        }
        Node* curr = head;
        while (curr->next && curr->next->data != target) {
            curr = curr->next;
        }
        if (curr->next) {
            Node* newNode = new Node(val);
            newNode->next = curr->next;
            curr->next = newNode;
            size++;
        }
        else {
            cout << "Элемент " << target << " не найден." << endl;
        }
    }

    void insert_after(int target, int val) {
        Node* curr = head;
        while (curr && curr->data != target) {
            curr = curr->next;
        }
        if (curr) {
            Node* newNode = new Node(val);
            newNode->next = curr->next;
            curr->next = newNode;
            size++;
        }
        else {
            cout << "Элемент " << target << " не найден." << endl;
        }
    }

    void remove_k(int index, int k) {
        if (index < 0 || index >= size || k <= 0) return;
        for (int i = 0; i < k && index < size; ++i) {
            if (index == 0) {
                Node* temp = head;
                head = head->next;
                delete temp;
            }
            else {
                Node* curr = head;
                for (int j = 0; j < index - 1; ++j) curr = curr->next;
                Node* temp = curr->next;
                curr->next = temp->next;
                delete temp;
            }
            size--;
        }
    }

    void insert_k(int index, int k, const int* values) {
        if (index < 0 || index > size) return;
        for (int i = 0; i < k; ++i) {
            insert_at(index + i, values[i]);
        }
    }

    void insertion_sort() {
        if (!head || !head->next) return;
        cout << "\n--- Этапы сортировки вставками (Однонаправленный) ---" << endl;
        Node* sorted = nullptr;
        Node* curr = head;
        int step = 1;

        while (curr) {
            Node* nextNode = curr->next;
            if (!sorted || sorted->data >= curr->data) {
                curr->next = sorted;
                sorted = curr;
            }
            else {
                Node* temp = sorted;
                while (temp->next && temp->next->data < curr->data) {
                    temp = temp->next;
                }
                curr->next = temp->next;
                temp->next = curr;
            }
            head = sorted;
            Node* tail = sorted;
            while (tail->next) tail = tail->next;
            tail->next = nextNode;

            print("Этап " + to_string(step++));

            tail->next = nullptr;
            curr = nextNode;
        }
        head = sorted;
    }

    void clear() {
        while (head) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
        size = 0;
    }
};

class DoublyList {
private:
    struct Node {
        int data;
        Node* prev;
        Node* next;
        Node(int val) : data(val), prev(nullptr), next(nullptr) {}
    };

    Node* head;
    Node* tail;
    int size;

public:
    DoublyList() : head(nullptr), tail(nullptr), size(0) {}
    ~DoublyList() { clear(); }

    void print(const string& msg = "") const {
        if (!msg.empty()) cout << msg << ": ";
        if (!head) {
            cout << "[пусто]" << endl;
            return;
        }
        Node* curr = head;
        while (curr) {
            cout << curr->data << (curr->next ? " <-> " : "");
            curr = curr->next;
        }
        cout << endl;
    }

    void push_front(int val) {
        Node* newNode = new Node(val);
        if (!head) {
            head = tail = newNode;
        }
        else {
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        }
        size++;
    }

    void push_back(int val) {
        Node* newNode = new Node(val);
        if (!tail) {
            head = tail = newNode;
        }
        else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
        size++;
    }

    void insert_at(int index, int val) {
        if (index < 0 || index > size) {
            cout << "Ошибка: некорректный индекс " << index << endl;
            return;
        }
        if (index == 0) { push_front(val); return; }
        if (index == size) { push_back(val); return; }

        Node* curr = head;
        for (int i = 0; i < index; ++i) curr = curr->next;

        Node* newNode = new Node(val);
        newNode->prev = curr->prev;
        newNode->next = curr;
        curr->prev->next = newNode;
        curr->prev = newNode;
        size++;
    }

    void insert_before(int target, int val) {
        Node* curr = head;
        while (curr && curr->data != target) curr = curr->next;
        if (!curr) {
            cout << "Элемент " << target << " не найден." << endl;
            return;
        }
        if (curr == head) { push_front(val); return; }

        Node* newNode = new Node(val);
        newNode->prev = curr->prev;
        newNode->next = curr;
        curr->prev->next = newNode;
        curr->prev = newNode;
        size++;
    }

    void insert_after(int target, int val) {
        Node* curr = head;
        while (curr && curr->data != target) curr = curr->next;
        if (!curr) {
            cout << "Элемент " << target << " не найден." << endl;
            return;
        }
        if (curr == tail) { push_back(val); return; }

        Node* newNode = new Node(val);
        newNode->next = curr->next;
        newNode->prev = curr;
        curr->next->prev = newNode;
        curr->next = newNode;
        size++;
    }

    void remove_k(int index, int k) {
        if (index < 0 || index >= size || k <= 0) return;
        for (int i = 0; i < k && index < size; ++i) {
            Node* curr = head;
            for (int j = 0; j < index; ++j) curr = curr->next;

            if (curr->prev) curr->prev->next = curr->next;
            else head = curr->next;

            if (curr->next) curr->next->prev = curr->prev;
            else tail = curr->prev;

            delete curr;
            size--;
        }
    }

    void insert_k(int index, int k, const int* values) {
        if (index < 0 || index > size) return;
        for (int i = 0; i < k; ++i) {
            insert_at(index + i, values[i]);
        }
    }

    void insertion_sort() {
        if (!head || !head->next) return;
        cout << "\n--- Этапы сортировки вставками (Двунаправленный) ---" << endl;
        Node* curr = head->next;
        int step = 1;

        while (curr) {
            int key = curr->data;
            Node* prevNode = curr->prev;
            while (prevNode && prevNode->data > key) {
                prevNode->next->data = prevNode->data;
                prevNode = prevNode->prev;
            }
            if (!prevNode) head->data = key;
            else prevNode->next->data = key;

            print("Этап " + to_string(step++));
            curr = curr->next;
        }
    }

    void clear() {
        while (head) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
        tail = nullptr;
        size = 0;
    }
};

int main() {
    setlocale(LC_ALL, "Russian");
    cout << "=== РАБОТА С ОДНОНАПРАВЛЕННЫМ СПИСКОМ ===" << endl;
    SinglyList sList;
    sList.push_back(30);
    sList.push_front(10);
    sList.insert_at(1, 20);
    sList.print("После добавления в начало, конец и по индексу");
    sList.insert_before(20, 15);
    sList.insert_after(20, 25);
    sList.print("После вставки до (15) и после (25) элемента 20");
    int addArr[] = { 99, 88 };
    sList.insert_k(2, 2, addArr);
    sList.print("После добавления 2 элементов с индекса 2");
    sList.remove_k(2, 2);
    sList.print("После удаления 2 элементов с индекса 2");
    sList.insertion_sort();
    sList.clear();
    sList.print("После удаления списка");
    cout << "\n=== РАБОТА С ДВУНАПРАВЛЕННЫМ СПИСКОМ ===" << endl;
    DoublyList dList;
    dList.push_back(40);
    dList.push_front(10);
    dList.insert_at(1, 30);
    dList.print("После добавления в начало, конец и по индексу");
    dList.insert_before(30, 20);
    dList.insert_after(40, 50);
    dList.print("После вставки до (20) и после (50)");
    int addArr2[] = { 77, 66, 55 };
    dList.insert_k(1, 3, addArr2);
    dList.print("После добавления 3 элементов с индекса 1");
    dList.remove_k(1, 3);
    dList.print("После удаления 3 элементов с индекса 1");
    dList.insertion_sort();
    dList.clear();
    dList.print("После удаления списка");
    return 0;
}