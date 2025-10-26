#include <algorithm>
#include <cstdint>
#include <functional>
#include <iostream>
#include <unordered_map>
#include <utility>
#include <vector>

namespace {

struct VectorHash {
	std::size_t operator()(const std::vector<int>& vec) const noexcept {
		std::size_t seed = vec.size();
		for (int value : vec) {
			seed ^= static_cast<std::size_t>(value) + 0x9e3779b97f4a7c15ULL + (seed << 6) + (seed >> 2);
		}
		return seed;
	}
};

}  // namespace

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);

	int n;
	if (!(std::cin >> n)) {
		return 0;
	}

	std::vector<std::vector<int>> adj(n + 1);
	adj.reserve(n + 1);
	for (int i = 0; i < n - 1; ++i) {
		int u, v;
		std::cin >> u >> v;
		adj[u].push_back(v);
		adj[v].push_back(u);
	}

	std::vector<int> parent(n + 1, 0);
	std::vector<int> order;
	order.reserve(n);
	std::vector<int> stack;
	stack.reserve(n);
	stack.push_back(1);

	while (!stack.empty()) {
		int u = stack.back();
		stack.pop_back();
		order.push_back(u);
		for (int v : adj[u]) {
			if (v == parent[u]) {
				continue;
			}
			parent[v] = u;
			stack.push_back(v);
		}
	}

	std::vector<int> subtree_id(n + 1, 0);
	std::vector<int> sibling_multiplicity(n + 1, 1);

	std::unordered_map<std::vector<int>, int, VectorHash> id_map;
	id_map.reserve(static_cast<std::size_t>(n));
	int next_id = 1;

	std::vector<std::pair<int, int>> child_info;
	std::vector<int> key;

	for (int idx = static_cast<int>(order.size()) - 1; idx >= 0; --idx) {
		int u = order[idx];
		std::size_t deg = adj[u].size();
		if (child_info.capacity() < deg) {
			child_info.reserve(deg);
		}
		if (key.capacity() < deg) {
			key.reserve(deg);
		}
		child_info.clear();
		key.clear();

		for (int v : adj[u]) {
			if (v == parent[u]) {
				continue;
			}
			child_info.emplace_back(subtree_id[v], v);
		}

		if (!child_info.empty()) {
			std::sort(child_info.begin(), child_info.end(), [](const auto& lhs, const auto& rhs) {
				return lhs.first < rhs.first;
			});

			std::size_t start = 0;
			while (start < child_info.size()) {
				std::size_t end = start;
				int type = child_info[start].first;
				while (end < child_info.size() && child_info[end].first == type) {
					++end;
				}
				int freq = static_cast<int>(end - start);
				for (std::size_t k = start; k < end; ++k) {
					sibling_multiplicity[child_info[k].second] = freq;
				}
				start = end;
			}

			for (const auto& entry : child_info) {
				key.push_back(entry.first);
			}
		}

		auto [it, inserted] = id_map.emplace(key, next_id);
		if (inserted) {
			subtree_id[u] = next_id;
			++next_id;
		} else {
			subtree_id[u] = it->second;
		}
	}

	std::vector<char> path_unique(n + 1, 0);
	path_unique[1] = 1;
	for (int u : order) {
		for (int v : adj[u]) {
			if (v == parent[u]) {
				continue;
			}
			path_unique[v] = static_cast<char>(path_unique[u] && sibling_multiplicity[v] == 1);
		}
	}

	long long result = 0;
	for (int i = 1; i <= n; ++i) {
		if (path_unique[i]) {
			++result;
		}
	}

	std::cout << result << '\n';
	return 0;
}
