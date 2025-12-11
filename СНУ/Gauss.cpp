#include <iostream>
#include <cmath>

using namespace std;

void MatrixPrint(double **, int, int);
void GaussMatrixPrint(double **, int);
double **Gauss(double **, int);
double **DecMatrix(double **, double **, int, int);
void useGauss(double **, int, int, double);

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
    useGauss(x0, varNum, 1, epsilon);
}

void useGauss(double **x_current, int n, int current_step, double breaker)
{
    cout << "STEP " << current_step << ":\n"
         << endl;
    double **SLAU = new double *[n];
    double **f = F(x_current);
    double **w = W(x_current);
    for (int i = 0; i < n; i++)
    {
        SLAU[i] = new double[n + 1];
        for (int j = 0; j < n; j++)
        {
            SLAU[i][j] = w[i][j];
        }
        SLAU[i][n] = f[i][0];
    }
    cout << "F(x" << current_step - 1 << ") = " << endl;
    MatrixPrint(f, n, 1);
    cout << endl;
    cout << "W(x" << current_step - 1 << ") = " << endl;
    MatrixPrint(w, n, n);
    cout << endl;
    cout << "SLAU = " << endl;
    GaussMatrixPrint(SLAU, n);
    cout << endl;
    cout << "Gaussed SLAU = ";
    double **solveSLAU = Gauss(SLAU, n);
    cout << endl;
    double **x_next = DecMatrix(x_current, solveSLAU, n, 1);
    double **epsilon = DecMatrix(x_next, x_current, n, 1);
    cout << "x" << current_step << " = x" << current_step - 1 << " - Solutions = " << endl;
    MatrixPrint(x_next, n, 1);
    cout << endl;
    cout << "epsilon = x" << current_step << " - x" << current_step - 1 << " = " << endl;
    MatrixPrint(epsilon, n, 1);
    cout << "_____________________________________________________\n"
         << endl;
    for (int i = 0; i < n; i++)
    {
        delete SLAU[i];
        delete f[i];
        delete w[i];
        delete x_current[i];
    }
    delete[] SLAU;
    delete[] f;
    delete[] w;
    delete[] x_current;
    if ((abs(epsilon[0][0]) >= breaker) || (abs(epsilon[1][0]) >= breaker))
    {
        current_step++;
        useGauss(x_next, n, current_step, breaker);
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

void GaussMatrixPrint(double **matrix, int n)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            cout << matrix[i][j] << "       ";
        }
        cout << "|      " << matrix[i][n] << endl;
        cout << endl;
        cout << endl;
    }
}

double **Gauss(double **matrix, int n)
{
    double max;
    int mainline;
    for (int i = 0; i < n; i++)
    {
        max = matrix[i][i];
        mainline = i;
        for (int c = i; c < n; c++)
        {
            if (abs(matrix[c][i]) > abs(max))
            {
                max = matrix[c][i];
                mainline = c;
            }
        }
        if (mainline > i)
        {
            double t;
            for (int c = 0; c < n + 1; c++)
            {
                t = matrix[mainline][c];
                matrix[mainline][c] = matrix[i][c];
                matrix[i][c] = t;
            }
        }
        for (int c = 0; c < n + 1; c++)
        {
            matrix[i][c] = matrix[i][c] / max;
        }
        for (int l = i + 1; l < n; l++)
        {
            double mn = matrix[l][i] / matrix[i][i];
            for (int c = 0; c < n + 1; c++)
            {
                matrix[l][c] -= (matrix[i][c] * mn);
            }
        }
        cout << endl;
        // GaussMatrixPrint(matrix, n);
        // cout << "_________________________________________________________________________________________________\n\n";
    }
    double solutions[n];
    solutions[n - 1] = matrix[n - 1][n];
    for (int i = n - 2; i >= 0; i--)
    {
        solutions[i] = matrix[i][n];
        for (int j = n - 1; j > i; j--)
        {
            solutions[i] -= (matrix[i][j] * solutions[j]);
        }
        solutions[i] = solutions[i] / matrix[i][i];
    }
    GaussMatrixPrint(matrix, n);
    double **result = new double *[n];
    cout << "Solutions = " << endl;
    for (int i = 0; i < n; i++)
    {
        result[i] = new double[1];
        result[i][0] = solutions[i];
        cout << solutions[i] << endl;
    }
    return result;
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