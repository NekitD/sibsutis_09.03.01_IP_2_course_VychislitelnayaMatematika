#include <iostream>
#include <cmath>

using namespace std;

double func(double x)
{
    return 1.0 / x;
}

void Trapez(double, double, double, double);

int main()
{
    cout << fixed;
    cout.precision(8);
    cout << "Function y(x) = 1/x" << endl;
    double bot = 1.0, top = 2.0, h = 0.1, epsilon = 1e-8;
    // cout << "\nInput bottom: ";
    // cin >> bot;
    // cout << endl;
    // cout << "Input top: ";
    // cin >> top;
    cout << endl;
    cout << "Input epsilon: ";
    cin >> epsilon;
    cout << endl;
    cout << "Bottom = " << bot << " Top = " << top << " h = " << h << endl;
    cout << "------------------------------------------------------------------------------------------" << endl;
    cout << "\nIntegral Trapezon: " << endl;
    Trapez(bot, top, h, epsilon);
    cout << endl;
    cout << "------------------------------------------------------------------------------------------" << endl;
}

void Trapez(double x_bottom, double x_top, double h, double epsilon)
{
    if (x_bottom > x_top)
    {
        cout << "ERROR: bottom can't be less than top" << endl;
        return;
    }
    double heigth = h;
    double I = 0, I_pre = 0;
    int STEP = 1;
    do
    {
        cout << "STEP " << STEP << ":" << endl;
        int n = int((x_top - x_bottom) / heigth);
        double *x = new double[n + 1];
        double *y = new double[n + 1];
        for (int i = 0; i <= n; i++)
        {
            x[i] = x_bottom + i * heigth;
            y[i] = func(x[i]);
        }
        // cout << "X:";
        // for (int i = 0; i <= n; i++)
        // {
        //     cout << "   " << x[i] << "  ";
        // }
        // cout << endl;
        // cout << "Y:";
        // for (int i = 0; i <= n; i++)
        // {
        //     cout << "   " << y[i] << "  ";
        // }
        // cout << endl;
        I = 0;
        for (int i = 0; i < n; i++)
        {
            // cout << "Integral(" << x[i] << ", " << x[i + 1]
            //      << ") = (x[" << i + 1 << "] - x[" << i << "]) * ((1 / 2) * y[" << i << "] + (1 / 2) * y[" << i + 1 << "]) = \n = (" << x[i + 1] << " - " << x[i] << ") * ((1 / 2) * " << y[i] << " + (1 / 2) * " << y[i + 1]
            //      << ") = \n = " << (x[i + 1] - x[i]) * ((1.0 / 2.0) * y[i] + (1.0 / 2.0) * y[i + 1]) << "\n"
            //      << endl;
            I += (x[i + 1] - x[i]) * ((1.0 / 2.0) * y[i] + (1.0 / 2.0) * y[i + 1]);
        }
        delete[] x;
        delete[] y;
        n = int((x_top - x_bottom) / (heigth / 2));
        x = new double[n + 1];
        y = new double[n + 1];
        for (int i = 0; i <= n; i++)
        {
            x[i] = x_bottom + i * (heigth / 2);
            y[i] = func(x[i]);
        }
        // cout << "X:";
        // for (int i = 0; i <= n; i++)
        // {
        //     cout << "   " << x[i] << "  ";
        // }
        // cout << endl;
        // cout << "Y:";
        // for (int i = 0; i <= n; i++)
        // {
        //     cout << "   " << y[i] << "  ";
        // }
        // cout << "\n"
        //      << endl;
        I_pre = 0;
        for (int i = 0; i < n; i++)
        {
            // cout << "Integral(" << x[i] << ", " << x[i + 1]
            //      << ") = (x[" << i + 1 << "] - x[" << i << "]) * ((1 / 2) * y[" << i << "] + (1 / 2) * y[" << i + 1 << "]) = \n = (" << x[i + 1] << " - " << x[i] << ") * ((1 / 2) * " << y[i] << " + (1 / 2) * " << y[i + 1]
            //      << ") = \n = " << (x[i + 1] - x[i]) * ((1.0 / 2.0) * y[i] + (1.0 / 2.0) * y[i + 1]) << "\n"
            //      << endl;
            I_pre += (x[i + 1] - x[i]) * ((1.0 / 2.0) * y[i] + (1.0 / 2.0) * y[i + 1]);
        }
        delete[] x;
        delete[] y;

        cout << "I = " << I << endl;
        cout << "I_precise = " << I_pre << endl;
        cout << "Heigth = " << heigth << endl;
        heigth = heigth / 2;
        STEP++;
        cout << "-------------------------------------------------------------------------------------------------" << endl;
    } while (abs(I - I_pre) >= epsilon);
    cout << STEP - 1 << " STEPS" << endl;
}
