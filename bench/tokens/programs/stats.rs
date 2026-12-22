fn main() {
    let xs = [12, 7, 29, 4, 18, 25, 9];
    let mut total = 0;
    let mut maximum = xs[0];
    for x in xs {
        total += x;
        if x > maximum {
            maximum = x;
        }
    }
    println!("{}", total);
    println!("{}", total / xs.len());
    println!("{}", maximum);
}
