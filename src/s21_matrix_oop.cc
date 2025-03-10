#include "s21_matrix_oop.h"

#include <cmath>
#include <iostream>

void S21Matrix::SizeValidation(int rows, int cols) const {
  if (rows < MIN_DIM) {
    throw std::invalid_argument("SizeValidation: rows must be > 0");
  }
  if (cols < MIN_DIM) {
    throw std::invalid_argument("SizeValidation: cols must be > 0");
  }
  if (rows > MAX_DIM) {
    throw std::invalid_argument("SizeValidation: rows must be <" +
                                std::to_string(MAX_DIM));
  }
  if (cols > MAX_DIM) {
    throw std::invalid_argument("SizeValidation: cols must be <" +
                                std::to_string(MAX_DIM));
  }
}

S21Matrix::S21Matrix() : rows_(3), cols_(3), matrix_(nullptr) {
  CreateMatrix();
}

S21Matrix::S21Matrix(int rows, int cols) : rows_(rows), cols_(cols) {
  SizeValidation(rows, cols);
  CreateMatrix();
}

S21Matrix::S21Matrix(const S21Matrix& other)
    : rows_(other.rows_), cols_(other.cols_) {
  CreateMatrix();
  for (int i = 0; i < rows_; i++)
    for (int j = 0; j < cols_; j++) matrix_[i][j] = other.matrix_[i][j];
}

S21Matrix::S21Matrix(S21Matrix&& other) noexcept
    : rows_(other.rows_), cols_(other.cols_), matrix_(other.matrix_) {
  other.rows_ = 0;
  other.cols_ = 0;
  other.matrix_ = nullptr;
}

void S21Matrix::CreateMatrix() {
  int allocated_rows = 0;
  SizeValidation(rows_, cols_);
  try {
    matrix_ = new double*[rows_];
    for (int i = 0; i < rows_; i++) {
      matrix_[i] = new double[cols_]();
      allocated_rows++;
    }
  } catch (const std::bad_alloc& e) {
    if (matrix_ != nullptr) {
      for (int i = 0; i < allocated_rows; i++) {
        delete[] matrix_[i];
      }
      delete[] matrix_;
      matrix_ = nullptr;
    }
    SetRows(0);
    SetCols(0);
    throw std::bad_alloc();
  }
}

S21Matrix::~S21Matrix() noexcept {
  if (rows_ >= 0 && cols_ >= 0 && matrix_ != nullptr) {
    DeleteMatrix();
  }
}

void S21Matrix::DeleteMatrix() {
  if (matrix_ != nullptr) {
    for (int i = 0; i < rows_; i++) {
      if (matrix_[i] != nullptr) {
        delete[] matrix_[i];
        matrix_[i] = nullptr;
      }
    }
    delete[] matrix_;
    matrix_ = nullptr;
  }

  rows_ = 0;
  cols_ = 0;
}

int S21Matrix::GetRows() const { return rows_; }
int S21Matrix::GetCols() const { return cols_; }
void S21Matrix::SetRows(int rows) {
  if (rows < MIN_DIM - 1) {
    throw std::invalid_argument("Number of rows cannot be negative");
  }
  if (rows > MAX_DIM) {
    throw std::invalid_argument("Number of rows cannot be more than " +
                                std::to_string(MAX_DIM));
  }
  if (rows != rows_) {
    S21Matrix temp(rows, cols_);
    int minRows = std::min(rows_, rows);
    for (int i = 0; i < minRows; ++i) {
      for (int j = 0; j < cols_; ++j) {
        temp(i, j) = matrix_[i][j];
      }
    }
    *this = std::move(temp);
  }
}

void S21Matrix::SetCols(int cols) {
  if (cols < MIN_DIM - 1) {
    throw std::invalid_argument("Number of columns cannot be negative");
  }
  if (cols > MAX_DIM) {
    throw std::invalid_argument("Number of columns cannot be more than " +
                                std::to_string(MAX_DIM));
  }
  if (cols != cols_) {
    S21Matrix temp(rows_, cols);

    int minCols = std::min(cols_, cols);
    for (int i = 0; i < rows_; ++i) {
      for (int j = 0; j < minCols; ++j) {
        temp(i, j) = matrix_[i][j];
      }
    }

    *this = std::move(temp);
  }
}

bool S21Matrix::EqMatrix(const S21Matrix& other) const {
  bool res = false;
  if (other.matrix_ != nullptr)
    if (rows_ == other.rows_ && cols_ == other.cols_) {
      res = true;
      for (int i = 0; i < rows_ && res; i++)
        for (int j = 0; j < cols_ && res; j++)
          if (fabs(matrix_[i][j] - other.matrix_[i][j]) >= 1e-7) {
            res = false;
          }
    }
  return res;
}

bool S21Matrix::SizeComparison(const S21Matrix& other) {
  bool res = false;
  if (other.GetRows() == this->GetRows() &&
      other.GetCols() == this->GetCols()) {
    res = true;
  }
  return res;
}

double& S21Matrix::operator()(int Rows, int Cols) {
  if (Rows >= rows_ || Cols >= cols_ || Rows < MIN_DIM - 1 ||
      Cols < MIN_DIM - 1) {
    throw std::out_of_range("(): index is out of range");
  } else {
    return matrix_[Rows][Cols];
  }
}

double* S21Matrix::operator[](int i) {
  if (i >= rows_ || i < MIN_DIM - 1) {
    throw std::out_of_range("operator[]: index is out of range");
  } else {
    return matrix_[i];
  }
}

S21Matrix& S21Matrix::operator=(const S21Matrix& other) {
  if (this != &other) {
    S21Matrix temp(other.rows_, other.cols_);
    for (int i = 0; i < other.rows_; i++) {
      for (int j = 0; j < other.cols_; j++) {
        temp.matrix_[i][j] = other.matrix_[i][j];
      }
    }
    DeleteMatrix();
    rows_ = temp.rows_;
    cols_ = temp.cols_;
    matrix_ = temp.matrix_;
    temp.matrix_ = nullptr;
    temp.rows_ = 0;
    temp.cols_ = 0;
  }
  return *this;
}

void S21Matrix::SumMatrix(const S21Matrix& other) {
  if (!SizeComparison(other)) {
    throw std::invalid_argument(
        "SumMatrix: dimensions of matrices do not match");
  }

  for (int i = 0; i < rows_; i++)
    for (int j = 0; j < cols_; j++) matrix_[i][j] += other.matrix_[i][j];
}

void S21Matrix::SubMatrix(const S21Matrix& other) {
  if (!SizeComparison(other)) {
    throw std::invalid_argument(
        "SubMatrix: dimensions of matrices do not match");
  }
  for (int i = 0; i < rows_; i++)
    for (int j = 0; j < cols_; j++) matrix_[i][j] -= other.matrix_[i][j];
}

void S21Matrix::MulNumber(const double num) {
  for (int i = 0; i < rows_; i++) {
    for (int j = 0; j < cols_; j++) {
      matrix_[i][j] = matrix_[i][j] * num;
    }
  }
}
void S21Matrix::MulMatrix(const S21Matrix& other) {
  if (rows_ != other.cols_ || cols_ != other.rows_)
    throw std::invalid_argument(
        "MulMatrix: dimensions of matrices do not match");

  S21Matrix result(rows_, other.cols_);
  for (int i = 0; i < rows_; i++)
    for (int j = 0; j < other.cols_; j++)
      for (int k = 0; k < cols_; k++)
        result.matrix_[i][j] += matrix_[i][k] * other.matrix_[k][j];
  *this = result;
}

S21Matrix S21Matrix::Transpose() {
  S21Matrix res(cols_, rows_);
  for (int i = 0; i < rows_; i++) {
    for (int j = 0; j < cols_; j++) {
      res[j][i] = matrix_[i][j];
    }
  }
  return res;
}

bool S21Matrix::operator==(const S21Matrix& other) const {
  return EqMatrix(other);
};

S21Matrix& S21Matrix::operator+=(const S21Matrix& other) {
  SumMatrix(other);
  return *this;
};

S21Matrix& S21Matrix::operator-=(const S21Matrix& other) {
  SubMatrix(other);
  return *this;
};

S21Matrix& S21Matrix::operator*=(const S21Matrix& other) {
  MulMatrix(other);
  return *this;
}

S21Matrix& S21Matrix::operator*=(double num) {
  MulNumber(num);
  return *this;
}

S21Matrix S21Matrix::operator*(const S21Matrix& other) const {
  if (rows_ != other.cols_)
    throw std::invalid_argument(
        "operator*: dimensions of matrices do not match");
  S21Matrix tmp(*this);
  tmp.MulMatrix(other);
  return tmp;
}

S21Matrix S21Matrix::operator*(double num) const {
  S21Matrix tmp = *this;
  tmp.MulNumber(num);
  return tmp;
}

S21Matrix S21Matrix::operator-(const S21Matrix& other) const {
  if (rows_ != other.rows_ || cols_ != other.cols_)
    throw std::invalid_argument(
        "operator-: dimensions of matrices do not match");
  S21Matrix tmp(*this);
  tmp.SubMatrix(other);
  return tmp;
}

S21Matrix S21Matrix::operator+(const S21Matrix& other) const {
  if (rows_ != other.rows_ || cols_ != other.cols_)
    throw std::invalid_argument(
        "operator+: dimensions of matrices do not match");
  S21Matrix tmp(*this);
  tmp.SumMatrix(other);
  return tmp;
}

S21Matrix S21Matrix::Minor(int exclude_row, int exclude_col) {
  S21Matrix result(GetRows() - 1, GetCols() - 1);
  int row_out = 0, col_out = 0;

  for (int row_in = 0; row_in < rows_; row_in++) {
    if (row_in != exclude_row) {
      col_out = 0;

      for (int col_in = 0; col_in < cols_; col_in++) {
        if (col_in != exclude_col)
          result.matrix_[row_out][col_out++] = matrix_[row_in][col_in];
      }
      row_out++;
    }
  }
  return result;
}

void S21Matrix::SquareValidate() const {
  if (this->GetRows() != this->GetCols()) {
    throw std::invalid_argument("SquareValidation: Matrix is not square");
  }
}

double S21Matrix::Determinant() {
  double determinant = 0;
  SquareValidate();
  if (this->GetRows() == 1) {
    determinant = this->matrix_[0][0];
  } else if (this->GetRows() == 2) {
    determinant = this->matrix_[0][0] * this->matrix_[1][1] -
                  this->matrix_[0][1] * this->matrix_[1][0];
  } else if (this->GetRows() > 2) {
    for (int col = 0; col < this->GetCols(); col++) {
      S21Matrix minor = this->Minor(0, col);
      double minor_determinanterminant = minor.Determinant();
      determinant += pow(-1, (double)col) * this->matrix_[0][col] *
                     minor_determinanterminant;
    }
  }
  return determinant;
}

S21Matrix S21Matrix::CalcComplements() {
  SquareValidate();

  S21Matrix result(this->GetRows(), this->GetCols());

  for (int row = 0; row < this->GetRows(); row++) {
    for (int col = 0; col < this->GetCols(); col++) {
      S21Matrix determinant_minors = this->Minor(row, col);
      double determinant = determinant_minors.Determinant();
      result[row][col] = determinant * pow(-1, (double)row + col);
    }
  }
  return result;
}

S21Matrix S21Matrix::InverseMatrix() {
  SquareValidate();
  double determinant = this->Determinant();
  if (determinant == 0) {
    throw std::invalid_argument("InverseMatrix: Determinant is zero");
  }

  S21Matrix result(this->GetRows(), this->GetCols());

  if (this->GetCols() == 1) {
    result.matrix_[0][0] = 1.0 / this->matrix_[0][0];
  } else {
    S21Matrix complements_matrix = this->CalcComplements();
    S21Matrix transposed_complements_matrix = complements_matrix.Transpose();
    transposed_complements_matrix.MulNumber(1 / determinant);
    result = transposed_complements_matrix;
  }

  return result;
}
