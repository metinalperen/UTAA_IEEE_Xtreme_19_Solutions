import sys


def _construct_triple(n: int):
	"""Return a valid (A, B, C) triple for the given n or None if impossible."""

	if n <= 0 or (n & 1) or (n & (n - 1)) == 0:
		return None

	lowest_set_bit = n & -n
	scale = lowest_set_bit >> 1
	odd_part = n // lowest_set_bit

	a = (odd_part - 1) * scale
	b = odd_part * scale
	c = (2 * odd_part + 1) * scale

	if a == 0 or a == b or b == c or a == c:
		return None

	return a, b, c


def solve():
	data = list(map(int, sys.stdin.read().strip().split()))
	if not data:
		return

	if len(data) > 1 and data[0] == len(data) - 1:
		tests = data[1:]
	else:
		tests = data

	outputs = []
	for value in tests:
		triple = _construct_triple(value)
		if triple is None:
			outputs.append("-1")
		else:
			outputs.append(f"{triple[0]} {triple[1]} {triple[2]}")

	sys.stdout.write("\n".join(outputs))


if __name__ == "__main__":
	solve()
