#include <iostream>
#include <cmath>
#include <SFML/OpenGL.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <sstream>

using namespace std;
using namespace sf;

double **Gauss(double **, int);
void MatrixPrint(double **matrix, int n, int m);
double *make_h(double *, int);
double **make_D(double *, double *, int);
double **make_C(double *, int);
double **make_M(double **, double **, int);
double Spline(double, double **, double *, double *, double *, int);

double y(double x)
{
    return 1/x;
}

double min(double *array, int n);
double max(double *array, int n);

int main()
{
    int n = 5;
    cout << fixed;
    cout.precision(4);
    cout << "Input num of nodes: ";
    cin >> n;
    double nodes_x[n], nodes_y[n];
    cout << "\nInput the first value: ";
    cin >> nodes_x[0];
    nodes_y[0] = y(nodes_x[0]);
    int step = 2;
    cout << "\nInput the step: ";
    cin >> step;
    for (int i = 1; i < n; i++)
    {
        nodes_x[i] = nodes_x[0] + step * i;
        nodes_y[i] = y(nodes_x[i]);
    }

    double *h = make_h(nodes_x, n);
    double par1 = 4, par2 = 6, par3 = 11;
    cout << "       x             |        y        " << endl;
    cout << "-------------------------------------------" << endl;
    for (int i = 0; i < n; i++)
    {
        cout << "       " << nodes_x[i] << "        |        " << nodes_y[i] << "        " << endl;
    }
    cout << endl;
    cout << "Heights: ";
    for (int i = 0; i < n - 1; i++)
    {
        cout << h[i] << " ";
    }
    cout << "\n"
         << endl;
    double **D = make_D(nodes_y, h, n);
    double **C = make_C(h, n);
    double **M = make_M(C, D, n);
    if (n >= 3)
    {
        cout << "D:" << endl;
        MatrixPrint(D, n - 2, 1);
        cout << endl;
        cout << "C:" << endl;
        MatrixPrint(C, n - 2, n - 2);
        cout << "M:" << endl;
        MatrixPrint(M, n, 1);
    }

    cout << endl;
    cout << "S(" << par1 << ") = " << Spline(par1, M, nodes_x, nodes_y, h, n) << endl;
    cout << endl;
    cout << endl;
    cout << "S(" << par2 << ") = " << Spline(par2, M, nodes_x, nodes_y, h, n) << endl;
    cout << endl;
    cout << endl;
    cout << "S(" << par3 << ") = " << Spline(par3, M, nodes_x, nodes_y, h, n) << endl;
    cout << endl;

    double minX = nodes_x[0], maxX = nodes_x[0];
    double minY = nodes_y[0], maxY = nodes_y[0];

    for (int i = 1; i < n; i++)
    {
        if (nodes_x[i] < minX)
        {
            minX = nodes_x[i];
        }
        if (nodes_x[i] > maxX)
        {
            maxX = nodes_x[i];
        };
        if (nodes_y[i] < minY)
        {
            minY = nodes_y[i];
        }
        if (nodes_y[i] > maxY)
        {
            maxY = nodes_y[i];
        }
    }


    int width = 1400, height = 800;
    RenderWindow window(VideoMode(width, height), "Spline");

    double padding = 0.1;
    double scaleX = (width * (1 - 2 * padding)) / (maxX - minX);
    double scaleY = (height * (1 - 2 * padding)) / (maxY - minY);

    int zero_x = width / 2 - (minX + maxX) / 2 * scaleX;
    int zero_y = height / 2 + (minY + maxY) / 2 * scaleY;

    Font font;
    if (!font.loadFromFile("arial.ttf"))
    {
        cout << "Font error!." << endl;
    }

    while (window.isOpen())
    {
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
            {
                window.close();
            }
        }
        window.clear(Color::White);

        RectangleShape axis_X(Vector2f(width, 2));
        axis_X.setFillColor(Color::Black);
        axis_X.setPosition(0, zero_y);
        window.draw(axis_X);

        RectangleShape axis_Y(Vector2f(2, height));
        axis_Y.setFillColor(Color::Black);
        axis_Y.setPosition(zero_x, 0);
        window.draw(axis_Y);

        for (int i = -20; i <= 20; i++)
        {
            RectangleShape diviner(Vector2f(3, 10));
            diviner.setFillColor(Color::Black);
            diviner.setPosition(zero_x + i * scaleX, zero_y);
            window.draw(diviner);
            stringstream ss;
            ss << i;
            Text label(ss.str(), font, 14);
            label.setCharacterSize(20);
            label.setFillColor(Color::Black);
            label.setPosition(zero_x + i * scaleX, zero_y);
            window.draw(label);
        }

        for (int i = -20; i <= 20; i++)
        {
            RectangleShape diviner(Vector2f(10, 3));
            diviner.setFillColor(Color::Black);
            diviner.setPosition(zero_x, zero_y - i * scaleY);
            window.draw(diviner);
            stringstream ss;
            ss << i;
            Text label(ss.str(), font, 14);
            label.setCharacterSize(20);
            label.setFillColor(Color::Black);
            label.setPosition(zero_x, zero_y - i * scaleY);
            window.draw(label);
        }

        for (double x = min(nodes_x, n); x <= max(nodes_x, n); x += 0.001)
        {
            RectangleShape pixel(Vector2f(1, 1));
            pixel.setFillColor(Color::Red);
            pixel.setPosition(zero_x + x * scaleX, zero_y - Spline(x, M, nodes_x, nodes_y, h, n) * scaleY);
            window.draw(pixel);
        }

        for (int i = 0; i < n; i++)
        {
            CircleShape point(4);
            point.setFillColor(Color::Black);
            point.setPosition(zero_x + nodes_x[i] * scaleX, zero_y - nodes_y[i] * scaleY);
            window.draw(point);
        }

        for (double x = -100; x <= 100; x += 0.001)
        {
            RectangleShape pixel(Vector2f(1, 1));
            pixel.setFillColor(Color::Magenta);
            pixel.setPosition(zero_x + x * scaleX, zero_y - y(x) * scaleY);
            window.draw(pixel);
        }

        window.display();
    }
}

double Spline(double par, double **M, double *x, double *y, double *h, int n)
{
    if (par < x[0] || par > x[n - 1])
    {
        return 0;
    }
    int i;
    double S = 0;

    for (i = 1; i < n; i++)
    {
        if (par >= x[i - 1] && par <= x[i])
        {
            break;
        }
    }

    double M1, M2;
    if (i == 1)
    {
        M1 = 0;
    }
    else
    {
        M1 = M[i - 1][0];
    }
    if (i == n - 1)
    {
        M2 = 0;
    }
    else
    {
        M2 = M[i][0];
    }

    S = M1 * (pow(x[i] - par, 3) / (6 * h[i - 1])) +
        M2 * (pow(par - x[i - 1], 3) / (6 * h[i - 1])) +
        (y[i - 1] - (M1 * pow(h[i - 1], 2)) / 6) * ((x[i] - par) / h[i - 1]) +
        (y[i] - (M2 * pow(h[i - 1], 2)) / 6) * ((par - x[i - 1]) / h[i - 1]);

    return S;
}

double *make_h(double *x, int n)
{
    double *h = new double[n - 1];
    for (int i = 0; i < n - 1; i++)
    {
        h[i] = x[i + 1] - x[i];
    }
    return h;
}

double **make_D(double *y, double *h, int n)
{
    double **D = new double *[n];
    for (int i = 1; i < n - 1; i++)
    {
        D[i - 1] = new double[1];
        D[i - 1][0] = ((y[i + 1] - y[i]) / h[i]) - ((y[i] - y[i - 1]) / h[i - 1]);
    }
    return D;
}

double **make_C(double *h, int n)
{
    int size = n - 2;
    double **C = new double *[size];
    for (int i = 0; i < size; i++)
    {
        C[i] = new double[size];
    }
    for (int i = 0; i < size; i++)
    {
        C[i][i] = (h[i] + h[i + 1]) / 3;
        if (i > 0)
            C[i][i - 1] = h[i] / 6;
        if (i < size - 1)
            C[i][i + 1] = h[i + 1] / 6;
    }
    return C;
}

double **make_M(double **C, double **D, int n)
{
    if (n < 3)
    {
        double **M_full = new double *[n];
        for (int i = 0; i < n; i++)
        {
            M_full[i] = new double[1];
            M_full[i][0] = 0.0;
        }
        return M_full;
    }

    int size = n - 2;
    double **CD = new double *[size];
    for (int i = 0; i < size; i++)
    {
        CD[i] = new double[size + 1];
        for (int j = 0; j < size; j++)
        {
            CD[i][j] = C[i][j];
        }
        CD[i][size] = D[i][0];
    }

    double **M = Gauss(CD, size);

    double **M_full = new double *[n];
    for (int i = 0; i < n; i++)
    {
        M_full[i] = new double[1];
        if (i == 0 || i == n - 1)
        {
            M_full[i][0] = 0;
        }
        else
        {
            M_full[i][0] = M[i - 1][0];
        }
    }
    for (int i = 0; i < size; i++)
    {
        delete[] CD[i];
        if (i < size - 1)
        {
            delete[] M[i];
        }
    }
    delete[] CD;
    delete[] M;

    return M_full;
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
    double **result = new double *[n];
    for (int i = 0; i < n; i++)
    {
        result[i] = new double[1];
        result[i][0] = solutions[i];
    }
    return result;
}

double min(double *array, int n)
{
    double m = 999999999999;
    for (int i = 0; i < n; i++)
    {
        if (array[i] < m)
        {
            m = array[i];
        }
    }
    return m;
}

double max(double *array, int n)
{
    double m = -999999999999;
    for (int i = 0; i < n; i++)
    {
        if (array[i] > m)
        {
            m = array[i];
        }
    }
    return m;
}
