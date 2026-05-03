#include <SFML/Graphics.hpp> // Para la ventana gráfica y eventos
#include <vector> // Para std::vector
#include <cmath> // Para funciones matemáticas como atan2
#include <algorithm> // Para std::min_element y std::distance
#include <random> // Para generación de números aleatorios

struct Point {
    sf::Vector2f pos; // Posición del punto en la ventana
};

float normalizeAngle(float angle) {
    while (angle < 0) angle += (float)M_PI; // Normaliza el ángulo a [0, π)
    while (angle >= (float)M_PI) angle -= (float)M_PI;
    return angle;
}

int main(){
    sf::RenderWindow window(sf::VideoMode({1000, 800}), "IMO Windmill - Corregido");
    window.setFramerateLimit(60); // Limita a 60 FPS
    
    std::vector<Point> points; // Vector para almacenar los puntos
    std::random_device rd; // Para obtener una semilla aleatoria
    std::mt19937 gen(rd()); // Generador de números aleatorios
    std::uniform_real_distribution<float> disX(200.0f, 800.0f); // Distribución para X
    std::uniform_real_distribution<float> disY(200.0f, 600.0f); // Distribución para Y

    // Genera 3 puntos aleatorios dentro de la ventana
    for(int i = 0; i < 3; ++i) {
        Point p;
        p.pos = sf::Vector2f(disX(gen), disY(gen)); // Asigna posición aleatoria
        points.push_back(p); // Agrega el punto al vector
    }
    int pivotIdx = 0; // Índice del punto pivote
    float lineAngle = 0.0f; // Ángulo inicial de la línea
    float rotationSpeed = 0.015f; // Velocidad de rotación   
}