#ifndef _VECTOR_H_
#define _VECTOR_H_

template<typename T>
class Vector
{
    size_t length{0};
    size_t capacity_c{8};
    T* data{nullptr};

    void resize_array(size_t new_length);

    class Item
    {
        Vector* ptr{nullptr};
        int index{-1};
    public:
        Item(Vector* tmp, int index) : ptr(tmp), index(index)
            { }

        T& operator = (T value)
        {
            if(index < 0 || index > ptr->length)
                throw VectorIndexError("Invalid element index.");
            ptr->data[index] = value;
            return ptr->data[index];
        }

        operator T()
        {
            if(index < 0 || index > ptr->length)
                throw VectorIndexError("Invalid element index.");
            return ptr->data[index];
        }
    };

public:
    Vector() = default;
    Vector(const Vector& other) 
    {
        this->data = new T[other.capacity_c];
        this->length = other.length;
        this->capacity_c = other.capacity_c;
        for(int i = 0; i < other.length; i++)
            this->data[i] = other.data[i];
    }

    const Vector& operator += (const Vector& other)
    {
        if(this->length + other.length >= this->capacity_c)
            this->resize_array(this->length + other.length);
        for(int i = 0; i < other.length; i++)
        {
            push_back(other.data[i]);
        }
        return *this;
    }
    Vector operator + (const Vector& other)
    {
        Vector vt(*this);
        vt += other;
        return vt;
    }
    void push_back(T value);
    void push_front(T value);
    void pop_back();
    void pop_front();
    Item operator[](int index)
    {
        return Item(this, index);
    }
    void insert(int index, T val);
    void remove(int index);
    bool empty()
    {
        if(length == 0) return true;
        return false;
    }

    void clear()
    {
        delete[] data;
        length = 0;
        capacity_c = 8;
    }

    size_t size() { return length;}
    size_t capacity() { return capacity_c;}
};



#endif