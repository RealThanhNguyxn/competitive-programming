class MyCircularQueue {
private:
    vector<int> data;
    int frontIdx;
    int rearIdx;
    int count;
    int capacity;
    
public:
    MyCircularQueue(int k) {
        capacity = k;
        data.resize(k);
        frontIdx = 0;
        rearIdx = k - 1;
        count = 0;
    }
    
    bool enQueue(int value) {
        if (isFull()) return false;
        rearIdx = (rearIdx + 1) % capacity;
        data[rearIdx] = value;
        count++;
        return true;
    }
    
    bool deQueue() {
        if (isEmpty()) return false;
        frontIdx = (frontIdx + 1) % capacity;
        count--;
        return true;
    }
    
    int Front() {
        if (isEmpty()) return -1;
        return data[frontIdx];
    }
    
    int Rear() {
        if (isEmpty()) return -1;
        return data[rearIdx];
    }
    
    bool isEmpty() {
        return count == 0;
    }
    
    bool isFull() {
        return count == capacity;
    }
};
