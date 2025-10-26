import sys


def modinv(value: int, modulus: int) -> int:

	value %= modulus
	if value == 0:
		raise ZeroDivisionError("DNE")
	return pow(value, modulus - 2, modulus)


def point_add(a: int, b: int, p: int, x1: int, y1: int, x2: int, y2: int):

	# Normal
	x1 %= p
	y1 %= p
	x2 %= p
	y2 %= p

	if (x1 == x2) and ((y1 + y2) % p == 0):
		return None

	try:
		if (x1 == x2) and (y1 == y2):
			if y1 == 0:
				return None
			numerator = (3 * x1 * x1 + a) % p
			denominator = (2 * y1) % p
			lam = numerator * modinv(denominator, p) % p
		else:
			numerator = (y2 - y1) % p
			denominator = (x2 - x1) % p
			if denominator == 0:
				return None
			lam = numerator * modinv(denominator, p) % p
	except ZeroDivisionError:
		return None

	x3 = (lam * lam - x1 - x2) % p
	y3 = (lam * (x1 - x3) - y1) % p
	return x3, y3


def main() -> None:
	data = sys.stdin.read().strip().split()
	if not data:
		return
	t = int(data[0])
	idx = 1
	outputs = []
	for _ in range(t):
		a, b, p, x1, y1, x2, y2 = map(int, data[idx: idx + 7])
		idx += 7
		result = point_add(a, b, p, x1, y1, x2, y2)
		if result is None:
			outputs.append("POINT_AT_INFINITY")
		else:
			x3, y3 = result
			outputs.append(f"{x3} {y3}")
	sys.stdout.write("\n".join(outputs))


if __name__ == "__main__":
	main()
