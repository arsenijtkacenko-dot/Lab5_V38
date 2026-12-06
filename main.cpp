#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

// ---------- Оголошення функцій (до main) ----------
int read_int(const char *msg, int lo, int hi);             // введення цілого з перевіркою діапазону
double read_double(const char *msg, double lo, double hi); // введення дійсного з перевіркою діапазону
bool in_figure(double r1, double r2, double a, double x, double y); // чи потрапляє точка в область 6
void task1();                                              // завдання 1: кількість точок в області
void task2();                                              // завдання 2: добуток (табл.2, вар.4)
void task3();                                              // завдання 3: ряд (табл.3, вар.8)

int main() {
    int menu;                                              // номер завдання
    do {                                                   // меню для багаторазового виконання
        cout << endl << "Task number (1, 2, 3; -1 - exit): ";
        cin >> menu;
        if (cin.fail()) {                                  // введено не число
            cin.clear();                                   // скидаємо помилку потоку
            cin.ignore(10000, '\n');                       // очищаємо буфер
            menu = 0;
        }
        switch (menu) {
            case 1: task1(); break;
            case 2: task2(); break;
            case 3: task3(); break;
            case -1: cout << "Exit ..." << endl; break;
            default: cout << "Wrong task!" << endl;
        }
    } while (menu != -1);                                  // поки не -1
    return 0;
}

// ---------- Визначення функцій (після main) ----------

// Введення цілого числа у діапазоні [lo, hi]; повторює запит, поки значення некоректне
int read_int(const char *msg, int lo, int hi) {
    int v;
    cout << msg;
    cin >> v;
    while (cin.fail() || v < lo || v > hi) {               // перевірка коректності
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Wrong value! Enter again: ";
        cin >> v;
    }
    return v;
}

// Введення дійсного числа у діапазоні [lo, hi]; повторює запит, поки значення некоректне
double read_double(const char *msg, double lo, double hi) {
    double v;
    cout << msg;
    cin >> v;
    while (cin.fail() || v < lo || v > hi) {               // перевірка коректності
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Wrong value! Enter again: ";
        cin >> v;
    }
    return v;
}

// Область 6: велике коло радіуса r2 з центром (0,0) мінус два внутрішні кола радіуса r1.
// Центри внутрішніх кіл лежать на прямій під 45 градусів на відстані a від початку:
// (-a/sqrt2, a/sqrt2) та (a/sqrt2, -a/sqrt2). Жовта область = велике коло без внутрішніх.
bool in_figure(double r1, double r2, double a, double x, double y) {
    double d = a / sqrt(2.0);                              // зміщення центрів за осями
    bool inBig = x * x + y * y <= r2 * r2;                 // у великому колі
    bool inC1 = pow(x + d, 2) + pow(y - d, 2) < r1 * r1;   // у лівому верхньому внутрішньому
    bool inC2 = pow(x - d, 2) + pow(y + d, 2) < r1 * r1;   // у правому нижньому внутрішньому
    return inBig && !inC1 && !inC2;
}

// Завдання 1: дано n точок (xi, yi); визначити, скільки з них в області 6
void task1() {
    cout << "************* Task 1 (Area 6) *****************" << endl;
    double r1 = read_double("r1 (0 < r1 <= 50): ", 0.000001, 50);
    double r2 = read_double("r2 (r1 < r2 <= 100): ", r1, 100);
    double a = read_double("a (0 <= a <= r2 - r1): ", 0, r2 - r1);   // внутрішні кола мають бути у великому
    int n = read_int("Number of points n (1..100): ", 1, 100);
    int count = 0;                                         // лічильник точок в області
    for (int i = 1; i <= n; i++) {                         // параметризований цикл по точках
        double x = read_double("x = ", -100, 100);
        double y = read_double("y = ", -100, 100);
        if (in_figure(r1, r2, a, x, y)) count++;           // точка в області - збільшуємо лічильник
    }
    cout << "Points in the yellow area: " << count << endl;
}

// Завдання 2: добуток P = prod_{k=1..n} ((1-x)^(k+1) + 1) / (k-1)!
// Вивести кожний третій елемент (варіант 4 - парний)
void task2() {
    cout << "************* Task 2 (Table 2, variant 4) *****************" << endl;
    double x = read_double("x (-10..10): ", -10, 10);
    int n = read_int("n (1..20): ", 1, 20);
    double prod = 1;                                       // добуток
    double fact = 1;                                       // (k-1)!
    for (int k = 1; k <= n; k++) {                         // параметризований цикл
        if (k > 1) fact *= (k - 1);                        // оновлюємо факторіал: (k-1)! = (k-2)! * (k-1)
        double elem = (pow(1 - x, k + 1) + 1) / fact;      // k-й елемент добутку
        prod *= elem;                                      // добуток
        if (k % 3 == 0)                                    // кожний третій елемент
            cout << "Element " << k << " = " << elem << endl;
    }
    cout << "Product = " << setprecision(15) << prod << endl;
}

// Завдання 3: ряд sum (-1)^n * n! / ((1*3*5*...*(2n-1)) * 5^n), n = 1, 2, ...
// Цикл закінчується, коли |un| < e (збіжний) або |un| > g (розбіжний)
void task3() {
    cout << "************* Task 3 (Table 3, variant 8) *****************" << endl;
    const double e = 1e-5;                                 // мала величина для збіжного ряду
    const double g = 1e5;                                  // велика величина для розбіжного ряду
    int M = read_int("Print step M (1..10): ", 1, 10);
    int n = 1;                                             // номер елемента
    double u = -1.0 / 5.0;                                 // u1 = -1 * 1! / (1 * 5) = -0.2
    double sum = u;                                        // сума ряду
    cout << fixed << setprecision(15);
    cout << "n=1 u=" << u << " sum=" << sum << endl;
    while (fabs(u) >= e && fabs(u) <= g) {                 // цикл з передумовою
        n++;
        u = u * (-1.0) * n / ((2.0 * n - 1) * 5.0);        // u(n) = u(n-1) * (-n) / ((2n-1) * 5)
        sum += u;                                          // наростаюча сума
        if (n % M == 0) cout << "n=" << n << " u=" << u << " sum=" << sum << endl;
    }
    cout << "Last: n=" << n << " u=" << u << endl;
    if (fabs(u) > g) cout << "Series DIVERGES (|un| > g)." << endl;
    else cout << "Series CONVERGES (|un| < e)." << endl;
    cout << "Sum = " << sum << endl;
}
