#pragma once

#include <utility>


// A Gaussian integer re + im i. Every value must have a norm below 2^63, and the operands of %
// and GaussianGcd components at most 1.7e9 in absolute value, for the products to fit in 64 bits.
class GaussianInteger {
public:
  long long re, im;

  GaussianInteger(long long re = 0, long long im = 0) : re(re), im(im) {}

  inline long long Norm() const { return re * re + im * im; }
  inline GaussianInteger Conj() const { return {re, -im}; }
  inline GaussianInteger operator-(GaussianInteger z) const { return {re - z.re, im - z.im}; }
  inline GaussianInteger operator*(GaussianInteger z) const {
    return {re * z.re - im * z.im, re * z.im + im * z.re};
  }

  // The remainder of the division by z != 0 with the quotient rounded to the nearest: its norm is
  // at most Norm(z) / 2.
  inline GaussianInteger operator%(GaussianInteger z) const {
    const long long norm = z.Norm(), half = norm / 2;
    // floor((v + half) / norm), for the components v of this conj(z)
    auto nearest = [&](long long v) {
      v += half;
      return v / norm - (v % norm < 0);
    };
    const GaussianInteger q(nearest(re * z.re + im * z.im), nearest(im * z.re - re * z.im));
    return *this - q * z;
  }
};

// A greatest common divisor of a and b, unique up to a unit, by Euclid's algorithm in
// O(log min(Norm(a), Norm(b))) divisions.
inline GaussianInteger GaussianGcd(GaussianInteger a, GaussianInteger b) {
  while (b.re != 0 || b.im != 0) a = a % b, std::swap(a, b);
  return a;
}
