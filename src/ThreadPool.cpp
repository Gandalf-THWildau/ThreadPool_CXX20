#include "ThreadPool.hpp"
#include <functional>
#include <mutex>
#include <thread>


namespace Threading::ThreadPool {
    ThreadPool::ThreadPool(int threads) : stop(false) {
        int n_threads = threads;
        if (n_threads <= 0) {
            n_threads = std::thread::hardware_concurrency();
            if (n_threads == 0) {
                n_threads = 1;
            }
        }

        for (int i = 0; i < n_threads; i++) {
            workers.emplace_back([this]{
                while(true) {
                    std::function<void()> task;

                    {
                        std::unique_lock<std::mutex> lock(this->queue_mutex);
                        this->condition.wait(lock, [this]{
                            return this->stop || !this->tasks.empty();
                        });
                        if (this->stop && this->tasks.empty())
                            return;
                        task = std::move(this->tasks.front());
                        this->tasks.pop();
                    }

                    task();
                }
            });
        }

    }

    void ThreadPool::enqueue(std::function<void()> task) {
        {
            std::unique_lock<std::mutex> lock(queue_mutex);
            tasks.push(std::move(task));    
        }

        condition.notify_one();
        
    }

    int ThreadPool::getThreadsAmount() {
        return workers.size();
    }

    ThreadPool::~ThreadPool() {
        {
            std::unique_lock<std::mutex> lock(queue_mutex);
            stop = true;
        }

        condition.notify_all();

        for (std::thread &worker : workers) {
            if (worker.joinable()) {
                worker.join();
            }
        }
    }
}
