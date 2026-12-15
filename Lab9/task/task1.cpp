#include <iostream>
#include <cstdio>
#include <cstring>
#include <windows.h>

using namespace std;

struct Student {
    char fio[100];
    char group[20];
    int birthYear;
    double averageMark;
};

void makeFile(const char* fname) {
    FILE* f = fopen(fname, "wb");
    if (!f) { cout << "Ошибка открытия файла" << endl; return; }

    int n;
    cout << "Введите количество студентов (не менее 5): ";
    cin >> n;
    cin.ignore(10000, '\n');

    Student st;
    for (int i = 0; i < n; i++) {
        cout << "\nСтудент " << (i + 1) << endl;
        cout << "ФИО: "; cin.getline(st.fio, 100);
        cout << "Группа: "; cin.getline(st.group, 20);
        cout << "Год рождения: "; cin >> st.birthYear;
        cout << "Средний балл: "; cin >> st.averageMark;
        cin.ignore(10000, '\n');

        if (fwrite(&st, sizeof(Student), 1, f) != 1) {
            cout << "Ошибка записи" << endl;
            fclose(f);
            return;
        }
    }
    fclose(f);
}

void printFile(const char* fname) {
    FILE* f = fopen(fname, "rb");
    if (!f) { cout << "Ошибка открытия файла" << endl; return; }

    Student st;
    int k = 1;
    while (fread(&st, sizeof(Student), 1, f) == 1) {
        cout << k++ << ") ФИО: " << st.fio
             << ", Группа: " << st.group
             << ", Год рождения: " << st.birthYear
             << ", Средний балл: " << st.averageMark << endl;
    }
    if (ferror(f)) cout << "Ошибка чтения файла" << endl;
    fclose(f);
}

int findByGroup(const char* fname, const char* group) {
    FILE* f = fopen(fname, "rb");
    if (!f) { cout << "Ошибка открытия файла" << endl; return -1; }

    Student st;
    int k = 1;
    while (fread(&st, sizeof(Student), 1, f) == 1) {
        if (strcmp(st.group, group) == 0) {
            fclose(f);
            return k;
        }
        k++;
    }
    fclose(f);
    return -1;
}

void delByGroup(const char* fname, const char* group) {
    int pos = findByGroup(fname, group);
    if (pos == -1) { cout << "Студент группы " << group << " не найден" << endl; return; }

    FILE* in = fopen(fname, "rb");
    if (!in) { cout << "Ошибка открытия файла" << endl; return; }

    FILE* out = fopen("temp.dat", "wb");
    if (!out) { cout << "Ошибка открытия temp.dat" << endl; fclose(in); return; }

    Student st;
    int k = 1;
    while (fread(&st, sizeof(Student), 1, in) == 1) {
        if (k != pos)
            fwrite(&st, sizeof(Student), 1, out);
        k++;
    }
    fclose(in);
    fclose(out);
    remove(fname);
    rename("temp.dat", fname);
}

void addBeforeNum(const char* fname, int num, const Student& newSt) {
    FILE* in = fopen(fname, "rb");
    if (!in) { cout << "Ошибка открытия файла" << endl; return; }

    FILE* out = fopen("temp.dat", "wb");
    if (!out) { cout << "Ошибка открытия temp.dat" << endl; fclose(in); return; }

    Student st;
    int k = 1;
    bool added = false;

    while (fread(&st, sizeof(Student), 1, in) == 1) {
        if (k == num) {
            fwrite(&newSt, sizeof(Student), 1, out);
            added = true;
        }
        fwrite(&st, sizeof(Student), 1, out);
        k++;
    }
    fclose(in);
    fclose(out);

    if (!added) {
        cout << "Элемент с номером " << num << " не найден" << endl;
        remove("temp.dat");
        return;
    }
    remove(fname);
    rename("temp.dat", fname);
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    const char* fname = "students.dat";
    makeFile(fname);

    cout << "\nСодержимое файла:" << endl;
    printFile(fname);

    char group[20];
    cout << "\nВведите группу для удаления: ";
    cin.getline(group, 20);
    delByGroup(fname, group);

    cout << "\nФайл после удаления:" << endl;
    printFile(fname);

    int num;
    cout << "\nВведите номер элемента, перед которым добавить запись: ";
    cin >> num;
    cin.ignore(10000, '\n');

    Student newSt;
    cout << "ФИО: "; cin.getline(newSt.fio, 100);
    cout << "Группа: "; cin.getline(newSt.group, 20);
    cout << "Год рождения: "; cin >> newSt.birthYear;
    cout << "Средний балл: "; cin >> newSt.averageMark;

    addBeforeNum(fname, num, newSt);

    cout << "\nФайл после добавления:" << endl;
    printFile(fname);

    return 0;
}
