#include "matrix.h"
#include <thread>
#include <string.h>
#include "matrix.h"
#include <thread>
#include <string.h>
#include <string>
#include <iostream>
#include <fstream>
#include <random>
#define e 2.7182818

extern double expit(double el_mas);

//"число - матрица"
extern matrix operator - (const double val, const matrix& those);
//extern double operator *(const double val, const matrix &those);//

//извлечение значений пикселей из txt
extern matrix extract_inputs_vec(string& line, int row_col);
//извлечение целевых значений из txt
extern matrix extract_targets_vec(string& line);
//приведение значений к диапазону от 0.01 до 0.99
extern void scale_data_set(matrix& data);

class neuralNetwork
{
private:
    int inodes, hnodes, onodes;//inputnodes, hiddennodes, outputnodes//кол узлов в входном, скрытом, выходном слое
    double lr;//learningrate;//коэф обучени€


    double _wei_minval, _wei_maxval;//ћ»Ќ»ћјЋ№Ќџ≈ «Ќј„≈Ќ»я ƒЋя «јƒјЌ»я Ќј„јЋ№Ќџ’ ¬≈—ќ¬

    //инициализируем ¬ихрь ћерсенна случайным стартовым числом
    mt19937_64 mersenne;
    uniform_real_distribution<double> distribution;

    //инициализировать нейронную сеть
    //матрицы весовых коэффициентов св€зей wih (между входным и скрытым
    //сло€ми) и who (между скрытым и выходным сло€ми).

   //применение функции над весами с целью дискретизации значений узлов
public:

    matrix who, wih;
    matrix inputs, hidden_inputs, final_inputs, final_outputs, hidden_outputs;
    //matrix targets_vec, inputs_vec;

    matrix* data_invec;
    matrix* data_targvec;

    //генераци€ весов
    void generat_weight(matrix& mat, int num_of_nodes);
    //извлечение изображений в пиксел€х 28 на 28 и их маркеров
    void init_data_set(string path, int num_marker);


    //конструктор
    neuralNetwork(int val_inodes, int val_hnodes, int val_onodes, double val_lr);
    //тренировка нейронной сети
    void train(matrix& inputs_vec, matrix& targets_vec);
    //опрос нейронной сети
    void query(matrix& inputs_vec);//остановилс€ вот здесь

    ~neuralNetwork();
};

