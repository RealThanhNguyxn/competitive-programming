class Solution
{
public:
    Solution(double radius,
             double x_center,
             double y_center)
    {
        circleRadius = radius;
        centerX = x_center;
        centerY = y_center;
    }

    vector<double> randPoint()
    {
        double angle = 2 * acos(-1.0) * randomUnit();
        double unit = randomUnit();
        double distance = circleRadius * sqrt(unit);

        double x = centerX + distance * cos(angle);
        double y = centerY + distance * sin(angle);

        return {x, y};
    }

private:
    double circleRadius;
    double centerX;
    double centerY;

    double randomUnit()
    {
        return rand() / (RAND_MAX + 1.0);
    }
};
