#include <bits/stdc++.h>

using namespace std;

const int MOD = 998244353;
const int PRIMITIVE_ROOT = 3;

int mod_pow(long long a, long long e) {
	long long r = 1;
	while (e) {
		if (e & 1) {
			r = r * a % MOD;
		}
		a = a * a % MOD;
		e >>= 1;
	}
	return static_cast<int>(r);
}

int mod_inv(int x) {
	return mod_pow(x, MOD - 2);
}

void ntt(vector<int>& a, bool invert) {
	int n = static_cast<int>(a.size());
	for (int i = 1, j = 0; i < n; ++i) {
		int bit = n >> 1;
		for (; j & bit; bit >>= 1) {
			j ^= bit;
		}
		j ^= bit;
		if (i < j) {
			swap(a[i], a[j]);
		}
	}

	for (int len = 2; len <= n; len <<= 1) {
		int wlen = mod_pow(PRIMITIVE_ROOT, (MOD - 1) / len);
		if (invert) {
			wlen = mod_inv(wlen);
		}
		for (int i = 0; i < n; i += len) {
			int w = 1;
			for (int j = 0; j < len / 2; ++j) {
				int u = a[i + j];
				int v = static_cast<int>(1LL * a[i + j + len / 2] * w % MOD);
				a[i + j] = u + v;
				if (a[i + j] >= MOD) {
					a[i + j] -= MOD;
				}
				a[i + j + len / 2] = u - v;
				if (a[i + j + len / 2] < 0) {
					a[i + j + len / 2] += MOD;
				}
				w = static_cast<int>(1LL * w * wlen % MOD);
			}
		}
	}

	if (invert) {
		int n_inv = mod_inv(n);
		for (int& x : a) {
			x = static_cast<int>(1LL * x * n_inv % MOD);
		}
	}
}

vector<int> convolution(const vector<int>& a, const vector<int>& b) {
	if (a.empty() || b.empty()) {
		return {};
	}
	int n = 1;
	int need = static_cast<int>(a.size() + b.size() - 1);
	while (n < need) {
		n <<= 1;
	}
	vector<int> fa(n), fb(n);
	copy(a.begin(), a.end(), fa.begin());
	copy(b.begin(), b.end(), fb.begin());
	ntt(fa, false);
	ntt(fb, false);
	for (int i = 0; i < n; ++i) {
		fa[i] = static_cast<int>(1LL * fa[i] * fb[i] % MOD);
	}
	ntt(fa, true);
	fa.resize(need);
	return fa;
}

void trim(vector<int>& a) {
	while (!a.empty() && a.back() == 0) {
		a.pop_back();
	}
}

vector<int> poly_sub(const vector<int>& a, const vector<int>& b) {
	size_t n = max(a.size(), b.size());
	vector<int> res(n, 0);
	for (size_t i = 0; i < n; ++i) {
		int av = (i < a.size()) ? a[i] : 0;
		int bv = (i < b.size()) ? b[i] : 0;
		int val = av - bv;
		if (val < 0) {
			val += MOD;
		}
		res[i] = val;
	}
	trim(res);
	return res;
}

vector<int> poly_inv(const vector<int>& a, int n) {
	vector<int> res(1, mod_inv(a[0]));
	int m = 1;
	while (m < n) {
		m <<= 1;
		vector<int> a_cut(min(static_cast<int>(a.size()), m));
		copy(a.begin(), a.begin() + static_cast<int>(a_cut.size()), a_cut.begin());
		vector<int> conv = convolution(a_cut, res);
		conv.resize(m);
		for (int i = 0; i < m; ++i) {
			int val = conv[i];
			if (i == 0) {
				val = (2 - val) % MOD;
				if (val < 0) {
					val += MOD;
				}
			} else {
				val = (MOD - val) % MOD;
			}
			conv[i] = val;
		}
		res = convolution(res, conv);
		res.resize(m);
	}
	res.resize(n);
	return res;
}

vector<int> poly_mod(const vector<int>& a, const vector<int>& b) {
	if (a.size() < b.size()) {
		return a;
	}
	int k = static_cast<int>(a.size() - b.size());
	vector<int> ra(a.rbegin(), a.rend());
	if (static_cast<int>(ra.size()) > k + 1) {
		ra.resize(k + 1);
	}
	vector<int> rb(b.rbegin(), b.rend());
	if (static_cast<int>(rb.size()) > k + 1) {
		rb.resize(k + 1);
	}
	vector<int> rb_inv = poly_inv(rb, k + 1);
	vector<int> q = convolution(ra, rb_inv);
	q.resize(k + 1);
	reverse(q.begin(), q.end());
	vector<int> qb = convolution(b, q);
	vector<int> r = poly_sub(a, qb);
	if (r.size() >= b.size()) {
		r.resize(b.size() - 1);
	}
	trim(r);
	return r;
}

vector<int> build_product(const vector<int>& roots, int l, int r) {
	if (l + 1 == r) {
		int val = roots[l];
		return { (MOD - val) % MOD, 1 };
	}
	int m = (l + r) >> 1;
	vector<int> left = build_product(roots, l, m);
	vector<int> right = build_product(roots, m, r);
	vector<int> prod = convolution(left, right);
	trim(prod);
	return prod;
}

vector<int> polynomial_derivative(const vector<int>& a) {
	if (a.size() <= 1) {
		return {};
	}
	vector<int> res(a.size() - 1);
	for (size_t i = 1; i < a.size(); ++i) {
		res[i - 1] = static_cast<int>(1LL * a[i] * static_cast<int>(i) % MOD);
	}
	trim(res);
	return res;
}

struct MultiEvaluator {
	int n;
	vector<int> points;
	vector<vector<int>> tree;

	explicit MultiEvaluator(const vector<int>& pts) : n(static_cast<int>(pts.size())), points(pts) {
		if (n) {
			tree.resize(n * 4);
			build(1, 0, n);
		}
	}

	void build(int node, int l, int r) {
		if (r - l == 1) {
			tree[node] = { (MOD - points[l]) % MOD, 1 };
			return;
		}
		int mid = (l + r) >> 1;
		build(node << 1, l, mid);
		build(node << 1 | 1, mid, r);
		tree[node] = convolution(tree[node << 1], tree[node << 1 | 1]);
		trim(tree[node]);
	}

	void dfs(int node, int l, int r, const vector<int>& poly, vector<int>& ans) {
		if (poly.empty()) {
			if (r - l == 1) {
				ans[l] = 0;
			} else {
				dfs(node << 1, l, (l + r) >> 1, poly, ans);
				dfs(node << 1 | 1, (l + r) >> 1, r, poly, ans);
			}
			return;
		}
		if (r - l == 1) {
			ans[l] = poly.empty() ? 0 : poly[0];
			return;
		}
		vector<int> left_poly = poly_mod(poly, tree[node << 1]);
		vector<int> right_poly = poly_mod(poly, tree[node << 1 | 1]);
		dfs(node << 1, l, (l + r) >> 1, left_poly, ans);
		dfs(node << 1 | 1, (l + r) >> 1, r, right_poly, ans);
	}

	vector<int> evaluate(const vector<int>& poly) {
		vector<int> ans(n, 0);
		if (n == 0) {
			return ans;
		}
		vector<int> root_poly = poly_mod(poly, tree[1]);
		dfs(1, 0, n, root_poly, ans);
		return ans;
	}
};

struct Operation {
	int type;
	int x;
};

struct State {
	int a, b, c, d, det;
};

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	int N, M;
	if (!(cin >> N >> M)) {
		return 0;
	}
	vector<int> S(N);
	long long sum_s = 0;
	for (int i = 0; i < N; ++i) {
		cin >> S[i];
		S[i] %= MOD;
		sum_s += S[i];
		if (sum_s >= MOD) {
			sum_s -= MOD;
		}
	}
	int sum_s_mod = static_cast<int>(sum_s);
	int n_mod = N % MOD;

	vector<Operation> ops(M);
	for (int i = 0; i < M; ++i) {
		int type;
		cin >> type;
		if (type == 1) {
			int x;
			cin >> x;
			ops[i] = {1, x % MOD};
		} else {
			ops[i] = {2, 0};
		}
	}

	vector<State> states(M);
	vector<int> query_es;
	query_es.reserve(M);

	int a = 1, b = 0, c = 0, d = 1;
	for (int i = 0; i < M; ++i) {
		if (ops[i].type == 1) {
			int x = ops[i].x;
			a = (a + static_cast<long long>(x) * c) % MOD;
			b = (b + static_cast<long long>(x) * d) % MOD;
		} else {
			swap(a, c);
			swap(b, d);
		}
		int det = (static_cast<long long>(a) * d - static_cast<long long>(b) * c) % MOD;
		if (det < 0) {
			det += MOD;
		}
		states[i] = {a, b, c, d, det};
		if (c != 0) {
			int inv_c = mod_inv(c);
			int E = static_cast<int>(static_cast<long long>(d) * inv_c % MOD);
			query_es.push_back(E);
		}
	}

	vector<int> unique_es = query_es;
	sort(unique_es.begin(), unique_es.end());
	unique_es.erase(unique(unique_es.begin(), unique_es.end()), unique_es.end());

	vector<int> points;
	points.reserve(unique_es.size());
	for (int val : unique_es) {
		int x = (MOD - val) % MOD;
		points.push_back(x);
	}

	vector<int> P;
	if (N) {
		P = build_product(S, 0, N);
	} else {
		P = {1};
	}
	vector<int> P_derivative = polynomial_derivative(P);

	vector<int> P_values(unique_es.size(), 0);
	vector<int> P_derivative_values(unique_es.size(), 0);

	if (!unique_es.empty()) {
		MultiEvaluator evaluator(points);
		P_values = evaluator.evaluate(P);
		P_derivative_values = evaluator.evaluate(P_derivative);
	}

	unordered_map<int, int> value_map;
	value_map.reserve(unique_es.size() * 2 + 1);
	// Cache F(E) = sum_i 1/(S_i + E) for all distinct shifts encountered.
	for (size_t i = 0; i < unique_es.size(); ++i) {
		int val = unique_es[i];
		int P_val = P_values[i];
		int P_der_val = (i < P_derivative_values.size()) ? P_derivative_values[i] : 0;
		int F = 0;
		if (P_val != 0) {
			int inv_P = mod_inv(P_val);
			int tmp = (MOD - P_der_val) % MOD;
			F = static_cast<int>(1LL * tmp * inv_P % MOD);
		}
		value_map[val] = F;
	}

	for (int i = 0; i < M; ++i) {
		int cur_a = states[i].a;
		int cur_b = states[i].b;
		int cur_c = states[i].c;
		int cur_d = states[i].d;
		int det = states[i].det;
		int ans = 0;
		if (cur_c == 0) {
			int inv_d = mod_inv(cur_d);
			int term1 = static_cast<int>(1LL * cur_a * inv_d % MOD * (sum_s % MOD) % MOD);
			int term2 = static_cast<int>(1LL * cur_b * inv_d % MOD * (N % MOD) % MOD);
			ans = term1 + term2;
			if (ans >= MOD) {
				ans -= MOD;
			}
		} else {
			int inv_c = mod_inv(cur_c);
			int inv_c_sq = static_cast<int>(1LL * inv_c * inv_c % MOD);
			int E = static_cast<int>(1LL * cur_d * inv_c % MOD);
			int F = value_map.at(E);
			int term1 = static_cast<int>(1LL * (N % MOD) * (1LL * cur_a * inv_c % MOD) % MOD);
			int term2 = static_cast<int>(1LL * det * (1LL * inv_c_sq * F % MOD) % MOD);
			ans = term1 - term2;
			if (ans < 0) {
				ans += MOD;
			}
		}
		cout << ans;
		if (i + 1 < M) {
			cout << '\n';
		}
	}

	return 0;
}
