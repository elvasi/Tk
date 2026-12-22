fn main() {
    let scores = [88, 45, 92, 67, 73, 51, 99, 60];
    let mut passed = 0;
    let mut failed = 0;
    let mut best = 0;
    for s in scores {
        if s >= 60 {
            passed += 1;
        } else {
            failed += 1;
        }
        if s > best {
            best = s;
        }
    }
    println!("{}", passed);
    println!("{}", failed);
    println!("{}", best);
}
