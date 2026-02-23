impl Solution {
    pub fn num_unique_emails(emails: Vec<String>) -> i32 {
        emails
            .iter()
            .flat_map(|e| e.split_once('@'))
            .map(|(l, d)| {
                l.bytes()
                    .take_while(|&c| c != b'+')
                    .filter(|&c| c != b'.')
                    .chain([b'@'])
                    .chain(d.bytes())
                    .collect::<Vec<_>>()
            })
            .collect::<std::collections::HashSet<_>>()
            .len() as _
    }
}
