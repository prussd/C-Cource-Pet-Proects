#include <LinkedList.h>

template< typename T>
void LinkedList<T>::push_back(T new_data)
{
    std::shared_ptr<Object <T> > ob = std::make_shared<Object<T>>();
    ob->data = new_data;
    ob->next = nullptr;


    if(this->head == nullptr && this->tail == nullptr)
    {
        ob->prev = nullptr;
        this->head = ob;
        this->tail = ob;
    }
    else
    {
        ob->prev = this->tail;
        this->tail->next = ob;
        this->tail = ob;
    }
}

template< typename T>
void LinkedList<T>::push_front(T new_data)
{
    std::shared_ptr<Object <T> > ob = std::make_shared<Object<T>>();
    ob->data = new_data;
    ob->prev = nullptr;

    if(this->head == nullptr && this->tail == nullptr)
    {
        ob->next = nullptr;
        this->head = ob;
        this->tail = ob;
    }
    else
    {
        this->head->prev = ob;
        ob->next = this->head;
        this->head = ob;
    }
}

template<typename T>
void LinkedList<T>::pop_back()
{
    if(head == tail)
    {
        this->head = nullptr;
        this->tail = nullptr;
    }
    else
    {
        std::shared_ptr< Object<T> > tmp = this->tail->prev;
        this->tail->prev = nullptr;
        this->tail = tmp;
        this->tail->next = nullptr;
    }
}

template< typename T>
void LinkedList<T>::pop_front()
{
    if(head == tail)
    {
        this->head = nullptr;
        this->tail = nullptr;
    }
    else
    {
        std::shared_ptr< Object<T> > tmp = this->head->next;
        this->head->next = nullptr;
        this->head = tmp;
        this->head->prev = nullptr;
    }
}

template<typename T>
void LinkedList<T>::remove(int index)
{
    if(index < 0)
        throw LinkedListIndexError("Invalid element index.");
    if(index == 0)
        this->pop_front();
    else{
        int k = 0;
        std::shared_ptr< Object<T> > tmp = this->head;
        while(k < index && tmp)
        {
            tmp = tmp->next;
            k++;
        }

        if(k == index)
        {
            if(!tmp)
            {
                this->pop_back();
            }
            else
            {
                tmp->prev->next = tmp->next;
                tmp->prev = nullptr;
                tmp->next = nullptr;
            }
        }
        else
            throw LinkedListIndexError("Invalid element index.");
    }
}

template<typename T>
void LinkedList<T>::insert(int index, T new_data) {
    if (index < 0) {
        throw LinkedListIndexError("Invalid element index.");
    }

    // Вставка в начало списка
    if (index == 0) {
        push_front(new_data);
        return;
    }

    // Поиск позиции для вставки
    int k = 0;
    std::shared_ptr<Object<T>> current = head;
    std::shared_ptr<Object<T>> previous = nullptr;

    // Проходим по списку, пока не достигнем нужного индекса или конца
    while (current && k < index) {
        previous = current;
        current = current->next;
        k++;
    }

    // Если индекс превышает длину списка
    if (k < index) {
        throw LinkedListIndexError("Invalid element index.");
    }

    // Вставка в конец списка (индекс равен длине списка)
    if (!current) {
        push_back(new_data);
        return;
    }

    // Вставка в середину списка
    std::shared_ptr<Object<T>> newNode = std::make_shared<Object<T>>();
    newNode->data = new_data;

    newNode->prev = previous;
    newNode->next = current;

    if (previous) {
        previous->next = newNode;
    } else {
        // Если previous == nullptr, это возможно только при index == 0 (уже обработано)
        head = newNode;
    }

    current->prev = newNode;
}

template<typename T>
T& LinkedList<T>::operator[](int index)
{
    if(index < 0)
        throw LinkedListIndexError("Invalid element index.");

    int k = 0;
    std::shared_ptr< Object<T> > tmp = this->head;

    while(k <= index && tmp)
    {
        if(k == index)
            return tmp->data;
        tmp = tmp->get_next();
        k++;
    }

    throw LinkedListIndexError("Invalid element index.");
}