fn main() {
    let xs = [3, 8, 15, 22, 37, 44, 59];
    let mut lo = 0;
    let mut hi = xs.len() as i32 - 1;
    let mut found = -1;
    while lo <= hi {
        let mid = (lo + hi) / 2;
        if xs[mid as usize] == 37 {
            found = mid;
            lo = hi + 1;
        } else if xs[mid as usize] < 37 {
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    println!("{}", found);
}
