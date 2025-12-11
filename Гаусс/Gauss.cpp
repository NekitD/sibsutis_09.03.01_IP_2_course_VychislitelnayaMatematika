#include <iostream>
#include <cmath>
#include <fstream>

using namespace std;

float **MatrixFull(float *, int);
void MatrixPrint(float **, int);
void Gauss(float **, int);

int main()
{
    ifstream file("numbers.txt");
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
    Gauss(matrix, n);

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

void Gauss(float **matrix, int n)
{
    float max;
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
            float t;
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
            float mn = matrix[l][i] / matrix[i][i];
            for (int c = 0; c < n + 1; c++)
            {
                matrix[l][c] -= (matrix[i][c] * mn);
            }
        }
        cout << endl;
        MatrixPrint(matrix, n);
        cout << "_________________________________________________________________________________________________\n\n";
    }
    float solutions[n];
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
    MatrixPrint(matrix, n);
    for (int i = 0; i < n; i++)
    {
        cout << "x" << i + 1 << " = " << solutions[i] << endl;
    }
}
