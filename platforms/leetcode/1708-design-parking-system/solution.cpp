class ParkingSystem {
public:
    int b;
    int m;
    int s;
    ParkingSystem(int big, int medium, int small) {
        this->b=big;
        this->m=medium;
        this->s=small;
    }
    
    bool addCar(int carType) {
        if(carType==1 && this->b>0) {
            this->b--;
            return true;
        } 
        else if(carType==2 && this->m>0) {
            this->m--;
            return true;
        } else if(carType==3 && this->s>0) {
            this->s--;
            return true;
        }
        else return false;
    }
};

/**
 * Your ParkingSystem object will be instantiated and called as such:
 * ParkingSystem* obj = new ParkingSystem(big, medium, small);
 * bool param_1 = obj->addCar(carType);
 */
