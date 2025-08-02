#include <gtest/gtest.h>

#include "../s21_matrix/s21_matrix_oop.h"

// --- 1. Тесты конструкторов и базовых операций ---

TEST(Constructors, Default) {
  S21Matrix m;
  ASSERT_EQ(m.get_rows(), 0);
  ASSERT_EQ(m.get_cols(), 0);
}

TEST(Constructors, Parameterized) {
  S21Matrix m(3, 4);
  ASSERT_EQ(m.get_rows(), 3);
  ASSERT_EQ(m.get_cols(), 4);
}

TEST(Constructors, ParameterizedIncorrect) {
  ASSERT_THROW(S21Matrix m(-1, 5), std::length_error);
  ASSERT_THROW(S21Matrix m(5, -1), std::length_error);
}

TEST(Constructors, Copy) {
  S21Matrix m1(2, 2);
  m1(0, 0) = 1;
  m1(0, 1) = 2;
  m1(1, 0) = 3;
  m1(1, 1) = 4;

  S21Matrix m2(m1);  // Вызов конструктора копирования

  ASSERT_EQ(m2.get_rows(), 2);
  ASSERT_EQ(m2.get_cols(), 2);
  ASSERT_DOUBLE_EQ(m2(1, 1), 4);
  ASSERT_TRUE(m1 == m2);

  // Убедимся, что это глубокая копия
  m2(0, 0) = 99;
  ASSERT_DOUBLE_EQ(m1(0, 0), 1);  // m1 не должна измениться
}

TEST(Constructors, Move) {
  S21Matrix m1(2, 2);
  m1(0, 0) = 1;
  m1(1, 1) = 4;

  S21Matrix m2(std::move(m1));  // Вызов конструктора перемещения

  ASSERT_EQ(m2.get_rows(), 2);
  ASSERT_EQ(m2.get_cols(), 2);
  ASSERT_DOUBLE_EQ(m2(1, 1), 4);

  // m1 должна стать "пустой"
  ASSERT_EQ(m1.get_rows(), 0);
  ASSERT_EQ(m1.get_cols(), 0);
}

// --- 2. Тесты операций сравнения ---

TEST(Equality, Equal) {
  S21Matrix m1(2, 2);
  m1(0, 0) = 1.0;
  m1(1, 1) = 1.0;
  S21Matrix m2(2, 2);
  m2(0, 0) = 1.0;
  m2(1, 1) = 1.0;

  ASSERT_TRUE(m1.EqMatrix(m2));
  ASSERT_TRUE(m1 == m2);
}

TEST(Equality, NotEqual) {
  S21Matrix m1(2, 2);
  S21Matrix m2(2, 2);
  m1(0, 0) = 1.0;
  m2(0, 0) = 2.0;

  ASSERT_FALSE(m1.EqMatrix(m2));
  ASSERT_FALSE(m1 == m2);
}

TEST(Equality, DifferentSize) {
  S21Matrix m1(2, 2);
  S21Matrix m2(3, 3);
  ASSERT_FALSE(m1.EqMatrix(m2));
}

// --- 3. Тесты арифметических операций ---

TEST(Arithmetic, Sum) {
  S21Matrix m1(2, 2);
  S21Matrix m2(2, 2);
  m1(0, 0) = 1;
  m1(0, 1) = 2;
  m1(1, 0) = 3;
  m1(1, 1) = 4;
  m2(0, 0) = 5;
  m2(0, 1) = 6;
  m2(1, 0) = 7;
  m2(1, 1) = 8;

  m1.SumMatrix(m2);

  ASSERT_DOUBLE_EQ(m1(0, 0), 6);
  ASSERT_DOUBLE_EQ(m1(0, 1), 8);
  ASSERT_DOUBLE_EQ(m1(1, 0), 10);
  ASSERT_DOUBLE_EQ(m1(1, 1), 12);

  // Проверка операторов + и +=
  S21Matrix m3(2, 2);
  m3(0, 0) = 1;
  S21Matrix m4(2, 2);
  m4(0, 0) = 2;
  S21Matrix result = m3 + m4;
  ASSERT_DOUBLE_EQ(result(0, 0), 3);
  m3 += m4;
  ASSERT_DOUBLE_EQ(m3(0, 0), 3);
}

TEST(Arithmetic, SumIncorrectSize) {
  S21Matrix m1(2, 2);
  S21Matrix m2(3, 3);
  ASSERT_THROW(m1.SumMatrix(m2), std::logic_error);
  ASSERT_THROW(m1 + m2, std::logic_error);
}

TEST(Arithmetic, Sub) {
  S21Matrix m1(2, 2);
  S21Matrix m2(2, 2);
  m1(0, 0) = 5;
  m1(1, 1) = 8;
  m2(0, 0) = 1;
  m2(1, 1) = 4;

  m1.SubMatrix(m2);

  ASSERT_DOUBLE_EQ(m1(0, 0), 4);
  ASSERT_DOUBLE_EQ(m1(1, 1), 4);

  // Проверка операторов - и -=
  S21Matrix m3(2, 2);
  m3(0, 0) = 5;
  S21Matrix m4(2, 2);
  m4(0, 0) = 2;
  S21Matrix result = m3 - m4;
  ASSERT_DOUBLE_EQ(result(0, 0), 3);
  m3 -= m4;
  ASSERT_DOUBLE_EQ(m3(0, 0), 3);
}

TEST(Arithmetic, SubIncorrectSize) {
  S21Matrix m1(2, 2);
  S21Matrix m2(3, 3);
  ASSERT_THROW(m1.SubMatrix(m2), std::logic_error);
  ASSERT_THROW(m1 - m2, std::logic_error);
}

TEST(Arithmetic, MulNumber) {
  S21Matrix m1(2, 2);
  m1(0, 0) = 1;
  m1(0, 1) = 2;
  m1(1, 0) = 3;
  m1(1, 1) = 4;

  m1.MulNumber(2.5);

  ASSERT_DOUBLE_EQ(m1(0, 0), 2.5);
  ASSERT_DOUBLE_EQ(m1(0, 1), 5.0);
  ASSERT_DOUBLE_EQ(m1(1, 0), 7.5);
  ASSERT_DOUBLE_EQ(m1(1, 1), 10.0);

  // Проверка операторов * и *=
  S21Matrix m2(2, 2);
  m2(0, 0) = 2;
  S21Matrix result1 = m2 * 3;
  S21Matrix result2 = 3 * m2;
  ASSERT_DOUBLE_EQ(result1(0, 0), 6);
  ASSERT_DOUBLE_EQ(result2(0, 0), 6);
  m2 *= 3;
  ASSERT_DOUBLE_EQ(m2(0, 0), 6);
}

TEST(Arithmetic, MulMatrix) {
  S21Matrix m1(2, 3);
  S21Matrix m2(3, 2);

  m1(0, 0) = 1;
  m1(0, 1) = 2;
  m1(0, 2) = 3;
  m1(1, 0) = 4;
  m1(1, 1) = 5;
  m1(1, 2) = 6;

  m2(0, 0) = 7;
  m2(0, 1) = 8;
  m2(1, 0) = 9;
  m2(1, 1) = 1;
  m2(2, 0) = 2;
  m2(2, 1) = 3;

  m1.MulMatrix(m2);

  ASSERT_EQ(m1.get_rows(), 2);
  ASSERT_EQ(m1.get_cols(), 2);
  ASSERT_DOUBLE_EQ(m1(0, 0), 31);
  ASSERT_DOUBLE_EQ(m1(0, 1), 19);
  ASSERT_DOUBLE_EQ(m1(1, 0), 85);
  ASSERT_DOUBLE_EQ(m1(1, 1), 55);
}

TEST(Arithmetic, MulMatrixIncorrectSize) {
  S21Matrix m1(2, 3);
  S21Matrix m2(4, 2);
  ASSERT_THROW(m1.MulMatrix(m2), std::logic_error);
  ASSERT_THROW(m1 * m2, std::logic_error);
}

// --- 4. Тесты более сложных матричных операций ---

TEST(MatrixOps, Transpose) {
  S21Matrix m(2, 3);
  m(0, 0) = 1;
  m(0, 1) = 2;
  m(0, 2) = 3;
  m(1, 0) = 4;
  m(1, 1) = 5;
  m(1, 2) = 6;

  S21Matrix transposed = m.Transpose();

  ASSERT_EQ(transposed.get_rows(), 3);
  ASSERT_EQ(transposed.get_cols(), 2);
  ASSERT_DOUBLE_EQ(transposed(0, 1), 4);
  ASSERT_DOUBLE_EQ(transposed(1, 0), 2);
  ASSERT_DOUBLE_EQ(transposed(2, 1), 6);
}

TEST(MatrixOps, Determinant) {
  S21Matrix m(3, 3);
  m(0, 0) = 2;
  m(0, 1) = 5;
  m(0, 2) = 7;
  m(1, 0) = 6;
  m(1, 1) = 3;
  m(1, 2) = 4;
  m(2, 0) = 5;
  m(2, 1) = -2;
  m(2, 2) = -3;

  ASSERT_NEAR(m.Determinant(), -1.0, 1e-7);

  S21Matrix m2(1, 1);
  m2(0, 0) = 10;
  ASSERT_DOUBLE_EQ(m2.Determinant(), 10.0);
}

TEST(MatrixOps, DeterminantZero) {
  S21Matrix m(2, 2);
  m(0, 0) = 1;
  m(0, 1) = 2;
  m(1, 0) = 2;
  m(1, 1) = 4;
  ASSERT_DOUBLE_EQ(m.Determinant(), 0.0);
}

TEST(MatrixOps, DeterminantIncorrectSize) {
  S21Matrix m(2, 3);
  ASSERT_THROW(m.Determinant(), std::logic_error);
}

TEST(MatrixOps, CalcComplements) {
  S21Matrix m(3, 3);
  m(0, 0) = 1;
  m(0, 1) = 2;
  m(0, 2) = 3;
  m(1, 0) = 0;
  m(1, 1) = 4;
  m(1, 2) = 2;
  m(2, 0) = 5;
  m(2, 1) = 2;
  m(2, 2) = 1;

  S21Matrix complements = m.CalcComplements();
  S21Matrix expected(3, 3);
  expected(0, 0) = 0;
  expected(0, 1) = 10;
  expected(0, 2) = -20;
  expected(1, 0) = 4;
  expected(1, 1) = -14;
  expected(1, 2) = 8;
  expected(2, 0) = -8;
  expected(2, 1) = -2;
  expected(2, 2) = 4;

  ASSERT_TRUE(complements == expected);
}

TEST(MatrixOps, CalcComplementsIncorrectSize) {
  S21Matrix m(2, 3);
  ASSERT_THROW(m.CalcComplements(), std::logic_error);
}

TEST(MatrixOps, InverseMatrix) {
  S21Matrix m(3, 3);
  m(0, 0) = 2;
  m(0, 1) = 5;
  m(0, 2) = 7;
  m(1, 0) = 6;
  m(1, 1) = 3;
  m(1, 2) = 4;
  m(2, 0) = 5;
  m(2, 1) = -2;
  m(2, 2) = -3;

  S21Matrix inverse = m.InverseMatrix();
  S21Matrix expected(3, 3);
  expected(0, 0) = 1;
  expected(0, 1) = -1;
  expected(0, 2) = 1;
  expected(1, 0) = -38;
  expected(1, 1) = 41;
  expected(1, 2) = -34;
  expected(2, 0) = 27;
  expected(2, 1) = -29;
  expected(2, 2) = 24;

  ASSERT_TRUE(inverse == expected);

  // Проверка, что M * M_inv = E (единичная матрица)
  S21Matrix identity_check = m * inverse;
  S21Matrix identity(3, 3);
  identity(0, 0) = 1;
  identity(1, 1) = 1;
  identity(2, 2) = 1;
  ASSERT_TRUE(identity_check == identity);
}

TEST(MatrixOps, InverseMatrixIncorrect) {
  // Не-квадратная матрица
  S21Matrix m1(2, 3);
  ASSERT_THROW(m1.InverseMatrix(), std::logic_error);

  // Матрица с определителем = 0
  S21Matrix m2(2, 2);
  m2(0, 0) = 1;
  m2(0, 1) = 1;
  m2(1, 0) = 1;
  m2(1, 1) = 1;
  ASSERT_THROW(m2.InverseMatrix(), std::logic_error);
}

// --- 5. Тесты сеттеров и оператора () ---

TEST(AccessorsMutators, SetRows) {
  S21Matrix m(2, 2);
  m(0, 0) = 1;
  m(1, 1) = 4;

  m.set_rows(3);
  ASSERT_EQ(m.get_rows(), 3);
  ASSERT_EQ(m.get_cols(), 2);
  ASSERT_DOUBLE_EQ(m(0, 0), 1);
  ASSERT_DOUBLE_EQ(m(1, 1), 4);
  ASSERT_DOUBLE_EQ(m(2, 0), 0);  // Новая строка должна быть обнулена

  m.set_rows(1);
  ASSERT_EQ(m.get_rows(), 1);
  ASSERT_EQ(m.get_cols(), 2);
  ASSERT_DOUBLE_EQ(m(0, 0), 1);
}

TEST(AccessorsMutators, SetCols) {
  S21Matrix m(2, 2);
  m(0, 0) = 1;
  m(1, 1) = 4;

  m.set_cols(3);
  ASSERT_EQ(m.get_rows(), 2);
  ASSERT_EQ(m.get_cols(), 3);
  ASSERT_DOUBLE_EQ(m(0, 0), 1);
  ASSERT_DOUBLE_EQ(m(1, 1), 4);
  ASSERT_DOUBLE_EQ(m(0, 2), 0);  // Новый столбец должен быть обнулен

  m.set_cols(1);
  ASSERT_EQ(m.get_rows(), 2);
  ASSERT_EQ(m.get_cols(), 1);
  ASSERT_DOUBLE_EQ(m(0, 0), 1);
}

TEST(AccessorsMutators, OperatorBrackets) {
  S21Matrix m(2, 2);
  m(0, 1) = 5.5;
  ASSERT_DOUBLE_EQ(m(0, 1), 5.5);
  ASSERT_THROW(m(2, 0), std::out_of_range);
  ASSERT_THROW(m(0, -1), std::out_of_range);
}

int main(int argc, char **argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}