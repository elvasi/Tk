fn main() {
    let mut xs = [5, 2, 9, 1, 7];
    let n = xs.len();
    for _i in 0..n {
        for j in 0..n - 1 {
            if xs[j] > xs[j + 1] {
                xs.swap(j, j + 1);
            }
        }
    }
    for x in xs {
        println!("{}", x);
    }
}
