#include <iostream>
#include <cmath>

using namespace std;

void MatrixPrint(double **, int, int);
double **DecMatrix(double **, double **, int, int);
double det(double **, int);
double **algextras(double **, int, int);
double **Transponate(double **, int, int);
double **Reverse(double **, int, int);
double **ValMultMatrix(double **, double, int, int);
double **MatrixMultMatrix(double **, double **, int, int);
void useReverseMatrix(double **, int, int, double);

const int varNum = 2;
double **F(double **x)
{
    double **f = new double *[varNum];
    for (int i = 0; i < varNum; i++)
    {
        f[i] = new double[1];
    }

    f[0][0] = pow(x[0][0], 2) + pow(x[1][0], 2) - 6;
    f[1][0] = x[0][0] - x[1][0] - 2;

    return f;
}

double **W(double **x)
{
    double **w = new double *[varNum];
    for (int i = 0; i < 2; i++)
    {
        w[i] = new double[varNum];
    }

    w[0][0] = 2 * x[0][0];
    w[0][1] = 2 * x[1][0];
    w[1][0] = 1;
    w[1][1] = -1;

    return w;
}

int main()
{
    cout << "{ x^2 + y^2 = 6" << endl;
    cout << "{ x - y = 2" << endl;
    cout << "\nF = (x^2 + y^2 - 6 = 0)" << endl;
    cout << "    (x - y - 2 = 0)" << endl;
    cout << "\nW = (2*x  2*y)" << endl;
    cout << "    ( 1   -1 )" << endl;
    cout << "\nx0 = (x) = (2)" << endl;
    cout << "     (y)   (1)" << endl;
    cout << "_____________________________________________________" << endl;
    cout << endl;
    double **x0 = new double *[varNum];
    for (int i = 0; i < varNum; i++)
    {
        x0[i] = new double[1];
    }
    x0[0][0] = 2;
    x0[1][0] = 1;
    double epsilon;
    cout << "Input accurancy: ";
    cin >> epsilon;
    cout << endl;
    cout << fixed;
    cout.precision(8);
    useReverseMatrix(x0, varNum, 1, epsilon);
}

void useReverseMatrix(double **x_current, int n, int current_step, double breaker)
{
    cout << "STEP " << current_step << ":\n"
         << endl;
    double **f = F(x_current);
    double **w = W(x_current);
    double **extras = algextras(w, n, n);
    double **trans = Transponate(extras, n, n);
    double **revers = Reverse(w, n, n);
    cout << "F(x" << current_step - 1 << ") = " << endl;
    MatrixPrint(f, n, 1);
    cout << endl;
    cout << "W(x" << current_step - 1 << ") = " << endl;
    MatrixPrint(w, n, n);
    cout << endl;

    cout << "W(x" << current_step - 1 << ") e = " << endl;
    MatrixPrint(extras, n, n);
    cout << endl;

    cout << "det(W(x" << current_step - 1 << ")) = " << det(w, n) << "\n"
         << endl;
    cout << "Transporated(W(x" << current_step - 1 << ")) = " << endl;
    MatrixPrint(trans, n, n);
    cout << endl;
    cout << "Reversed(W(x" << current_step - 1 << ")) = (1/det(W(x" << current_step - 1 << "))) * Transporated(W(x" << current_step - 1 << ")) = " << endl;
    MatrixPrint(revers, n, n);
    cout << endl;
    double **x_next = DecMatrix(x_current, MatrixMultMatrix(revers, f, varNum, 1), varNum, 1);
    cout << "x" << current_step << " = x" << current_step - 1 << " - Reversed(W(x" << current_step - 1 << ")) * F(x" << current_step - 1 << ") = " << endl;
    MatrixPrint(x_next, n, 1);
    double **epsilon = DecMatrix(x_next, x_current, n, 1);
    cout << endl;
    cout << "epsilon = x" << current_step << " - x" << current_step - 1 << " = " << endl;
    MatrixPrint(epsilon, n, 1);
    cout << "_____________________________________________________\n"
         << endl;
    for (int i = 0; i < n; i++)
    {
        delete trans[i];
        delete extras[i];
        delete revers[i];
        delete f[i];
        delete w[i];
        delete x_current[i];
    }
    delete[] trans;
    delete[] revers;
    delete[] f;
    delete[] w;
    delete[] x_current;
    if ((abs(epsilon[0][0]) >= breaker) || (abs(epsilon[1][0]) >= breaker))
    {
        current_step++;
        useReverseMatrix(x_next, n, current_step, breaker);
    }
}

void MatrixPrint(double **matrix, int n, int m)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            cout << matrix[i][j] << "       ";
        }
        cout << endl;
        cout << endl;
    }
}

double **DecMatrix(double **matrix1, double **matrix2, int n, int m)
{
    double **result = new double *[n];
    for (int i = 0; i < n; i++)
    {
        result[i] = new double[m];
        for (int j = 0; j < m; j++)
        {
            result[i][j] = matrix1[i][j] - matrix2[i][j];
        }
    }
    return result;
}

double **ValMultMatrix(double **matrix1, double value, int n, int m)
{
    double **result = new double *[n];
    for (int i = 0; i < n; i++)
    {
        result[i] = new double[m];
        for (int j = 0; j < m; j++)
        {
            result[i][j] = matrix1[i][j] * value;
        }
    }
    return result;
}

double **MatrixMultMatrix(double **matrix, double **solutions, int n, int m)
{
    double **result = new double *[n];
    for (int i = 0; i < n; i++)
    {
        result[i] = new double[1];
        for (int j = 0; j < 1; j++)
        {
            result[i][j] = 0;
        }
    }

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j <= 1 ; j++) // ÎØÈÁÊÀ ÁÛËÀ ÇÄÅÑÜ
        {
            result[i][0] += matrix[i][j] * solutions[j][0];
        }
    }
    return result;
}

double det(double **matrix, int n)
{
    double first = 1, second = 1;
    for (int i = 0; i < n; i++)
    {
        first *= matrix[i][i];
    }
    for (int i = n - 1, j = 0; i >= 0; i--, j++)
    {
        second *= matrix[i][j];
    }
    return first - second;
}

double **algextras(double **matrix, int n, int m)
{
    double **result = new double *[n];
    for (int i = 0; i < n; i++)
    {
        result[i] = new double[m];
    }
    result[0][0] = matrix[1][1];
    result[0][1] = -matrix[1][0];
    result[1][0] = -matrix[0][1];
    result[1][1] = matrix[0][0];
    return result;
}

double **Transponate(double **matrix, int n, int m)
{
    double **result = new double *[m];
    for (int i = 0; i < m; i++)
    {
        result[i] = new double[n];
        for (int j = 0; j < n; j++)
        {
            result[i][j] = matrix[j][i];
        }
    }
    return result;
}

double **Reverse(double **matrix, int n, int m)
{
    return ValMultMatrix(Transponate(algextras(matrix, n, m), n, m), 1 / det(matrix, n), n, m);
}
