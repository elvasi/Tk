xs = [5, 2, 9, 1, 7]
n = len(xs)
for i in range(n):
    for j in range(n - 1):
        if xs[j] > xs[j + 1]:
            xs[j], xs[j + 1] = xs[j + 1], xs[j]
for x in xs:
    print(x)
