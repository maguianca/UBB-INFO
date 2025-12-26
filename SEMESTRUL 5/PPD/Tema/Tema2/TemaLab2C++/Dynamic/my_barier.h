//
// Created by magui on 10/29/2025.
//

#ifndef TEMALAB2C_MY_BARIER_H
#define TEMALAB2C_MY_BARIER_H

#endif //TEMALAB2C_MY_BARIER_H
#pragma once
#include <mutex>
#include <condition_variable>

class my_barrier {
public:
    explicit my_barrier(int count)
            : thread_count(count), counter(0), waiting(0) {}

    void wait() {
        std::unique_lock<std::mutex> lk(m);
        ++counter;
        ++waiting;
        cv.wait(lk, [&]{ return counter >= thread_count; });
        cv.notify_one();
        --waiting;
        if (waiting == 0) counter = 0;
        lk.unlock();
    }

private:
    std::mutex m;
    std::condition_variable cv;
    int counter;
    int waiting;
    int thread_count;
};
