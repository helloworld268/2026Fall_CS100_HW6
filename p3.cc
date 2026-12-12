#ifndef DYNARRAY_HPP
#define DYNARRAY_HPP

// Adapt your Dynarray from HW5 as described in the handout.
#include <cstddef>
#include <stdexcept>
#include <algorithm>
#include <ostream>
#include <type_traits>
#include <iterator>
template <typename T>
class Dynarray
{
    static_assert(!std::is_reference_v<T>, "Dynarray element type must not be a reference");
    static_assert(!std::is_const_v<T> && !std::is_volatile_v<T>,
                  "Dynarray element type must not be const or volatile");

public:
    using size_type = std::size_t;
    using value_type = T;
    using pointer = T *;
    using reference = T &;
    using const_pointer = const T *;
    using const_reference = const T &;
    using iterator = pointer;
    using const_iterator = const_pointer;
    using difference_type = std::ptrdiff_t;
    using reverse_iterator = std::reverse_iterator<iterator>;
    using const_reverse_iterator = std::reverse_iterator<const_iterator>;

private:
    size_type size_;
    pointer data_;

public:
    Dynarray() : size_(0), data_(nullptr) {}
    size_type size() const
    {
        return size_;
    }
    bool empty() const
    {
        return size_ == 0;
    }
    explicit Dynarray(size_type n) : size_(n), data_(n == 0 ? nullptr : new value_type[n]{}) {}
    ~Dynarray()
    {
        delete[] data_;
    }
    Dynarray(size_type n, const_reference x) : size_(n), data_(n == 0 ? nullptr : new value_type[n])
    {
        for (size_type i = 0; i < n; ++i)
        {
            data_[i] = x;
        }
    }
    reference at(size_type index)
    {
        if (index >= size_)
        {
            throw std::out_of_range{"Dynarray index out of range!"};
        }
        return data_[index];
    }
    const_reference at(size_type index) const
    {
        if (index >= size_)
        {
            throw std::out_of_range{"Dynarray index out of range!"};
        }
        return data_[index];
    }
    template <typename ForwardIter,
              typename = std::enable_if_t<std::is_base_of_v<std::forward_iterator_tag, typename std::iterator_traits<ForwardIter>::iterator_category>>>

    Dynarray(ForwardIter begin, ForwardIter end) : size_(static_cast<size_type>(std::distance(begin, end))),
                                                   data_(size_ == 0 ? nullptr : new value_type[size_]{})
    {
        for (size_type i = 0; i < size_; ++i)
        {
            data_[i] = *begin;
            begin++;
        }
    }
    Dynarray(const Dynarray &other) : size_(other.size_), data_(size_ == 0 ? nullptr : new value_type[size_]{})
    {
        for (size_type i = 0; i < size_; ++i)
        {
            data_[i] = other.data_[i];
        }
    }
    Dynarray &operator=(const Dynarray &other)
    {
        if (this == &other)
        {
            return *this;
        }
        pointer new_data = (other.size_ == 0 ? nullptr : new value_type[other.size_]);
        for (size_type i = 0; i < other.size_; ++i)
        {
            new_data[i] = other.data_[i];
        }
        delete[] data_;
        data_ = new_data;
        size_ = other.size_;
        return *this;
    }
    Dynarray(Dynarray &&other) noexcept
        : size_(other.size_), data_(other.data_)
    {
        other.size_ = 0;
        other.data_ = nullptr;
    }
    Dynarray &operator=(Dynarray &&other) noexcept
    {
        if (this == &other)
        {
            return *this;
        }
        delete[] data_;
        size_ = other.size_;
        data_ = other.data_;
        other.size_ = 0;
        other.data_ = nullptr;
        return *this;
    }
    reference operator[](size_type index)
    {
        return data_[index];
    }
    const_reference operator[](size_type index) const
    {
        return data_[index];
    }
    iterator begin()
    {
        return data_;
    }
    iterator end()
    {
        return size_ == 0 ? data_ : data_ + size_;
    }
    const_iterator begin() const
    {
        return data_;
    }
    const_iterator end() const
    {
        return size_ == 0 ? data_ : data_ + size_;
    }
    const_iterator cbegin() const
    {
        return begin();
    }
    const_iterator cend() const
    {
        return end();
    }
    reverse_iterator rbegin()
    {
        return reverse_iterator(end());
    }
    reverse_iterator rend()
    {
        return reverse_iterator(begin());
    }
    const_reverse_iterator rbegin() const
    {
        return const_reverse_iterator(end());
    }
    const_reverse_iterator rend() const
    {
        return const_reverse_iterator(begin());
    }
    const_reverse_iterator crbegin() const
    {
        return rbegin();
    }
    const_reverse_iterator crend() const
    {
        return rend();
    }
    bool operator==(const Dynarray &other) const
    {
        return std::equal(
            data_, data_ + size_, other.data_, other.data_ + other.size_);
    }
    bool operator<(const Dynarray &other) const
    {
        return std::lexicographical_compare(
            data_, data_ + size_, other.data_, other.data_ + other.size_);
    }
    bool operator!=(const Dynarray &other) const
    {
        return !(*this == other);
    }
    bool operator>(const Dynarray &other) const
    {
        return (other < *this);
    }
    bool operator<=(const Dynarray &other) const
    {
        return !(*this > other);
    }
    bool operator>=(const Dynarray &other) const
    {
        return !(*this < other);
    }
};
template <typename ForwardIter>
Dynarray(ForwardIter, ForwardIter)
    -> Dynarray<typename std::iterator_traits<ForwardIter>::value_type>;

template <typename T>
inline std::ostream &operator<<(std::ostream &os, const Dynarray<T> &a)
{
    os << '[';
    for (typename Dynarray<T>::size_type i = 0; i < a.size(); ++i)
    {
        if (i != 0)
        {
            os << ", ";
        }
        os << a[i];
    }
    os << ']';
    return os;
}
#endif
