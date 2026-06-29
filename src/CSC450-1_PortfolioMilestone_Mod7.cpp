#include <iostream>
#include <thread>
#include <mutex>
#include <string>

using namespace std;

mutex outputMutex;

void safePrint(string message) {
    lock_guard<mutex> lock(outputMutex);
    cout << message << endl;
}

void countUp() {
    safePrint("Thread 1 starting: Counting up to 20");

    for (int i = 1; i <= 20; i++) {
        safePrint("Thread 1 count: " + to_string(i));
    }

    safePrint("Thread 1 finished.");
}

void countDown() {
    safePrint("Thread 2 starting: Counting down to 0");

    for (int i = 20; i >= 0; i--) {
        safePrint("Thread 2 count: " + to_string(i));
    }

    safePrint("Thread 2 finished.");
}

int main() {
    safePrint("C++ Concurrency Counter Application");

    thread threadOne(countUp);
    threadOne.join();

    thread threadTwo(countDown);
    threadTwo.join();

    safePrint("Program complete.");

    return 0;
}
