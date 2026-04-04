#include <SFML/Graphics.hpp>
#include <vector>
#include <cmath>
#include <algorithm>
#include <random>

struct Point {
    sf::Vector2f pos;
};

float normalizeAngle(float angle) {
    while (angle < 0) angle += (float)M_PI;
    while (angle >= (float)M_PI) angle -= (float)M_PI;
    return angle;
}

int main() {
    sf::RenderWindow window(sf::VideoMode({1000, 800}), "IMO Windmill - Corregido");
    window.setFramerateLimit(60);

    std::vector<Point> points;
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<float> disX(200.0f, 800.0f);
    std::uniform_real_distribution<float> disY(200.0f, 600.0f);

    for(int i = 0; i < 3; ++i) {
        Point p;
        p.pos = sf::Vector2f(disX(gen), disY(gen));
        points.push_back(p);
    }

    int pivotIdx = 0; 
    float lineAngle = 0.0f; 
    float rotationSpeed = 0.015f; 

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) window.close();

            if (event->is<sf::Event::MouseButtonPressed>()) {
                if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) {
                    auto mousePos = sf::Mouse::getPosition(window);
                    Point newPoint;
                    newPoint.pos = sf::Vector2f(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y));
                    points.push_back(newPoint);
                }
            }
        }

        if (pivotIdx != -1 && points.size() > 1) {
            int nextPivot = -1;
            float minDiff = 1e9;
            sf::Vector2f p1 = points[pivotIdx].pos;

            for (int i = 0; i < (int)points.size(); i++) {
                if (i == pivotIdx) continue; // No compararse consigo mismo

                sf::Vector2f p2 = points[i].pos;
                float angleToPoint = std::atan2(p2.y - p1.y, p2.x - p1.x);
                
                float normAngleToPoint = normalizeAngle(angleToPoint);
                float normCurrentLine = normalizeAngle(lineAngle);

                float diff = normAngleToPoint - normCurrentLine;
                if (diff <= 0) diff += (float)M_PI; // Buscamos siempre el siguiente en sentido horario

                if (diff < minDiff) {
                    minDiff = diff;
                    nextPivot = i;
                }
            }

            // CAMBIO CRÍTICO: Si la diferencia es menor a la velocidad, saltamos al siguiente
            if (nextPivot != -1 && minDiff < rotationSpeed) {
                pivotIdx = nextPivot;
                // Ajustamos el ángulo exacto hacia el nuevo punto y sumamos un extra para no estancarnos
                lineAngle = normalizeAngle(std::atan2(points[nextPivot].pos.y - p1.y, 
                                                     points[nextPivot].pos.x - p1.x) + 0.001f);
            } else {
                lineAngle += rotationSpeed;
            }
        }

        window.clear(sf::Color(10, 10, 15));

        // Dibujar la Recta
        if (pivotIdx != -1) {
            sf::Vector2f center = points[pivotIdx].pos;
            float len = 1500.f;
            sf::Vector2f dir(std::cos(lineAngle) * len, std::sin(lineAngle) * len);

            sf::Vertex line[] = {
                {center - dir, sf::Color(100, 255, 100, 180)}, 
                {center + dir, sf::Color(100, 255, 100, 180)}
            };
            window.draw(line, 2, sf::PrimitiveType::Lines);
        }

        // Dibujar los Puntos
        for (int i = 0; i < (int)points.size(); i++) {
            float r = (i == pivotIdx) ? 8.f : 4.f;
            sf::CircleShape dot(r);
            dot.setOrigin({r, r});
            dot.setPosition(points[i].pos);
            // Solo el pivote actual es rojo
            dot.setFillColor((i == pivotIdx) ? sf::Color::Red : sf::Color::White);
            window.draw(dot);
        }

        window.display();
    }
    return 0;
}