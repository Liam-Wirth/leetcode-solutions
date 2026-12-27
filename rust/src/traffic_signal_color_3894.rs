use crate::Solution;
impl Solution {
    pub fn traffic_signal(timer: i32) -> String {
        match timer {
            0 => return String::from("Green"),
            30 => return String::from("Orange"),
            30..=90 => return String::from("Red"),
            _ => return String::from("Invalid"),
        }
        String::from("Invalid")
    }
}
