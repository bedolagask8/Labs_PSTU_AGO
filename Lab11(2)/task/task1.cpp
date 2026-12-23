#include <iostream>
#include <fstream>
#include <iomanip>
#include <cmath>
#include <cstdlib>
#include <ctime>

using namespace std;

void printHeader(const char* title) {
    cout << "\n====================================================================\n";
    cout << "  " << title << "\n";
    cout << "====================================================================\n";
}

void printSubHeader(const char* title) {
    cout << "\n--- " << title << " ---\n";
}

struct SNode {
    int data;
    SNode* next;
};

struct DNode {
    int data;
    DNode* prev;
    DNode* next;
};

SNode* sCreateEmpty() {
    return nullptr;
}

SNode* sMakeNode(int value) {
    SNode* node = new SNode;
    node->data = value;
    node->next = nullptr;
    return node;
}

void sPrint(SNode* head, const char* label = "Однонаправленный список") {
    cout << label << ": ";
    if (head == nullptr) {
        cout << "[пусто]\n";
        return;
    }
    SNode* cur = head;
    while (cur != nullptr) {
        cout << cur->data;
        if (cur->next != nullptr) cout << " -> ";
        cur = cur->next;
    }
    cout << " -> NULL\n";
}

int sLength(SNode* head) {
    int cnt = 0;
    while (head != nullptr) {
        cnt++;
        head = head->next;
    }
    return cnt;
}

void sPushFront(SNode*& head, int value) {
    SNode* node = sMakeNode(value);
    node->next = head;
    head = node;
}

void sPushBack(SNode*& head, int value) {
    SNode* node = sMakeNode(value);
    if (head == nullptr) {
        head = node;
        return;
    }
    SNode* cur = head;
    while (cur->next != nullptr) {
        cur = cur->next;
    }
    cur->next = node;
}

void sInsertAt(SNode*& head, int index, int value) {
    if (index <= 0 || head == nullptr) {
        sPushFront(head, value);
        return;
    }
    SNode* cur = head;
    int i = 0;
    while (cur->next != nullptr && i < index - 1) {
        cur = cur->next;
        i++;
    }
    SNode* node = sMakeNode(value);
    node->next = cur->next;
    cur->next = node;
}

bool sInsertBeforeKey(SNode*& head, int key, int value) {
    if (head == nullptr) return false;
    if (head->data == key) {
        sPushFront(head, value);
        return true;
    }
    SNode* prev = head;
    SNode* cur = head->next;
    while (cur != nullptr && cur->data != key) {
        prev = cur;
        cur = cur->next;
    }
    if (cur == nullptr) return false;
    SNode* node = sMakeNode(value);
    node->next = cur;
    prev->next = node;
    return true;
}

bool sInsertAfterKey(SNode*& head, int key, int value) {
    SNode* cur = head;
    while (cur != nullptr && cur->data != key) {
        cur = cur->next;
    }
    if (cur == nullptr) return false;
    SNode* node = sMakeNode(value);
    node->next = cur->next;
    cur->next = node;
    return true;
}

bool sDeleteByKey(SNode*& head, int key) {
    if (head == nullptr) return false;
    if (head->data == key) {
        SNode* tmp = head;
        head = head->next;
        delete tmp;
        return true;
    }
    SNode* prev = head;
    SNode* cur = head->next;
    while (cur != nullptr && cur->data != key) {
        prev = cur;
        cur = cur->next;
    }
    if (cur == nullptr) return false;
    prev->next = cur->next;
    delete cur;
    return true;
}

int sDeleteKFromIndex(SNode*& head, int index, int k) {
    if (head == nullptr || index < 0 || k <= 0) return 0;
    int removed = 0;

    while (head != nullptr && index == 0 && removed < k) {
        SNode* tmp = head;
        head = head->next;
        delete tmp;
        removed++;
    }
    if (removed == k || head == nullptr) return removed;

    SNode* prev = head;
    int pos = 0;
    while (prev->next != nullptr && pos < index - 1) {
        prev = prev->next;
        pos++;
    }

    while (prev->next != nullptr && removed < k) {
        SNode* tmp = prev->next;
        prev->next = tmp->next;
        delete tmp;
        removed++;
    }
    return removed;
}

void sInsertKFromIndex(SNode*& head, int index, int k, const int values[]) {
    for (int i = 0; i < k; i++) {
        sInsertAt(head, index + i, values[i]);
    }
}

void sInsertionSortStepByStep(SNode*& head) {
    cout << "\n[Пошаговая сортировка вставками — однонаправленный список]\n";
    if (head == nullptr || head->next == nullptr) {
        sPrint(head, "Уже отсортирован");
        return;
    }

    SNode* sorted = nullptr;
    SNode* cur = head;
    int step = 0;

    while (cur != nullptr) {
        step++;
        SNode* nextNode = cur->next;
        int val = cur->data;

        if (sorted == nullptr || sorted->data >= cur->data) {
            cur->next = sorted;
            sorted = cur;
        } else {
            SNode* p = sorted;
            while (p->next != nullptr && p->next->data < cur->data) {
                p = p->next;
            }
            cur->next = p->next;
            p->next = cur;
        }

        cout << "Шаг " << step << " (вставили " << val << "): ";
        SNode* tmp = sorted;
        while (tmp != nullptr) {
            cout << tmp->data << (tmp->next ? " -> " : "");
            tmp = tmp->next;
        }
        if (nextNode != nullptr) {
            cout << "  | осталось: ";
            SNode* r = nextNode;
            while (r != nullptr) {
                cout << r->data << (r->next ? " " : "");
                r = r->next;
            }
        }
        cout << "\n";
        cur = nextNode;
    }
    head = sorted;
}

bool sSaveToFile(SNode* head, const char* filename) {
    ofstream fout(filename);
    if (!fout.is_open()) return false;
    int n = sLength(head);
    fout << n << "\n";
    SNode* cur = head;
    while (cur != nullptr) {
        fout << cur->data << " ";
        cur = cur->next;
    }
    fout << "\n";
    fout.close();
    return true;
}

SNode* sLoadFromFile(const char* filename) {
    ifstream fin(filename);
    if (!fin.is_open()) return nullptr;
    int n = 0;
    fin >> n;
    SNode* head = nullptr;
    for (int i = 0; i < n; i++) {
        int val = 0;
        if (fin >> val) sPushBack(head, val);
    }
    fin.close();
    return head;
}

void sClear(SNode*& head) {
    while (head != nullptr) {
        SNode* tmp = head;
        head = head->next;
        delete tmp;
    }
}

struct DList {
    DNode* head;
    DNode* tail;
};

DList dCreateEmpty() {
    DList list;
    list.head = nullptr;
    list.tail = nullptr;
    return list;
}

DNode* dMakeNode(int value) {
    DNode* node = new DNode;
    node->data = value;
    node->prev = nullptr;
    node->next = nullptr;
    return node;
}

void dPrintForward(const DList& list, const char* label = "Двунаправленный список (->)") {
    cout << label << ": ";
    if (list.head == nullptr) {
        cout << "[пусто]\n";
        return;
    }
    DNode* cur = list.head;
    while (cur != nullptr) {
        cout << cur->data;
        if (cur->next != nullptr) cout << " <-> ";
        cur = cur->next;
    }
    cout << "\n";
}

void dPrintBackward(const DList& list, const char* label = "Двунаправленный список (<-)") {
    cout << label << ": ";
    if (list.tail == nullptr) {
        cout << "[пусто]\n";
        return;
    }
    DNode* cur = list.tail;
    while (cur != nullptr) {
        cout << cur->data;
        if (cur->prev != nullptr) cout << " <-> ";
        cur = cur->prev;
    }
    cout << "\n";
}

void dPushFront(DList& list, int value) {
    DNode* node = dMakeNode(value);
    node->next = list.head;
    if (list.head != nullptr) {
        list.head->prev = node;
    } else {
        list.tail = node;
    }
    list.head = node;
}

void dPushBack(DList& list, int value) {
    DNode* node = dMakeNode(value);
    node->prev = list.tail;
    if (list.tail != nullptr) {
        list.tail->next = node;
    } else {
        list.head = node;
    }
    list.tail = node;
}

void dInsertAt(DList& list, int index, int value) {
    if (index <= 0 || list.head == nullptr) {
        dPushFront(list, value);
        return;
    }
    DNode* cur = list.head;
    int i = 0;
    while (cur != nullptr && i < index) {
        cur = cur->next;
        i++;
    }
    if (cur == nullptr) {
        dPushBack(list, value);
        return;
    }
    DNode* node = dMakeNode(value);
    node->prev = cur->prev;
    node->next = cur;
    if (cur->prev != nullptr) cur->prev->next = node;
    cur->prev = node;
}

bool dInsertBeforeKey(DList& list, int key, int value) {
    DNode* cur = list.head;
    while (cur != nullptr && cur->data != key) {
        cur = cur->next;
    }
    if (cur == nullptr) return false;
    if (cur == list.head) {
        dPushFront(list, value);
        return true;
    }
    DNode* node = dMakeNode(value);
    node->prev = cur->prev;
    node->next = cur;
    cur->prev->next = node;
    cur->prev = node;
    return true;
}

bool dInsertAfterKey(DList& list, int key, int value) {
    DNode* cur = list.head;
    while (cur != nullptr && cur->data != key) {
        cur = cur->next;
    }
    if (cur == nullptr) return false;
    if (cur == list.tail) {
        dPushBack(list, value);
        return true;
    }
    DNode* node = dMakeNode(value);
    node->next = cur->next;
    node->prev = cur;
    cur->next->prev = node;
    cur->next = node;
    return true;
}

bool dDeleteByKey(DList& list, int key) {
    DNode* cur = list.head;
    while (cur != nullptr && cur->data != key) {
        cur = cur->next;
    }
    if (cur == nullptr) return false;
    if (cur->prev != nullptr) cur->prev->next = cur->next;
    else list.head = cur->next;
    if (cur->next != nullptr) cur->next->prev = cur->prev;
    else list.tail = cur->prev;
    delete cur;
    return true;
}

int dDeleteKFromIndex(DList& list, int index, int k) {
    if (list.head == nullptr || index < 0 || k <= 0) return 0;
    DNode* cur = list.head;
    int i = 0;
    while (cur != nullptr && i < index) {
        cur = cur->next;
        i++;
    }
    int removed = 0;
    while (cur != nullptr && removed < k) {
        DNode* nextNode = cur->next;
        if (cur->prev != nullptr) cur->prev->next = cur->next;
        else list.head = cur->next;
        if (cur->next != nullptr) cur->next->prev = cur->prev;
        else list.tail = cur->prev;
        delete cur;
        cur = nextNode;
        removed++;
    }
    return removed;
}

void dInsertKFromIndex(DList& list, int index, int k, const int values[]) {
    for (int i = 0; i < k; i++) {
        dInsertAt(list, index + i, values[i]);
    }
}

void dInsertionSortStepByStep(DList& list) {
    cout << "\n[Пошаговая сортировка вставками — двунаправленный список]\n";
    if (list.head == nullptr || list.head->next == nullptr) {
        dPrintForward(list, "Уже отсортирован");
        return;
    }

    DNode* cur = list.head->next;
    int step = 0;
    while (cur != nullptr) {
        step++;
        DNode* nextNode = cur->next;
        int key = cur->data;

        if (cur->prev != nullptr) cur->prev->next = cur->next;
        if (cur->next != nullptr) cur->next->prev = cur->prev;
        else list.tail = cur->prev;

        DNode* pos = cur->prev;
        while (pos != nullptr && pos->data > key) {
            pos = pos->prev;
        }

        if (pos == nullptr) {

            cur->prev = nullptr;
            cur->next = list.head;
            if (list.head != nullptr) list.head->prev = cur;
            list.head = cur;
        } else {

            cur->next = pos->next;
            cur->prev = pos;
            if (pos->next != nullptr) pos->next->prev = cur;
            else list.tail = cur;
            pos->next = cur;
        }

        cout << "Шаг " << step << " (ключ " << key << "): ";
        DNode* p = list.head;
        while (p != nullptr) {
            cout << p->data << (p->next ? " <-> " : "");
            p = p->next;
        }
        cout << "\n";
        cur = nextNode;
    }
}

void dClear(DList& list) {
    DNode* cur = list.head;
    while (cur != nullptr) {
        DNode* tmp = cur;
        cur = cur->next;
        delete tmp;
    }
    list.head = nullptr;
    list.tail = nullptr;
}

struct StackNode {
    int data;
    StackNode* next;
};

void stackInit(StackNode*& top) {
    top = nullptr;
}

bool stackIsEmpty(StackNode* top) {
    return top == nullptr;
}

void stackPush(StackNode*& top, int value) {
    StackNode* node = new StackNode;
    node->data = value;
    node->next = top;
    top = node;
}

bool stackPop(StackNode*& top, int& outValue) {
    if (top == nullptr) return false;
    StackNode* tmp = top;
    outValue = tmp->data;
    top = top->next;
    delete tmp;
    return true;
}

void stackPrint(StackNode* top, const char* label = "Стек (вершина -> дно)") {
    cout << label << ": ";
    if (top == nullptr) {
        cout << "[пусто]\n";
        return;
    }
    StackNode* cur = top;
    while (cur != nullptr) {
        cout << cur->data << (cur->next ? " | " : "");
        cur = cur->next;
    }
    cout << "\n";
}

int stackSize(StackNode* top) {
    int n = 0;
    while (top != nullptr) {
        n++;
        top = top->next;
    }
    return n;
}

void stackPushBottom(StackNode*& top, int value) {
    StackNode* aux = nullptr;
    int x = 0;
    while (stackPop(top, x)) {
        stackPush(aux, x);
    }
    stackPush(top, value);
    while (stackPop(aux, x)) {
        stackPush(top, x);
    }
}

void stackInsertAt(StackNode*& top, int index, int value) {
    if (index <= 0) {
        stackPush(top, value);
        return;
    }
    StackNode* aux = nullptr;
    int x = 0, i = 0;
    while (i < index && stackPop(top, x)) {
        stackPush(aux, x);
        i++;
    }
    stackPush(top, value);
    while (stackPop(aux, x)) {
        stackPush(top, x);
    }
}

bool stackInsertBeforeKey(StackNode*& top, int key, int value) {
    StackNode* aux = nullptr;
    int x = 0;
    bool found = false;
    while (stackPop(top, x)) {
        if (!found && x == key) {
            stackPush(top, x);
            stackPush(top, value);
            found = true;
            break;
        }
        stackPush(aux, x);
    }
    while (stackPop(aux, x)) {
        stackPush(top, x);
    }
    return found;
}

bool stackInsertAfterKey(StackNode*& top, int key, int value) {
    StackNode* aux = nullptr;
    int x = 0;
    bool found = false;
    while (stackPop(top, x)) {
        stackPush(aux, x);
        if (!found && x == key) {
            stackPush(aux, value);
            found = true;
        }
    }
    while (stackPop(aux, x)) {
        stackPush(top, x);
    }
    return found;
}

int stackDeleteKFromIndex(StackNode*& top, int index, int k) {
    StackNode* aux = nullptr;
    int x = 0, i = 0, removed = 0;
    while (i < index && stackPop(top, x)) {
        stackPush(aux, x);
        i++;
    }
    while (removed < k && stackPop(top, x)) {
        removed++;
    }
    while (stackPop(aux, x)) {
        stackPush(top, x);
    }
    return removed;
}

void stackInsertKFromIndex(StackNode*& top, int index, int k, const int values[]) {
    for (int i = 0; i < k; i++) {
        stackInsertAt(top, index + i, values[i]);
    }
}

void stackInsertionSortStepByStep(StackNode*& top) {
    cout << "\n[Пошаговая сортировка стека вставками]\n";
    StackNode* sorted = nullptr;
    int step = 0;
    while (!stackIsEmpty(top)) {
        step++;
        int cur = 0;
        stackPop(top, cur);
        int tmp = 0;
        while (!stackIsEmpty(sorted) && sorted->data > cur) {
            stackPop(sorted, tmp);
            stackPush(top, tmp);
        }
        stackPush(sorted, cur);
        cout << "Шаг " << step << " (вставили " << cur << "): ";
        stackPrint(sorted, "отсортированный стек");
    }
    top = sorted;
}

bool stackDeleteByKey(StackNode*& top, int key) {
    StackNode* aux = nullptr;
    int x = 0;
    bool found = false;
    while (stackPop(top, x)) {
        if (!found && x == key) {
            found = true;
            break;
        }
        stackPush(aux, x);
    }
    while (stackPop(aux, x)) {
        stackPush(top, x);
    }
    return found;
}

void stackClear(StackNode*& top) {
    int x = 0;
    while (stackPop(top, x)) {}
}

struct DStackNode {
    int data;
    DStackNode* prev;
    DStackNode* next;
};

struct DStack {
    DStackNode* top;
    DStackNode* bottom;
};

void dstackInit(DStack& s) { s.top = nullptr; s.bottom = nullptr; }

void dstackPush(DStack& s, int value) {
    DStackNode* node = new DStackNode{value, nullptr, s.top};
    if (s.top) s.top->prev = node;
    else s.bottom = node;
    s.top = node;
}

bool dstackPop(DStack& s, int& outVal) {
    if (!s.top) return false;
    DStackNode* tmp = s.top;
    outVal = tmp->data;
    s.top = tmp->next;
    if (s.top) s.top->prev = nullptr;
    else s.bottom = nullptr;
    delete tmp;
    return true;
}

void dstackPrint(const DStack& s, const char* label = "Двунаправленный стек") {
    cout << label << ": ";
    DStackNode* cur = s.top;
    while (cur) {
        cout << cur->data << (cur->next ? " <-> " : "");
        cur = cur->next;
    }
    if (!s.top) cout << "[пусто]";
    cout << "\n";
}

void dstackClear(DStack& s) {
    int v = 0;
    while (dstackPop(s, v)) {}
}

struct QueueNode {
    int data;
    QueueNode* next;
};

struct Queue {
    QueueNode* front;
    QueueNode* rear;
};

void queueInit(Queue& q) {
    q.front = nullptr;
    q.rear = nullptr;
}

bool queueIsEmpty(const Queue& q) {
    return q.front == nullptr;
}

void queueEnqueue(Queue& q, int value) {
    QueueNode* node = new QueueNode{value, nullptr};
    if (q.rear == nullptr) {
        q.front = q.rear = node;
    } else {
        q.rear->next = node;
        q.rear = node;
    }
}

bool queueDequeue(Queue& q, int& outVal) {
    if (q.front == nullptr) return false;
    QueueNode* tmp = q.front;
    outVal = tmp->data;
    q.front = q.front->next;
    if (q.front == nullptr) q.rear = nullptr;
    delete tmp;
    return true;
}

int queueSize(const Queue& q) {
    int n = 0;
    QueueNode* cur = q.front;
    while (cur) {
        n++;
        cur = cur->next;
    }
    return n;
}

void queuePrint(const Queue& q, const char* label = "Очередь (начало -> конец)") {
    cout << label << ": ";
    if (!q.front) {
        cout << "[пусто]\n";
        return;
    }
    QueueNode* cur = q.front;
    while (cur) {
        cout << cur->data << (cur->next ? " <- " : "");
        cur = cur->next;
    }
    cout << "\n";
}

void queueInsertAt(Queue& q, int index, int value) {
    int n = queueSize(q);
    if (index <= 0) {
        Queue newQ;
        queueInit(newQ);
        queueEnqueue(newQ, value);
        int x = 0;
        while (queueDequeue(q, x)) queueEnqueue(newQ, x);
        q = newQ;
        return;
    }
    if (index >= n) {
        queueEnqueue(q, value);
        return;
    }
    Queue newQ;
    queueInit(newQ);
    int x = 0, i = 0;
    while (queueDequeue(q, x)) {
        if (i == index) queueEnqueue(newQ, value);
        queueEnqueue(newQ, x);
        i++;
    }
    q = newQ;
}

bool queueInsertBeforeKey(Queue& q, int key, int value) {
    Queue newQ;
    queueInit(newQ);
    int x = 0;
    bool found = false;
    while (queueDequeue(q, x)) {
        if (!found && x == key) {
            queueEnqueue(newQ, value);
            found = true;
        }
        queueEnqueue(newQ, x);
    }
    q = newQ;
    return found;
}

bool queueInsertAfterKey(Queue& q, int key, int value) {
    Queue newQ;
    queueInit(newQ);
    int x = 0;
    bool found = false;
    while (queueDequeue(q, x)) {
        queueEnqueue(newQ, x);
        if (!found && x == key) {
            queueEnqueue(newQ, value);
            found = true;
        }
    }
    q = newQ;
    return found;
}

int queueDeleteKFromIndex(Queue& q, int index, int k) {
    Queue newQ;
    queueInit(newQ);
    int x = 0, i = 0, removed = 0;
    while (queueDequeue(q, x)) {
        if (i >= index && removed < k) {
            removed++;
        } else {
            queueEnqueue(newQ, x);
        }
        i++;
    }
    q = newQ;
    return removed;
}

void queueInsertKFromIndex(Queue& q, int index, int k, const int values[]) {
    for (int i = 0; i < k; i++) {
        queueInsertAt(q, index + i, values[i]);
    }
}

bool queueDeleteByKey(Queue& q, int key) {
    Queue newQ;
    queueInit(newQ);
    int x = 0;
    bool found = false;
    while (queueDequeue(q, x)) {
        if (!found && x == key) {
            found = true;
        } else {
            queueEnqueue(newQ, x);
        }
    }
    q = newQ;
    return found;
}

void queueInsertionSortStepByStep(Queue& q) {
    cout << "\n[Пошаговая сортировка очереди вставками]\n";
    int n = queueSize(q);
    if (n <= 1) {
        queuePrint(q, "Уже отсортирована");
        return;
    }
    int* arr = new int[n];
    int idx = 0, x = 0;
    while (queueDequeue(q, x)) arr[idx++] = x;

    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
        cout << "Шаг " << i << " (вставили " << key << "): ";
        for (int t = 0; t < n; t++) cout << arr[t] << (t + 1 < n ? " <- " : "");
        cout << "\n";
    }

    for (int t = 0; t < n; t++) queueEnqueue(q, arr[t]);
    delete[] arr;
}

void queueClear(Queue& q) {
    int x = 0;
    while (queueDequeue(q, x)) {}
}

double eqF(double x) {
    return 0.25 * x * x * x + x - 1.2502;
}

double eqDF(double x) {
    return 0.75 * x * x + 1.0;
}

double eqD2F(double x) {
    return 1.5 * x;
}

double solveBisection(double a, double b, double eps) {
    printSubHeader("Метод половинного деления (бисекции)");
    cout << fixed << setprecision(7);
    double x0 = a;
    double x1 = b;
    int step = 0;
    while (true) {
        step++;
        double mid = 0.5 * (x0 + x1);
        double fMid = eqF(mid);
        cout << "Шаг " << setw(2) << step
             << " | [a, b] = [" << x0 << ", " << x1 << "]"
             << " | c = " << mid
             << " | f(c) = " << fMid
             << " | |b-a| = " << fabs(x1 - x0) << "\n";
        if (fabs(x1 - x0) <= eps && fabs(fMid) <= eps) {
            return mid;
        }
        if (eqF(x0) * fMid < 0.0) {
            x1 = mid;
        } else {
            x0 = mid;
        }
        if (step > 200) return mid;
    }
}

double solveNewton(double a, double b, double eps) {
    printSubHeader("Метод Ньютона (касательных)");
    cout << fixed << setprecision(7);

    double x = (eqF(b) * eqD2F(b) > 0.0) ? b : a;
    cout << "Начальная точка x0 = " << x << " (f(x0)*f''(x0) > 0)\n";
    int step = 0;
    while (true) {
        step++;
        double fx = eqF(x);
        double dfx = eqDF(x);
        double xNext = x - fx / dfx;
        double diff = fabs(xNext - x);
        cout << "Шаг " << setw(2) << step
             << " | x_prev = " << x
             << " | x_next = " << xNext
             << " | |x_next - x_prev| = " << diff << "\n";
        x = xNext;
        if (diff <= eps || step > 200) break;
    }
    return x;
}

double solveIteration(double a, double b, double eps) {
    printSubHeader("Метод простой итерации");
    cout << fixed << setprecision(7);
    double k = eqDF(b);
    double x = a;
    cout << "Коэффициент k = " << k << ", x0 = " << x << "\n";
    int step = 0;
    while (true) {
        step++;
        double xNext = x - eqF(x) / k;
        double diff = fabs(xNext - x);
        cout << "Шаг " << setw(2) << step
             << " | x_prev = " << x
             << " | x_next = " << xNext
             << " | |x_next - x_prev| = " << diff << "\n";
        x = xNext;
        if (diff <= eps || step > 500) break;
    }
    return x;
}

int main() {
    setlocale(LC_ALL, "Russian");
    srand(static_cast<unsigned>(time(nullptr)));

    printHeader("РАЗДЕЛ 1. СПИСКИ (ОДНОНАПРАВЛЕННЫЙ И ДВУНАПРАВЛЕННЫЙ)");
    SNode* sList = sCreateEmpty();
    DList dList = dCreateEmpty();

    int initVals[] = {15, 4, 22, 9, 12, 3};
    for (int v : initVals) {
        sPushBack(sList, v);
        dPushBack(dList, v);
    }
    sPrint(sList, "Исходный однонаправленный");
    dPrintForward(dList, "Исходный двунаправленный");

    sPushFront(sList, 100);
    sPushBack(sList, 200);
    sInsertAt(sList, 2, 55);
    sInsertBeforeKey(sList, 22, 77);
    sInsertAfterKey(sList, 9, 88);
    sPrint(sList, "После вставок (однонаправленный)");

    dPushFront(dList, 100);
    dPushBack(dList, 200);
    dInsertAt(dList, 2, 55);
    dInsertBeforeKey(dList, 22, 77);
    dInsertAfterKey(dList, 9, 88);
    dPrintForward(dList, "После вставок (двунаправленный)");
    dPrintBackward(dList, "Обратный проход (двунаправленный)");

    sDeleteKFromIndex(sList, 1, 2);
    int addK[] = {301, 302};
    sInsertKFromIndex(sList, 1, 2, addK);
    sPrint(sList, "После удаления/добавления k (однонаправленный)");

    dDeleteKFromIndex(dList, 1, 2);
    dInsertKFromIndex(dList, 1, 2, addK);
    dPrintForward(dList, "После удаления/добавления k (двунаправленный)");

    sDeleteByKey(sList, 12);
    sInsertBeforeKey(sList, 9, 999);
    sSaveToFile(sList, "list_var2.txt");
    SNode* loadedList = sLoadFromFile("list_var2.txt");
    sPrint(loadedList, "Восстановленный из файла (Вариант 2)");
    sClear(loadedList);

    sInsertionSortStepByStep(sList);
    dInsertionSortStepByStep(dList);

    sClear(sList);
    dClear(dList);
    sPrint(sList, "После удаления однонаправленного");
    dPrintForward(dList, "После удаления двунаправленного");

    printHeader("РАЗДЕЛ 2. СТЕКИ НА УЗЛАХ (БЕЗ std::stack)");
    StackNode* st = nullptr;
    stackInit(st);
    for (int v : initVals) stackPush(st, v);
    stackPrint(st, "Исходный стек");
    stackInsertAt(st, 2, 55);
    stackInsertBeforeKey(st, 22, 77);
    stackInsertAfterKey(st, 9, 88);
    stackDeleteKFromIndex(st, 1, 1);
    stackInsertKFromIndex(st, 1, 2, addK);
    stackDeleteByKey(st, 12);
    stackPrint(st, "Стек после операций");
    stackInsertionSortStepByStep(st);
    stackClear(st);
    stackPrint(st, "Стек после очистки");

    DStack dst;
    dstackInit(dst);
    for (int v : initVals) dstackPush(dst, v);
    dstackPrint(dst, "Двунаправленный стек");
    dstackClear(dst);

    printHeader("РАЗДЕЛ 3. ОЧЕРЕДИ НА УЗЛАХ (БЕЗ std::queue)");
    Queue q;
    queueInit(q);
    for (int v : initVals) queueEnqueue(q, v);
    queuePrint(q, "Исходная очередь");
    queueInsertAt(q, 2, 55);
    queueInsertBeforeKey(q, 22, 77);
    queueInsertAfterKey(q, 9, 88);
    queueDeleteKFromIndex(q, 1, 1);
    queueInsertKFromIndex(q, 1, 2, addK);
    queueDeleteByKey(q, 12);
    queuePrint(q, "Очередь после операций");
    queueInsertionSortStepByStep(q);
    queueClear(q);
    queuePrint(q, "Очередь после очистки");

    printHeader("РАЗДЕЛ 4. НЕЛИНЕЙНОЕ УРАВНЕНИЕ 0.25*x^3 + x - 1.2502 = 0");
    double eps = 1e-6;
    double rBis = solveBisection(0.0, 2.0, eps);
    double rNew = solveNewton(0.0, 2.0, eps);
    double rIt  = solveIteration(0.0, 2.0, eps);

    cout << "\nИтоговое сравнение (ориентир: 1.0001):\n";
    cout << fixed << setprecision(7);
    cout << "  Половинное деление : " << rBis << "\n";
    cout << "  Метод Ньютона       : " << rNew << "\n";
    cout << "  Метод итераций      : " << rIt  << "\n";

    return 0;
}
