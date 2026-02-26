class MyQueue {
private:
    stack<int> in, out;
    
    void moveInToOut() {
        while (!in.empty()) {
            out.push(in.top());
            in.pop();
        }
    }

public:
    MyQueue() { }
    
    void push(int x) {
        in.push(x);
    }
    
    int pop() {
        if (out.empty()) {
            moveInToOut();
        }
        int frontVal = out.top();
        out.pop();
        return frontVal;
    }
    
    int peek() {
        if (out.empty()) {
            moveInToOut();
        }
        return out.top();
    }
    
    bool empty() {
        return in.empty() && out.empty();
    }
};
