fn main() {
    let words = ["tk", "rust", "tk", "python", "tk", "go"];
    let mut count = 0;
    for word in words {
        if word == "tk" {
            count += 1;
        }
    }
    println!("{}", count);
    println!("{}", words.len());
}
