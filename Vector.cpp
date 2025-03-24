#include <iostream>
#include "Vector.h"

template< typename T>
void Vector<T>::resize_array(size_t new_length)
{
    while(capacity_c <= new_length)
        this->capacity_c *= 2;

    T* new_data = new T[this->capacity_c];

    for(int i = 0; i < this->length; i++)
        new_data[i] = this->data[i];

    delete[] this->data;
    this->data = new_data;
}


template<typename T>
void Vector<T>::push_back(T value)
{
    if(length == 0)
        data = new T[capacity_c];
    if(length == capacity_c)
        this->resize_array(length * 2);
    this->data[length++] = value;
}

template<typename T>
void Vector<T>::push_front(T value)
{
    if(length == 0){
        data = new T[capacity_c];
        data[0] = value;
        return;
    }
    if(length == capacity_c)
        this->resize_array(length * 2);
    
    T* new_data = new T[++this->length];
    for(int i = 0; i < this->length; i++)
    {
        if(i == 0)
            new_data[i] = value;
        else
            new_data[i] = this->data[i-1];
    }

    delete[] data;
    data = new_data;
}

template<typename T>
void Vector<T>::pop_back()
{
    if(this->length == 0 ) return;
    this->length -= 1;
}

template<typename T>
void Vector<T>::pop_front()
{
    if(this->length == 0) return;

    T* new_data = new T[this->length - 1];
    this->length -= 1;

    for(int i = 0; i < this->length; i++)
        new_data[i] = this->data[i + 1];
    delete[] data;
    data = new_data;
}

template<typename T>
void Vector<T>::insert(int index, T val)
{
    if(index < 0 || index > length)
        throw VectorIndexError("Invalid element index."); 
    if(this->length == capacity_c)
        this->resize_array(this->length * 2);
    if(index == 0)
    {
        this->push_front(val);
        return;
    }
    if(index == length)
    {
        this->push_back(val);
        return;
    }

    T* new_data = new T[this->length + 1];
    this->length += 1;

    for(int i = 0; i < this->length; i++)
    {
        if(i < index)
            new_data[i] = this->data[i];
        else if(i == index)
            new_data[i] = val;
        else
            new_data[i] = this->data[i-1];
    }
    delete[] data;
    data = new_data;             
}

template<typename T>
void Vector<T>::remove(int index)
{
    if(index < 0 || index >= length)
        throw VectorIndexError("Invalid element index."); 

    if(length == 0) return;
    T* new_data = new T[this->length - 1];

    if(index == 0)
    {
        this->pop_front();
        return;
    }
    if(index == length-1)
    {
        this->pop_back();
        return;
    }

    for(int i = 0; i < this->length; i++)
    {
        if(i < index)
            new_data[i] = this->data[i];
        else if(i == index)
            continue;
        else
            new_data[i-1] = this->data[i];
    }

    this->length -= 1;

    delete[] data;
    data = new_data;
}