#include <iostream>
#include <vector>
#include <queue>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <functional>

class TaskScheduler
{
public:
    TaskScheduler(size_t numThreads) : stop(false)
    {
        for (size_t i = 0; i < numThreads; i++)
        {
            workers.emplace_back([this]
                                 {
                while(true){
                    std :: function<void()> task;
                    {
                        std::unique_lock<std::mutex> lock(this -> queue_mutex);

                        this -> condition.wait(lock, [this]{
                            return this -> stop || !this -> tasks.empty();
                        });

                        if(this -> stop && this -> tasks.empty()) return;

                        task = std::move(this -> tasks.front());
                        this -> tasks.pop();
                    }
                    task();
                } });
        }
    }

    void enqueue(std ::function<void()> task)
    {
        {
            std ::lock_guard<std ::mutex> lock(queue_mutex);
            tasks.push(std ::move(task));
        }
        condition.notify_one();
    }

    ~TaskScheduler()
    {
        {
            std ::lock_guard<std ::mutex> lock(queue_mutex);
            stop = true;
        }
        condition.notify_all();
        for (std ::thread &worker : workers)
        {
            if (worker.joinable())
            {
                worker.join();
            }
        }
        std ::cout << "Scheduler is sucessfully shutdown " << std ::endl;
    }

private:
    std ::vector<std ::thread> workers;
    std ::queue<std ::function<void()>> tasks;
    std ::mutex queue_mutex;
    std ::condition_variable condition;
    bool stop;
};

int main()
{
    TaskScheduler scheduler(4);

    for (int i = 1; i <= 8; i++)
    {
        scheduler.enqueue([i]
                          {
            std::cout << "Task " << i << " is running on Thread ID: " 
                      << std::this_thread::get_id() << std::endl;
            
            std::this_thread::sleep_for(std::chrono::milliseconds(200)); });
    }
    return 0;
}