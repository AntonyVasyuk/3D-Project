#include <SFML/Graphics.hpp>
#include <iostream>
#include <math.h>
#include <vector>


int WIDTH = 800;
int HEIGHT = 600;
float PI = 3.1415;
int F = 150;

int circle_n = 24;
int circle_r = 30;

int torus_n = 50;
int torus_r = 70;

using std::cos;
using std::sin;
using std::cout;
using std::cin;



class Point
{
private:
    double x;
    double y;
    double z;

public:
    Point(double x, double y, double z)
    {
        this->x = x;
        this->y = y;
        this->z = z;
    }

    Point& operator = (const Point& other)
    {
        this->x = other.x;
        this->y = other.y;
        this->z = other.z;

        return *this;
    }

    double get_x()
    {
        return x;
    }

    double get_y()
    {
        return y;
    }

    double get_z()
    {
        return z;
    }

    void rotate(double yaw, double pitch, double roll)
    {
        double x_ = this->x, y_ = this->y, z_ = this->z;

        this->x = cos(yaw) * cos(pitch) * x_ + (cos(yaw) * sin(pitch) * sin(roll) - sin(yaw) * cos(roll)) * y_ + (cos(yaw) * sin(pitch) * cos(roll) + sin(yaw) * sin(roll)) * z_;
        this->y = sin(yaw) * cos(pitch) * x_ + (sin(yaw) * sin(pitch) * sin(roll) + cos(yaw) * cos(roll)) * y_ + (sin(yaw) * sin(pitch) * cos(roll) - cos(yaw) * sin(roll)) * z_;
        this->z = -sin(pitch) * x_ + cos(pitch) * sin(roll) * y_ + cos(pitch) * cos(roll) * z_;
    }
};


void generate_torus(std::vector <Point> &v)
{
    //cout << "1\n";

    std::vector <Point> circle;
    for (int i = 0; i < circle_n; i++)
    {
        Point p(cos(2 * PI * i / circle_n) * circle_r + torus_r, sin(2 * PI * i / circle_n) * circle_r, 0);
        circle.push_back(p);
    }

    //cout << "2\n";

    for (int i = 0; i < torus_n; i++)
    {
        for (int j = 0; j < circle_n; j++)
        {
            Point p(0, 0, 0);
            p = circle[j];
            //cout << 2 * PI / torus_n << '\n';

            v.push_back(p);
        }

        for (int j = 0; j < circle_n; j++)
        {
            circle[j].rotate(0, 2 * PI / torus_n, 0);
        }
    }

    //cout << "3\n";
    
}


int main()
{
    sf::RenderWindow window(sf::VideoMode(sf::Vector2u(WIDTH, HEIGHT)), "First time");

    window.setFramerateLimit(24);

    std::vector <Point> torus;

    generate_torus(torus);

    //cout << torus.size() << '\n';

    //for (int i = 0; i < 4; i++)
    //{
    //    cout << torus[i].get_x() << ' ' << torus[i].get_y() << ' ' << torus[i].get_z() << '\n';
    //}

    std::vector <sf::CircleShape> to_draw;

    while (window.isOpen())
    {
        // check all the window's events that were triggered since the last iteration of the loop
        while (const std::optional event = window.pollEvent())
        {
            // "close requested" event: we close the window
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        window.clear(sf::Color::White);

        to_draw.clear();

        for (size_t i = 0; i < torus.size(); i++)
        {
            double x = torus[i].get_x(), y = torus[i].get_y(), z = torus[i].get_z();

            sf::CircleShape point(2);

            point.setPosition(sf::Vector2f(F * x / (F + y) + WIDTH / 2, (F * z / (F + y)) + HEIGHT / 2));
            point.setFillColor(sf::Color::Black);

            //cout << x << ' ' << y << ' ' << z << ' ' << point.getPosition().x << ' ' << point.getPosition().y << '\n';


            to_draw.push_back(point);

            torus[i].rotate(PI / 30, 0, PI / 30);
        }



        //cout << to_draw.size() << '\n';

        for (size_t i = 0; i < to_draw.size(); i++)
        {
            window.draw(to_draw[i]);
            //cout << to_draw[i].getPosition().x << ' ' << to_draw[i].getPosition().y << '\n';
        }

        //break;

        window.display();
    }
}