#include "ThreadPool.hpp"
#include <chrono>
#include <iostream>
#include <thread>
#include <mutex>

using namespace Threading::ThreadPool;

std::mutex cout_mutex;
void doWork(int a, int b, int range) {
    int result = 0;
    for (int i = 0; i < range; i++) {
        result += a;
        result += b;
    }

    std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    {
        std::lock_guard<std::mutex> lock(cout_mutex);
        std::cout << "Thread " << std::this_thread::get_id() << " " << "has as result " << result << std::endl;
    }
    
}

int main() {
    ThreadPool pool(-1);

    for (int i = 0; i < 80; i++) {
        int a = i + 5;
        int b = i + 10;
        int range = i + 3;

        pool.enqueue([a, b, range, i](){
            doWork(a, b, range);
        });
    }
    
}
