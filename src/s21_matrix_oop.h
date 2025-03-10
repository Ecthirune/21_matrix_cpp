#ifndef S21_MATRIX_OOP_H
#define S21_MATRIX_OOP_H

#define MIN_DIM 1
#define MAX_DIM 46340

class S21Matrix {
  /*****************************************************************
   *
   * Private section
   *
   *****************************************************************/

 private:
  int rows_, cols_;
  double** matrix_;
  void SizeValidation(int rows, int cols) const;
  void CreateMatrix();
  void DeleteMatrix();
  void SquareValidate() const;

  /*****************************************************************
   *
   * Public section
   *
   *****************************************************************/

 public:
  // accessors and mutators
  void SetRows(int rows);
  void SetCols(int cols);
  int GetRows() const;
  int GetCols() const;

  // constructors and destructor
  S21Matrix(int rows, int cols);
  S21Matrix(const S21Matrix& other);
  S21Matrix(S21Matrix&& other) noexcept;
  ~S21Matrix() noexcept;
  S21Matrix();

  // overloading operators
  double* operator[](int i);
  double& operator()(int Rows, int Cols);
  S21Matrix& operator=(const S21Matrix& other);
  bool operator==(const S21Matrix& other) const;
  S21Matrix& operator+=(const S21Matrix& other);
  S21Matrix& operator*=(const S21Matrix& other);
  S21Matrix& operator*=(double num);
  S21Matrix operator*(const S21Matrix& other) const;
  S21Matrix operator*(double num) const;
  S21Matrix& operator-=(const S21Matrix& other);
  S21Matrix operator-(const S21Matrix& other) const;
  S21Matrix operator+(const S21Matrix& other) const;

  // comparison methods
  bool SizeComparison(const S21Matrix& other);
  bool EqMatrix(const S21Matrix& other) const;

  // arithmetic methods
  void SumMatrix(const S21Matrix& other);
  void SubMatrix(const S21Matrix& other);
  void MulNumber(const double num);
  void MulMatrix(const S21Matrix& other);
  S21Matrix Minor(int exclude_row, int exclude_col);
  S21Matrix Transpose();
  S21Matrix CalcComplements();
  double Determinant();
  S21Matrix InverseMatrix();
};

#endif  // S21_MATRIX_OOP_H