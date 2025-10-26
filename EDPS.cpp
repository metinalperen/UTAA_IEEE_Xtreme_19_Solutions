#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

namespace {

int N;
std::vector<int> subtreeSize;
std::vector<int> memoTree;
std::vector<int> memoForest;
std::vector<int> treeRoot;
std::vector<int> forestChoice;

bool isForest(int mask);

bool isTree(int mask) {
	if (mask == 0) {
		return false;
	}
	int &memo = memoTree[mask];
	if (memo != -1) {
		return memo;
	}
	int size = __builtin_popcount(static_cast<unsigned int>(mask));
	for (int r = 0; r < N; ++r) {
		if (((mask >> r) & 1) == 0) {
			continue;
		}
		if (subtreeSize[r] != size) {
			continue;
		}
		int rest = mask ^ (1 << r);
		if (isForest(rest)) {
			treeRoot[mask] = r;
			memo = 1;
			return true;
		}
	}
	memo = 0;
	return false;
}

bool isForest(int mask) {
	if (mask == 0) {
		return true;
	}
	int &memo = memoForest[mask];
	if (memo != -1) {
		return memo;
	}
	int lsb = mask & -mask;
	for (int sub = mask; sub; sub = (sub - 1) & mask) {
		if ((sub & lsb) == 0) {
			continue;
		}
		if (isTree(sub) && isForest(mask ^ sub)) {
			forestChoice[mask] = sub;
			memo = 1;
			return true;
		}
	}
	memo = 0;
	return false;
}

std::vector<std::vector<int>> children;

int buildTree(int mask);

std::vector<int> buildForest(int mask) {
	std::vector<int> roots;
	while (mask) {
		int sub = forestChoice[mask];
		int root = buildTree(sub);
		roots.push_back(root);
		mask ^= sub;
	}
	return roots;
}

int buildTree(int mask) {
	int root = treeRoot[mask];
	int rest = mask ^ (1 << root);
	children[root] = buildForest(rest);
	return root;
}

void emit(int node, std::string &out) {
	out.push_back('(');
	for (int child : children[node]) {
		emit(child, out);
	}
	out.push_back(')');
}

}  // namespace

int main() {
	if (!(std::cin >> N)) {
		return 0;
	}
	std::vector<int> distances(N);
	for (int i = 0; i < N; ++i) {
		std::cin >> distances[i];
		if (distances[i] % 2 != 0) {
			std::cout << "No\n";
			return 0;
		}
	}

	subtreeSize.resize(N);
	for (int i = 0; i < N; ++i) {
		subtreeSize[i] = distances[i] / 2 + 1;
		if (subtreeSize[i] < 1 || subtreeSize[i] > N) {
			std::cout << "No\n";
			return 0;
		}
	}

	int totalMasks = 1 << N;
	memoTree.assign(totalMasks, -1);
	memoForest.assign(totalMasks, -1);
	treeRoot.assign(totalMasks, -1);
	forestChoice.assign(totalMasks, -1);

	if (!isForest(totalMasks - 1)) {
		std::cout << "No\n";
		return 0;
	}

	children.assign(N, {});
	std::vector<int> topRoots = buildForest(totalMasks - 1);

	std::string answer;
	answer.reserve(2 * N);
	for (int root : topRoots) {
		emit(root, answer);
	}

	if (static_cast<int>(answer.size()) != 2 * N) {
		std::cout << "No\n";
		return 0;
	}

	std::cout << "Yes\n" << answer << '\n';
	return 0;
}
