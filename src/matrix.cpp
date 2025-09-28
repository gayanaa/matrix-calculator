#include "matrix.h"
#include <iostream>
#include <stdexcept>
#include <iomanip>
// Создание матрицы заданного размера
Matrix create_matrix(int rows, int cols) {
    if (rows <= 0 || cols <= 0) {
        throw std::invalid_argument("Matrix dimensions must be positive");
    }

    Matrix mat;
    mat.rows = rows;
    mat.cols = cols;
    mat.data = new double*[rows];

    for (int i = 0; i < rows; i++) {
        mat.data[i] = new double[cols](); // () инициализирует нулями
    }

    return mat;
}

// Освобождение памяти матрицы
void free_matrix(Matrix m) {
    if (m.data == nullptr) return;

    for (int i = 0; i < m.rows; i++) {
        delete[] m.data[i];
    }
    delete[] m.data;
}
void print_matrix(Matrix m) {
    if (m.data == nullptr) {
        std::cout << "[Empty matrix]" << std::endl;
        return;
    }

    std::cout << "Matrix " << m.rows << "x" << m.cols << ":" << std::endl;
    for (int i = 0; i < m.rows; i++) {
        std::cout << "[ ";
        for (int j = 0; j < m.cols; j++) {
            std::cout << m.data[i][j] << " ";
        }
        std::cout << "]" << std::endl;
    }
}

// Сложение двух матриц
Matrix matrix_add(Matrix a, Matrix b) {
    // Проверка совпадения размеров
    if (a.rows != b.rows || a.cols != b.cols) {
        throw std::invalid_argument("Matrix dimensions must match for addition");
    }

    Matrix result = create_matrix(a.rows, a.cols);

    for (int i = 0; i < a.rows; i++) {
        for (int j = 0; j < a.cols; j++) {
            result.data[i][j] = a.data[i][j] + b.data[i][j];
        }
    }

    return result;
}
// Умножение матриц
Matrix matrix_multiply(Matrix a, Matrix b) {
    // Проверка совместимости размеров
    if (a.cols != b.rows) {
        throw std::invalid_argument("Number of columns in A must equal number of rows in B");
    }

    Matrix result = create_matrix(a.rows, b.cols);

    for (int i = 0; i < a.rows; i++) {
        for (int j = 0; j < b.cols; j++) {
            result.data[i][j] = 0;
            for (int k = 0; k < a.cols; k++) {
                result.data[i][j] += a.data[i][k] * b.data[k][j];
            }
        }
    }

    return result;
}
// Создание матрицы из одномерного массива
Matrix matrix_from_array(double* data, int rows, int cols) {
    Matrix result = create_matrix(rows, cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result.data[i][j] = data[i * cols + j];
        }
    }
    return result;
}
//Индивидуальное задание №1 - вычисление суммы всех элементов матрицы
double matrix_sum(Matrix m) {
    // Проверка на nullptr
    if (m.data == nullptr) {
        throw std::invalid_argument("Matrix data is nullptr");
    }
    
    // Проверка корректности размеров
    if (m.rows <= 0 || m.cols <= 0) {
        throw std::invalid_argument("Matrix dimensions must be positive");
    }
    
    // Проверка, что все строки не являются nullptr
    for (int i = 0; i < m.rows; ++i) {
        if (m.data[i] == nullptr) {
            throw std::invalid_argument("Matrix row is nullptr");
        }
    }
    
    double sum = 0.0;
    
    // Вычисление суммы всех элементов
    for (int i = 0; i < m.rows; ++i) {
        for (int j = 0; j < m.cols; ++j) {
            sum += m.data[i][j];
        }
    }
    
    return sum;
}
//Транспонирование
Matrix matrix_transpose(Matrix m) {
    // Проверка на нулевой указатель данных матрицы
    if (m.data == nullptr) {
        throw std::invalid_argument("Matrix data is nullptr in matrix_transpose");
    }
    
    // Проверка корректности размеров матрицы
    if (m.rows <= 0 || m.cols <= 0) {
        throw std::invalid_argument("Matrix dimensions must be positive in matrix_transpose");
    }
    
    // Проверка каждой строки на nullptr
    for (int i = 0; i < m.rows; ++i) {
        if (m.data[i] == nullptr) {
            throw std::invalid_argument("Matrix row is nullptr in matrix_transpose");
        }
    }
    
    // Создаем результирующую матрицу с обратными размерами
    Matrix result;
    result.rows = m.cols;
    result.cols = m.rows;
    
    // Выделяем память для указателей на строки
    result.data = new double*[result.rows];
    if (result.data == nullptr) {
        throw std::bad_alloc();
    }
    
    try {
        // Выделяем память для каждой строки и выполняем транспонирование
        for (int i = 0; i < result.rows; ++i) {
            result.data[i] = new double[result.cols];
            if (result.data[i] == nullptr) {
                // Освобождаем ранее выделенную память в случае ошибки
                for (int j = 0; j < i; ++j) {
                    delete[] result.data[j];
                }
                delete[] result.data;
                throw std::bad_alloc();
            }
            
            // Заполняем транспонированную матрицу
            for (int j = 0; j < result.cols; ++j) {
                result.data[i][j] = m.data[j][i];
            }
        }
    } catch (...) {
        // Освобождаем память в случае любого исключения
        if (result.data != nullptr) {
            for (int i = 0; i < result.rows; ++i) {
                if (result.data[i] != nullptr) {
                    delete[] result.data[i];
                }
            }
            delete[] result.data;
        }
        throw;
    }
    
    return result;
}
