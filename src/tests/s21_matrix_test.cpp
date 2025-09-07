#include <gtest/gtest.h>

#include "../s21_matrix_oop.h"

TEST(MatrixTest, DefaultConstructor) {
  S21Matrix mat;
  EXPECT_EQ(mat.GetRows(), 0);
  EXPECT_EQ(mat.GetCols(), 0);
}

TEST(MatrixTest, ParameterizedConstructor) {
  S21Matrix mat(3, 4);
  EXPECT_EQ(mat.GetRows(), 3);
  EXPECT_EQ(mat.GetCols(), 4);

  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 4; j++) {
      EXPECT_DOUBLE_EQ(mat[i][j], 0.0);
    }
  }
}

TEST(MatrixTest, CopiedConstructor) {
  double n = 0.0;
  S21Matrix mat(2, 2);

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      mat[i][j] = n++;
    }
  }

  S21Matrix mat2(mat);

  EXPECT_EQ(mat.GetRows(), mat2.GetRows());
  EXPECT_EQ(mat.GetCols(), mat2.GetCols());

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      EXPECT_DOUBLE_EQ(mat[i][j], mat2[i][j]);
    }
  }
}

TEST(MatrixTest, MovedConstructor) {
  double n = 0.0;
  S21Matrix mat(2, 2);

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      mat[i][j] = n++;
    }
  }

  S21Matrix mat2(mat);
  S21Matrix mat3 = std::move(mat);

  EXPECT_EQ(mat.GetRows(), 0);
  EXPECT_EQ(mat.GetCols(), 0);

  EXPECT_EQ(mat2.GetRows(), mat3.GetRows());
  EXPECT_EQ(mat2.GetCols(), mat3.GetCols());

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      EXPECT_DOUBLE_EQ(mat2[i][j], mat3[i][j]);
    }
  }
}

TEST(MatrixTest, EqMatrix) {
  double n = 0.0;
  S21Matrix mat(2, 2);

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      mat[i][j] = n++;
    }
  }

  S21Matrix mat2(mat);

  EXPECT_TRUE(mat.EqMatrix(mat2));

  mat2[0][0] = 10;

  EXPECT_FALSE(mat.EqMatrix(mat2));

  mat2.SetRows(3);

  EXPECT_FALSE(mat.EqMatrix(mat2));
}

TEST(MatrixTest, EqMatrix2) {
  double n = 0.0;
  S21Matrix mat(2, 2);

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      mat[i][j] = n++;
    }
  }

  S21Matrix mat2(mat);

  EXPECT_TRUE(mat == mat2);

  mat2[0][0] = 10;

  EXPECT_FALSE(mat == mat2);

  mat2.SetRows(3);

  EXPECT_FALSE(mat == mat2);
}

TEST(MatrixTest, SumMatrix) {
  double n = 0.0;
  S21Matrix mat(2, 2);

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      mat[i][j] = n++;
    }
  }

  S21Matrix mat2(mat);

  mat.SumMatrix(mat2);
  n = 0.0;

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      EXPECT_DOUBLE_EQ(mat[i][j], 2 * n);
      n++;
    }
  }

  mat2.SetRows(3);

  EXPECT_THROW(mat.SumMatrix(mat2), std::out_of_range);
}

TEST(MatrixTest, SumMatrix2) {
  double n = 0.0;
  S21Matrix mat1(2, 2);

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      mat1[i][j] = n++;
    }
  }

  S21Matrix mat2(mat1);
  S21Matrix res = mat1 + mat2;
  n = 0.0;

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      EXPECT_DOUBLE_EQ(res[i][j], 2 * n);
      n++;
    }
  }

  mat2.SetCols(3);

  EXPECT_THROW(mat1 + mat2, std::out_of_range);
}

TEST(MatrixTest, SumMatrix3) {
  double n = 0.0;
  S21Matrix mat(2, 2);

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      mat[i][j] = n++;
    }
  }

  S21Matrix mat2(mat);

  mat += mat2;
  n = 0.0;

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      EXPECT_DOUBLE_EQ(mat[i][j], 2 * n);
      n++;
    }
  }
}

TEST(MatrixTest, SubMatrix) {
  double n = 0.0;
  S21Matrix mat(2, 2);

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      mat[i][j] = n++;
    }
  }

  S21Matrix mat2(mat);

  mat.SubMatrix(mat2);

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      EXPECT_DOUBLE_EQ(mat[i][j], 0);
      n++;
    }
  }

  mat2.SetRows(3);

  EXPECT_THROW(mat.SubMatrix(mat2), std::out_of_range);
}

TEST(MatrixTest, SubMatrix2) {
  double n = 0.0;
  S21Matrix mat1(2, 2);

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      mat1[i][j] = n++;
    }
  }

  S21Matrix mat2(mat1);
  S21Matrix res = mat1 - mat2;

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      EXPECT_DOUBLE_EQ(res[i][j], 0);
      n++;
    }
  }

  mat2.SetCols(3);

  EXPECT_THROW(mat1 - mat2, std::out_of_range);
}

TEST(MatrixTest, SubMatrix3) {
  double n = 0.0;
  S21Matrix mat(2, 2);

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      mat[i][j] = n++;
    }
  }

  S21Matrix mat2(mat);

  mat -= mat2;

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      EXPECT_DOUBLE_EQ(mat[i][j], 0);
      n++;
    }
  }
}

TEST(MatrixTest, MulNumber) {
  double n = 0.0;
  S21Matrix mat(2, 2);

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      mat[i][j] = n++;
    }
  }

  n = 0.0;

  mat.MulNumber(3);

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      EXPECT_DOUBLE_EQ(mat[i][j], n * 3);
      n++;
    }
  }
}

TEST(MatrixTest, MulNumber2) {
  double n = 0.0;
  S21Matrix mat(2, 2);

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      mat[i][j] = n++;
    }
  }

  n = 0.0;

  S21Matrix res = mat * 3;

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      EXPECT_DOUBLE_EQ(res[i][j], n * 3);
      n++;
    }
  }
}

TEST(MatrixTest, MulNumber3) {
  double n = 0.0;
  S21Matrix mat(2, 2);

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      mat[i][j] = n++;
    }
  }

  n = 0.0;

  mat *= 3;

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      EXPECT_DOUBLE_EQ(mat[i][j], n * 3);
      n++;
    }
  }
}

TEST(MatrixTest, MulMatrix) {
  S21Matrix mat1(2, 2);
  double n = 1.0;

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      mat1[i][j] = n++;
    }
  }

  S21Matrix mat2(2, 2);
  n = 1.0;

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      mat2[i][j] = n++;
    }
  }

  mat1.MulMatrix(mat2);

  EXPECT_DOUBLE_EQ(mat1[0][0], 7);
  EXPECT_DOUBLE_EQ(mat1[0][1], 10);
  EXPECT_DOUBLE_EQ(mat1[1][0], 15);
  EXPECT_DOUBLE_EQ(mat1[1][1], 22);

  S21Matrix mat3(3, 3);

  EXPECT_THROW(mat1.MulMatrix(mat3), std::invalid_argument);
}

TEST(MatrixTest, MulMatrix2) {
  S21Matrix mat1(2, 2);
  double n = 1.0;

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      mat1[i][j] = n++;
    }
  }

  S21Matrix mat2(2, 2);
  n = 1.0;

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      mat2[i][j] = n++;
    }
  }

  S21Matrix res = mat1 * mat2;

  EXPECT_DOUBLE_EQ(res[0][0], 7);
  EXPECT_DOUBLE_EQ(res[0][1], 10);
  EXPECT_DOUBLE_EQ(res[1][0], 15);
  EXPECT_DOUBLE_EQ(res[1][1], 22);

  S21Matrix mat3(3, 3);

  EXPECT_THROW(mat1 * mat3, std::invalid_argument);
}

TEST(MatrixTest, MulMatrix3) {
  S21Matrix mat1(2, 2);
  double n = 1.0;

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      mat1[i][j] = n++;
    }
  }

  S21Matrix mat2(2, 2);
  n = 1.0;

  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      mat2[i][j] = n++;
    }
  }

  mat1 *= mat2;

  EXPECT_DOUBLE_EQ(mat1[0][0], 7);
  EXPECT_DOUBLE_EQ(mat1[0][1], 10);
  EXPECT_DOUBLE_EQ(mat1[1][0], 15);
  EXPECT_DOUBLE_EQ(mat1[1][1], 22);
}

TEST(MatrixTest, Transpose) {
  S21Matrix mat1(3, 2);

  mat1[0][0] = 1;
  mat1[0][1] = 4;
  mat1[1][0] = 2;
  mat1[1][1] = 5;
  mat1[2][0] = 3;
  mat1[2][1] = 6;

  S21Matrix mat2 = mat1.Transpose();

  EXPECT_DOUBLE_EQ(mat2[0][0], 1);
  EXPECT_DOUBLE_EQ(mat2[0][1], 2);
  EXPECT_DOUBLE_EQ(mat2[0][2], 3);
  EXPECT_DOUBLE_EQ(mat2[1][0], 4);
  EXPECT_DOUBLE_EQ(mat2[1][1], 5);
  EXPECT_DOUBLE_EQ(mat2[1][2], 6);
}

TEST(MatrixTest, Determinant) {
  S21Matrix mat1(3, 3);

  mat1[0][0] = 1;
  mat1[0][1] = 2;
  mat1[0][2] = 3;
  mat1[1][0] = 4;
  mat1[1][1] = 5;
  mat1[1][2] = 6;
  mat1[2][0] = 7;
  mat1[2][1] = 8;
  mat1[2][2] = 9;

  double res = mat1.Determinant();

  EXPECT_DOUBLE_EQ(res, 0);

  S21Matrix mat2(2, 3);
  EXPECT_THROW(mat2.Determinant(), std::invalid_argument);
}

TEST(MatrixTest, CalcComplements) {
  S21Matrix mat1(3, 3);

  mat1[0][0] = 1;
  mat1[0][1] = 2;
  mat1[0][2] = 3;
  mat1[1][0] = 0;
  mat1[1][1] = 4;
  mat1[1][2] = 2;
  mat1[2][0] = 5;
  mat1[2][1] = 2;
  mat1[2][2] = 1;

  S21Matrix res = mat1.CalcComplements();

  EXPECT_DOUBLE_EQ(res[0][0], 0);
  EXPECT_DOUBLE_EQ(res[0][1], 10);
  EXPECT_DOUBLE_EQ(res[0][2], -20);
  EXPECT_DOUBLE_EQ(res[1][0], 4);
  EXPECT_DOUBLE_EQ(res[1][1], -14);
  EXPECT_DOUBLE_EQ(res[1][2], 8);
  EXPECT_DOUBLE_EQ(res[2][0], -8);
  EXPECT_DOUBLE_EQ(res[2][1], -2);
  EXPECT_DOUBLE_EQ(res[2][2], 4);

  S21Matrix mat2(2, 3);
  EXPECT_THROW(mat2.CalcComplements(), std::invalid_argument);
}

TEST(MatrixTest, InverseMatrix) {
  S21Matrix mat1(3, 3);

  mat1[0][0] = 2;
  mat1[0][1] = 5;
  mat1[0][2] = 7;
  mat1[1][0] = 6;
  mat1[1][1] = 3;
  mat1[1][2] = 4;
  mat1[2][0] = 5;
  mat1[2][1] = -2;
  mat1[2][2] = -3;

  S21Matrix res = mat1.InverseMatrix();

  EXPECT_DOUBLE_EQ(res[0][0], 1);
  EXPECT_DOUBLE_EQ(res[0][1], -1);
  EXPECT_DOUBLE_EQ(res[0][2], 1);
  EXPECT_DOUBLE_EQ(res[1][0], -38);
  EXPECT_DOUBLE_EQ(res[1][1], 41);
  EXPECT_DOUBLE_EQ(res[1][2], -34);
  EXPECT_DOUBLE_EQ(res[2][0], 27);
  EXPECT_DOUBLE_EQ(res[2][1], -29);
  EXPECT_DOUBLE_EQ(res[2][2], 24);

  S21Matrix mat2(3, 3);

  mat2[0][0] = 1;
  mat2[0][1] = 2;
  mat2[0][2] = 3;
  mat2[1][0] = 4;
  mat2[1][1] = 5;
  mat2[1][2] = 6;
  mat2[2][0] = 7;
  mat2[2][1] = 8;
  mat2[2][2] = 9;

  EXPECT_THROW(mat2.InverseMatrix(), std::invalid_argument);
}

TEST(MatrixTest, GetIndex) {
  S21Matrix mat1(3, 3);

  mat1[0][0] = 2;
  mat1[0][1] = 5;
  mat1[0][2] = 7;
  mat1[1][0] = 6;
  mat1[1][1] = 3;
  mat1[1][2] = 4;
  mat1[2][0] = 5;
  mat1[2][1] = -2;
  mat1[2][2] = -3;

  EXPECT_EQ(mat1(0, 0), 2);
  EXPECT_EQ(mat1(0, 1), 5);
  EXPECT_EQ(mat1(0, 2), 7);
  EXPECT_EQ(mat1(1, 0), 6);
  EXPECT_EQ(mat1(1, 1), 3);
  EXPECT_EQ(mat1(1, 2), 4);
  EXPECT_EQ(mat1(2, 0), 5);
  EXPECT_EQ(mat1(2, 1), -2);
  EXPECT_EQ(mat1(2, 2), -3);

  EXPECT_THROW(mat1(5, 2), std::out_of_range);
}

TEST(MatrixTest, MutatorsAndAccessors) {
  S21Matrix mat1(3, 3);

  mat1[0][0] = 2;
  mat1[0][1] = 5;
  mat1[0][2] = 7;
  mat1[1][0] = 6;
  mat1[1][1] = 3;
  mat1[1][2] = 4;
  mat1[2][0] = 5;
  mat1[2][1] = -2;
  mat1[2][2] = -3;

  mat1.SetRows(2);

  EXPECT_EQ(mat1.GetRows(), 2);
  EXPECT_EQ(mat1.GetCols(), 3);
  EXPECT_EQ(mat1[0][0], 2);
  EXPECT_EQ(mat1[0][1], 5);
  EXPECT_EQ(mat1[0][2], 7);
  EXPECT_EQ(mat1[1][0], 6);
  EXPECT_EQ(mat1[1][1], 3);
  EXPECT_EQ(mat1[1][2], 4);

  mat1.SetCols(2);

  EXPECT_EQ(mat1.GetRows(), 2);
  EXPECT_EQ(mat1.GetCols(), 2);
  EXPECT_EQ(mat1[0][0], 2);
  EXPECT_EQ(mat1[0][1], 5);
  EXPECT_EQ(mat1[1][0], 6);
  EXPECT_EQ(mat1[1][1], 3);

  mat1.SetCols(3);

  EXPECT_EQ(mat1.GetRows(), 2);
  EXPECT_EQ(mat1.GetCols(), 3);
  EXPECT_EQ(mat1[0][0], 2);
  EXPECT_EQ(mat1[0][1], 5);
  EXPECT_EQ(mat1[0][2], 0);
  EXPECT_EQ(mat1[1][0], 6);
  EXPECT_EQ(mat1[1][1], 3);
  EXPECT_EQ(mat1[1][2], 0);

  mat1.SetRows(3);

  EXPECT_EQ(mat1.GetRows(), 3);
  EXPECT_EQ(mat1.GetCols(), 3);
  EXPECT_EQ(mat1[0][0], 2);
  EXPECT_EQ(mat1[0][1], 5);
  EXPECT_EQ(mat1[0][2], 0);
  EXPECT_EQ(mat1[1][0], 6);
  EXPECT_EQ(mat1[1][1], 3);
  EXPECT_EQ(mat1[1][2], 0);
  EXPECT_EQ(mat1[2][0], 0);
  EXPECT_EQ(mat1[2][1], 0);
  EXPECT_EQ(mat1[2][2], 0);

  EXPECT_THROW(mat1.SetRows(-2), std::invalid_argument);
  EXPECT_THROW(mat1.SetCols(0), std::invalid_argument);
}

int main(int argc, char **argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}