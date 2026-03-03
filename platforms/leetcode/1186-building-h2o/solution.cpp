#include <barrier>

class H2O {
public:
    H2O() {}

    void hydrogen(function<void()> releaseHydrogen) {

        hydr.acquire();

        b.arrive_and_wait();

        // releaseHydrogen() outputs "H". Do not change or remove this line.
        releaseHydrogen();

        hydr.release();
    }

    void oxygen(function<void()> releaseOxygen) {

        ox.acquire();

        b.arrive_and_wait();

        
        // releaseOxygen() outputs "O". Do not change or remove this line.
        releaseOxygen();   
        
        ox.release();
    }
private:
    static barrier<> b;
    static counting_semaphore<2> hydr;
    static binary_semaphore ox;
};

barrier<> H2O::b{3};
counting_semaphore<2> H2O::hydr{2};
binary_semaphore H2O::ox{1};
