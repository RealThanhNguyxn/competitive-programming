impl Solution {
    pub fn generate_tag(caption: String) -> String {
        std::iter::once('#')
            .chain({
                let mut words = caption.split_ascii_whitespace();
                words
                    .next()
                    .unwrap_or_default()
                    .chars()
                    .flat_map(char::to_lowercase)
                    .chain(words.map(|w| w.split_at(1)).flat_map(|(f, r)| {
                        f.chars()
                            .flat_map(char::to_uppercase)
                            .chain(r.chars().flat_map(char::to_lowercase))
                    }))
            })
            .take(100)
            .collect()
    }
}
