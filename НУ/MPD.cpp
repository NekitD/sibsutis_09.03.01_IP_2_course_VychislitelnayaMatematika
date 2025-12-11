#include <iostream>
#include <cmath>

using namespace std;

float f(float x)
{
    return pow(x, 2) - 2;
}

void MPD(float left, float right, int step_counter, int last_step);

int accurancy(float left, float right, float epselent)
{
    return ceil(log2(abs(right - left) / epselent));
}

int main()
{
     cout << fixed;
     cout.precision(8);
    cout << "f(x) = x^2 - 2 = 0  (1,2)" << endl;
    float a = 1;
    cout << "Input the accurancy: ";
    cin >> a;
    cout << endl;
    MPD(1, 2, 1, accurancy(1, 2, a));
}

void MPD(float left, float right, int step_counter, int last_step)
{
    if (step_counter < last_step)
    {
        cout << "\nStep "
             << step_counter << ")\nInterval(" << left << ", " << right << "): ";
        cout << "f(" << left << ") * f(" << right << ") = " << f(left) * f(right) << endl;
        cout << "center = " << (left + right) / 2 << endl;
        cout << "epsilon = " << abs(right - left) / 2 << endl;
        cout << "(" << left << ", " << (left + right) / 2 << ") = f(" << left << ") * f(" << (left + right) / 2 << ") = " << f(left) * f((left + right) / 2) << endl;
        cout << "(" << (left + right) / 2 << ", " << right << ") = f(" << (left + right) / 2 << ") * f(" << right << ") = " << f((left + right) / 2) * f(right) << endl;
        cout << "Next interval: ";
        step_counter++;
        if ((f(left) * f((left + right) / 2)) < 0)
        {
            cout << "(" << left << ", " << (left + right) / 2 << ")" << endl;
            MPD(left, (left + right) / 2, step_counter, last_step);
        }
        else
        {
            cout << "(" << (left + right) / 2 << ", " << right << ")" << endl;
            MPD((left + right) / 2, right, step_counter, last_step);
        }
        cout << endl;
    }
    else
    {
        cout << endl;
        cout << "x = " << (left + right) / 2 << endl;
        cout << "epselent = " << abs(right - left) / 2 << endl;
    }
}
