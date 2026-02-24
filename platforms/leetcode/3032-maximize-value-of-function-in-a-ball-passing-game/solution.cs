public class Solution {
    private long maxi;

    public long GetMaxFunctionValue(int[] receiver, long k) {
        // Method to perform DFS and calculate path sum
        void PathSum(int node, int n, HashSet<int> visited, List<long> prefixSum, Dictionary<int, List<int>> reversedAdj, long cycleSum, int cycleLen) {
            visited.Add(node);
            prefixSum.Add(prefixSum[^1] + node);

            // Calculate max sum from this node
            if (k > n) {
                long count = k - n;
                long summa = cycleSum * (count / cycleLen);
                summa += prefixSum[^1] - prefixSum[^((int)(count % cycleLen) + n + 2)];
                maxi = Math.Max(maxi, summa);
            } else {
                maxi = Math.Max(maxi, prefixSum[^1] - prefixSum[^((int)k + 2)]);
            }

            // DFS
            if (reversedAdj.ContainsKey(node)) {
                foreach (var item in reversedAdj[node]) {
                    PathSum(item, n + 1, visited, prefixSum, reversedAdj, cycleSum, cycleLen);
                }
            }
            prefixSum.RemoveAt(prefixSum.Count - 1);
        }

        // Build reversed adjacency list
        var reversedAdj = new Dictionary<int, List<int>>();
        for (int i = 0; i < receiver.Length; i++) {
            if (!reversedAdj.ContainsKey(receiver[i])) {
                reversedAdj[receiver[i]] = new List<int>();
            }
            reversedAdj[receiver[i]].Add(i);
        }

        maxi = 0;
        var visited = new HashSet<int>();

        // Iterate through the graph
        foreach (var node in receiver) {
            if (!visited.Contains(node)) {
                int currentNode = node;

                // Find a node from cycle
                while (!visited.Contains(currentNode)) {
                    visited.Add(currentNode);
                    currentNode = receiver[currentNode];
                }

                // Initialize prefixSum
                int start = currentNode;
                var prefixSum = new List<long> { 0, -start };
                while (receiver[currentNode] != start) {
                    currentNode = receiver[currentNode];
                    prefixSum.Add(prefixSum[^1] - currentNode);
                }

                prefixSum.Reverse();
                long cycleSum = -prefixSum[0];
                int cycleLen = prefixSum.Count - 1;
                reversedAdj[start].Remove(currentNode);

                PathSum(currentNode, 0, visited, prefixSum, reversedAdj, cycleSum, cycleLen);
            }
        }

        return maxi;
    }

    // Entry point for driver to convert IList<int> to int[]
    public long GetMaxFunctionValue(IList<int> receiver, long k) {
        return GetMaxFunctionValue(receiver.ToArray(), k);
    }
}
