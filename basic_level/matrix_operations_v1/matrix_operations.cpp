#include<iostream>
#include "matrix_class.h"
using namespace std;

int main()
{
    double matrix_elems_1[] = {1, 2, 3, 4};
    Matrix matrix_A = Matrix(2, 2, matrix_elems_1);
    double matrix_elems_2[] = {1, 2, 3, 4};
    Matrix matrix_B = Matrix(2, 2, matrix_elems_2);
    matrix_A.show_matrix();
    matrix_B.show_matrix();
    cout << "-----------\n";
    cout << "Testing operations:\n";
    Matrix result_dot_product = matrix_A.dot_product(matrix_B);
    cout << "Dot product:\n";
    result_dot_product.show_matrix();
}
