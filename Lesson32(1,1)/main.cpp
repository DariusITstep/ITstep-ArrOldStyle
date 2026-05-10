#include <iostream>
#include "ArrUltra.h"

int main()
{
    std::cout << "===== BASIC CONSTRUCTION =====\n";

    Array<int> a;
    std::cout << "Empty size: " << a.GetSize() << "\n";

    Array<int> b(5);
    std::cout << "Size after param ctor: " << b.GetSize() << "\n";

    for (int i = 0; i < b.GetSize(); i++)
        b[i] = i + 1;

    std::cout << "\n===== OPERATOR [] =====\n";
    for (int i = 0; i < b.GetSize(); i++)
        std::cout << b[i] << " ";
    std::cout << "\n";

    std::cout << "\n===== ADD =====\n";
    b.Add(100);
    b.Add(200);

    for (int i = 0; i < b.GetSize(); i++)
        std::cout << b[i] << " ";
    std::cout << "\n";

    std::cout << "\n===== INSERT AT =====\n";
    b.InsertAt(2, 999);

    for (int i = 0; i < b.GetSize(); i++)
        std::cout << b[i] << " ";
    std::cout << "\n";

    std::cout << "\n===== REMOVE AT =====\n";
    b.RemoveAt(2);

    for (int i = 0; i < b.GetSize(); i++)
        std::cout << b[i] << " ";
    std::cout << "\n";

    std::cout << "\n===== APPEND =====\n";
    Array<int> c(3);
    c[0] = 7;
    c[1] = 8;
    c[2] = 9;

    b.Append(c);

    for (int i = 0; i < b.GetSize(); i++)
        std::cout << b[i] << " ";
    std::cout << "\n";

    std::cout << "\n===== COPY / MOVE =====\n";
    Array<int> copy = b;

    Array<int> moved = std::move(copy);

    std::cout << "Moved size: " << moved.GetSize() << "\n";

    std::cout << "\n===== FREE EXTRA =====\n";
    moved.FreeExtra();

    std::cout << "Capacity trimmed (logic test done)\n";

    std::cout << "\n===== REMOVE ALL =====\n";
    moved.RemoveAll();

    std::cout << "Size after remove all: " << moved.GetSize() << "\n";

    return 0;
}