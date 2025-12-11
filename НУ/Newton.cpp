#include <iostream>
#include <cmath>

using namespace std;

float f(float x)
{
    return pow(x, 2) - 2;
}

float f_p(float x)
{
    return 2 * x;
}

float x_more(float x)
{
    return x - f(x) / f_p(x);
}

int accurancy(float x0, float x1, float epsilon)
{
    return ceil(log2(log2(abs(x1 - x0) / epsilon)));
}

void Newton(float x, int step_counter, int last_step, float last_x);

int main()
{
     cout << fixed;
     cout.precision(8);
    cout << "f(x) = x^2 - 2 = 0  (1,2)" << endl;
    int x = 0;
    for (int i = 0; i < 10; i++)
    {
        if ((f(i) >= 0) && (f_p(i) >= 0) || (f(i) < 0) && (f_p(i) < 0))
        {
            x = i;
            break;
        }
    }
    cout << "x0 = " << x << endl;
    float a;
    cout << "Input the accurancy: ";
    cin >> a;
    cout << endl;
    Newton(x, 1, accurancy(x, x_more(x), a), 0);
}

void Newton(float x, int step_counter, int last_step, float last_x)
{
    if (step_counter < last_step)
    {
        cout << "\nIteration " << step_counter << ":" << endl;
        cout << "x" << step_counter << " = " << x_more(x) << endl;
        cout << "epsilon = " << abs(x_more(x) - last_x) << endl;
        step_counter++;
        Newton(x_more(x), step_counter, last_step, x_more(x));
        cout << endl;
    }
    else
    {
        cout << endl;
        cout << "Iteration " << step_counter << ":" << endl;
        cout << "x" << step_counter << " = " << x_more(x) << endl;
        cout << "epsilon = " << abs(x_more(x) - last_x) << endl;
    }
}
