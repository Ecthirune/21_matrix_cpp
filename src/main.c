#include "s21_matrix_oop.h"
#include <exception>
#include <iostream>
#include <time.h>

int main()
{
  
    S21Matrix matrix(3,3);
    matrix[0][0] = 1;  
    matrix[0][1] = 2;
    matrix[0][2] = 3;
    matrix[1][0] = 5;
    matrix[1][1] = 25;
    matrix[1][2] = 7;
    matrix[2][0] = 9;
    matrix[2][1] = 15;
    matrix[2][2] = 11;
    
    S21Matrix m2 = matrix.InverseMatrix();
    
    for (int i = 0; i < m2.GetRows(); i++){
    for (int j = 0; j < m2.GetCols(); j++)
    std::cout << m2[i][j] << " ";
    std::cout << std::endl;
    }
    return 0;
}