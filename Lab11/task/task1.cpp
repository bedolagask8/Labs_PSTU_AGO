#include <iostream>
#include <cstdio>
#include <windows.h>

using namespace std;

struct point {
    int key;
    point* next;
};

point* make_point() {
    return NULL;
}

point* add_head(point* first, int key) {
    point* p = new point;
    p->key = key;
    p->next = first;
    return p;
}

point* add_before_key(point* first, int key, int newKey) {
    if (first == NULL) {
        cout << "Список пуст" << endl;
        return first;
    }
    if (first->key == key) {
        return add_head(first, newKey);
    }

    point* p = first;
    while (p->next != NULL && p->next->key != key)
        p = p->next;

    if (p->next == NULL) {
        cout << "Элемент с ключом " << key << " не найден" << endl;
        return first;
    }

    point* q = new point;
    q->key = newKey;
    q->next = p->next;
    p->next = q;
    return first;
}

point* del_by_key(point* first, int key) {
    if (first == NULL) {
        cout << "Список пуст" << endl;
        return first;
    }

    if (first->key == key) {
        point* p = first;
        first = first->next;
        delete p;
        return first;
    }

    point* p = first;
    while (p->next != NULL && p->next->key != key)
        p = p->next;

    if (p->next == NULL) {
        cout << "Элемент с ключом " << key << " не найден" << endl;
        return first;
    }

    point* q = p->next;
    p->next = q->next;
    delete q;
    return first;
}

void print_point(point* first) {
    if (first == NULL) {
        cout << "Список пуст" << endl;
        return;
    }
    point* p = first;
    while (p != NULL) {
        cout << p->key << " ";
        p = p->next;
    }
    cout << endl;
}

void save_file(point* first, const char* fname) {
    FILE* f = fopen(fname, "wb");
    if (!f) { cout << "Ошибка открытия файла" << endl; return; }

    point* p = first;
    while (p != NULL) {
        fwrite(&p->key, sizeof(int), 1, f);
        p = p->next;
    }
    fclose(f);
}

point* destroy(point* first) {
    while (first != NULL) {
        point* p = first;
        first = first->next;
        delete p;
    }
    return NULL;
}

point* load_file(const char* fname) {
    FILE* f = fopen(fname, "rb");
    if (!f) { cout << "Ошибка открытия файла" << endl; return NULL; }

    point* first = NULL;
    point* last = NULL;
    int key;

    while (fread(&key, sizeof(int), 1, f) == 1) {
        point* p = new point;
        p->key = key;
        p->next = NULL;
        if (first == NULL) {
            first = p;
            last = p;
        } else {
            last->next = p;
            last = p;
        }
    }
    fclose(f);
    return first;
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    const char* fname = "list.dat";

    point* first = make_point();
    int n;
    cout << "Введите количество элементов: ";
    cin >> n;
    for (int i = 0; i < n; i++) {
        int k;
        cout << "Элемент " << (i + 1) << ": ";
        cin >> k;
        first = add_head(first, k);
    }

    cout << "\nИсходный список: ";
    print_point(first);

    int delKey;
    cout << "\nВведите ключ для удаления: ";
    cin >> delKey;
    first = del_by_key(first, delKey);
    cout << "Список после удаления: ";
    print_point(first);

    int searchKey, newKey;
    cout << "\nВведите ключ, перед которым добавить: ";
    cin >> searchKey;
    cout << "Введите значение нового элемента: ";
    cin >> newKey;
    first = add_before_key(first, searchKey, newKey);
    cout << "Список после добавления: ";
    print_point(first);

    save_file(first, fname);
    first = destroy(first);
    cout << "\nПосле уничтожения: ";
    print_point(first);

    first = load_file(fname);
    cout << "Список после восстановления: ";
    print_point(first);

    first = destroy(first);

    return 0;
}
