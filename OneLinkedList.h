#ifndef _ONELINKEDLIST_H_
#define _ONELINKEDLIST_H_

template<typename T>
struct Object
{
    T data;
    std::shared_ptr< Object<T> > next;

    T get_data() { return data;}
    std::shared_ptr< Object<T> > get_next() { return next;}
};

template<typename T>
class OneLinkedList
{
    std::shared_ptr< Object<T> > head{nullptr};
    std::shared_ptr< Object<T> > tail {nullptr};
public:
    void push_back(T new_data);
    void push_front(T new_data);
    void pop_back();
    void pop_front();
    T& operator[](int index);

    std::shared_ptr<Object<T>> get_head()
        { return head;}
};


#endif