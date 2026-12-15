#include <iostream>
#include <cstdlib>
#include <ctime>
#include <windows.h>

using namespace std;

int* makeMas(int n) {
    int* mas = (int*)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++)
        mas[i] = rand() % 100;
    return mas;
}

void printMas(int* mas, int n) {
    for (int i = 0; i < n; i++)
        cout << mas[i] << " ";
    cout << endl;
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    srand(time(NULL));

    int n;
    cout << "Введите размер массива: ";
    cin >> n;

    int* mas = makeMas(n);
    cout << "Исходный массив: ";
    printMas(mas, n);

    int num;
    cout << "Введите номер элемента для удаления: ";
    cin >> num;

    int* res = (int*)malloc((n - 1) * sizeof(int));
    int k = 0;
    for (int i = 0; i < n; i++) {
        if (i != num - 1)
            res[k++] = mas[i];
    }
    cout << "Массив после удаления: ";
    printMas(res, n - 1);

    int key;
    cout << "Введите ключ для добавления: ";
    cin >> key;

    int* res2 = (int*)malloc(n * sizeof(int));
    k = 0;
    for (int i = 0; i < n - 1; i++) {
        if (i == num - 1)
            res2[k++] = key;
        res2[k++] = res[i];
    }
    if (k < n)
        res2[k++] = key;

    cout << "Массив после добавления: ";
    printMas(res2, n);

    free(mas);
    free(res);
    free(res2);

    return 0;
}
