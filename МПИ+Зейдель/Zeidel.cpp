#include <iostream>
#include <cmath>
#include <fstream>
#include <cmath>

using namespace std;

float **MatrixFull(float *, int);
void MatrixPrint(float **, int);
void Zeidel(float **, int);
int stepNum(float **, int, int);
float max(float[], int);

int main()
{
    ifstream file("matrix3.txt");
    if (!file)
    {
        cout << "ERROR in the file opening!" << endl;
        return 1;
    }
    int n = 3;
    float array[n * (n + 1)];

    float num;
    int ind = 0;
    while (file >> num)
    {
        array[ind] = num;
        ind++;
    }

    float **matrix = MatrixFull(array, n);
    cout << "\n"
         << endl;
    MatrixPrint(matrix, n);
    cout << "_________________________________________________________________________________________________\n\n";
    Zeidel(matrix, n);

    file.close();
    return 0;
}

float **MatrixFull(float *array, int n)
{
    float **matrix = new float *[n];
    for (int i = 0; i < n; i++)
    {
        matrix[i] = new float[n + 1];
    }
    int arr_ind = 0;
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n + 1; j++)
        {
            matrix[i][j] = array[arr_ind];
            arr_ind++;
        }
    }
    return matrix;
}

void MatrixPrint(float **matrix, int n)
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

float max(float array[], int n)
{
    float max = array[0];
    for (int i = 0; i < n; i++)
    {
        if (array[i] > max)
        {
            max = array[i];
        }
    }
    return max;
}

int stepNum(float **matrix, int n, int pre)
{
    if (pre > 0)
    {
        cout << "ERROR, degree cannot be more than 0";
        return 0;
    }
    else
    {
        float c[n], b[n];
        for (int i = 0; i < n; i++)
        {
            c[i] = 0;
            b[i] = 0;
        }
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
            {
                if (j != i)
                {
                    c[i] += abs(matrix[i][j]);
                }
            }
            b[i] = abs(matrix[i][n]);
        }
        float C = max(c, n), B = max(b, n);
        int N = ceil((log((pow(10, pre) * (1 - C)) / B)) / (log(C)));
        return N;
    }
}

void Zeidel(float **matrix, int n)
{
    cout << endl;
    for (int i = 0; i < n; i++)
    {
        float d = matrix[i][i];
        for (int c = 0; c < n - 1; c++)
        {
            matrix[i][c] = matrix[i][c] / d;
            cout << "(" << matrix[i][c] << " * x" << c + 1 << ") + ";
        }
        matrix[i][n - 1] = matrix[i][n - 1] / d;
        cout << "(" << matrix[i][n - 1] << " * x" << n << ") = ";
        matrix[i][n] = matrix[i][n] / d;
        cout << matrix[i][n] << "\n"
             << endl;
    }
    cout << "_________________________________________________________________________________________________\n\n";
    for (int i = 0; i < n; i++)
    {
        cout << "x" << i + 1 << " = " << matrix[i][n];
        for (int c = 0; c < n; c++)
        {
            if (c != i)
            {
                cout << " + (" << matrix[i][c] * (-1) << " * x" << c + 1 << ")";
            }
        }
        cout << "\n"
             << endl;
    }
    cout << "_________________________________________________________________________________________________\n\n";
    int s = -3;
    cout << "Num of steps for 10^(" << s << ") accurancy: " << stepNum(matrix, n, s) << endl;
    cout << "_________________________________________________________________________________________________\n\n";
    int iter = 1;
    float x_iters[n], x[n];
    for (int i = 0; i < n; i++)
    {
        x_iters[i] = 0;
        x[i] = 0;
    }
    cout << "Input number of iterations: ";
    cin >> iter;
    cout << endl;
    for (int i = 0; i < iter; i++)
    {
        cout << "Iteration " << i + 1 << ": " << endl;
        for (int j = 0; j < n; j++)
        {
            x[j] = 0;
            cout << "(x" << j + 1 << " = " << x_iters[j] << ")";
            for (int c = 0; c < n; c++)
            {
                if (c != j)
                {
                    x[j] += matrix[j][c] * (-1) * x_iters[c];
                }
            }
            x[j] += matrix[j][n];
            for (int r = 0; r < j; r++)
            {
                cout << " => (x" << j + 1 << " = " << x_iters[j] << ")";
            }
            x_iters[j] = x[j];
            for (int r = j; r < n; r++)
            {
                cout << " => (x" << j + 1 << " = " << x_iters[j] << ")";
            }
            cout << endl;
        }
        for (int t = 0; t < n; t++)
        {
            x_iters[t] = x[t];
        }
        cout << "_________________________________________________________________________________________________\n\n";
    }
}
