struct TextEditor {
    left: Vec<char>,
    right: Vec<char>,
}

impl TextEditor {
    fn new() -> Self {
        TextEditor {
            left: Vec::new(),
            right: Vec::new(),
        }
    }

    fn add_text(&mut self, text: String) {
        // Add text at the cursor position by pushing it onto the `left` stack
        for c in text.chars() {
            self.left.push(c);
        }
    }

    fn delete_text(&mut self, k: i32) -> i32 {
        // Remove up to `k` characters to the left of the cursor
        let mut count = 0;
        for _ in 0..k {
            if self.left.pop().is_none() {
                break;
            }
            count += 1;
        }
        count
    }

    fn cursor_left(&mut self, k: i32) -> String {
        // Move the cursor `k` positions to the left
        for _ in 0..k {
            if let Some(c) = self.left.pop() {
                self.right.push(c);
            }
        }
        // Return the last 10 characters to the left of the cursor as a string
        self.get_last_10_left()
    }

    fn cursor_right(&mut self, k: i32) -> String {
        // Move the cursor `k` positions to the right
        for _ in 0..k {
            if let Some(c) = self.right.pop() {
                self.left.push(c);
            }
        }
        // Return the last 10 characters to the left of the cursor as a string
        self.get_last_10_left()
    }

    fn get_last_10_left(&self) -> String {
        // Collect the last 10 characters from the `left` stack into a string
        let start = self.left.len().saturating_sub(10);
        self.left[start..].iter().collect()
    }
}
