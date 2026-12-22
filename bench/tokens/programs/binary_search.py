xs = [3, 8, 15, 22, 37, 44, 59]
lo = 0
hi = len(xs) - 1
found = -1
while lo <= hi:
    mid = (lo + hi) // 2
    if xs[mid] == 37:
        found = mid
        lo = hi + 1
    elif xs[mid] < 37:
        lo = mid + 1
    else:
        hi = mid - 1
print(found)
