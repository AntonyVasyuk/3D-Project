#include <SFML/Graphics.hpp>
#include <iostream>
#include <math.h>
#include <vector>


int WIDTH = 800;
int HEIGHT = 600;
float PI = 3.1415;
int F = 1000;
int K = 1000;

int circle_n = 50;
int circle_r = 30;
int sphere_circle_r = 50;

int torus_n = 100;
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


class Light : public Point
{
private:
    int intencity;

public:
    Light(double x, double y, double z) : Point(x, y, z) {};

    int calculate_poit_brightness_by_normal(Point p, double nx, double ny, double nz)
    {
        double light_v_x = p.get_x() - this->get_x();
        double light_v_y = p.get_y() - this->get_y();
        double light_v_z = p.get_z() - this->get_z();

        double dot_product = light_v_x * nx + light_v_y * ny + light_v_z * nz;
        if (dot_product <= 0)
        {
            return 0;
        }
        else 
        {
            double cos_to_notmal = dot_product / (std::sqrt(nx * nx + ny * ny + nz * nz) * std::sqrt(light_v_x * light_v_x + light_v_y * light_v_y + light_v_z * light_v_z));

            return 255 * cos_to_notmal;
        }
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

void generate_sphere(std::vector <Point>& v)
{
    //cout << "1\n";

    std::vector <Point> circle;
    for (int i = 0; i < circle_n; i++)
    {
        Point p(cos(2 * PI * i / circle_n) * sphere_circle_r, sin(2 * PI * i / circle_n) * sphere_circle_r, 0);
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

    Light light(0, 0, 1000);
    std::vector <Point> torus;

    generate_torus(torus);
    //generate_sphere(torus);

    //cout << torus.size() << '\n';

    //for (int i = 0; i < 4; i++)
    //{
    //    cout << torus[i].get_x() << ' ' << torus[i].get_y() << ' ' << torus[i].get_z() << '\n';
    //}

    std::vector <sf::CircleShape> to_draw;
    std::vector <Point> to_draw_points;

    while (window.isOpen())
    {
        // check all the window's events that were triggered since the last iteration of the loop
        while (const std::optional event = window.pollEvent())
        {
            // "close requested" event: we close the window
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        window.clear(sf::Color(70, 70, 70, 255));

        to_draw.clear();
        to_draw_points.clear();

        for (size_t i = 0; i < torus.size(); i++)
        {
            double x = torus[i].get_x(), y = torus[i].get_y(), z = torus[i].get_z();

            bool draw = true;

            for (size_t j = 0; j < to_draw_points.size(); j++)
            {
                double x_ = to_draw_points[j].get_x(), y_ = to_draw_points[j].get_y(), z_ = to_draw_points[j].get_z();
                double d = std::sqrt((x - x_) * (x - x_) + (z - z_) * (z - z_));
                double d_real = std::sqrt((x - x_) * (x - x_) + (y - y_) * (y - y_) + (z - z_) * (z - z_));

                    if (d < 3)
                    {
                        if (d_real > 10)
                        {
                            if (y < y_)
                            {
                                to_draw_points.erase(std::next(to_draw_points.begin(), j));
                            }
                            else
                            {
                                draw = false;
                            }
                        }
                    }
            }

            if (draw)
            {
                to_draw_points.push_back(torus[i]);
            }

            torus[i].rotate(PI / 120, PI / 120, PI / 120);
        }

        cout << to_draw_points.size() << '\n';

        for (size_t j = 0; j < to_draw_points.size(); j++)
        {
            double x = to_draw_points[j].get_x(), y = to_draw_points[j].get_y(), z = to_draw_points[j].get_z();

            sf::CircleShape point(2);

            point.setPosition(sf::Vector2f(F * x / (K + y) + WIDTH / 2, (F * z / (K + y)) + HEIGHT / 2));

            int br = light.calculate_poit_brightness_by_normal(to_draw_points[j], x, y, z);
            //int br = 255;

            point.setFillColor(sf::Color(br, br, br, 255));

            to_draw.push_back(point);

        }



        //cout << x << ' ' << y << ' ' << z << ' ' << point.getPosition().x << ' ' << point.getPosition().y << '\n';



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