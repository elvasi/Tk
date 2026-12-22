a, b = 0, 1
for i in range(10):
    print(a)
    a, b = b, a + b
temps = [0, 20, 37, 100]
for c in temps:
    print(c * 9 // 5 + 32)
