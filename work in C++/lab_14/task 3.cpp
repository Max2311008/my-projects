#include <iostream>

#ifdef _WIN32
#include <Windows.h>
#endif

template <typename T>
class Queue {
private:
    int capacity; // Ёмкость массива
    int head;     // Индекс первого элемента
    int count;    // Количество элементов
    T* data;      // Динамический массив

    // Вычисление индекса в кольцевой очереди
    int index(int offset) const {
        return (head + offset) % capacity;
    }

public:
    // Конструктор по умолчанию
    Queue() : capacity(5), head(0), count(0) {
        data = new T[capacity];

        std::cout << "Queue(): capacity=" << capacity
            << std::endl;
    }

    // Конструктор с параметром
    explicit Queue(int n) : head(0), count(0) {
        if (n <= 0) {
            std::cout << "Ошибка размера: используется ёмкость 5"
                << std::endl;
            n = 5;
        }

        capacity = n;
        data = new T[capacity];

        std::cout << "Queue(n): capacity=" << capacity
            << std::endl;
    }

    // Конструктор копирования (глубокая копия)
    Queue(const Queue& other)
        : capacity(other.capacity), head(0),
        count(other.count) {

        data = new T[capacity];

        for (int i = 0; i < count; i++) {
            data[i] = other.data[other.index(i)];
        }

        std::cout << "Queue(copy): size=" << count
            << std::endl;
    }

    // Оператор копирующего присваивания
    Queue& operator=(const Queue& other) {
        if (this != &other) {
            T* temp = new T[other.capacity];

            for (int i = 0; i < other.count; i++) {
                temp[i] = other.data[other.index(i)];
            }

            delete[] data;

            data = temp;
            capacity = other.capacity;
            head = 0;
            count = other.count;
        }

        return *this;
    }

    // Деструктор
    ~Queue() {
        std::cout << "~Queue(): size=" << count
            << std::endl;

        delete[] data;
    }

    // Проверка очереди на пустоту
    bool isEmpty() const {
        return count == 0;
    }

    // Получение количества элементов
    int size() const {
        return count;
    }

    // Добавление элемента в конец очереди
    void enqueue(const T& value) {
        if (count == capacity) {
            std::cout << "Ошибка: Очередь заполнена"
                << std::endl;
            return;
        }

        data[index(count)] = value;
        count++;
    }

    // Удаление первого элемента
    T dequeue() {
        if (isEmpty()) {
            std::cout << "Ошибка dequeue: Очередь пуста"
                << std::endl;
            return T();
        }

        T value = data[head];

        head = index(1);
        count--;

        return value;
    }

    // Получение первого элемента без удаления
    T front() const {
        if (isEmpty()) {
            std::cout << "Ошибка front: Очередь пуста"
                << std::endl;
            return T();
        }

        return data[head];
    }

    // Вывод очереди
    void print() const {
        for (int i = 0; i < count; i++) {
            std::cout << data[index(i)] << " ";
        }

        std::cout << std::endl;
    }
};

// Передача очереди по значению
void printByValue(Queue<int> q) {
    std::cout << "Передача по значению: ";
    q.print();
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    // Создание очередей
    Queue<int> empty;
    Queue<int> q(3);

    // Заполнение очереди
    q.enqueue(10);
    q.enqueue(20);
    q.enqueue(30);

    // Удаление первого элемента
    std::cout << "Удалён: " << q.dequeue()
        << std::endl;

    // Демонстрация кольцевой очереди
    q.enqueue(40);

    std::cout << "Кольцевая очередь: ";
    q.print();

    // Вызов конструктора копирования
    Queue<int> copy = q;

    // Изменение копии
    copy.dequeue();
    copy.enqueue(50);

    std::cout << "Оригинал: ";
    q.print();

    std::cout << "Копия: ";
    copy.print();

    // Проверка методов front() и size()
    std::cout << "Первый элемент: " << q.front()
        << std::endl;

    std::cout << "Размер: " << q.size()
        << std::endl;

    // Копирование при передаче в функцию
    printByValue(q);

    // Проверка оператора присваивания
    empty = q;
    empty.dequeue();

    std::cout << "Присвоенная очередь: ";
    empty.print();

    // Проверка переполнения
    q.enqueue(60);

    // Проверка пустой очереди
    Queue<int> test;

    if (test.isEmpty()) {
        test.front();
        test.dequeue();
    }

    // Проверка некорректного размера
    {
        Queue<int> bad(-1);
    }

    std::cout << "Конец main" << std::endl;

    return 0;
}
