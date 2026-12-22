fn main() {
    let (mut a, mut b) = (0, 1);
    for _i in 0..10 {
        println!("{}", a);
        let t = a + b;
        a = b;
        b = t;
    }
    let temps = [0, 20, 37, 100];
    for c in temps {
        println!("{}", c * 9 / 5 + 32);
    }
}
