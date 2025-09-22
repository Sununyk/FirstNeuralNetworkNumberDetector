#include <iostream>
#include "matrix.h"
#include <malloc.h>
#include <cassert>
#include <iomanip>

using namespace std;

matrix::matrix()
{
    _col_num = 0;
    _row_num = 0;
    _data = nullptr;
}

//конструктор копирования
matrix::matrix(const matrix& those)
{
    _col_num = those._col_num;
    _row_num = those._row_num;
    _data = those._data;
    if (_data != nullptr)
        _data->use_count++;
}

//конструктор
matrix::matrix(int row_num, int col_num)
{
    _col_num = col_num;
    _row_num = row_num;
    if (_col_num * _row_num > 0)
    {
        _data = (matrix_data*)malloc(sizeof(matrix_data) + sizeof(double) * _col_num * _row_num);
        _data->use_count = 1;
    }
    else
    {
        _data = nullptr;
    }
}

matrix::~matrix()
{
    if (_data != nullptr)
    {
        _data->use_count--;
        if (_data->use_count <= 0)
            free(_data);
    }

}

matrix matrix::operator * (const double val)
{
    matrix new_matrix(_row_num, _col_num);
    for (int col = 0; col < _col_num; col++)
    {
        for (int row = 0; row < _row_num; row++)
        {
            new_matrix._data->data[row * _col_num + col] = _data->data[row * _col_num + col] * val;
        }
    }
    return new_matrix;
}

//перегрузка умножения для матриц
matrix matrix::operator * (matrix& those)
{
    if (_col_num != those._row_num)
    {
        cout << _col_num << "<- количество столбцов левой матрицы" << those._row_num << "<- количество строк правой матрицы" << endl;
        throw std::runtime_error("Ошибка умножения: row_num != col_num");
    }

    matrix new_matrix(_row_num, those._col_num);
    new_matrix = 0.0;
    for (int i = 0; i < new_matrix._row_num; i++)
    {
        for (int j = 0; j < new_matrix._col_num; j++)
        {
            for (int c = 0; c < new_matrix._col_num; c++)
            {
                new_matrix._data->data[i * those._col_num + c] += _data->data[i * _col_num + j] * those(j, c);
            }
        }
    }
    return new_matrix;
}



matrix matrix::operator & (const matrix& those)
{

    if ((those._col_num != this->_col_num) || (those._row_num != this->_row_num))
    {
        throw std::runtime_error("Ошибка поэлементного умножениия '&': this_col_or_row != those_col_or_row ");
    }

    matrix new_matrix = those;
    for (int i = 0; i < _row_num; i++)
    {
        for (int j = 0; j < _col_num; j++)
        {
            new_matrix(i, j) = this->_data->data[i * _col_num + j] * those._data->data[i * _col_num + j];
        }
    }

    return new_matrix;
}

double& matrix::operator ()(int y, int x)
{
    return _data->data[y * _col_num + x];
}

double& matrix::operator [](int x)
{
    assert(_col_num == 1 && x < _row_num);
    return _data->data[x];
}

matrix matrix::operator - (const matrix& those)
{
    if ((those._col_num != this->_col_num) || (those._row_num != this->_row_num))
    {

        throw std::runtime_error("Ошибка разности матриц: this_col_and_row!= those_col_and_row ");
    }

    matrix new_matrix(_row_num, _col_num);
    for (int i = 0; i < _row_num; i++)
    {
        for (int j = 0; j < _col_num; j++)
        {
            new_matrix(i, j) = this->_data->data[i * _col_num + j] - those._data->data[i * _col_num + j];
        }
    }
    return new_matrix;
}


matrix& matrix::operator = (const matrix& those)
{
    if (_data != nullptr)
    {
        _data->use_count--;
        if (_data->use_count <= 0)
        {
            free(_data);
        }
    }

    _col_num = those._col_num;
    _row_num = those._row_num;
    _data = those._data;
    if (_data != nullptr)
        _data->use_count++;

    return *this;
}

matrix& matrix::operator = (const double val)
{
    copy_data();
    for (int i = 0; i < _row_num; i++)
    {
        for (int j = 0; j < _col_num; j++)
        {
            _data->data[i * _col_num + j] = val;
        }
    }
    return *this;
}

void matrix::copy_data()
{
    if (_data->use_count > 1)
    {
        matrix_data* new_matrix_data = (matrix_data*)malloc(sizeof(matrix_data) + sizeof(double) * _col_num * _row_num);
        new_matrix_data->use_count = 1;
        for (int i = 0; i < _row_num; i++)
        {
            for (int j = 0; j < _col_num; j++)
            {
                new_matrix_data->data[i * _col_num + j] = this->_data->data[i * _col_num + j];
            }
        }
        _data->use_count--;
        _data = new_matrix_data;
    }
}

matrix& matrix::operator *= (const double devider)
{
    copy_data();
    for (int i = 0; i < _row_num; i++)
    {
        for (int j = 0; j < _col_num; j++)
        {
            _data->data[i * _col_num + j] *= devider;
        }
    }
    return *this;
}

matrix& matrix::operator /= (const double devider)
{
    if (devider == 0)
    {
        throw std::runtime_error("Ошибка инкрементального деления на const: devider = 0");
    }

    copy_data();
    for (int i = 0; i < _row_num; i++)
    {
        for (int j = 0; j < _col_num; j++)
        {
            this->_data->data[i * _col_num + j] /= devider;
        }
    }
    return *this;
}

matrix& matrix::operator += (const double val)
{
    copy_data();
    for (int i = 0; i < _row_num; i++)
    {
        for (int j = 0; j < _col_num; j++)
        {
            this->_data->data[i * _col_num + j] += val;
        }
    }
    return *this;
}

matrix& matrix::operator += (const matrix& those)
{
    if ((those._col_num != this->_col_num) || (those._row_num != this->_row_num))
    {
        throw std::runtime_error("Ошибка инкрементальной суммы: this_col_and_row != those_col_and_row");
    }

    copy_data();

    for (int i = 0; i < _row_num; i++)
    {
        for (int j = 0; j < _col_num; j++)
        {
            this->_data->data[i * _col_num + j] += those._data->data[i * _col_num + j];
        }
    }
    return *this;
}

int matrix::get_num_of_col()
{
    return _col_num;
}

int matrix::get_num_of_row()
{
    return _row_num;
}

void matrix::set_matrix()
{
    printf("заполните матрицу ->");
    for (int i = 0; i < _row_num; i++)
    {
        for (int j = 0; j < _col_num; j++)
        {
            cin >> _data->data[i * _col_num + j];
        }
    }
}

matrix& matrix::T()
{
    matrix new_matrix(_col_num, _row_num);
    for (int i = 0; i < _row_num; i++)
    {
        for (int j = 0; j < _col_num; j++)
        {
            new_matrix._data->data[i * _col_num + j] = _data->data[j * _row_num + i];
        }
    }
    return new_matrix;
}

matrix matrix::func_of_mat(double (*operation)(double))
{
    matrix new_matrix(*this);
    for (int i = 0; i < _row_num; i++)
    {
        for (int j = 0; j < _col_num; j++)
        {
            new_matrix._data->data[i * _col_num + j] = operation(_data->data[i * _col_num + j]);
        }
    }
    return new_matrix;
}

ostream& operator << (ostream& os, matrix& mat)
{
    for (int i = 0; i < mat.get_num_of_row(); i++)
    {
        for (int j = 0; j < mat.get_num_of_col(); j++)
        {
            cout << setprecision(3) << mat(i, j) << " ";
        }
        cout << endl;
    }
    return os;
};
