#include "engine/Vector2D.hpp"

// Calcula la longitud real del vector usando el Teorema de Pitágoras [7, 8]
float Vector2D::length() const {
    return sqrt(m_x * m_x + m_y * m_y);
}

// Retorna el cuadrado de la longitud; útil para comparar distancias sin usar sqrt [9]
float Vector2D::lengthSq() const {
    return (m_x * m_x + m_y * m_y);
}

// Ajusta el vector para que su magnitud sea 1, manteniendo su dirección [10, 11]
void Vector2D::normalize() {
    float l = length();
    if (l > 0) { // Evitar división por cero
        (*this) *= (1 / l);
    }
}

// Suma de componentes: v3 = (x1 + x2, y1 + y2) [7, 15]
Vector2D Vector2D::operator+(const Vector2D& v2) const {
    return Vector2D(m_x + v2.m_x, m_y + v2.m_y);
}

Vector2D& operator+=(Vector2D& v1, const Vector2D& v2) {
    v1.m_x += v2.m_x;
    v1.m_y += v2.m_y;
    return v1;
}

// Resta de componentes: v3 = (x1 - x2, y1 - y2) [12, 16]
Vector2D Vector2D::operator-(const Vector2D& v2) const {
    return Vector2D(m_x - v2.m_x, m_y - v2.m_y);
}

Vector2D& operator-=(Vector2D& v1, const Vector2D& v2) {
    v1.m_x -= v2.m_x;
    v1.m_y -= v2.m_y;
    return v1;
}

// Multiplicación por escalar: escala la magnitud sin cambiar la dirección [17, 18]
Vector2D Vector2D::operator*(float scalar) const {
    return Vector2D(m_x * scalar, m_y * scalar);
}

Vector2D& Vector2D::operator*=(float scalar) {
    m_x *= scalar;
    m_y *= scalar;
    return *this;
}

// División por escalar [13]
Vector2D Vector2D::operator/(float scalar) const {
    return Vector2D(m_x / scalar, m_y / scalar);
}

Vector2D& Vector2D::operator/=(float scalar) {
    m_x /= scalar;
    m_y /= scalar;
    return *this;
}

