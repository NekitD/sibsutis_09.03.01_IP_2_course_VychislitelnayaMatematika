#include <iostream>
#include <cmath>
#include <SFML/OpenGL.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <sstream>

using namespace sf;
using namespace std;

double g0(double x)
{
    return 1.0;
}

double g1(double x)
{
    return x;
}

double g2(double x)
{
    return sqrt(x);
}

double beg_func(double x){
	return 1/x;
}

double func(double x, double a, double b, double c)
{
    return a + b * x + c * sqrt(x);
}

const int num_of_func = 3;
void Approximation(double *, double *, int);
void MatrixPrint(double **, int);
void Gauss(double **, int, double &, double &, double &);

int main()
{
    cout << fixed;
    cout.precision(8);
    cout << "Apr functions: g0(x) * a + g1(x) * b + g2(x) * c" << endl;

    cout << "g0(x) = 1      g1(x) = x       g2(x) = sqrt(x)" << endl;
    int n = 4;
    double nodes_x[n] = {1, 2, 3, 4}, nodes_y[n] = {beg_func(nodes_x[0]), beg_func(nodes_x[1]), beg_func(nodes_x[2]), beg_func(nodes_x[3])};
    cout << "-------------------------------------------------------------" << endl;
    cout << "          x               |        y        " << endl;
    cout << "-------------------------------------------------------------" << endl;
    for (int i = 0; i < n; i++)
    {
        cout << "       " << nodes_x[i] << "        |        " << nodes_y[i] << "        " << endl;
    }
    cout << endl;
    // cout << "\nInput bottom: ";
    // cin >> bot;
    // cout << endl;
    // cout << "Input top: ";
    // cin >> top;
    cout << endl;
    cout << "------------------------------------------------------------------------------------------" << endl;
    Approximation(nodes_x, nodes_y, n);
    cout << endl;
    cout << "------------------------------------------------------------------------------------------" << endl;
    
}

void Approximation(double *x, double *y, int n)
{
    cout << " | a * sum[i = 1->n](g0(x[i]) * g0(x[i])) + b * sum[i = 1->n](g1(x[i]) * g0(x[i])) + c * sum[i = 1->n](g2(x[i]) * g0(x[i]))" << endl;
    cout << "{  a * sum[i = 1->n](g0(x[i]) * g1(x[i])) + b * sum[i = 1->n](g1(x[i]) * g1(x[i])) + c * sum[i = 1->n](g2(x[i]) * g1(x[i]))" << endl;
    cout << " | a * sum[i = 1->n](g0(x[i]) * g2(x[i])) + b * sum[i = 1->n](g1(x[i]) * g2(x[i])) + c * sum[i = 1->n](g2(x[i]) * g2(x[i]))" << endl;
    cout << "------------------------------------------------------------------------------------------" << endl;
    cout << " | a * sum[i = 1->n](1) + b * sum[i = 1->n](x[i]) + c * sum[i = 1->n](sqrt(x[i])) = sum[i = 1->n](y[i])" << endl;
    cout << "{  a * sum[i = 1->n](x[i]) + b * sum[i = 1->n]((x[i])^2) + c * sum[i = 1->n](x[i] * sqrt(x[i])) = sum[i = 1->n](x[i]*y[i])" << endl;
    cout << " | a * sum[i = 1->n](sqrt(x[i])) + b * sum[i = 1->n](x[i] * sqrt(x[i])) + c * sum[i = 1->n](x[i]) = sum[i = 1->n](sqrt(x[i])*y[i])" << endl;
    cout << "------------------------------------------------------------------------------------------" << endl;
    double **matrix = new double *[num_of_func];
    for (int i = 0; i < num_of_func; i++)
    {
        matrix[i] = new double[num_of_func + 1];
    }
    // double matrix[num_of_func][num_of_func + 1];

    double sum1 = 0, sum2 = 0, sum3 = 0, sum4 = 0;
    for (int j = 0; j < n; j++)
    {
        sum1 += g0(x[j]) * g0(x[j]);
        sum2 += g1(x[j]) * g0(x[j]);
        sum3 += g2(x[j]) * g0(x[j]);
        sum4 += y[j] * g0(x[j]);
    }
    matrix[0][0] = sum1;
    matrix[0][1] = sum2;
    matrix[0][2] = sum3;
    matrix[0][3] = sum4;
    sum1 = 0;
    sum2 = 0;
    sum3 = 0;
    sum4 = 0;
    cout << " | " << matrix[0][0] << " * a + " << matrix[0][1] << " * b + " << matrix[0][2] << " * c = " << matrix[0][3] << endl;
    for (int j = 0; j < n; j++)
    {
        sum1 += g0(x[j]) * g1(x[j]);
        sum2 += g1(x[j]) * g1(x[j]);
        sum3 += g2(x[j]) * g1(x[j]);
        sum4 += y[j] * g1(x[j]);
    }
    matrix[1][0] = sum1;
    matrix[1][1] = sum2;
    matrix[1][2] = sum3;
    matrix[1][3] = sum4;
    sum1 = 0;
    sum2 = 0;
    sum3 = 0;
    sum4 = 0;
    cout << "{  " << matrix[1][0] << " * a + " << matrix[1][1] << " * b + " << matrix[1][2] << " * c = " << matrix[1][3] << endl;
    for (int j = 0; j < n; j++)
    {
        sum1 += g0(x[j]) * g2(x[j]);
        sum2 += g1(x[j]) * g2(x[j]);
        sum3 += g2(x[j]) * g2(x[j]);
        sum4 += y[j] * g2(x[j]);
    }
    matrix[2][0] = sum1;
    matrix[2][1] = sum2;
    matrix[2][2] = sum3;
    matrix[2][3] = sum4;
    sum1 = 0;
    sum2 = 0;
    sum3 = 0;
    sum4 = 0;
    cout << " | " << matrix[2][0] << " * a + " << matrix[2][1] << " * b + " << matrix[2][2] << " * c = " << matrix[2][3] << endl;
    cout << endl;
    cout << "--------------------------------------------------------------------------" << endl;
    MatrixPrint(matrix, num_of_func);
    cout << "--------------------------------------------------------------------------" << endl;
    double a = 0, b = 0, c = 0;
    Gauss(matrix, num_of_func, a, b, c);
    cout << endl;
    cout << "Result function f(x) = " << a << " + " << b << " * x + " << c << " * sqrt(x)" << endl;
//    double input = 0;
//    do
//    {
//        cout << "Input x (x >= 0): ";
//        cin >> input;
//    } while (input < 0);
    cout << endl;
//    cout << "f(" << input << ") = " << func(input, a, b, c);
	double minX = x[0], maxX = x[0];
    double minY = y[0], maxY = y[0];
for (int i = 1; i < n; i++)
    {
        if (x[i] < minX)
        {
            minX = x[i];
        }
        if (x[i] > maxX)
        {
            maxX = x[i];
        };
        if (y[i] < minY)
        {
            minY = y[i];
        }
        if (y[i] > maxY)
        {
            maxY = y[i];
        }
    }
    
    Font font;
    if (!font.loadFromFile("arial.ttf"))
    {
        cout << "Font error!." << endl;
    }
int width = 1400, height = 800;
    RenderWindow window(VideoMode(width, height), "Approximation");

    double padding = 0.1;
    double scaleX = (width * (1 - 2 * padding)) / (maxX - minX);
    double scaleY = ((height * (1 - 2 * padding)) / (maxY - minY))*0.7;

    int zero_x = width / 2 - (minX + maxX) / 2 * scaleX;
    int zero_y = height / 2 + (minY + maxY) / 2 * scaleY;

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
            diviner.setPosition(zero_x - 5, zero_y - i * scaleX);
            window.draw(diviner);
            stringstream ss;
            ss << i;
            Text label(ss.str(), font, 14);
            label.setCharacterSize(20);
            label.setFillColor(Color::Black);
            label.setPosition(zero_x, zero_y - i * scaleY);
            window.draw(label);
        }

        for (double x = -100; x <= 100; x += 0.001)
        {
            RectangleShape pixel(Vector2f(1, 1));
            pixel.setFillColor(Color::Red);
            pixel.setPosition(zero_x + x * scaleX, zero_y - func(x, a, b, c) * scaleY);
            window.draw(pixel);
            window.draw(pixel);
        }
        for (double x = -100; x <= 100; x += 0.001)
        {
            RectangleShape pixel(Vector2f(1, 1));
            pixel.setFillColor(Color::Blue);
            pixel.setPosition(zero_x + x * scaleX, zero_y - beg_func(x) * scaleY);
            window.draw(pixel);
            window.draw(pixel);
        }

        for (int i = 0; i < n; i++)
        {
            CircleShape point(4);
            point.setFillColor(Color::Black);
            point.setPosition(zero_x + x[i] * scaleX, zero_y - y[i] * scaleY-2);
            window.draw(point);
//            cout << endl;
//          cout << "Re(S(" << i << ")) = " << y_re(S(i, nodes_x, A, n, h)) << endl;
//    		cout << "Im(S(" << i << ")) = " << y_im(S(i, nodes_x, A, n, h)) << endl;
//    		cout << endl;
        }

//        for (double x = -100; x <= 100; x += 0.001)
//        {
//            RectangleShape pixel(Vector2f(1, 1));
//            pixel.setFillColor(Color::Magenta);
//            pixel.setPosition(zero_x + x * scaleX, zero_y - y(x) * scaleY);
//            window.draw(pixel);
//        }

        window.display();
    }
    
}

void Gauss(double **matrix, int n, double &a, double &b, double &c)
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
        MatrixPrint(matrix, n);
        cout << "_________________________________________________________________________________________________\n\n";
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
    MatrixPrint(matrix, n);
    for (int i = 0; i < n; i++)
    {
        cout << "x" << i + 1 << " = " << solutions[i] << endl;
    }
    a = solutions[0];
    b = solutions[1];
    c = solutions[2];
}

void MatrixPrint(double **matrix, int n)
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
