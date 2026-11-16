class Solution
{
public:
    int differenceOfSum(vector<int>& nums)
    {
        int elementSum = 0;
        int digitSum = 0;

        for (int number : nums)
        {
            elementSum += number;
            digitSum += sumOfDigits(number);
        }

        return abs(elementSum - digitSum);
    }

private:
    int sumOfDigits(int number)
    {
        int sum = 0;

        while (number > 0)
        {
            sum += number % 10;
            number /= 10;
        }

        return sum;
    }
};
