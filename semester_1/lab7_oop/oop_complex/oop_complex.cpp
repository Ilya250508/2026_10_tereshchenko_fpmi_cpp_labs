#include "oop_complex.h"


Complex::Complex() : real_(0.0), imag_(0.0) {}

Complex::Complex(double real, double imag) : real_(real), imag_(imag) {}

Complex::Complex(const Complex& other) : real_(other.real_), imag_(other.imag_) {}


Complex& Complex::operator=(const Complex& other) {
    if (this != &other) {   
        real_ = other.real_;
        imag_ = other.imag_;
    }
    return *this;
}


double Complex::Real() const {
    return real_;
}

double Complex::Imag() const {
    return imag_;
}

void Complex::Real(double value) {
    real_ = value;
}

void Complex::Imag(double value) {
    imag_ = value;
}

double Complex::Abs() const {
    return std::sqrt(real_ * real_ + imag_ * imag_);
}


Complex Complex::operator+() const {
    return *this;
}

Complex Complex::operator-() const {
    return Complex(-real_, -imag_);
}


Complex& Complex::operator+=(const Complex& other) {
    real_ += other.real_;
    imag_ += other.imag_;
    return *this;
}

Complex& Complex::operator-=(const Complex& other) {
    real_ -= other.real_;
    imag_ -= other.imag_;
    return *this;
}

Complex& Complex::operator*=(const Complex& other) {

    double new_real = real_ * other.real_ - imag_ * other.imag_;
    double new_imag = real_ * other.imag_ + imag_ * other.real_;
    real_ = new_real;
    imag_ = new_imag;
    return *this;
}

Complex& Complex::operator/=(const Complex& other) {

    double denominator = other.real_ * other.real_ + other.imag_ * other.imag_;
    double new_real = (real_ * other.real_ + imag_ * other.imag_) / denominator;
    double new_imag = (imag_ * other.real_ - real_ * other.imag_) / denominator;
    real_ = new_real;
    imag_ = new_imag;
    return *this;
}


bool operator==(const Complex& left, const Complex& right) {
    return left.Real() == right.Real() && left.Imag() == right.Imag();
}

bool operator!=(const Complex& left, const Complex& right) {
    return !(left == right);
}


Complex operator+(const Complex& left, const Complex& right) {
    Complex result = left;
    result += right;
    return result;
}

Complex operator-(const Complex& left, const Complex& right) {
    Complex result = left;
    result -= right;
    return result;
}

Complex operator*(const Complex& left, const Complex& right) {
    Complex result = left;
    result *= right;
    return result;
}

Complex operator/(const Complex& left, const Complex& right) {
    Complex result = left;
    result /= right;
    return result;
}


std::ostream& operator<<(std::ostream& out, const Complex& z) {
    out << "(" << z.Real() << ", " << z.Imag() << ")";
    return out;
}

std::istream& operator>>(std::istream& in, Complex& z) {
    double real = 0.0;
    double imag = 0.0;
    in >> real >> imag;
    z = Complex(real, imag);
    return in;
}