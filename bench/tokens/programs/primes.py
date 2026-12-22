def prime(n):
    if n < 2:
        return False
    for d in range(2, n):
        if n % d == 0:
            return False
    return True

count = 0
for i in range(2, 50):
    if prime(i):
        count += 1
print(count)
