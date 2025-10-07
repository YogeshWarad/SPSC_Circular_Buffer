#pragma once
#include <atomic>
#include <vector>
#include <optional>
#include <cassert>

template<typename T>
class SpscCircularBuffer 
{
public:
    explicit SpscCircularBuffer(size_t capacity)
        : m_capacity(capacity + 1),
          m_buffer(m_capacity),
          m_head(0),
          m_tail(0) 
          {
             assert(capacity > 0);
          }

    SpscCircularBuffer(const SpscCircularBuffer&) = delete;
    SpscCircularBuffer& operator=(const SpscCircularBuffer&) = delete;

    bool push(const T& item) 
    {
        const auto tail = m_tail.load(std::memory_order_relaxed);
        const auto next_tail = increment(tail);

        if (next_tail == m_head.load(std::memory_order_acquire)) 
        {
            return false; // full
        }

        m_buffer[tail] = item;
        m_tail.store(next_tail, std::memory_order_release);
        return true;
    }

    std::optional<T> pop() 
    {
        const auto head = m_head.load(std::memory_order_relaxed);
        if (head == m_tail.load(std::memory_order_acquire)) 
        {
            return std::nullopt; // empty
        }

        T item = m_buffer[head];
        m_head.store(increment(head), std::memory_order_release);
        return item;
    }

    bool empty() const 
    {
        return m_head.load(std::memory_order_acquire) ==
               m_tail.load(std::memory_order_acquire);
    }

    bool full() const 
    {
        const auto next_tail = increment(m_tail.load(std::memory_order_relaxed));
        return next_tail == m_head.load(std::memory_order_acquire);
    }

    size_t capacity() const 
    { 
        return m_capacity - 1; 
    }

private:
    size_t increment(size_t idx) const noexcept 
    {
        return (idx + 1) % m_capacity;
    }

    const size_t m_capacity;
    std::vector<T> m_buffer;
    std::atomic<size_t> m_head;
    std::atomic<size_t> m_tail;
};
