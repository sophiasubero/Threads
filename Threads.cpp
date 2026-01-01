#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>

using namespace std;

int counter = 0;
bool reachedTwenty = false;

mutex mtx;
condition_variable cv;

// Thread 1: Count up to 20
void countUp() {
    unique_lock<mutex> lock(mtx);
    for (counter = 0; counter <= 20; counter++) {
        cout << "Counting Up: " << counter << endl;
        this_thread::sleep_for(chrono::milliseconds(200));
    }
    reachedTwenty = true;
    cv.notify_one(); // Notify second thread
}

// Thread 2: Count down to 0
void countDown() {
    unique_lock<mutex> lock(mtx);
    cv.wait(lock, [] { return reachedTwenty; });

    for (int i = 20; i >= 0; i--) {
        cout << "Counting Down: " << i << endl;
        this_thread::sleep_for(chrono::milliseconds(200));
    }
}

int main() {
    thread t1(countUp);
    thread t2(countDown);

    t1.join();
    t2.join();

    return 0;
}
