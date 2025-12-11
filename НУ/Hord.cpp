#include <iostream>
#include <cmath>

using namespace std;

float f(float x)
{
    return pow(x, 2) - 2;
}

void Hord(float left, float right, float epsilon, float last_c, int step_counter);

float center(float left, float right)
{
    return ((left * f(right) - right * f(left)) / (f(right) - f(left)));
}

int main()
{
	cout << fixed;
     cout.precision(8);
    cout << "f(x) = x^2 - 2 = 0  (1,2)" << endl;
    float a;
    cout << "Input the accurancy: ";
    cin >> a;
    cout << endl;

    Hord(1, 2, a, 0, 0);
}

void Hord(float left, float right, float epsilon, float last_c, int step_counter)
{
    if (abs(center(left, right) - last_c) > epsilon)
    {
        cout << "\nStep "
             << step_counter << ")\nInterval(" << left << ", " << right << "): ";
        cout << "f(" << left << ") * f(" << right << ") = " << f(left) * f(right) << endl;
        cout << "center = " << center(left, right) << endl;
        cout << "epsilon = " << abs(center(left, right) - last_c) << endl;
        cout << "(" << left << ", " << center(left, right) << ") = f(" << left << ") * f(" << center(left, right) << ") = " << f(left) * f(center(left, right)) << endl;
        cout << "(" << center(left, right) << ", " << right << ") = f(" << center(left, right) << ") * f(" << right << ") = " << f(center(left, right)) * f(right) << endl;
        cout << "Next interval: ";
        step_counter++;
        if (f(left) * f(center(left, right)) < 0)
        {
            cout << "(" << left << ", " << center(left, right) << ")" << endl;
            Hord(left, center(left, right), epsilon, center(left, right), step_counter);
        }
        else
        {
            cout << "(" << center(left, right) << ", " << right << ")" << endl;
            Hord(center(left, right), right, epsilon, center(left, right), step_counter);
        }
        cout << endl;
    }
    else
    {
        cout << endl;
        cout << "x = " << center(left, right) << endl;
        cout << "epsilon = " << abs(center(left, right) - last_c) << endl;
    }
}
