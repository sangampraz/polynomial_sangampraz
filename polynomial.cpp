/*
 *  Title: Lab 1 - Polynomial.cpp
 *  Purpose: practice dynamic memory with simple class
 *  Author: Sangam Prajapati
 *  Date: April 8, 2025
 */


#include "polynomial.h"

#include <sstream>
#include <iomanip>
using std::stringstream;
using std::showpos;
using std::fixed;
using std::setprecision;


/**
 * Constructor
 * Initializes a polynomial of a given degree and sets all coefficients to 0.0
 * @param degree        the degree of the polynomial
 */
Polynomial::Polynomial(size_t degree) : _degree(degree) {
    _coefficients = new float[_degree + 1];                 // allocates memory for (_degree + 1) coefficients

    for (size_t i = 0; i <= _degree; i++) {
        _coefficients[i] = 0.0f;                             // sets each coefficient to 0.0f
    }

}


/**
 * Constructor
 * Initializes a polynomial of a given degree and coefficients
 * @param degree        the degree of the polynomial
 * @param coefficients  pointer to an array of coefficients
 */
Polynomial:: Polynomial(size_t degree, const float* coefficients) : _degree(degree) {
    _coefficients = new float[degree + 1];                  // allocates memory for coefficients

    for (size_t i = 0; i <= _degree; i++) {
        _coefficients[i] = coefficients[i];                 // copy the coefficient from the given array pointer
    }

}


/**
 * Copy Constructor
 * @param other         the polynomial to copy from
 */
Polynomial::Polynomial(const Polynomial& other) : _degree(other._degree) {
    _coefficients = new float[_degree + 1];                 // allocates memory for coefficients

    for (size_t i = 0; i <= _degree; i++) {
        _coefficients[i] = other._coefficients[i];          // copy the coefficient from the other polynomial
    }
}


/**
 * Destructor
 * Frees dynamically allocated memory for coefficients
 */
Polynomial::~Polynomial() {
    delete[] _coefficients;                                 // deallocate memory to avoid memory leak
}


/**
 * Sum
 * Adds this polynomial with other polynomial
 * @param rhs           the other polynomial to add
 * @return              a new polynomial that is the sum
 */
const Polynomial Polynomial::Sum(const Polynomial& rhs) const {
    size_t newDegree = std::max(_degree, rhs._degree);         // determine the maximum degree between two polynomials
    float* newCoefficients = new float[newDegree+1];                // allocates memory to hold new coefficients

    for (size_t i = 0; i <= newDegree; i++) {
        newCoefficients[i] = 0.0f;                                   // initialize all new coefficients to 0.0f
    }

    for (size_t i = 0; i <= _degree; i++) {
        newCoefficients[i] += _coefficients[i];                     // adds coefficients from this polynomial
    }

    for (size_t i = 0; i <= rhs._degree; i++) {
        newCoefficients[i] += rhs._coefficients[i];                 // adds coefficients from other polynomial
    }

    Polynomial result(newDegree, newCoefficients);                  // creates a new polynomial from the resulting coefficients
    delete[] newCoefficients;                                       // deallocates the array memory
    return result;                                                  // return the result polynomial
}


/**
 * Subtract
 * Subtracts another polynomial from this polynomial
 * @param rhs           the other polynomial to subtract
 * @return              a new polynomial that is the difference
 */
const Polynomial Polynomial::Subtract(const Polynomial& rhs) const {
    size_t newDegree = std::max(_degree, rhs._degree);         // determine the maximum degree of two polynomial
    float* newCoefficients = new float[newDegree+1];                // allocate memory to hold new coefficients

    for (size_t i = 0; i <= newDegree; i++) {
        newCoefficients[i] = 0.0f;                                   // initialize all new coefficients to 0.0f
    }

    for (size_t i = 0; i <= _degree; i++) {
        newCoefficients[i] += _coefficients[i];                     // adds coefficients from this polynomial
    }

    for (size_t i = 0; i<= rhs._degree; i++) {
        newCoefficients[i] -= (rhs._coefficients[i]);               // subtracts coefficients from other polynomial
    }

    Polynomial result(newDegree, newCoefficients);                  // creates a new polynomial from the resulting coefficients
    delete[] newCoefficients;                                       // deallocates the array memory
    return result;                                                  // return the result polynomial
}


/**
 * Minus
 * Produce the opposite of this polynomial
 * @return              a new Polynomial that is the negation
 */
const Polynomial Polynomial::Minus()const {
    float* newCoefficients = new float[_degree];                    // allocate memory to hold new coefficients

    for (size_t i = 0; i <= _degree; i++) {
        newCoefficients[i] = _coefficients[i] * -1;                 // multiply each coefficient by -1
    }

    Polynomial result(_degree, newCoefficients);                    // creates a new polynomial
    delete[] newCoefficients;                                       // deallocates the array memory
    return result;                                                  // return the result polynomial
}


/**
 * Multiply
 * Multiplies this polynomial by other(rhs) polynomial
 * @param rhs           the other polynomial
 * @return              a new polynomial that is the product
 */
const Polynomial Polynomial::Multiply(const Polynomial& rhs)const {
    size_t newDegree = _degree + rhs._degree;                       // degree of the resulting polynomial
    float* newCoefficient = new float[newDegree + 1];               // allocates memory to hold new coefficients

    for (size_t i = 0; i <= newDegree; i++) {
        newCoefficient[i] = 0.0f;                                   // initialize all coefficients to 0.0f
    }

    for (size_t i = 0; i <= _degree; i++) {                         // outer loop for this polynomial
        for (size_t j = 0; j <= rhs._degree; j++) {                 // inner loop for other polynomial
            newCoefficient[i+j] += _coefficients[i] * rhs._coefficients[j];     // multiply and add the coefficients of same degree to the new array
        }
    }

    Polynomial result(newDegree, newCoefficient);                   // create new polynomial with multiplied coefficients
    delete[] newCoefficient;                                        // deallocates the array memory
    return result;                                                  // returns the result polynomial
}


/**
 * Divide
 * Performs polynomial long division of this by rhs
 * @param rhs           The divisor polynomial
 * @return              A new Polynomial representing the quotient
 */
const Polynomial Polynomial::Divide(const Polynomial& rhs)const{
    if (_degree < rhs._degree) {                                    // degree of dividend needs to be greater than divisor or else result is zero
        float zero = 0.0f;
        return Polynomial(0, &zero);
    }

    size_t quotientDegree = _degree - rhs._degree;                      // degree of the quotient polynomial
    float* quotientCoefficient = new float[quotientDegree + 1] {0.0f};  // allocates memory to hold quotient coefficients, initializing all to 0.0f
    float* dividentCoefficient = new float[_degree + 1];                // allocates memory to copy dividend coefficients for modification during division

    for (size_t i = 0; i <= _degree; i++) {
        dividentCoefficient[i] = _coefficients[i];
    }

    for (int i = static_cast<int>(_degree); i >= static_cast<int>(rhs._degree); i--) {                  // perform long division starting from the highest degree term to divisor's degree
        float leadingCoefficient = dividentCoefficient[i] / rhs._coefficients[rhs._degree];             // calculate the current leading coefficient for the quotient
        quotientCoefficient[i - rhs._degree] = leadingCoefficient;

        for (size_t j = 0; j <= rhs._degree; j++) {
            dividentCoefficient[i - rhs._degree + j] -= rhs._coefficients[j] * leadingCoefficient;      // subtract (divisor * leadingCoefficient) from the appropriate terms in the dividend
        }
    }

    Polynomial result(quotientDegree, quotientCoefficient);             // creates result polynomial
    delete[] quotientCoefficient;                                       // deletes dynamically allocated memory
    delete[] dividentCoefficient;                                       // deletes dynamically allocated memory
    return result;
}


const Polynomial Polynomial::Divide(const Polynomial& rhs, Polynomial& remainder)const{
    remainder = Polynomial(0);
    return Polynomial(0);
}


/**
 * Derive
 * Computes teh derivative of the polynomial
 * @return              a new Polynomial representing the derivative of the polynomial
 */
const Polynomial Polynomial::Derive() const {
    if (_degree == 0) {                                                     // handle special case where the polynomial is constant (_degree = 0)
        float zero = 0.0f;                                                  // derivative of constant is 0
        return Polynomial(0, &zero);                                  // returns a polynomial of degree 0 and coefficient 0
    }

    size_t newDegree = _degree - 1;                                         // derivative lowers degree by 1
    float* newCoefficient = new float[newDegree + 1];                       // allocates memory for new coefficients

    for (size_t i = 0; i <= newDegree; i++) {
        newCoefficient[i] = _coefficients[i+1] * (i+1);                     // derivative rule, multiply coefficient with power and power of x - 1
    }

    Polynomial result(newDegree, newCoefficient);                           // create new polynomial with new coefficient
    delete[] newCoefficient;                                                // deallocate array memory
    return result;                                                          // returns the result polynomial
}


/**
 * Evaluate
 * Evaluates the polynomial at a given x value
 * @param x             the value to evaluate at
 * @return              the result of the polynomial after evaluating at x
 */
float Polynomial::Evaluate(float x) const {
    float value = 0.0f;                                                     // initialize value to 0.0f
    float xPower = 1.0f;                                                    // x power 0 is 1

    for (size_t i = 0; i <= _degree; i++) {
        value += _coefficients[i] * xPower;                                 // adds the coefficient after multiplying by the exponent with x
        xPower *= x;
    }
    return value;                                                           // returns the value after evaluating the polynomial
}

float Polynomial::Integrate(float start, float end)const{
    return 0.0;
}


/**
 * Assignment Operator
 * Assigns values from another polynomial to this polynomial
 * @param rhs           the other polynomial
 * @return              reference to this polynomial
 */
const Polynomial &Polynomial::operator=(const Polynomial& rhs) {
    delete[] _coefficients;                                                 // delete existing memory to prevent memory leaks

    this->_degree = rhs._degree;                                            // copy the degree from other polynomial
    this->_coefficients = new float[rhs._degree + 1];                       // allocates memory for new coefficients

    for (size_t i = 0; i <= this->_degree; ++i) {
        this->_coefficients[i] = rhs._coefficients[i];                      // copy each  coefficient
    }
    return *this;                                                           // returns this object by reference
}


/**
 *ToString
 * Converts the polynomial to a string representation.
 * @return              string version of the polynomial
 */
string Polynomial::ToString()const{
    stringstream ss;
    for (size_t i = _degree; i > 0; i--) {
        ss << showpos << fixed << setprecision(2) << _coefficients[i] << "x^" << i << " ";
    }
    ss << showpos << fixed << setprecision(2) << _coefficients[0];
    return ss.str();
}


/**
 * Equals
 * Compares this polynomial with another for equality.
 * @param rhs           the right-hand side polynomial
 * @return              true if both are equal, false otherwise
 */
bool Polynomial::Equals(const Polynomial &rhs) const {
    if (_degree != rhs._degree) {                                               // checks if the degees are equal or not
        return false;
    }

    for (size_t i = 0; i <= _degree; i++) {
        if (_coefficients[i] != rhs._coefficients[i]) {                         // checks if the coefficients are equal or not
            return false;
        }
    }

    return true;
}


/**
 *Write
 * Writes the polynomial to an output stream.
 * @param output        the output stream
 * @return              reference to the output stream
 */
ostream& Polynomial::Write(ostream& output)const{
    output << _degree << " ";
    for (size_t i = 0; i < _degree + 1; i++) {
        output << _coefficients[i] << " ";
    }
    return output;
}


/**
 *Read
 * Reads a polynomial from an input stream.
 * If reading fails, input state remains failed.
 * @param input         the input stream
 * @return              reference to the input stream
 */
istream& Polynomial::Read(istream& input){
    size_t degree;
    input >> degree;
    if (input.fail()){
        return input;
    }
    float* coefficients = new float[degree + 1];
    for (size_t i = 0; i < degree + 1; i++) {
        input >> coefficients[i];
        if (input.fail()){
            delete[] coefficients;
            return input;
        }
    }

    if (degree != _degree){
        if (_coefficients){
            delete[] _coefficients;
        }
        _degree = degree;
        _coefficients = coefficients;
    }else{
        for (size_t i = 0; i < _degree + 1; i++) {
            _coefficients[i] = coefficients[i];
        }
        delete[] coefficients;
    }
    return input;
}
