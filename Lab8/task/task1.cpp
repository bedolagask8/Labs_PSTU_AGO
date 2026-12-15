```cpp
#include <iostream>
#include <cstdio>
#include <cstring>
#include <windows.h>

using namespace std;

struct Employee {
    char fio[100];
    char post[60];
    int birthYear;
    double salary;
};

void makeFile(const char* fname) {
    FILE* f = fopen(fname, "wb");
    if (f == NULL) {
        cout << "Ошибка открытия файла " << fname << " для записи" << endl;
        return;
    }

    int n;
    cout << "Введите количество сотрудников (не менее 5): ";
    cin >> n;
    cin.ignore(10000, '\n');

    Employee emp;
    for (int i = 0; i < n; i++) {
        cout << "\nСотрудник " << (i + 1) << endl;
        cout << "ФИО: ";
        cin.getline(emp.fio, 100);
        cout << "Должность: ";
        cin.getline(emp.post, 60);
        cout << "Год рождения: ";
        cin >> emp.birthYear;
        cout << "Заработная плата: ";
        cin >> emp.salary;
        cin.ignore(10000, '\n');

        if (fwrite(&emp, sizeof(Employee), 1, f) != 1) {
            cout << "Ошибка записи в файл" << endl;
            fclose(f);
            return;
        }
    }

    fclose(f);
}

void printFile(const char* fname) {
    FILE* f = fopen(fname, "rb");
    if (f == NULL) {
        cout << "Ошибка открытия файла " << fname << " для чтения" << endl;
        return;
    }

    Employee emp;
    int k = 1;
    while (fread(&emp, sizeof(Employee), 1, f) == 1) {
        cout << k << ") ФИО: " << emp.fio
             << ", Должность: " << emp.post
             << ", Год рождения: " << emp.birthYear
             << ", Зарплата: " << emp.salary << endl;
        k++;
    }

    if (ferror(f)) {
        cout << "Ошибка чтения файла" << endl;
    }

    fclose(f);
}

int findBySurname(const char* fname, const char* surname) {
    FILE* f = fopen(fname, "rb");
    if (f == NULL) {
        cout << "Ошибка открытия файла " << fname << endl;
        return -1;
    }

    Employee emp;
    int k = 1;
    size_t len = strlen(surname);

    while (fread(&emp, sizeof(Employee), 1, f) == 1) {
        if (strncmp(emp.fio, surname, len) == 0 &&
            (emp.fio[len] == ' ' || emp.fio[len] == '\0')) {
            fclose(f);
            return k;
        }
        k++;
    }

    fclose(f);
    return -1;
}

void delBySurname(const char* fname, const char* surname) {
    int pos = findBySurname(fname, surname);
    if (pos == -1) {
        cout << "Сотрудник с фамилией " << surname << " не найден" << endl;
        return;
    }

    FILE* in = fopen(fname, "rb");
    if (in == NULL) {
        cout << "Ошибка открытия файла " << fname << endl;
        return;
    }

    FILE* out = fopen("temp.dat", "wb");
    if (out == NULL) {
        cout << "Ошибка открытия вспомогательного файла" << endl;
        fclose(in);
        return;
    }

    Employee emp;
    int k = 1;
    while (fread(&emp, sizeof(Employee), 1, in) == 1) {
        if (k != pos) {
            if (fwrite(&emp, sizeof(Employee), 1, out) != 1) {
                cout << "Ошибка записи во вспомогательный файл" << endl;
                fclose(in);
                fclose(out);
                return;
            }
        }
        k++;
    }

    fclose(in);
    fclose(out);
    remove(fname);
    rename("temp.dat", fname);
}

void addAfterNum(const char* fname, int num, const Employee& newEmp) {
    FILE* in = fopen(fname, "rb");
    if (in == NULL) {
        cout << "Ошибка открытия файла " << fname << endl;
        return;
    }

    FILE* out = fopen("temp.dat", "wb");
    if (out == NULL) {
        cout << "Ошибка открытия вспомогательного файла" << endl;
        fclose(in);
        return;
    }

    Employee emp;
    int k = 1;
    bool added = false;

    while (fread(&emp, sizeof(Employee), 1, in) == 1) {
        if (fwrite(&emp, sizeof(Employee), 1, out) != 1) {
            cout << "Ошибка записи во вспомогательный файл" << endl;
            fclose(in);
            fclose(out);
            return;
        }
        if (k == num) {
            if (fwrite(&newEmp, sizeof(Employee), 1, out) != 1) {
                cout << "Ошибка записи нового элемента" << endl;
                fclose(in);
                fclose(out);
                return;
            }
            added = true;
        }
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

    const char* fname = "employees.dat";
    makeFile(fname);

    cout << "\nСодержимое файла:" << endl;
    printFile(fname);

    char surname[60];
    cout << "\nВведите фамилию для удаления: ";
    cin.getline(surname, 60);
    delBySurname(fname, surname);

    cout << "\nФайл после удаления:" << endl;
    printFile(fname);

    int num;
    cout << "\nВведите номер элемента, после которого добавить запись: ";
    cin >> num;
    cin.ignore(10000, '\n');

    Employee newEmp;
    cout << "ФИО: ";
    cin.getline(newEmp.fio, 100);
    cout << "Должность: ";
    cin.getline(newEmp.post, 60);
    cout << "Год рождения: ";
    cin >> newEmp.birthYear;
    cout << "Заработная плата: ";
    cin >> newEmp.salary;

    addAfterNum(fname, num, newEmp);

    cout << "\nФайл после добавления:" << endl;
    printFile(fname);

    return 0;
}

```
