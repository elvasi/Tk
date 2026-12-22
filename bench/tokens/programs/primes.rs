fn prime(n: i32) -> bool {
    if n < 2 {
        return false;
    }
    for d in 2..n {
        if n % d == 0 {
            return false;
        }
    }
    true
}

fn main() {
    let mut count = 0;
    for i in 2..50 {
        if prime(i) {
            count += 1;
        }
    }
    println!("{}", count);
}
