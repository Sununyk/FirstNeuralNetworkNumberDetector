#ifndef MATRIX_H
#define MATRIX_H
#include <locale>

using namespace std;

struct matrix_data
{
    int use_count;
    double data[0];
};

class matrix//класс простой матрицы
{
private:
    int _col_num;
    int _row_num;
    matrix_data* _data;

    void copy_data();
public:


    matrix();
    matrix(const matrix& those);
    matrix(int row_num, int col_num);
    ~matrix();

    //математические операции
    matrix operator * (double b);
    matrix operator * (matrix& those);//перегрузка умножения для матриц
    matrix operator & (const matrix& those);//поэлементное умножение матрицу на матрицу
    matrix operator - (const matrix& those);

    double& operator ()(int y, int x);//получения доступа к элементам _data
    double& operator [](int x);//получение доступа к эл. data

    matrix& operator = (const matrix& those);//перегрузка оператора присваивания для матриц
    matrix& operator = (const double val);
    matrix& operator *= (const double multiplier);//умножение значений **matrix** на const
    matrix& operator /= (const double devider);//деление значений **matrix* *на const
    matrix& operator += (const double val);
    matrix& operator += (const matrix& those);
    bool operator == (const matrix& those);

    matrix func_of_mat(double (*operation)(double el_mas));
    matrix& T();

    //элементарные операции
    int get_num_of_col();
    int get_num_of_row();
    void set_matrix();
};

ostream& operator << (ostream& os, matrix& mat);
#endif // MATRIX_H
