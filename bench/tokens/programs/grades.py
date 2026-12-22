scores = [88, 45, 92, 67, 73, 51, 99, 60]
passed = 0
failed = 0
best = 0
for s in scores:
    if s >= 60:
        passed += 1
    else:
        failed += 1
    if s > best:
        best = s
print(passed)
print(failed)
print(best)
