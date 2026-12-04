N = int(input())
scores = {}
for _ in range(N*(N-1)//2):
    p1, p2, s1, s2 = input().split()
    s1, s2 = int(s1), int(s2)
    if s1 > s2:
        s1, s2 = 3, 0
    elif s1 < s2:
        s1, s2 = 0, 3
    else:
        s1, s2 = 1, 1
    scores.setdefault(p1,0)
    scores.setdefault(p2,0)
    scores[p1] += s1
    scores[p2] += s2

scores_list = list(scores.items())
scores_list.sort(key=lambda x: (-x[1], x[0]))
for i in range(min(5, len(scores_list))):
    print(scores_list[i][0], scores_list[i][1])
