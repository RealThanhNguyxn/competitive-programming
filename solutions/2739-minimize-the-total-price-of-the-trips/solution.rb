def minimum_total_price(n, edges, price, trips)
  adj_h = Hash.new { |h,k| h[k] = Set.new }
  edges.each { |a,b|  adj_h[a]<<b; adj_h[b]<<a }
  total_price = Array.new(n,0)
  
  # dfs for the trip, and updates a node's total price contribution
  travel=->((node, finish), visited=Set.new) {
    return total_price[node]+=price[node] if node==finish
    visited.add(node)
    
    adj_h[node].each do |neighbor|
      next if visited.include?(neighbor)
      return total_price[node]+=price[node] if travel.call([neighbor, finish], visited)
    end
    false
  }
  
  trips.each(&travel)
  
  dp = Array.new(n)
  
  # simulate both choices, return [half, full] for each node, see house robber 3 for a simpler version
  simulate=->(node, parent) {
    children = adj_h[node].select{|x| x!=parent}
    return [total_price[node]/2, total_price[node]] if children.empty? # base case for leaf node
    
    dp[node] ||= [
      # half choice for current node, child value is only the full choice
      total_price[node]/2 + children.sum { |child| simulate.call(child, node)[1] },
      # full choice for current node, child value is min of both choices
      total_price[node] + children.sum { |child| simulate.call(child, node).min }
    ]
  }
  simulate.call(0, -1).min # best of half, full choices
end
