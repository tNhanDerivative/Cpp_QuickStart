// #include "pch.h" // Use with pre-compiled header
#include <thread>
#include <iostream>
#include <vector>
#include <string>
#include <mutex>


std::mutex mtx;

struct Count{
    int x;
    int y;
};

Count count{0,0};
int data = 0;

void doSomeWork() {
    std::cout << "The doSomeWork function is running on another thread." << std::endl;
    for (int i = 0; i < 4; ++i) {
        {
            std::lock_guard<std::mutex> lock(mtx);
            data = count.x++;
        }

        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
    std::string str = std::to_string(data);
    std::cout << "The function called by the worker thread has ended. " + str<< std::endl;
}

int main() {
    std::vector<std::thread> threads;

    for (int i = 0; i < 30; ++i) {
        threads.push_back(std::thread(doSomeWork));
        std::cout << "The Main() thread calls this after starting the new thread" << std::endl;
        {
            std::lock_guard<std::mutex> lock(mtx);
            data = count.y++;

        }
        std::this_thread::sleep_for(std::chrono::seconds(2));
    }

    for (auto& thread : threads) {
        thread.join();
    }

return 0;
}