#include <SFML/Graphics.hpp>
#include <vector>
#include <cmath>
#include <algorithm>
#include <random>

struct Point {
    sf::Vector2f pos;
};
float nomralizeAngle(float angle) {
    while (angle < 0) angle += (float)M_PI;
    while (angle >= (float)M_PI) angle -= (float)M_PI;
    return angle;
}
int main() {
    sf::RenderWindow window(sf::VideoMode({1000, 800}), "IMO Windmill - Corregido");
    window.setFramerateLimit(60);
    std::vector<Point> points; // Vector para almacenar los puntos
    std::random_device rd;
    std::mt19937 gen(rd()); // Generador de números aleatorios
    std::uniform_real_distribution<float> disX(200.0f, 800.0f);
    std::uniform_real_distribution<float> disY(100.0f, 700.0f);
    for (int i = 0; i < 100; ++i) {
        Point p;
        p.pos = sf::Vector2f(disX(gen), disY(gen));
        points.push_back(p);
    }
    int pivotIdx = 0; // Índice del punto pivote
    float lineAngle = 0.0f; // Ángulo inicial de la línea
    float rotationSpeed = 0.015f; // Velocidad de rotación
    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) window.close();
            if (event->is<sf::Event::MouseButtonPressed>()){
                if(sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
                {
                    // Handle left mouse button press
                    auto mousePos = sf::Mouse::getPosition(window);
                    Point newPoint;
                    newPoint.pos = sf::Vector2f(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y));
                    points.push_back(newPoint);
                }
            }
        }
    }
    return 0;
}