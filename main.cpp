#include "SpscCircularBuffer.h"
#include <iostream>
#include <thread>
#include <optional>

int main() 
{
    SpscCircularBuffer<int> buffer(8);

    std::thread producer([&]() {
        for (int i = 0; i < 20; i++) {
            while (!buffer.push(i)) {
                // buffer full, spin
            }
            std::cout << "Produced: " << i << std::endl;
        }
    });

    std::thread consumer([&]() 
    {
        for (int i = 0; i < 20; i++) 
        {
            std::optional<int> val;
            while (!(val = buffer.pop())) {
                // buffer empty, spin
            }
            std::cout << "Consumed: " << *val << std::endl;
        }
    });

    producer.join();
    consumer.join();
    return 0;
}
