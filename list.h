
#ifndef CPPCOMMON_CONTAINERS_LIST_H
#define CPPCOMMON_CONTAINERS_LIST_H

template <typename T>
class List
{
public:
    // Standard container type definitions
    typedef T value_type;
    typedef value_type& reference;
    typedef const value_type& const_reference;
    typedef value_type* pointer;
    typedef const value_type* const_pointer;
    typedef ptrdiff_t difference_type;
    typedef size_t size_type;

    //! List node
    struct Node
    {
        T* next;    //!< Pointer to the next list node
        T* prev;    //!< Pointer to the previous list node

        Node() : next(nullptr), prev(nullptr) {}
    };

    List() noexcept : _size(0), _front(nullptr), _back(nullptr) {}
    template <class InputIterator>
    List(InputIterator first, InputIterator last) noexcept;
    List(const List&) noexcept = default;
    List(List&&) noexcept = default;
    ~List() noexcept = default;

    List& operator=(const List&) noexcept = default;
    List& operator=(List&&) noexcept = default;

    //! Check if the list is not empty
    explicit operator bool() const noexcept { return !empty(); }

    //! Is the list empty?
    bool empty() const noexcept { return _front == nullptr; }

    //! Get the list size
    size_t size() const noexcept { return _size; }

    //! Get the front list item
    T* front() noexcept { return _front; }
    const T* front() const noexcept { return _front; }
    //! Get the back list item
    T* back() noexcept { return _back; }
    const T* back() const noexcept { return _back; }

private:
    size_t _size;   // List size
    T* _front;      // List front node
    T* _back;       // List back node

};

#include "list.inl"
# endif 