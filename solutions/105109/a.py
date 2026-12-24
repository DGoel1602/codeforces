n, m = list(map(int, input().split()))
arr = []
for i in range(n):
    x = input()
    arr.append(x)
cur = -1
for i in range(m):
    x = int(input())
    cur = (cur + x + 1) % n
    print(arr[cur])
