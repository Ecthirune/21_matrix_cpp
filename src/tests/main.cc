#include <cmath>
#include <exception>

#include "tests.h"

TEST(S21Matrix, Default_Constructor) {
  S21Matrix matrix_a;
  ASSERT_TRUE(matrix_a.GetRows() == 3);
  ASSERT_TRUE(matrix_a.GetCols() == 3);
}

TEST(S21Matrix, Arguments_Constructor) {
  S21Matrix matrix_a(4, 4);
  ASSERT_TRUE(matrix_a.GetRows() == 4);
  ASSERT_TRUE(matrix_a.GetCols() == 4);
}

TEST(S21Matrix, Resize_test) {
  S21Matrix matrix_a(2, 2);
  matrix_a[0][0] = 1;
  matrix_a[0][1] = 2;
  matrix_a[1][0] = 3;
  matrix_a[1][1] = 4;
  matrix_a.SetCols(3);
  matrix_a.SetRows(3);
  ASSERT_EQ(matrix_a[0][0], 1);
  ASSERT_EQ(matrix_a[0][1], 2);
  ASSERT_EQ(matrix_a[1][0], 3);
  ASSERT_EQ(matrix_a[1][1], 4);
  ASSERT_EQ(matrix_a[2][2], 0);
  matrix_a.SetRows(1);
  matrix_a.SetCols(1);
  ASSERT_EQ(matrix_a[0][0], 1);
}

TEST(S21Matrix, Exception_Constructor1) {
  EXPECT_THROW(S21Matrix(-2, 5), std::invalid_argument);
}
TEST(S21Matrix, Exception_Constructor2) {
  EXPECT_THROW(S21Matrix(5, -2), std::invalid_argument);
}

TEST(S21Matrix, Exception_Constructor3) {
  EXPECT_THROW(S21Matrix(46341, 2), std::invalid_argument);
}

TEST(S21Matrix, Exception_Constructor4) {
  EXPECT_THROW(S21Matrix(2, 46341), std::invalid_argument);
}

TEST(S21Matrix, Mutator_exception) {
  S21Matrix matrix_a(4, 4);
  EXPECT_THROW(matrix_a.SetRows(-2), std::invalid_argument);
  EXPECT_THROW(matrix_a.SetCols(-2), std::invalid_argument);
  EXPECT_THROW(matrix_a.SetRows(46341), std::invalid_argument);
  EXPECT_THROW(matrix_a.SetCols(46341), std::invalid_argument);
}

TEST(S21Matrix, Copy_Constructor) {
  S21Matrix matrix_a(4, 4);
  S21Matrix matrix_b(matrix_a);
  ASSERT_TRUE(matrix_b.GetRows() == 4);
  ASSERT_TRUE(matrix_b.GetCols() == 4);
}

TEST(S21Matrix, Move_constructor) {
  S21Matrix matrix_a(4, 4);
  S21Matrix matrix_b(std::move(matrix_a));

  ASSERT_TRUE(matrix_b.GetRows() == 4);

  ASSERT_TRUE(matrix_b.GetCols() == 4);

  ASSERT_TRUE(matrix_a.GetRows() == 0);
  ASSERT_TRUE(matrix_a.GetCols() == 0);
}

TEST(S21Matrix, Equal_test1) {
  S21Matrix matrix_a(4, 4);
  S21Matrix matrix_b(4, 4);

  for (int i = 0; i < 4; i++)
    for (int j = 0; j < 4; j++) {
      matrix_a[i][j] = i + j;
      matrix_b[i][j] = i + j;
    }
  ASSERT_TRUE(matrix_a.EqualMatrix(matrix_b));
}

TEST(S21Matrix, Equal_test2) {
  S21Matrix matrix_a(4, 4);
  S21Matrix matrix_b(4, 4);
  for (int i = 0; i < 4; i++)
    for (int j = 0; j < 4; j++) {
      matrix_a[i][j] = i + j;
      matrix_b[i][j] = i + j;
    }
  matrix_a[0][0] = -15;
  ASSERT_FALSE(matrix_a.EqualMatrix(matrix_b));
}

TEST(S21Matrix, Index_out_of_range) {
  S21Matrix matrix_a(4, 4);
  EXPECT_THROW(matrix_a[5], std::out_of_range);
  EXPECT_THROW(matrix_a[-5], std::out_of_range);
  EXPECT_NO_THROW(matrix_a[0]);
}

TEST(S21Matrix, Brackets_test) {
  S21Matrix matrix_a(4, 4);
  matrix_a(0, 0) = 1;
  ASSERT_TRUE(matrix_a(0, 0) == 1);
}

TEST(S21Matrix, Brackets_test_out_of_range) {
  S21Matrix matrix_a(4, 4);
  matrix_a(0, 0) = 1;
  EXPECT_THROW(matrix_a(-5, -5), std::out_of_range);
  EXPECT_THROW(matrix_a(5, 5), std::out_of_range);
}

TEST(S21Matrix, Size_comparison) {
  S21Matrix matrix_a(4, 4);
  S21Matrix matrix_b(4, 4);
  ASSERT_TRUE(matrix_a.SizeComparison(matrix_b));
  S21Matrix matrix_c(5, 5);
  ASSERT_FALSE(matrix_a.SizeComparison(matrix_c));
}

TEST(S21Matrix, Sum_matrix) {
  S21Matrix matrix_a(4, 4);
  S21Matrix matrix_b(4, 4);
  S21Matrix matrix_c(4, 4);
  S21Matrix matrix_d(4, 4);
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      matrix_a[i][j] = i + j;
      matrix_b[i][j] = i + j;
      matrix_c[i][j] = i + j + i + j;
    }
  }
  matrix_a.SumMatrix(matrix_b);

  ASSERT_TRUE(matrix_a.EqualMatrix(matrix_c));
}

TEST(S21Matrix, Sum_matrix_invalid_range) {
  S21Matrix matrix_a(4, 4);
  S21Matrix matrix_b(5, 5);
  EXPECT_THROW(matrix_a.SumMatrix(matrix_b), std::invalid_argument);
}

TEST(S21Matrix, Sub_matrix) {
  S21Matrix matrix_a(4, 4);
  S21Matrix matrix_b(4, 4);
  S21Matrix matrix_c(4, 4);
  S21Matrix matrix_d(4, 4);
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      matrix_a[i][j] = i + j;
      matrix_b[i][j] = i + j;
      matrix_c[i][j] = 0;
    }
  }
  matrix_a.SubMatrix(matrix_b);

  ASSERT_TRUE(matrix_a.EqualMatrix(matrix_c));
}

TEST(S21Matrix, Sub_matrix_invalid_range) {
  S21Matrix matrix_a(4, 4);
  S21Matrix matrix_b(5, 5);
  EXPECT_THROW(matrix_a.SubMatrix(matrix_b), std::invalid_argument);
}

TEST(S21Matrix, Mul_number_test) {
  S21Matrix matrix_a(4, 4);
  S21Matrix matrix_b(4, 4);
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      matrix_a[i][j] = 1;
      matrix_b[i][j] = 2;
    }
  }
  S21Matrix matrix_c = matrix_a * 2;
  ASSERT_TRUE(matrix_c.EqualMatrix(matrix_b));
  matrix_a.MulNumber(2);
  ASSERT_TRUE(matrix_a.EqualMatrix(matrix_b));
}

TEST(S21Matrix, Mul_matrix) {
  S21Matrix matrix_a(3, 3);
  S21Matrix matrix_b(3, 3);
  S21Matrix matrix_c(3, 3);
  matrix_a[0][0] = 1;
  matrix_a[0][1] = 2;
  matrix_a[0][2] = 3;
  matrix_a[1][0] = 4;
  matrix_a[1][1] = 5;
  matrix_a[1][2] = 6;
  matrix_a[2][0] = 1;
  matrix_a[2][1] = 2;
  matrix_a[2][2] = 3;
  matrix_b[0][0] = 3;
  matrix_b[0][1] = 2;
  matrix_b[0][2] = 1;
  matrix_b[1][0] = 1;
  matrix_b[1][1] = 2;
  matrix_b[1][2] = 3;
  matrix_b[2][0] = 3;
  matrix_b[2][1] = 2;
  matrix_b[2][2] = 1;

  matrix_c[0][0] = 14;
  matrix_c[0][1] = 12;
  matrix_c[0][2] = 10;
  matrix_c[1][0] = 35;
  matrix_c[1][1] = 30;
  matrix_c[1][2] = 25;
  matrix_c[2][0] = 14;
  matrix_c[2][1] = 12;
  matrix_c[2][2] = 10;
  matrix_a.MulMatrix(matrix_b);

  ASSERT_TRUE(matrix_c.EqualMatrix(matrix_a));
}

TEST(S21Matrix, Mul_matrix_invalid_size) {
  S21Matrix matrix_a(4, 4);
  S21Matrix matrix_b(4, 5);

  EXPECT_THROW(matrix_a.MulMatrix(matrix_b), std::invalid_argument);
}

TEST(S21Matrix, Transpose_matrix) {
  S21Matrix matrix_a(4, 4);
  S21Matrix matrix_b(4, 4);
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      matrix_a[i][j] = i + j;
      matrix_b[j][i] = i + j;
    }
  }
  S21Matrix matrix_c = matrix_a.Transpose();
  ASSERT_TRUE(matrix_c.EqualMatrix(matrix_b));
}
TEST(S21Matrix, Transpose_matrix2) {
  S21Matrix matrix_a(2, 4);
  S21Matrix matrix_b(4, 2);
  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 4; j++) {
      matrix_a[i][j] = i + j;
    }
  }
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 2; j++) {
      matrix_b[i][j] = j + i;
    }
  }
  S21Matrix matrix_c = matrix_a.Transpose();
  ASSERT_TRUE(matrix_c.EqualMatrix(matrix_b));
}

TEST(S21Matrix, Self_Assigment) {
  S21Matrix matrix_a(2, 2);
  matrix_a[0][0] = 1;
  matrix_a[0][1] = 2;
  matrix_a[1][0] = 3;
  matrix_a[1][1] = 4;
  matrix_a = matrix_a;
  ASSERT_TRUE(matrix_a.EqualMatrix(matrix_a));
}

TEST(S21Matrix, Assignment_Different_Sizes) {
  S21Matrix matrix_a(2, 2);
  matrix_a(0, 0) = 1;
  matrix_a(0, 1) = 2;
  matrix_a(1, 0) = 3;
  matrix_a(1, 1) = 4;

  S21Matrix matrix_b;
  matrix_b = matrix_a;

  EXPECT_EQ(matrix_b.GetRows(), 2);
  EXPECT_EQ(matrix_b.GetCols(), 2);
  EXPECT_EQ(matrix_b(0, 0), 1);
  EXPECT_EQ(matrix_b(1, 1), 4);
}

TEST(S21MatrixTest, AssignmentMemoryException) {
  S21Matrix matrix_a(3, 3);
  S21Matrix matrix_b(2, 2);
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      matrix_a[i][j] = i + j;
    }
  }

  EXPECT_NO_THROW(matrix_b = matrix_a);

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      EXPECT_EQ(matrix_b[i][j], matrix_a[i][j]);
    }
  }
}

TEST(S21Matrix, SetRows) {
  S21Matrix matrix_a(2, 2);
  EXPECT_NO_THROW(matrix_a.SetRows(3));
  EXPECT_NO_THROW(matrix_a.SetCols(4));
}

TEST(S21Matrix, Equal_overloaded) {
  S21Matrix matrix_a(2, 2);
  S21Matrix matrix_b(2, 2);
  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      matrix_a[i][j] = i + j;
      matrix_b[i][j] = i + j;
    }
  }
  ASSERT_TRUE(matrix_a == matrix_b);
}

TEST(S21Matrix, Equal_overloaded2) {
  S21Matrix matrix_a(2, 2);
  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      matrix_a[i][j] = i + j;
    }
  }
  ASSERT_TRUE(matrix_a == matrix_a);
}

TEST(S21Matrix, SelfSum_overloaded) {
  S21Matrix matrix_a(2, 2);
  S21Matrix matrix_b(2, 2);
  S21Matrix matrix_c(2, 2);
  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      matrix_a[i][j] = i + j;
      matrix_b[i][j] = i + j;
      matrix_c[i][j] = i + j;
    }
  }
  matrix_a += matrix_a;
  matrix_c.SumMatrix(matrix_b);
  ASSERT_TRUE(matrix_a.EqualMatrix(matrix_c));
}

TEST(S21Matrix, SelfSub_overloaded) {
  S21Matrix matrix_a(2, 2);
  S21Matrix matrix_b(2, 2);
  S21Matrix matrix_c(2, 2);
  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      matrix_a[i][j] = i + j;
      matrix_b[i][j] = i + j;
      matrix_c[i][j] = i + j;
    }
  }
  matrix_a -= matrix_a;
  matrix_c.SubMatrix(matrix_b);
  ASSERT_TRUE(matrix_a.EqualMatrix(matrix_c));
}

TEST(S21Matrix, SelfSub_overloaded_throw) {
  S21Matrix matrix_a(2, 2);
  S21Matrix matrix_b(3, 3);
  S21Matrix matrix_c(2, 2);
  S21Matrix matrix_d(3, 3);
  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      matrix_a[i][j] = i + j;
      matrix_c[i][j] = i + j;
    }
  }
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      matrix_b[i][j] = i + j;
      matrix_d[i][j] = i + j;
    }
  }

  EXPECT_THROW(matrix_b.SubMatrix(matrix_a), std::invalid_argument);
  ASSERT_TRUE(matrix_b.EqualMatrix(matrix_d));
  ASSERT_TRUE(matrix_a.EqualMatrix(matrix_c));
}

TEST(S21Matrix, Overloaded_mult_self) {
  S21Matrix matrix_a(2, 2);
  EXPECT_NO_THROW(matrix_a *= matrix_a);
}

TEST(S21Matrix, Overloaded_mult) {
  S21Matrix matrix_a(2, 2);
  S21Matrix matrix_b(2, 2);
  S21Matrix matrix_c(2, 2);
  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      matrix_a[i][j] = i + j;
      matrix_b[i][j] = i + j;
      matrix_c[i][j] = i + j;
    }
  }
  EXPECT_NO_THROW(matrix_a *= matrix_b);
  matrix_c.MulMatrix(matrix_b);
  ASSERT_TRUE(matrix_a.EqualMatrix(matrix_c));
}

TEST(S21Matrix, Overloaded_mult_exception) {
  S21Matrix matrix_a(2, 2);
  S21Matrix matrix_b(3, 3);
  EXPECT_THROW(matrix_a *= matrix_b, std::invalid_argument);
}

TEST(S21Matrix, Overloaded_mult_number) {
  S21Matrix matrix_a(2, 2);
  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      matrix_a[i][j] = i + j;
    }
  }

  matrix_a *= 2;
  S21Matrix result(2, 2);
  result(0, 0) = 0;
  result(0, 1) = 2;
  result(1, 0) = 2;
  result(1, 1) = 4;
  ASSERT_TRUE(matrix_a.EqualMatrix(result));
}

TEST(S21Matrix, Overloaded_mult_number2) {
  S21Matrix matrix_a(3, 2);
  matrix_a[0][0] = 0;
  matrix_a[0][1] = 1;
  matrix_a[1][0] = 5;
  matrix_a[1][1] = 1;
  matrix_a[2][0] = 2;
  matrix_a[2][1] = 4;

  matrix_a *= 2;
  S21Matrix result(3, 2);
  result(0, 0) = 0;
  result(0, 1) = 2;
  result(1, 0) = 10;
  result(1, 1) = 2;
  result(2, 0) = 4;
  result(2, 1) = 8;
  ASSERT_TRUE(matrix_a.EqualMatrix(result));
}

TEST(S21Matrix, Mult_with_result) {
  S21Matrix matrix_a(2, 2);
  S21Matrix matrix_b(2, 2);
  S21Matrix matrix_c(2, 2);
  S21Matrix result(2, 2);

  matrix_a(0, 0) = 1;
  matrix_a(0, 1) = 2;
  matrix_a(1, 0) = 4;
  matrix_a(1, 1) = 5;

  matrix_b(0, 0) = 3;
  matrix_b(0, 1) = 0;
  matrix_b(1, 0) = 1;
  matrix_b(1, 1) = 0;
  matrix_c = (matrix_a * matrix_b);

  result(0, 0) = 5;
  result(0, 1) = 0;
  result(1, 0) = 17;
  result(1, 1) = 0;
  ASSERT_TRUE(matrix_c.EqualMatrix(result));
}

TEST(S21Matrix, Overloaded_mult_exception2) {
  S21Matrix matrix_a(2, 2);
  S21Matrix matrix_b(3, 3);
  EXPECT_THROW(matrix_a * matrix_b, std::invalid_argument);
}

TEST(S21Matrix, Overloaded_substraction) {
  S21Matrix matrix_a(2, 2);
  S21Matrix matrix_b(2, 2);
  S21Matrix matrix_c(2, 2);
  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      matrix_a[i][j] = i + j;
      matrix_b[i][j] = i + j;
      matrix_c[i][j] = 0;
    }
  }
  EXPECT_NO_THROW(matrix_a = matrix_a - matrix_b);
  ASSERT_TRUE(matrix_a.EqualMatrix(matrix_c));
}

TEST(S21Matrix, Overloaded_substraction_exception) {
  S21Matrix matrix_a(3, 2);
  S21Matrix matrix_b(2, 2);
  EXPECT_THROW(matrix_a = matrix_a - matrix_b, std::invalid_argument);
}

TEST(S21Matrix, Overloaded_substraction_exception2) {
  S21Matrix matrix_a(2, 3);
  S21Matrix matrix_b(2, 2);
  EXPECT_THROW(matrix_a = matrix_a - matrix_b, std::invalid_argument);
}

TEST(S21Matrix, Overloaded_summation) {
  S21Matrix matrix_a(2, 2);
  S21Matrix matrix_b(2, 2);
  S21Matrix matrix_c(2, 2);
  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      matrix_a[i][j] = i + j;
      matrix_b[i][j] = i + j;
      matrix_c[i][j] = i + j + i + j;
    }
  }
  EXPECT_NO_THROW(matrix_a = matrix_a + matrix_b);
  ASSERT_TRUE(matrix_a.EqualMatrix(matrix_c));
}

TEST(S21Matrix, Overloaded_summation_exception) {
  S21Matrix matrix_a(3, 2);
  S21Matrix matrix_b(2, 2);
  EXPECT_THROW(matrix_a = matrix_a + matrix_b, std::invalid_argument);
}

TEST(S21Matrix, Overloaded_summation_exception2) {
  S21Matrix matrix_a(2, 3);
  S21Matrix matrix_b(2, 2);
  EXPECT_THROW(matrix_a = matrix_a + matrix_b, std::invalid_argument);
}

TEST(S21Matrix, CalcComplements) {
  S21Matrix A, result, expected(3, 3);
  A[0][0] = 1;
  A[0][1] = 2;
  A[0][2] = 3;
  A[1][0] = 0;
  A[1][1] = 4;
  A[1][2] = 2;
  A[2][0] = 5;
  A[2][1] = 2;
  A[2][2] = 1;

  expected[0][0] = 0;
  expected[0][1] = 10;
  expected[0][2] = -20;
  expected[1][0] = 4;
  expected[1][1] = -14;
  expected[1][2] = 8;
  expected[2][0] = -8;
  expected[2][1] = -2;
  expected[2][2] = 4;

  result = A.CalcComplements();

  EXPECT_TRUE(result.EqualMatrix(expected));
}

TEST(S21Matrix, InverseMatrix) {
  S21Matrix A(1, 1), result(1, 1), expected(1, 1);
  A[0][0] = 1;
  result = A.InverseMatrix();
  expected[0][0] = 1;
  EXPECT_TRUE(result.EqualMatrix(expected));
}

TEST(S21Matrix, InverseMatrix2) {
  S21Matrix A(2, 2), result(2, 2);
  A[0][0] = 0;
  A[0][1] = 0;
  A[1][0] = 0;
  A[1][1] = 0;
  EXPECT_THROW(result = A.InverseMatrix(), std::invalid_argument);
}

TEST(S21Matrix, InverseMatrix3) {
  S21Matrix A, result, expected(3, 3);
  A[0][0] = 2;
  A[0][1] = 5;
  A[0][2] = 7;
  A[1][0] = 6;
  A[1][1] = 3;
  A[1][2] = 4;
  A[2][0] = 5;
  A[2][1] = -2;
  A[2][2] = -3;

  expected[0][0] = 1;
  expected[0][1] = -1;
  expected[0][2] = 1;
  expected[1][0] = -38;
  expected[1][1] = 41;
  expected[1][2] = -34;
  expected[2][0] = 27;
  expected[2][1] = -29;
  expected[2][2] = 24;

  result = A.InverseMatrix();

  EXPECT_TRUE(result.EqualMatrix(expected));
}

TEST(S21Matrix, InverseMatrix4) {
  S21Matrix A(2, 1), result(1, 1), expected(1, 1);
  A[0][0] = 1;
  EXPECT_THROW(result = A.InverseMatrix(), std::invalid_argument);
}
void fillMatrix(double* seq, S21Matrix& other) {
  int n = 0;
  for (int i = 0; i < other.GetRows(); i++) {
    for (int j = 0; j < other.GetCols(); j++) {
      other(i, j) = seq[n++];
    }
  }
}

int main(int argc, char** argv) {
  testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}