#ifndef _LINKEDLIST_H_
#define _LINKEDLIST_H_

template<typename T>
struct Object
{
    T data;
    std::shared_ptr< Object<T> > next;
    std::shared_ptr< Object<T> > prev;

    T get_data() { return data;}
    std::shared_ptr< Object<T> > get_next() { return next;}
    std::shared_ptr< Object<T> > get_prev() { return prev;}
};

template<typename T>
class LinkedList
{
    std::shared_ptr< Object<T> > head{nullptr};
    std::shared_ptr< Object<T> > tail{nullptr};
public:
    void push_back(T new_data);
    void push_front(T new_data);
    void pop_back();
    void pop_front();
    void remove(int index);
    void insert(int index, T new_data);
    T& operator[](int index);

    std::shared_ptr< Object<T> > get_tail() { return tail;}
    std::shared_ptr< Object<T> > get_head() { return head;}
};



#endif