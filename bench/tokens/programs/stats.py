xs = [12, 7, 29, 4, 18, 25, 9]
total = 0
maximum = xs[0]
for x in xs:
    total += x
    if x > maximum:
        maximum = x
print(total)
print(total // len(xs))
print(maximum)
