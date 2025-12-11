#include <iostream>
#include <cmath>
#include <SFML/OpenGL.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>

using namespace std;
using namespace sf;

double y(double x)
{
    return sqrt(x);
}


double P(double x, double *nodes_x, double *nodes_y, int n)
{
	double *tnodes_y = new double [n], *tnodes_x = new double [n];
	for(int i = 0; i < n; i++){
		tnodes_y[i] = nodes_y[i];
		tnodes_x[i] = nodes_x[i];
	}
    for (int i = 1; i < n; i++)
    {
        for (int j = 0; j < n - i; j++)
        {
//            cout << "Merge Px" << j << " and Px" << j + 1 << " = " << "(" << tnodes_y[j] << " * (" << x << " - " << tnodes_x[j + i] << ") - " << tnodes_y[j + 1] << " * (" << x << " - " << tnodes_x[j] << ")) / (" << tnodes_x[j] << " - " << tnodes_x[j + i] << ") = ";
            tnodes_y[j] = (tnodes_y[j] * (x - tnodes_x[j + i]) - tnodes_y[j + 1] * (x - tnodes_x[j])) / (tnodes_x[j] - tnodes_x[j + i]);
//            cout << tnodes_y[j] << endl;
        }
    }
    return tnodes_y[0];
}

int main()
{
    int n = 4;
    cout << fixed;
    cout.precision(4);
    double nodes_x[n] = {1, 2, 3, 4}, nodes_y[n] = {1.0000, 1.4142, 1.7321, 2.0000};
    double x = 2.56;
    cout << "       x             |        y        " << endl;
    cout << "-------------------------------------------" << endl;
    for (int i = 0; i < n; i++)
    {
        cout << "       " << nodes_x[i] << "        |        " << nodes_y[i] << "        " << endl;
    }
    cout << endl;
    cout << "P(" << x << ") = " << P(x, nodes_x, nodes_y, n) << endl;
    cout << endl;

    RenderWindow window(VideoMode(800, 800), "Aitken");
    window.display();

    RectangleShape axis_X(sf::Vector2f(800, 2));
    axis_X.setFillColor(Color::Green);
    axis_X.setPosition(0, 400);

    RectangleShape axis_Y(Vector2f(2, 800));
    axis_Y.setFillColor(Color::Green);
    axis_Y.setPosition(400, 0);

    int zero_x = 400, zero_y = 400, size = 80;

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
        window.clear(sf::Color::White);
        window.draw(axis_X);
        window.draw(axis_Y);

        for (int i = -5; i < 5; i++)
        {
            RectangleShape diviner(sf::Vector2f(3, 10));
            diviner.setFillColor(Color::Green);
            diviner.setPosition(zero_x + i * size, zero_y - 4);
            window.draw(diviner);
        }

        for (int i = -5; i < 5; i++)
        {
            RectangleShape diviner(sf::Vector2f(10, 3));
            diviner.setFillColor(Color::Green);
            diviner.setPosition(zero_x - 4, zero_y - i * size);
            window.draw(diviner);
        }

        for (double x = 0; x < 5; x += 0.0001)
        {
            RectangleShape pixel(sf::Vector2f(1, 1));
            pixel.setFillColor(Color::Blue);
            pixel.setPosition(zero_x + x * size, zero_y - y(x) * size);
            window.draw(pixel);
        }

        for (double x = 0; x < 5; x += 0.0001)
        {
            RectangleShape pixel(sf::Vector2f(1, 1));
            pixel.setFillColor(Color::Red);
            pixel.setPosition(zero_x + x * size, zero_y - P(x, nodes_x, nodes_y, n) * size);
            window.draw(pixel);
        }
        for(int i = 0; i < n; i++){
			CircleShape point;
			point.setRadius(3);
			point.setFillColor(Color::Red);
    		point.setPosition(zero_x + nodes_x[i] * size, zero_y - nodes_y[i] * size - 2);
			window.draw(point); 
		}
        window.display();
    }
}
