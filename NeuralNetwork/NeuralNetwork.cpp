#include "NeuralNetwork.h"
#include <chrono>
#include "matrix.h"
#include <string>
#include <cmath>
#include <iostream>
#include <random>
#include <iomanip>
#include <chrono>
#include "network_functions.h"
#include <stdio.h>

#define e 2.7182818

using namespace std;

double expit(double el_mas)
{
    double x = -el_mas;
    return 1 / (1 + pow(e, x));
}

matrix operator - (double val, matrix& those)//число - матрица
{
    matrix new_matrix = those;
    new_matrix = val;

    return new_matrix - those;
}

matrix extract_inputs_vec(string& line, int lenof_vec)
{
    string word_int = "";
    matrix inputs_vec(lenof_vec, 1);
    int mas_index = 0;
    int i = 2;
    char ch = line[i];
    while (ch != '\0')
    {
        if (ch == ',')
        {
            inputs_vec[mas_index] = std::stod(word_int);
            word_int = "";

            mas_index++;
            i++;

            ch = line[i];
            continue;
        }
        else
        {
            while ((ch != ',') && (ch != '\0'))
            {
                word_int += ch;
                i++;
                //cout << "извлечение входного вектора" << endl;
                ch = line[i];
            }
        }
    }
    inputs_vec[mas_index] = std::stod(word_int);
    scale_data_set(inputs_vec);
    return inputs_vec;
}

matrix extract_targets_vec(string& line)//вынуть эталонный ответ
{
    string buff = "";
    buff += line[0];
    int marker;
    matrix targets_vec(10, 1);

    targets_vec = 0.01;
    marker = std::stoi(buff);
    targets_vec[marker] = 0.99;

    return targets_vec;
}

void scale_data_set(matrix& data)//
{
    int col = data.get_num_of_col();
    for (int i = 0; i < data.get_num_of_row(); i++)
    {
        for (int j = 0; j < col; j++)
        {
            data(i, j) = (data(i, j) / 255.0 * 0.99) + 0.01;
        }
    }
}

void neuralNetwork::init_data_set(string path, int num_marker)
{
    ifstream data_file;
    data_file.open(path);

    if (!data_file.is_open())
    {
        cout << "ошибка открытии файла ->" + path << endl;
        throw std::runtime_error("Ошибка открытия файла: mnist_train_100");
    }
    else
    {
        cout << "файл открыт" << endl;

        if ((data_invec != nullptr) && (data_targvec != nullptr))
        {
            delete[] data_invec;
            delete[] data_targvec;
            data_invec = nullptr;
            data_targvec = nullptr;
        }
        else if (data_invec != data_targvec)
        {
            cout << data_invec << endl;
            cout << data_targvec << endl;
            throw std::runtime_error("Ошибка заполнения data_invec, data_targvec; в методе init_data_set.");
        }

        if ((data_invec == nullptr) && (data_targvec == nullptr))
        {
            data_invec = new matrix[num_marker];
            data_targvec = new matrix[num_marker];

            string line_0 = "";
            //getline(data_file, line_0);
            for (int i = 0; i < num_marker; i++)
            {
                line_0 = "";
                getline(data_file, line_0);
                data_invec[i] = extract_inputs_vec(line_0, 784);
                data_targvec[i] = extract_targets_vec(line_0);
            }
        }
    }
}

neuralNetwork::neuralNetwork(int val_inodes, int val_hnodes, int val_onodes, double val_lr)
{
    inodes = val_inodes;
    hnodes = val_hnodes;
    onodes = val_onodes;
    lr = val_lr;

    //matrix wih(hnodes, inodes);
    //cout << wih.get_num_of_col() << endl;
    wih = matrix(hnodes, inodes);
    who = matrix(onodes, hnodes);
    data_invec = nullptr;
    data_targvec = nullptr;

    inputs = matrix(inodes, 1);//вектор входных значений
    hidden_inputs = matrix(hnodes, 1);//вектор скрытых узлов
    final_inputs = matrix(onodes, 1);//вектор ответа

    //инициализация случайных весов
    generat_weight(wih, hnodes);
    cout << wih.get_num_of_col();

    //для лучшего расперделения случайных начальных чисел - заморозка:
    //this_thread::sleep_for(std::chrono::milliseconds(1));

    //генерация весов матрицы wih
    generat_weight(who, onodes);
}

void neuralNetwork::generat_weight(matrix& mat, int num_of_nodes)
{
    int col = mat.get_num_of_col();
    int row = mat.get_num_of_row();

    _wei_maxval = pow(num_of_nodes, -0.5);

    /*auto currentTime = std::chrono::system_clock::now();
    auto currentTimeMs = std::chrono::time_point_cast<std::chrono::nanoseconds>(currentTime);
    auto currentTimeMsValue = currentTimeMs.time_since_epoch().count();
    */
    std::random_device rd{ };
    std::mt19937 gen{ rd() };
    std::normal_distribution<double> d{ 0.0 , _wei_maxval };

    // извлекаем выборку из нормального распределения и округляем ее до целого числа
    auto double_int = [&d, &gen] {  return (d(gen));  };
    /* // Использование времени в миллисекундах для инициализации вихря Мерсена
     std::mt19937_64 mersenne(static_cast<unsigned int>(currentTimeMsValue));
  // инициализируем Вихрь Мерсенна случайным стартовым числом
     distribution = uniform_real_distribution<double>(-_wei_maxval, _wei_maxval);
 */
    for (int i = 0; i < row; i++)
    {
        for (int j = 0; j < col; j++)
        {
            mat(i, j) = double_int();
        }
    }
}

void neuralNetwork::train(matrix& inputs_vec, matrix& target_vec)
{
    auto start = std::chrono::high_resolution_clock::now();

    inputs = inputs_vec;//входной вектор переношу в матрицу входных значений

    cout << wih.get_num_of_col() << " количество столбцов у матрицы wih в тренировке" << endl;
    cout << inputs.get_num_of_row() << "количество строк во входящем векторе" << endl;
    cout << wih.get_num_of_row() << " количество строк у матрицы wih в тренировке";

    hidden_inputs = wih * inputs;//трансляция вектора на матрицу вход-скрыт
    hidden_outputs = hidden_inputs.func_of_mat(expit);//активация узлов
    final_inputs = who * hidden_outputs;
    final_outputs = final_inputs.func_of_mat(expit);
    cout << "мы проспали тренировки" << endl;
    matrix output_errors = target_vec - final_outputs;
    //cout << who << endl;
    //cout << output_errors << "ошибка" << endl;

    matrix hidden_errors = who.T() * output_errors;

    this->who += (((output_errors & final_outputs & (1.0 - final_outputs)) * (hidden_outputs.T()))* lr);
    this->wih += (((hidden_errors & hidden_outputs & (1.0 - hidden_outputs)) * inputs.T()) * lr);
    auto end = std::chrono::high_resolution_clock::now();

    // Вычисляем время, затраченное на выполнение команды
    std::chrono::duration<double> duration = end - start;
    std::cout << "Время выполнения: " << duration.count() << " секунд\n";
}

void neuralNetwork::query(matrix& inputs_vec)//передача переменных по константной ссылке вектора
{
    inputs = inputs_vec;//входной вектор переношу в матрицу входных значений
    hidden_inputs = wih * inputs;
    hidden_inputs = hidden_inputs.func_of_mat(expit);

    final_inputs = who * hidden_inputs;
    final_outputs = final_inputs.func_of_mat(expit);

    cout << final_outputs << endl;
    cout << "ответ нейронки ->" << max_el(final_outputs) << endl;
}

neuralNetwork::~neuralNetwork()
{
    delete[] data_invec;
    delete[] data_targvec;
}
