#include <iostream>
#include <cmath>

using namespace std;

double func(double x)
{
    return pow(x, 2) - 6 * x;
}

void Gold(double, double, double);

int main()
{
    cout << fixed;
    cout.precision(8);
    cout << "Function f(x) = x^2 - 6x" << endl;
    double bot = 0, top = 5.0, epsilon = 1e-8;
    // cout << "\nInput bottom: ";
    // cin >> bot;
    // cout << endl;
    // cout << "Input top: ";
    // cin >> top;
    cout << endl;
    cout << "Input epsilon: ";
    cin >> epsilon;
    cout << endl;
    cout << "Bottom = " << bot << " Top = " << top << endl;
    cout << "------------------------------------------------------------------------------------------" << endl;
    Gold(bot, top, epsilon);
    cout << endl;
    cout << "------------------------------------------------------------------------------------------" << endl;
}

void Gold(double x_bottom, double x_top, double epsilon)
{
    int step = 1;
    double a = x_bottom, b = x_top;
    double del1 = a + 0.382 * (b - a);
    double del2 = a + 0.618 * (b - a);
    cout << "GOLDEN RATIO:" << endl;
    cout << "del1 = a + 0.382 * (b - a)" << endl;
    cout << "del2 = a + 0.618 * (b - a)" << endl;

    double func1 = func(del1);
    double func2 = func(del2);
    do
    {
        cout << "--------------------------------------------------------------------" << endl;
        cout << "STEP " << step << ":" << endl;
        cout << "del1 = " << a << " + 0.382 * (" << b << " - " << a << ") = " << del1 << endl;
        cout << "del2 = " << a << " + 0.618 * (" << b << " - " << a << ") = " << del2 << endl;

        if (func1 > func2)
        {
            a = del1;
            del1 = del2;
            func1 = func2;
            del2 = a + 0.618 * (b - a);
            func2 = func(del2);
            cout << "f(" << del1 << ") > f(" << del2 << ") ==> a = " << a << endl;
        }
        else
        {
            b = del2;
            del2 = del1;
            func2 = func1;
            del1 = a + 0.382 * (b - a);
            func1 = func(del1);
            cout << "f(" << del1 << ") <= f(" << del2 << ") ==> b = " << b << endl;
        }
        cout << "Next Interval:" << "[" << a << ", " << b << "]" << endl;
        step++;
    } while (abs(b - a) >= epsilon);
    double x = (a + b) / 2;
    cout << "--------------------------------------------------------------------" << endl;
    cout << "x = (a + b) / 2 = (" << a << " + " << b << ") / 2 = " << x << endl;
    cout << "f(x) = f(" << x << ") = " << func(x) << endl;
}
