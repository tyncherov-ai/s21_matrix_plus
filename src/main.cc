#include <iostream>

#include "s21_matrix/s21_matrix_oop.h"

int main() {
  std::cout << "--- Test 6: Matrix summation ---" << std::endl;
  S21Matrix m1(2, 2);
  S21Matrix m2(2, 2);

  m1(0, 0) = 1.0;
  m1(0, 1) = 2.0;
  m1(1, 0) = 3.0;
  m1(1, 1) = 4.0;

  m2(0, 0) = 5.0;
  m2(0, 1) = 6.0;
  m2(1, 0) = 7.0;
  m2(1, 1) = 8.0;

  std::cout << "m1(0, 0) before +=: " << m1(0, 0) << std::endl;
  m1 += m2;  // Используем operator+=
  std::cout << "m1(0, 0) after +=: " << m1(0, 0)
            << std::endl;  // Должно быть 1.0 + 5.0 = 6.0

  S21Matrix m3(2, 2);
  m3(0, 0) = 10.0;
  S21Matrix m4(2, 2);
  m4(0, 0) = 20.0;

  S21Matrix res = m3 + m4;  // Используем operator+

  std::cout << "m3(0, 0) after +: " << m3(0, 0)
            << std::endl;  // Должно остаться 10.0
  std::cout << "res(0, 0) after +: " << res(0, 0)
            << std::endl;  // Должно быть 10.0 + 20.0 = 30.0
}