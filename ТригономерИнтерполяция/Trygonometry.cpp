#include <iostream>
#include <cmath>
#include <SFML/OpenGL.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <sstream>
#include <complex>
const double PI = 3.141592653589793;

using namespace std;
using namespace sf;

complex<double> find_A(int, double *, int, int);
complex<double> S(double, double *, complex<double> *, int, int);
double y_re(complex<double>);
double y_im(complex<double>);

double y(double x)
{
    return pow(x-4,2);
}

double min(double *array, int n);
double max(double *array, int n);

int main()
{
    int n = 4;
    cout << fixed;
    cout.precision(2);
    //    double nodes_x[n] = {2, 4, 6, 8}, nodes_y[n] = {1, 0, 1, 4};
    cout << fixed;
    cout.precision(4);
    cout << "Input num of nodes: ";
    cin >> n;
    double nodes_x[n], nodes_y[n], gr_nodes_y[n];
    cout << "\nInput the first value: ";
    cin >> nodes_x[0];
    nodes_y[0] = y(nodes_x[0]);
    int h = 2;
    cout << "\nInput the h: ";
    cin >> h;
    for (int i = 1; i < n; i++)
    {
        nodes_x[i] = nodes_x[0] + h * i;
        nodes_y[i] = y(nodes_x[i]);
    }

    double par1 = 3, par2 = 5, par3 = 4, par4 = 6;
    cout << "       x             |        y        " << endl;
    cout << "-------------------------------------------" << endl;
    for (int i = 0; i < n; i++)
    {
        cout << "       " << nodes_x[i] << "        |        " << nodes_y[i] << "        " << endl;
    }
    cout << endl;

    cout << "\n"
         << endl;
         
    complex<double> A[n];
    if(n%2 == 0){
	
    	for (int j = -n / 2 + 1; j <= n / 2; j++)
    	{
        	int index = j + n / 2;
        	A[index] = find_A(j, nodes_y, n, h);
    	} 
	}else{
    	for (int j = -(n-1) / 2; j <= (n-1) / 2; j++)
    	{
        	int index = j + (n-1) / 2;
        	A[index] = find_A(j, nodes_y, n, h);
    	}
    		
	}
    
    
    for (int i = 1; i < n; i++)
    {
        gr_nodes_y[i] = y_re(S(nodes_x[i], nodes_x, A, n, h));
//        gr_nodes_y[i] = y_im(S(nodes_x[i], nodes_x, A, n, h));
    }
    
    cout << endl;
    cout << "Re(S(" << par1 << ")) = " << y_re(S(par1, nodes_x, A, n, h)) << endl;
    cout << "Im(S(" << par1 << ")) = " << y_im(S(par1, nodes_x, A, n, h)) << endl;
    cout << endl;
    cout << "Re(S(" << par2 << ")) = " << y_re(S(par2, nodes_x, A, n, h)) << endl;
    cout << "Im(S(" << par2 << ")) = " << y_im(S(par2, nodes_x, A, n, h)) << endl;
    cout << endl;
    cout << "Re(S(" << par3 << ")) = " << y_re(S(par3, nodes_x, A, n, h)) << endl;
    cout << "Im(S(" << par3 << ")) = " << y_im(S(par3, nodes_x, A, n, h)) << endl;
    cout << endl;
    cout << "Re(S(" << par4 << ")) = " << y_re(S(par4, nodes_x, A, n, h)) << endl;
    cout << "Im(S(" << par4 << ")) = " << y_im(S(par4, nodes_x, A, n, h)) << endl;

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
            minY = gr_nodes_y[i];
        }
        if (nodes_y[i] > maxY)
        {
            maxY = gr_nodes_y[i];
        }
    }
	
//	for (double x = -100; x <= 100; x += 0.001)
//        {
//            if(y_re(S(zero_x + x * scaleX, zero_y - y_im(S(x, nodes_x, A, n, h) * scaleY))) > minY){
//            	minY = y_re(S(zero_x + x * scaleX, zero_y - y_im(S(x, nodes_x, A, n, h) * scaleY)));
//			}
//			if(y_im(S(zero_x + x * scaleX, zero_y - y_im(S(x, nodes_x, A, n, h) * scaleY))) < minY){
//            	minY = y_re(S(zero_x + x * scaleX, zero_y - y_im(S(x, nodes_x, A, n, h) * scaleY)));
//			}
//			
//			if(y_re(S(zero_x + x * scaleX, zero_y - y_im(S(x, nodes_x, A, n, h) * scaleY))) > maxY){
//            	minY = y_re(S(zero_x + x * scaleX, zero_y - y_im(S(x, nodes_x, A, n, h) * scaleY)));
//			}
//			if(y_im(S(zero_x + x * scaleX, zero_y - y_im(S(x, nodes_x, A, n, h) * scaleY))) > maxY){
//            	minY = y_re(S(zero_x + x * scaleX, zero_y - y_im(S(x, nodes_x, A, n, h) * scaleY)));
//			}
//        }
	

    int width = 1400, height = 800;
    RenderWindow window(VideoMode(width, height), "Trygonometry");

    double padding = 0.1;
    double scaleX = (width * (1 - 2 * padding)) / (maxX - minX);
    double scaleY = ((height * (1 - 2 * padding)) / (maxY - minY))*0.7;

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
            RectangleShape re_pixel(Vector2f(1, 1)), im_pixel(Vector2f(1, 1));
            re_pixel.setFillColor(Color::Red);
            im_pixel.setFillColor(Color::Blue);
            re_pixel.setPosition(zero_x + x * scaleX, zero_y - y_re(S(x, nodes_x, A, n, h) * scaleY));
            im_pixel.setPosition(zero_x + x * scaleX, zero_y - y_im(S(x, nodes_x, A, n, h) * scaleY));
            window.draw(re_pixel);
            window.draw(im_pixel);
        }

        for (int i = 0; i < n; i++)
        {
            CircleShape point(4);
            point.setFillColor(Color::Black);
            point.setPosition(zero_x + nodes_x[i] * scaleX, zero_y - nodes_y[i] * scaleY-2);
            window.draw(point);
//            cout << endl;
//          cout << "Re(S(" << i << ")) = " << y_re(S(i, nodes_x, A, n, h)) << endl;
//    		cout << "Im(S(" << i << ")) = " << y_im(S(i, nodes_x, A, n, h)) << endl;
//    		cout << endl;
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

complex<double> find_A(int j, double *y, int n, int h)
{
    complex<double> A = 0;
    for (int k = 0; k < n; k++)
    {
        double angle = 2.0 * PI * k * j / n;
        // complex<double> e(cos(-2.0 * PI * ((k * j) / n)), sin(-2.0 * PI * ((k * j) / n)));
        A += y[k] * polar(1.0, -angle);
    }
    return A / (double)n;
}

complex<double> S(double par, double *x, complex<double> *A, int n, int h)
{
    complex<double> sum = 0;
    if(n%2 == 0){
    	for (int j = -n / 2 + 1; j <= n / 2; j++)
    	{
        	double angle = 2.0 * PI * j * (par - x[0]) / (n * h);
        	// sum += A[j + n / 2] * cos(-2.0 * PI * j * ((par - x[0]) / (n * h)));
        	sum += A[j + n / 2] * polar(1.0, angle);
    	}
	} else {
		for (int j = -(n-1) / 2; j <= (n-1) / 2; j++)
    	{
        	double angle = 2.0 * PI * j * (par - x[0]) / (n * h);
        	// sum += A[j + n / 2] * cos(-2.0 * PI * j * ((par - x[0]) / (n * h)));
        	sum += A[j + (n-1) / 2] * polar(1.0, angle);
    	}
	}
    return sum;
}

double y_re(complex<double> S)
{
    return S.real();
}

double y_im(complex<double> S)
{
    return S.imag();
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
