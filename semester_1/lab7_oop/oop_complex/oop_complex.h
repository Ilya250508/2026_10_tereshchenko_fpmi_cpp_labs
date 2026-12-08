#pragma once

#include <cmath>
#include <iostream>

class Complex {
public:

    Complex();                                  
    Complex(double real, double imag = 0.0);   
    Complex(const Complex& other);              

    
    Complex& operator=(const Complex& other);

  
    double Real() const;
    double Imag() const;

   
    void Real(double value);
    void Imag(double value);

   
    double Abs() const;

    
    Complex operator+() const;
    Complex operator-() const;

   
    Complex& operator+=(const Complex& other);
    Complex& operator-=(const Complex& other);
    Complex& operator*=(const Complex& other);
    Complex& operator/=(const Complex& other);

private:
    double real_;   
    double imag_;   
};


bool operator==(const Complex& left, const Complex& right);
bool operator!=(const Complex& left, const Complex& right);


Complex operator+(const Complex& left, const Complex& right);
Complex operator-(const Complex& left, const Complex& right);
Complex operator*(const Complex& left, const Complex& right);
Complex operator/(const Complex& left, const Complex& right);


std::ostream& operator<<(std::ostream& out, const Complex& z);
std::istream& operator>>(std::istream& in, Complex& z); 
