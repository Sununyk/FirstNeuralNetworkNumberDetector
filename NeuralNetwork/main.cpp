// NeuralNetwork.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//
#include <iostream>
#include "matrix.h"
#include "NeuralNetwork.h"
#include <chrono>

using namespace std;

int main()
{
    setlocale(LC_CTYPE, "Russian");

    auto start = std::chrono::high_resolution_clock::now();
    try
    {

        neuralNetwork brain(784, 100, 10, 0.25);

        string path = "D:\\шарага\\нейронка\\mnist_dataset\\mnist_train_100.csv";
        brain.init_data_set(path, 100);
        cout << "okay" << endl;
        for (int i = 0; i < 100; i++)
        {
            brain.train(brain.data_invec[i], brain.data_targvec[i]);
        }
        path = "D:\\шарага\\алгоритмы\\mnist_files\\fashion-mnist_test";
        brain.init_data_set(path, 10);

        for (int i = 0; i < 10; i++)
        {
            brain.query(brain.data_invec[i]);
            cout << brain.data_targvec[i] << "проверочный ответа" << endl;
        }
    }
    catch (...)
    {
        cout << "ошибка тренировки" << endl;
    }
    auto end = std::chrono::high_resolution_clock::now();
    
    // Вычисляем время, затраченное на выполнение команды
    std::chrono::duration<double> duration = end - start;
    std::cout << "Время выполнения: " << duration.count() << " секунд\n";

    matrix a(3, 2), d(2, 4);

    a.set_matrix();
    d.set_matrix();
    matrix b = a * d;
    cout << b << endl;

    return 0;
}

// Запуск программы: CTRL+F5 или меню "Отладка" > "Запуск без отладки"
// Отладка программы: F5 или меню "Отладка" > "Запустить отладку"

// Советы по началу работы 
//   1. В окне обозревателя решений можно добавлять файлы и управлять ими.
//   2. В окне Team Explorer можно подключиться к системе управления версиями.
//   3. В окне "Выходные данные" можно просматривать выходные данные сборки и другие сообщения.
//   4. В окне "Список ошибок" можно просматривать ошибки.
//   5. Последовательно выберите пункты меню "Проект" > "Добавить новый элемент", чтобы создать файлы кода, или "Проект" > "Добавить существующий элемент", чтобы добавить в проект существующие файлы кода.
//   6. Чтобы снова открыть этот проект позже, выберите пункты меню "Файл" > "Открыть" > "Проект" и выберите SLN-файл.
