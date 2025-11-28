#pragma once
#include <condition_variable>
#include <cstddef>
#include <functional>
#include <mutex>
#include <queue>
#include <thread>
#include <vector>

namespace Threading::ThreadPool {

    class ThreadPool {
        private:
        std::vector<std::thread> workers;
        std::queue<std::function<void()>> tasks;
        std::mutex queue_mutex;
        std::condition_variable condition;
        bool stop;

        public:
        ThreadPool(int threads = -1);
        ~ThreadPool();

        void enqueue(std::function<void()> task);

        int getThreadsAmount();
    };

}
