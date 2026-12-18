#include <iostream>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <cmath>
#include <clocale>
#include <stdexcept>
using namespace std;

bool checkValidInput(istream &input, double &a, double &b, double &h, int &n)
{
    string nText;

    if (!(input >> a >> b >> h >> nText))
        return false;

    istringstream number(nText);
    char extra;

    return (number >> n) && !(number >> extra);
}

bool checkValidParams(double a, double b, double h, int n)
{
    return isfinite(a) && isfinite(b) && isfinite(h) &&
           a <= b && h > 0 && n >= 4;
}

double calculate(double x, int n)
{
    if (!isfinite(x) || n < 4)
        throw invalid_argument("Некоректні параметри");

    double y;

    if (x < 0)
    {
        y = 1;

        for (int j = 2; j <= n - 2; j++)
            y *= j + x;
    }
    else
    {
        y = 0;

        for (int i = 0; i < n; i++)
        {
            double p = 1;

            for (int j = 0; j < n; j++)
                p *= x + i + static_cast<double>(j) * j;

            y += p;
        }
    }

    return y;
}

#ifndef UNIT_TEST

int main()
{
    setlocale(LC_ALL, ".UTF8");

    double a, b, h;
    int n;
    char source, save;

    // Зміна 1: вибір джерела вхідних даних.
    cout << "Джерело даних (1 - клавiатура, 2 - input.txt): ";
    cin >> source;

    if (!cin || (source != '1' && source != '2'))
    {
        cout << "Некоректний вибiр!" << endl;
        return 1;
    }

    bool valid;

    if (source == '1')
    {
        cout << "Введiть a, b, h, n: ";
        valid = checkValidInput(cin, a, b, h, n);
    }
    else
    {
        ifstream input("input.txt");

        if (!input)
        {
            cout << "Не вдалося вiдкрити input.txt!" << endl;
            return 1;
        }

        valid = checkValidInput(input, a, b, h, n);
    }

    if (!valid || !checkValidParams(a, b, h, n))
    {
        cout << "Некоректнi данi" << endl;
        return 1;
    }

    // Зміна 2: можливість збереження у форматі CSV.
    cout << "Збереження (0 - нi, 1 - TXT, 2 - CSV): ";
    cin >> save;

    if (!cin || (save != '0' && save != '1' && save != '2'))
    {
        cout << "Некоректний вибiр!" << endl;
        return 1;
    }

    ofstream file;

    if (save != '0')
    {
        file.open(save == '1' ? "results.txt" : "results.csv");

        if (!file)
        {
            cout << "Не вдалося вiдкрити файл!" << endl;
            return 1;
        }

        file << fixed << setprecision(4);

        if (save == '2')
            file << "x,y\n";
    }

    cout << fixed << setprecision(4);

    for (double x = a; x <= b + 1e-9; x += h)
    {
        double y = calculate(x, n);

        cout << "x = " << x << "; y = " << y << endl;

        if (save == '1')
            file << "x = " << x << "; y = " << y << '\n';
        else if (save == '2')
            file << x << ',' << y << '\n';

        if (x >= b)
            break;

        if (x + h <= x)
        {
            cout << "Занадто малий крок!" << endl;
            return 1;
        }
    }

    // Зміна 3: перевірка успішності запису даних.
    if (save != '0')
    {
        file.close();

        if (!file)
        {
            cout << "Помилка запису!" << endl;
            return 1;
        }
    }

    return 0;
}

#endif