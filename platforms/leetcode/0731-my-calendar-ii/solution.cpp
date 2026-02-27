class MyCalendarTwo {
public:
    map<int,int> timeline;

    MyCalendarTwo() {
    }

    bool book(int start, int end) {
        // add tentatively
        timeline[start]++;
        timeline[end]--;
        
        int active = 0;
        for (auto &p : timeline) {
            active += p.second;
            if (active > 2) {
                // rollback
                timeline[start]--;
                timeline[end]++;
                if (timeline[start] == 0) timeline.erase(start);
                if (timeline[end] == 0) timeline.erase(end);
                return false;
            }
        }
        return true;
    }
};
