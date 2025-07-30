#include "s21_matrix_oop.h"

S21Matrix::S21Matrix() {
  rows_ = 0;
  cols_ = 0;
  matrix_ = nullptr;
}

S21Matrix::~S21Matrix() { delete[] matrix_; }

S21Matrix::S21Matrix(int rows, int cols) {
  if (rows <= 0 || cols <= 0) {
    throw std::invalid_argument("Rows and columns must be greater than zero.");
  }
  rows_ = rows;
  cols_ = cols;
  matrix_ = new double[rows * cols]{};
}

int S21Matrix::get_rows() const { return rows_; }
int S21Matrix::get_cols() const { return cols_; }

double& S21Matrix::operator()(int row, int col) {
  if (row < 0 || col < 0 || row > rows_ || col > cols_) {
    throw std::out_of_range("Index out of range.");
  }
  return matrix_[row * cols_ + col];
}

void S21Matrix::SumMatrix(const S21Matrix& other) {
  if (rows_ != other.rows_ || cols_ != other.cols_) {
    throw std::logic_error("Matrices must have the same dimensions.");
  }
  for (int i = 0; i < rows_; ++i) {
    for (int j = 0; j < cols_; ++j) {
      (*this)(i, j) += const_cast<S21Matrix&>(other)(i, j);
    }
  }
}

S21Matrix& S21Matrix::operator+=(const S21Matrix& other) {
  SumMatrix(other);
  return *this;
}

S21Matrix S21Matrix::operator+(const S21Matrix& other) const {
  S21Matrix result = *this;
  result.SumMatrix(other);
  return result;
}