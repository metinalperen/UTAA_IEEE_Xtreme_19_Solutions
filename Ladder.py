import sys

def uv(N: int):
    U0 = U1 = 1  # U_0=1, U_1=1
    V0 = V1 = 1  # V_0=1, V_1=1
    if N == 0: return U0, V0
    if N == 1: return U1, V1
    for _ in range(2, N + 1):
        U0, U1 = U1, U1 + 2 * U0
        V0, V1 = V1, V1 + 4 * V0
    return U1, V1

def round_half_even(num: int, den: int) -> int:
    q, r = divmod(num, den)
    twice = 2 * r
    if twice < den:      # < .5
        return q
    elif twice > den:    # > .5
        return q + 1
    else:                # == .5  -> nearest even
        return q if q % 2 == 0 else q + 1

def solve():
    it = iter(sys.stdin.read().strip().split())
    t = int(next(it))
    out_lines = []
    for _ in range(t):
        S = int(next(it)); N = int(next(it))
        U, V = uv(N)
        num = 19 * S * V
        den = U * U
        out_lines.append(str(round_half_even(num, den)))
    sys.stdout.write("\n".join(out_lines))

if __name__ == "__main__":
    solve()
