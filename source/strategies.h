#pragma once
#include <cstddef>

template <typename T>
class Fixed_size_strategy {
public:
    static size_t define_block_size() {
        //Похожая стратегия в GCC
        const size_t target_bytes = 512;
        size_t max_elements = target_bytes / sizeof(T);
        return (max_elements > 0) ? max_elements : 1;
    }
};
