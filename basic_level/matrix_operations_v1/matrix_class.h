#include<iostream>
using namespace std;

class Matrix
{
public:
    Matrix():
        rows_amount{0}, columns_amount{0},
        matrix_elems{nullptr}{};
    Matrix(int rows, int columns, double* elems):
        rows_amount{rows}, columns_amount{columns},
        matrix_elems_amount{rows_amount * columns_amount},
        matrix_elems{new double [matrix_elems_amount]}
    {
        cout << "Init matrix...\n";
        for(int i = 0; i < matrix_elems_amount; i++)
        {
            matrix_elems[i] = elems[i];
        }
    };
    ~Matrix()
    {
        delete[] matrix_elems;
    };

    Matrix(const Matrix& m_new);
    Matrix& operator=(const Matrix& m_new);
    Matrix(Matrix&& new_matrix);
    Matrix& operator=(Matrix&& new_matrix);

    void show_matrix();

    int get_rows_amount();
    int get_columns_amount();
    double* get_matrix_elems();

    void set_rows_amount(int rows);
    void set_columns_amount(int columns);
    void set_matrix_elems(double* elems);

    Matrix dot_product(Matrix matrix);
private:
    int rows_amount;
    int columns_amount;
    int matrix_elems_amount;
    double* matrix_elems;
};

Matrix::Matrix(const Matrix& m_new):
    rows_amount{m_new.rows_amount},
    columns_amount{m_new.columns_amount},
    matrix_elems_amount{rows_amount * columns_amount},
    matrix_elems{new double[matrix_elems_amount]}
{
    for(int i = 0; i < matrix_elems_amount; i++)
    {
        matrix_elems[i] = m_new.matrix_elems[i];
    }
}

Matrix& Matrix::operator=(const Matrix& m_new)
{
    double* new_elems = new double[m_new.matrix_elems_amount];
    for(int i = 0; i < m_new.matrix_elems_amount; i++)
    {
        new_elems[i] = m_new.matrix_elems[i];
    }
    delete[] matrix_elems;

    matrix_elems = new_elems;
    rows_amount = m_new.rows_amount;
    columns_amount = m_new.columns_amount;
    matrix_elems_amount = m_new.matrix_elems_amount;
    return *this;
}

Matrix::Matrix(Matrix&& new_matrix):
    rows_amount{new_matrix.rows_amount},
    columns_amount{new_matrix.columns_amount},
    matrix_elems_amount{rows_amount * columns_amount},
    matrix_elems{new_matrix.matrix_elems}
{
    cout << "Calling Move-Constructor method!\n";
    new_matrix.rows_amount = 0;
    new_matrix.columns_amount = 0;
    new_matrix.matrix_elems_amount = 0;
    new_matrix.matrix_elems = nullptr;
}

Matrix& Matrix::operator=(Matrix&& new_matrix)
{
    cout << "Calling Move-Assignment method!\n";
    double* new_matrix_elems = new double[new_matrix.matrix_elems_amount];
    for(int i = 0; i < new_matrix.matrix_elems_amount; i++)
    {
        new_matrix_elems[i] = new_matrix.matrix_elems[i];
    }
    delete[] matrix_elems;
    matrix_elems = new_matrix_elems;
    rows_amount = new_matrix.rows_amount;
    columns_amount = new_matrix.columns_amount;
    matrix_elems_amount = new_matrix.rows_amount * new_matrix.columns_amount;
    return *this;
}

void Matrix::show_matrix()
{
    cout << "Matrix:\n";
    for(int i = 0; i < Matrix::matrix_elems_amount; i++)
    {
        if (i % Matrix::columns_amount == 0 && i != 0){
            cout << '\n';
        }
        cout << Matrix::matrix_elems[i] << " ";
    }
    cout << "\n============\n";
}

void Matrix::set_matrix_elems(double* elems)
{
    int matrix_elems_amount = rows_amount * columns_amount;
    for(int i = 0; i < matrix_elems_amount; i++)
    {
        matrix_elems[i] = elems[i];
    }
}

Matrix Matrix::dot_product(Matrix right_matrix)
{
    int left_matrix_rows = this->rows_amount;
    int left_matrix_columns = this->columns_amount;
    double* left_matrix_elems = this->matrix_elems;

    int right_matrix_rows = right_matrix.rows_amount;
    int right_matrix_columns = right_matrix.columns_amount;
    double* right_matrix_elems = right_matrix.matrix_elems;

    if (left_matrix_columns == right_matrix_rows)
    {
        int dot_matrix_rows = left_matrix_rows;
        int dot_matrix_columns = right_matrix_columns;
        double* dot_matrix_elems = new double[dot_matrix_rows * dot_matrix_columns];

        int dot_matrix_current_index = 0;
        for(int i = 0; i < dot_matrix_rows; i++)
        {
            for(int k = 0; k < dot_matrix_columns; k++)
            {
                double current_elem = 0;
                for(int j = 0; j < dot_matrix_columns; j++)
                {
                    current_elem += left_matrix_elems[i * left_matrix_columns + j] * right_matrix_elems[j * right_matrix_columns + k];
                }
                dot_matrix_elems[dot_matrix_current_index] = current_elem;
                dot_matrix_current_index += 1;
            }
        }
        cout << "\n";
        Matrix dot_matrix = Matrix(dot_matrix_rows, dot_matrix_columns, dot_matrix_elems);
        return dot_matrix;
    }
    else{
        cout << "Error! inner dimensions must be the same size!\n";
        return Matrix();
    }
}

//TODO: create get-transpose-matrix method
