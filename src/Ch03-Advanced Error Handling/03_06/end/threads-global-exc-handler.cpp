#include <iostream>
#include <thread>
#include <vector>
#include <stdexcept>

void threadFunction(int id)
{
    // Simulate a task that might throw an exception
    if (id % 2 == 0)
    { // Threads with even IDs throw an exception
        throw std::runtime_error("Exception from thread " + std::to_string(id));
    }
    else
    {
        std::cout << std::endl;
        throw std::runtime_error(" Exception from thread " + std::to_string(id));
    }
}

int main()
{
    const int numThreads = 4;
    std::vector<std::thread> threads;

    std::set_terminate([]()
                       {
        try {
            std::rethrow_exception(std::current_exception());
        } catch(std::exception &e) {
            std::cerr << "Caught exception " << e.what() << std::endl;
        } catch(...) {
            std::cerr << "Caugh Unexpected expection" << std::endl;
        } });

    // Spawn threads
    for (int i = 0; i < numThreads; ++i)
    {
        threads.emplace_back(threadFunction, i);
    }

    // Join threads
    for (auto &th : threads)
    {
        th.join();
    }

    std::cout << "All threads have completed." << std::endl;

    return 0;
}