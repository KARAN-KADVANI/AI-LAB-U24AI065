from itertools import permutations

def solve_crypt():
    # Letters: S, E, N, D, M, O, R, Y
    letters = ('S', 'E', 'N', 'D', 'M', 'O', 'R', 'Y')
    digits = range(10)
    
    for p in permutations(digits, len(letters)):
        s, e, n, d, m, o, r, y = p
        
        # Leading digits cannot be zero
        if s == 0 or m == 0:
            continue
            
        send = s * 1000 + e * 100 + n * 10 + d
        more = m * 1000 + o * 100 + r * 10 + e
        money = m * 10000 + o * 1000 + n * 100 + e * 10 + y
        
        if send + more == money:
            return dict(zip(letters, p))

sol = solve_crypt()
print("Cryptarithmetic Solution:", sol)