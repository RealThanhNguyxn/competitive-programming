public class Solution {
    public double[] GetCollisionTimes(int[][] cars) {
        return CalculateCollisionTimes(cars);
    }

    private double[] CalculateCollisionTimes(int[][] cars) {
        double[] collisionTimes = new double[cars.Length];
        Array.Fill(collisionTimes, -1.0); // Initialize all collision times to -1
        Stack<int> stack = new Stack<int>(); // Stack to track indices of cars

        for (int i = cars.Length - 1; i >= 0; i--) {
            int currentSpeed = cars[i][1];
            int currentPosition = cars[i][0];

            while (stack.Count > 0) {
                int topIndex = stack.Peek();
                int topSpeed = cars[topIndex][1];
                int topPosition = cars[topIndex][0];

                // If the current car is slower than or equal to the top car, pop it off
                if (currentSpeed <= topSpeed) {
                    stack.Pop();
                    continue;
                }

                // Calculate the time taken for the current car to collide with the top car
                double timeTaken = (double)(topPosition - currentPosition) / (currentSpeed - topSpeed);

                // If the top car hasn't merged or merges later, record the collision time
                if (collisionTimes[topIndex] == -1 || collisionTimes[topIndex] > timeTaken) {
                    collisionTimes[i] = timeTaken;
                    break;
                } else {
                    // Pop the top car since it merges with another car before the current car
                    stack.Pop();
                }
            }

            // Push the current car's index onto the stack
            stack.Push(i);
        }

        return collisionTimes;
    }
}
