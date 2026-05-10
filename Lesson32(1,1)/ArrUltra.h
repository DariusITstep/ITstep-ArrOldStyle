#pragma once
#include <iostream>

template <typename T>
class Array {
private:

    T* data;

    int size;
    int capacity;

public:

    // =========================
    // CONSTRUCTORS / DESTRUCTOR
    // =========================

    Array()
    {
        data = nullptr;

        size = 0;
        capacity = 0;
    }

    explicit Array(int size)
    {
        size = (size < 0) ? 0 : size;

        this->size = size;
        capacity = size;

        data = (capacity > 0) ? new T[capacity] : nullptr;
    }

    Array(const Array<T>& other)
    {
        size = other.size;
        capacity = other.capacity;

        data = (capacity > 0) ? new T[capacity] : nullptr;

        for (int i = 0; i < size; i++)
            data[i] = other.data[i];
    }

    Array(Array<T>&& other) noexcept
    {
        data = other.data;

        size = other.size;
        capacity = other.capacity;

        other.data = nullptr;

        other.size = 0;
        other.capacity = 0;
    }

    ~Array()
    {
        delete[] data;
    }



    // =========================
    // COPY ASSIGNMENT
    // =========================

    Array<T>& operator=(const Array<T>& other)
    {
        if (this == &other)
            return *this;

        delete[] data;

        size = other.size;
        capacity = other.capacity;

        data = (capacity > 0) ? new T[capacity] : nullptr;

        for (int i = 0; i < size; i++)
            data[i] = other.data[i];

        return *this;
    }



    // =========================
    // MOVE ASSIGNMENT
    // =========================

    Array<T>& operator=(Array<T>&& other) noexcept
    {
        if (this == &other)
            return *this;

        delete[] data;

        data = other.data;

        size = other.size;
        capacity = other.capacity;

        other.data = nullptr;

        other.size = 0;
        other.capacity = 0;

        return *this;
    }



    // =========================
    // GET SIZE
    // =========================

    int GetSize() const
    {
        return size;
    }



    // =========================
    // IS EMPTY
    // =========================

    bool IsEmpty() const
    {
        return size == 0;
    }



    // =========================
    // GET UPPER BOUND
    // =========================

    int GetUpperBound() const
    {
        return size - 1;
    }



    // =========================
    // REMOVE ALL
    // =========================

    void RemoveAll()
    {
        delete[] data;

        data = nullptr;

        size = 0;
        capacity = 0;
    }



    // =========================
    // FREE EXTRA
    // =========================

    void FreeExtra()
    {
        if (size == capacity)
            return;

        if (size == 0)
        {
            RemoveAll();
            return;
        }

        T* buffer = new T[size];

        for (int i = 0; i < size; i++)
            buffer[i] = data[i];

        delete[] data;

        data = buffer;

        capacity = size;
    }



    // =========================
    // SET SIZE
    // =========================

    void SetSize(int newSize, int grow = 1)
    {
        if (newSize < 0)
            return;

        if (newSize <= capacity)
        {
            size = newSize;
            return;
        }

        int newCapacity = capacity;

        if (grow < 1)
            grow = 1;

        while (newCapacity < newSize)
            newCapacity += grow;

        if (newCapacity == 0)
            newCapacity = grow;

        T* buffer = new T[newCapacity];

        for (int i = 0; i < size; i++)
            buffer[i] = data[i];

        delete[] data;

        data = buffer;

        capacity = newCapacity;

        size = newSize;
    }



    // =========================
    // GET AT
    // =========================

    T& GetAt(int index)
    {
        return data[index];
    }

    const T& GetAt(int index) const
    {
        return data[index];
    }


    // =========================
    // SET AT
    // =========================

    void SetAt(int index, const T& value)
    {
        if (index >= 0 && index < size)
            data[index] = value;
    }



    // =========================
    // OPERATOR []
    // =========================

    T& operator[](int index)
    {
        return data[index];
    }

    const T& operator[](int index) const
    {
        return data[index];
    }



    // =========================
    // ADD
    // =========================

    int Add(const T& value)
    {
        SetSize(size + 1);

        data[size - 1] = value;

        return size - 1;
    }



    // =========================
    // APPEND
    // =========================

    void Append(const Array<T>& other)
    {
        int oldSize = size;

        SetSize(size + other.size);

        for (int i = 0; i < other.size; i++)
            data[oldSize + i] = other.data[i];
    }



    // =========================
    // GET DATA
    // =========================

    T* GetData()
    {
        return data;
    }

    const T* GetData() const
    {
        return data;
    }



    // =========================
    // INSERT AT
    // =========================

    void InsertAt(int index, const T& value)
    {
        if (index < 0 || index > size)
            return;

        SetSize(size + 1);

        for (int i = size - 1; i > index; i--)
            data[i] = data[i - 1];

        data[index] = value;
    }



    // =========================
    // REMOVE AT
    // =========================

    void RemoveAt(int index)
    {
        if (index < 0 || index >= size)
            return;

        for (int i = index; i < size - 1; i++)
            data[i] = data[i + 1];

        size--;
    }
};