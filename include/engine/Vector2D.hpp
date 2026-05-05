#pragma once

#include <math.h>

class Vector2D {
public:
    Vector2D(float x = 0.0f, float y = 0.0f) : m_x(x), m_y(y) {}

    // Getters y Setters
    float getX() const { return m_x; }
    float getY() const { return m_y; }
    void setX(float x) { m_x = x; }
    void setY(float y) { m_y = y; }

    // Operaciones Básicas
    float length() const;        // Magnitud del vector [7, 8]
    float lengthSq() const;      // Magnitud al cuadrado (optimización) [9]
    void normalize();            // Convierte a vector unitario (longitud 1) [10, 11]

    // Sobrecarga de Operadores Aritméticos [7, 12, 13]
    Vector2D operator+(const Vector2D& v2) const;
    friend Vector2D& operator+=(Vector2D& v1, const Vector2D& v2);

    Vector2D operator-(const Vector2D& v2) const;
    friend Vector2D& operator-=(Vector2D& v1, const Vector2D& v2);

    Vector2D operator*(float scalar) const;
    Vector2D& operator*=(float scalar);

    Vector2D operator/(float scalar) const;
    Vector2D& operator/=(float scalar);

private:
    float m_x;
    float m_y;
};