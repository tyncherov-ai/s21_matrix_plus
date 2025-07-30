#ifndef S21_MATRIX_OOP_H
#define S21_MATRIX_OOP_H

#include <stdexcept>

class S21Matrix {
 private:
  int rows_, cols_;
  double* matrix_;

 public:
  S21Matrix();
  S21Matrix(int rows, int cols);
  ~S21Matrix();

  int get_rows() const;
  int get_cols() const;
  double& operator()(int row, int col);

  void SumMatrix(const S21Matrix& other);

  S21Matrix& operator+=(const S21Matrix& other);
  S21Matrix operator+(const S21Matrix& other) const;
};

#endif  // S21_MATRIX_OOP_H