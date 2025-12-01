#include <algorithm>
#include <cstdint>
#include <memory>
#include <print>
#include <stdexcept>

// Implement your own version of a vector with the following methods:

//     push_back – Adds an element to the back.
//     at – Retrieves an element by index.
//     getSize – Gets the size of the container.
//     getCapacity – Gets the capacity of the container.
//     shrinkToFit – Shrinks the capacity to equal the size of the container.
//     pop_back – Removes the last element in the container. Will never be called on an empty container.

// Requirements

//     Do not worry about memory alignment or advanced optimizations.
//     Do not use std::vector in your getcracked::vector implementation — we will detect cheating.
//     Your vector's capacity must start at 1.
//     The capacity should triple every time it is reached.

// Note: If you default construct new objects as you expand capacity, you will fail a test.
// Expanding capacity should not default construct new objects — that's not how vector works.

namespace getcracked
{
template <typename Element>
class vector
{
public:
    vector()
        : begin_{ allocator_.allocate(INITIAL_CAPACITY) }
        , end_{ begin_ + INITIAL_CAPACITY }
    {
    }

    ~vector()
    {
        deallocate_all();
    }

public:
    void push_back(Element element)
    {
        if ((size_ + 1) == get_capacity())
        {
            reallocate(std::max(size_ + 1, get_capacity() * CAPACITY_MULTIPLIER));
        }

        std::construct_at(begin_ + size_, std::move(element));
        ++size_;
    }

    const Element& at(std::size_t index) const
    {
        [[unlikely]] if (index >= size_)
        {
            throw std::out_of_range("Index" + std::to_string(index) + "is out of range");
        }

        return begin_[index];
    }

    inline std::size_t get_size() const
    {
        return size_;
    }

    inline std::size_t get_capacity() const
    {
        return end_ - begin_;
    }

    void shrink_to_fit()
    {
        reallocate(size_);
    }

    inline void pop_back()
    {
        [[unlikely]] if (size_ == 0)
        {
            return;
        }

        std::destroy_at(begin_ + --size_);
    }

private:
    void deallocate_all()
    {
        for (Element* ptr{ begin_ }; ptr != begin_ + size_; ++ptr)
        {
            ptr->~Element();
        }

        if (begin_) allocator_.deallocate(begin_, get_capacity());
    }

    void reallocate(uint32_t new_capacity)
    {
        Element* new_begin      = allocator_.allocate(new_capacity);
        Element* new_end        = new_begin + new_capacity;
        Element* new_begin_iter = new_begin;

        for (Element* begin_iter{ begin_ }; begin_iter != begin_ + size_; ++begin_iter)
        {
            std::construct_at(new_begin_iter, std::move(*begin_iter));
            begin_iter->~Element();
            ++new_begin_iter;
        }

        allocator_.deallocate(begin_, get_capacity());

        begin_ = new_begin;
        end_   = new_end;
    }

private:
    constexpr static uint32_t INITIAL_CAPACITY{ 1 };
    constexpr static uint32_t CAPACITY_MULTIPLIER{ 3 };
    [[no_unique_address]] std::allocator<Element> allocator_{};
    uint64_t size_{};
    Element* begin_{};
    Element* end_{};
};

}  // namespace getcracked

struct Test
{
    Test()
    {
        std::println("Constructor called");
    }

    ~Test()
    {
        std::println("Destructor called");
    }
};

int main()
{
    getcracked::vector<int> vec{};

    vec.push_back(1);

    std::println("Size: {}", vec.get_size());
    std::println("Capacity: {}", vec.get_capacity());

    std::println("vec size: {}", sizeof(getcracked::vector<int>));

    return 0;
}
