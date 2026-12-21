#include <iostream>
#include <string>
#include <limits>
#include <locale>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

// Вариант 2: структура данных "Сотрудник" (с поддержкой ключа/зарплаты для сортировки)
struct Employee {
    string fio;
    string post;
    int birthYear;
    double salary;

    friend ostream& operator<<(ostream& os, const Employee& e) {
        os << "[" << e.fio << " | " << e.post << " | " << e.birthYear << " | " << e.salary << "]";
        return os;
    }
};

// ==================== 1. ОДНОНАПРАВЛЕННЫЙ СПИСОК ====================
struct SNode {
    Employee data;
    SNode* next;
    SNode(const Employee& d, SNode* n = nullptr) : data(d), next(n) {}
};

class SinglyList {
public:
    SNode* head = nullptr;

    void pushFront(const Employee& val) {
        head = new SNode(val, head);
    }

    void pushBack(const Employee& val) {
        SNode* node = new SNode(val);
        if (!head) { head = node; return; }
        SNode* cur = head;
        while (cur->next) cur = cur->next;
        cur->next = node;
    }

    bool insertAt(int idx, const Employee& val) {
        if (idx < 0) return false;
        if (idx == 0) { pushFront(val); return true; }
        SNode* cur = head;
        for (int i = 0; i < idx - 1 && cur; ++i) cur = cur->next;
        if (!cur) return false;
        cur->next = new SNode(val, cur->next);
        return true;
    }

    bool insertBefore(const string& targetFio, const Employee& val) {
        if (!head) return false;
        if (head->data.fio == targetFio) { pushFront(val); return true; }
        SNode* cur = head;
        while (cur->next && cur->next->data.fio != targetFio) cur = cur->next;
        if (!cur->next) return false;
        cur->next = new SNode(val, cur->next);
        return true;
    }

    bool insertAfter(const string& targetFio, const Employee& val) {
        SNode* cur = head;
        while (cur && cur->data.fio != targetFio) cur = cur->next;
        if (!cur) return false;
        cur->next = new SNode(val, cur->next);
        return true;
    }

    int removeRange(int idx, int k) {
        if (idx < 0 || k <= 0 || !head) return 0;
        int removed = 0;
        if (idx == 0) {
            while (head && removed < k) {
                SNode* tmp = head;
                head = head->next;
                delete tmp;
                ++removed;
            }
            return removed;
        }
        SNode* prev = head;
        for (int i = 0; i < idx - 1 && prev; ++i) prev = prev->next;
        if (!prev || !prev->next) return 0;
        while (prev->next && removed < k) {
            SNode* tmp = prev->next;
            prev->next = tmp->next;
            delete tmp;
            ++removed;
        }
        return removed;
    }

    bool insertManyAt(int idx, const Employee* arr, int k) {
        if (idx < 0 || k <= 0) return false;
        for (int i = 0; i < k; ++i) {
            if (!insertAt(idx + i, arr[i])) return false;
        }
        return true;
    }

    void insertionSort(bool ascending = true) {
        SNode* sorted = nullptr;
        SNode* cur = head;
        while (cur) {
            SNode* next = cur->next;
            bool condHead = !sorted || (ascending ? cur->data.salary < sorted->data.salary
                                                   : cur->data.salary > sorted->data.salary);
            if (condHead) {
                cur->next = sorted;
                sorted = cur;
            } else {
                SNode* p = sorted;
                while (p->next && (ascending ? p->next->data.salary <= cur->data.salary
                                               : p->next->data.salary >= cur->data.salary)) {
                    p = p->next;
                }
                cur->next = p->next;
                p->next = cur;
            }
            cur = next;
        }
        head = sorted;
    }

    void clear() {
        while (head) {
            SNode* tmp = head;
            head = head->next;
            delete tmp;
        }
    }

    void print(const string& title) const {
        cout << "  [" << title << "]: ";
        if (!head) { cout << "пусто\n"; return; }
        SNode* cur = head;
        int i = 0;
        while (cur) {
            cout << i++ << ":" << cur->data.fio << "(" << cur->data.salary << ")";
            if (cur->next) cout << " -> ";
            cur = cur->next;
        }
        cout << "\n";
    }
};

// ==================== 2. ДВУНАПРАВЛЕННЫЙ СПИСОК ====================
struct DNode {
    Employee data;
    DNode* prev;
    DNode* next;
    DNode(const Employee& d, DNode* p = nullptr, DNode* n = nullptr) : data(d), prev(p), next(n) {}
};

class DoublyList {
public:
    DNode* head = nullptr;
    DNode* tail = nullptr;

    void pushFront(const Employee& val) {
        DNode* node = new DNode(val, nullptr, head);
        if (head) head->prev = node; else tail = node;
        head = node;
    }

    void pushBack(const Employee& val) {
        DNode* node = new DNode(val, tail, nullptr);
        if (tail) tail->next = node; else head = node;
        tail = node;
    }

    bool insertAt(int idx, const Employee& val) {
        if (idx < 0) return false;
        if (idx == 0) { pushFront(val); return true; }
        DNode* cur = head;
        for (int i = 0; i < idx && cur; ++i) cur = cur->next;
        if (!cur) {
            if (idx == size()) { pushBack(val); return true; }
            return false;
        }
        DNode* node = new DNode(val, cur->prev, cur);
        if (cur->prev) cur->prev->next = node;
        cur->prev = node;
        return true;
    }

    bool insertBefore(const string& targetFio, const Employee& val) {
        DNode* cur = head;
        while (cur && cur->data.fio != targetFio) cur = cur->next;
        if (!cur) return false;
        if (cur == head) { pushFront(val); return true; }
        DNode* node = new DNode(val, cur->prev, cur);
        cur->prev->next = node;
        cur->prev = node;
        return true;
    }

    bool insertAfter(const string& targetFio, const Employee& val) {
        DNode* cur = head;
        while (cur && cur->data.fio != targetFio) cur = cur->next;
        if (!cur) return false;
        if (cur == tail) { pushBack(val); return true; }
        DNode* node = new DNode(val, cur, cur->next);
        cur->next->prev = node;
        cur->next = node;
        return true;
    }

    int removeRange(int idx, int k) {
        if (idx < 0 || k <= 0 || !head) return 0;
        DNode* cur = head;
        for (int i = 0; i < idx && cur; ++i) cur = cur->next;
        int removed = 0;
        while (cur && removed < k) {
            DNode* nxt = cur->next;
            if (cur->prev) cur->prev->next = cur->next; else head = cur->next;
            if (cur->next) cur->next->prev = cur->prev; else tail = cur->prev;
            delete cur;
            cur = nxt;
            ++removed;
        }
        return removed;
    }

    bool insertManyAt(int idx, const Employee* arr, int k) {
        if (idx < 0 || k <= 0) return false;
        for (int i = 0; i < k; ++i) {
            if (!insertAt(idx + i, arr[i])) return false;
        }
        return true;
    }

    void insertionSort(bool ascending = true) {
        if (!head || !head->next) return;
        DNode* cur = head->next;
        while (cur) {
            DNode* nxt = cur->next;
            Employee key = cur->data;
            DNode* pos = cur->prev;
            while (pos && (ascending ? pos->data.salary > key.salary
                                     : pos->data.salary < key.salary)) {
                pos->next->data = pos->data;
                pos = pos->prev;
            }
            if (!pos) head->data = key;
            else pos->next->data = key;
            cur = nxt;
        }
    }

    int size() const {
        int c = 0;
        for (DNode* p = head; p; p = p->next) ++c;
        return c;
    }

    void clear() {
        DNode* cur = head;
        while (cur) {
            DNode* nxt = cur->next;
            delete cur;
            cur = nxt;
        }
        head = tail = nullptr;
    }

    void print(const string& title) const {
        cout << "  [" << title << "]: ";
        if (!head) { cout << "пусто\n"; return; }
        DNode* cur = head;
        int i = 0;
        while (cur) {
            cout << i++ << ":" << cur->data.fio << "(" << cur->data.salary << ")";
            if (cur->next) cout << " <-> ";
            cur = cur->next;
        }
        cout << "\n";
    }
};

// ==================== 3. АТД СТЕК (на базе одно- и двунаправленного списков) ====================
class StackADT {
    SinglyList sList;
    DoublyList dList;
public:
    void push(const Employee& e) { sList.pushFront(e); dList.pushFront(e); }
    void pushBack(const Employee& e) { sList.pushBack(e); dList.pushBack(e); }
    bool insertAt(int idx, const Employee& e) { return sList.insertAt(idx, e) && dList.insertAt(idx, e); }
    bool insertBefore(const string& t, const Employee& e) { return sList.insertBefore(t, e) && dList.insertBefore(t, e); }
    bool insertAfter(const string& t, const Employee& e) { return sList.insertAfter(t, e) && dList.insertAfter(t, e); }
    int removeRange(int idx, int k) { int r = sList.removeRange(idx, k); dList.removeRange(idx, k); return r; }
    bool insertManyAt(int idx, const Employee* arr, int k) { return sList.insertManyAt(idx, arr, k) && dList.insertManyAt(idx, arr, k); }
    void sortInsertion(bool asc = true) { sList.insertionSort(asc); dList.insertionSort(asc); }
    void clear() { sList.clear(); dList.clear(); }
    void printAll(const string& step) const {
        cout << "СТЕК — " << step << "\n";
        sList.print("однонапр.");
        dList.print("двунапр.");
    }
};

// ==================== 4. АТД ОЧЕРЕДЬ (на базе одно- и двунаправленного списков) ====================
class QueueADT {
    SinglyList sList;
    DoublyList dList;
public:
    void enqueue(const Employee& e) { sList.pushBack(e); dList.pushBack(e); }
    void pushFront(const Employee& e) { sList.pushFront(e); dList.pushFront(e); }
    bool insertAt(int idx, const Employee& e) { return sList.insertAt(idx, e) && dList.insertAt(idx, e); }
    bool insertBefore(const string& t, const Employee& e) { return sList.insertBefore(t, e) && dList.insertBefore(t, e); }
    bool insertAfter(const string& t, const Employee& e) { return sList.insertAfter(t, e) && dList.insertAfter(t, e); }
    int removeRange(int idx, int k) { int r = sList.removeRange(idx, k); dList.removeRange(idx, k); return r; }
    bool insertManyAt(int idx, const Employee* arr, int k) { return sList.insertManyAt(idx, arr, k) && dList.insertManyAt(idx, arr, k); }
    void sortInsertion(bool asc = true) { sList.insertionSort(asc); dList.insertionSort(asc); }
    void clear() { sList.clear(); dList.clear(); }
    void printAll(const string& step) const {
        cout << "ОЧЕРЕДЬ — " << step << "\n";
        sList.print("однонапр.");
        dList.print("двунапр.");
    }
};

template <typename ADT>
void runScenario(const string& name, ADT& adt, bool isStack) {
    cout << "============================================================\n";
    cout << "АТД: " << name << "\n";
    cout << "============================================================\n";

    Employee e1{"Иванов", "Инженер", 1995, 85000};
    Employee e2{"Петров", "Админ", 1992, 78000};
    Employee e3{"Сидорова", "Аналитик", 1998, 92000};

    if (isStack) {
        reinterpret_cast<StackADT&>(adt).push(e1);
        reinterpret_cast<StackADT&>(adt).push(e2);
        reinterpret_cast<StackADT&>(adt).push(e3);
    } else {
        reinterpret_cast<QueueADT&>(adt).enqueue(e1);
        reinterpret_cast<QueueADT&>(adt).enqueue(e2);
        reinterpret_cast<QueueADT&>(adt).enqueue(e3);
    }
    adt.printAll("1. Создание");

    Employee eFront{"Волков", "DevOps", 1994, 110000};
    Employee eBack{"Орлова", "QA", 1999, 72000};
    Employee eIdx{"Морозов", "C++", 1996, 98000};
    if (isStack) {
        reinterpret_cast<StackADT&>(adt).push(eFront);
        reinterpret_cast<StackADT&>(adt).pushBack(eBack);
    } else {
        reinterpret_cast<QueueADT&>(adt).pushFront(eFront);
        reinterpret_cast<QueueADT&>(adt).enqueue(eBack);
    }
    adt.insertAt(2, eIdx);
    adt.printAll("2. Добавление в начало, конец и по индексу 2");

    Employee eBefore{"Соколов", "PM", 1991, 120000};
    Employee eAfter{"Лебедева", "HR", 1997, 68000};
    adt.insertBefore("Петров", eBefore);
    adt.insertAfter("Сидорова", eAfter);
    adt.printAll("3. Добавление перед 'Петров' и после 'Сидорова'");

    Employee batch[2]{
        {"Новиков", "Architect", 1989, 150000},
        {"Павлова", "Analyst", 1995, 88000}
    };
    adt.removeRange(1, 2);
    adt.insertManyAt(1, batch, 2);
    adt.printAll("4. Удаление 2 эл. с индекса 1 и вставка 2 новых");

    adt.sortInsertion(true);
    adt.printAll("6а. Сортировка вставками по возрастанию зарплаты");
    adt.sortInsertion(false);
    adt.printAll("6б. Сортировка вставками по убыванию зарплаты");

    adt.clear();
    adt.printAll("7. Удаление списка");
}

int main() {
    setlocale(LC_ALL, "");
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    cout << "ЛР №11 (Вариант 2) — Списки, Стеки, Очереди (одно- и двунаправленные)\n";

    SinglyList sl;
    DoublyList dl;
    Employee base[3]{
        {"Иванов", "Инженер", 1995, 85000},
        {"Петров", "Админ", 1992, 78000},
        {"Сидорова", "Аналитик", 1998, 92000}
    };
    for (auto& e : base) { sl.pushBack(e); dl.pushBack(e); }
    cout << "============================================================\n";
    cout << "СПИСКИ (исходные)\n";
    sl.print("однонапр.");
    dl.print("двунапр.");

    sl.pushFront({"Волков", "DevOps", 1994, 110000});
    sl.pushBack({"Орлова", "QA", 1999, 72000});
    sl.insertAt(2, {"Морозов", "C++", 1996, 98000});
    dl.pushFront({"Волков", "DevOps", 1994, 110000});
    dl.pushBack({"Орлова", "QA", 1999, 72000});
    dl.insertAt(2, {"Морозов", "C++", 1996, 98000});
    cout << "СПИСКИ — 2. Вставка в начало, конец, индекс 2\n";
    sl.print("однонапр."); dl.print("двунапр.");

    sl.insertBefore("Петров", {"Соколов", "PM", 1991, 120000});
    sl.insertAfter("Сидорова", {"Лебедева", "HR", 1997, 68000});
    dl.insertBefore("Петров", {"Соколов", "PM", 1991, 120000});
    dl.insertAfter("Сидорова", {"Лебедева", "HR", 1997, 68000});
    cout << "СПИСКИ — 3. Вставка перед 'Петров' и после 'Сидорова'\n";
    sl.print("однонапр."); dl.print("двунапр.");

    Employee batch[2]{{"Новиков", "Arch", 1989, 150000}, {"Павлова", "BA", 1995, 88000}};
    sl.removeRange(1, 2); sl.insertManyAt(1, batch, 2);
    dl.removeRange(1, 2); dl.insertManyAt(1, batch, 2);
    cout << "СПИСКИ — 4. Удаление 2 эл. с индекса 1 и вставка 2 новых\n";
    sl.print("однонапр."); dl.print("двунапр.");

    sl.insertionSort(true); dl.insertionSort(true);
    cout << "СПИСКИ — 6а. Сортировка вставками по возрастанию\n";
    sl.print("однонапр."); dl.print("двунапр.");

    sl.insertionSort(false); dl.insertionSort(false);
    cout << "СПИСКИ — 6б. Сортировка вставками по убыванию\n";
    sl.print("однонапр."); dl.print("двунапр.");

    sl.clear(); dl.clear();
    cout << "СПИСКИ — 7. Удаление списков\n";
    sl.print("однонапр."); dl.print("двунапр.");

    StackADT st;
    runScenario("СТЕК (одно- и двунаправленный)", st, true);

    QueueADT q;
    runScenario("ОЧЕРЕДЬ (одно- и двунаправленный)", q, false);

    return 0;
}
