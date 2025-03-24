#include "OneLinkedList.h"

template<typename T>
void OneLinkedList<T>::push_back(T new_data)
{
    std::shared_ptr< Object<T> > ob = std::make_shared< Object<T> >();
    ob->data = new_data;
    ob->next = nullptr;

    if(head == nullptr && tail == nullptr)
    {
        this->head = ob;
        this->tail = ob;
    }
    else
    {
        this->tail->next = ob;
        this->tail = ob;
    }
}

template<typename T>
void OneLinkedList<T>::push_front(T new_data)
{
    std::shared_ptr< Object<T> > ob = std::make_shared< Object<T> >();
    ob->data = new_data;
    ob->next = nullptr;

    if(head == nullptr && tail == nullptr)
    {
        this->head = ob;
        this->tail = ob;
    }
    else
    {
        ob->next = this->head;
        this->head = ob;
    }
}

template<typename T>
void OneLinkedList<T>::pop_back()
{
    if(head == tail)
    {
        head = nullptr;
        tail = nullptr;
    }
    else{
        std::shared_ptr< Object<T>> tmp = this->get_head();
        while(tmp->next != tail)
            tmp = tmp->get_next();
        tmp->next = nullptr;
        tail = tmp;
    }
}

template<typename T>
void OneLinkedList<T>::pop_front()
{
    if(head == tail)
    {
        head = nullptr;
        tail = nullptr;
    }
    else{
        std::shared_ptr< Object<T> > tmp = this->get_head();
        tmp = tmp->get_next();

        head->next = nullptr;
        head = tmp;
    }
}

template<typename T>
T& OneLinkedList<T>::operator[](int index)
{
    if(index < 0)
        throw LinkedListIndexError("Invalid element index.");
    int k = 0;
    std::shared_ptr< Object<T> > tmp = this->get_head();
    while(tmp){
        if(k == index)
            return tmp->data;
        k++;
        tmp = tmp->get_next();
    }
    
    throw LinkedListIndexError("Invalid element index.");
}