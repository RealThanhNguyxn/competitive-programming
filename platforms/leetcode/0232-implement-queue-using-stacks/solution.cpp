class MyQueue {
public:
    stack<int>in,out;
    MyQueue() {
        
    }
    
    void push(int x) {
        in.push(x);
    }
    
    int pop() {
        if(!out.empty()) {
            int temp=out.top();
            out.pop();
            return temp;
        }
        else{
        while(!in.empty()){
            int temp=in.top(); in.pop();
            out.push(temp);
        }
        int temp= out.top();
        out.pop();
        return temp;
        }
    }
    
    int peek() {
        if(!out.empty()) return out.top();
        else{
        while(!in.empty()){
            int temp=in.top(); in.pop();
            out.push(temp);
        }
        }
      return out.top();
    }
    
    bool empty() {
        return in.empty() && out.empty();
    }
};

/**
 * Your MyQueue object will be instantiated and called as such:
 * MyQueue* obj = new MyQueue();
 * obj->push(x);
 * int param_2 = obj->pop();
 * int param_3 = obj->peek();
 * bool param_4 = obj->empty();
 */
