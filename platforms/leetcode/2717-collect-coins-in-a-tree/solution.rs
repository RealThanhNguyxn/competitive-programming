use std::collections::{HashSet, VecDeque};

impl Solution {
    pub fn collect_the_coins(coins: Vec<i32>, edges: Vec<Vec<i32>>) -> i32 {
        let n = edges.len();
        let mut g: Vec<HashSet<i32>> = vec![HashSet::new(); n + 1];
        let mut q: VecDeque<i32> = VecDeque::new();

        let mut total_edges = 2 * n as i32;
        let mut deleted_edges = 0;

        for edge in edges.iter() {
            let a = edge[0];
            let b = edge[1];
            g[a as usize].insert(b);
            g[b as usize].insert(a);
        }

        for i in 0..=n as i32 {
            if g[i as usize].len() == 1 && coins[i as usize] == 0 {
                q.push_back(i);
            }
        }

        while !q.is_empty() {
            let curr = q.pop_front().unwrap();
            if g[curr as usize].is_empty() {
                continue;
            }
            let p = *g[curr as usize].iter().next().unwrap();
            g[curr as usize].remove(&p);
            g[p as usize].remove(&curr);
            if g[p as usize].len() == 1 && coins[p as usize] == 0 {
                q.push_back(p);
            }
            deleted_edges += 2;
        }

        for i in 0..=n as i32 {
            if g[i as usize].len() == 1 {
                q.push_back(i);
            }
        }

        let mut size = 2;
        while size > 0 {
            size -= 1;
            let q_size = q.len();
            for _ in 0..q_size {
                let curr = q.pop_front().unwrap();
                if g[curr as usize].is_empty() {
                    continue;
                }
                let p = *g[curr as usize].iter().next().unwrap();
                g[curr as usize].remove(&p);
                g[p as usize].remove(&curr);

                if g[p as usize].len() == 1 {
                    q.push_back(p);
                }
                deleted_edges += 2;
            }
        }

        total_edges - deleted_edges
    }
}
