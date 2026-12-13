#include <algorithm>
#include <fstream>
#include <iostream>
#include <unordered_map>
#include <vector>

int main() {
  std::ifstream input("input.txt");
  std::vector<int> ids;

  int x{};
  while (input >> x) {
    ids.push_back(x);
  }

  input.close();

  std::unordered_map<int, int> counts; // ids to counts

  for (int i = 0; i < ids.size(); i++) {
    int id = ids[i];
    if (!counts.contains(id)) {
      counts[id] = 1;
    } else {
      counts[ids[i]] = counts[ids[i]] + 1;
    }
  }

  std::vector<std::pair<int, int>> vec(counts.begin(), counts.end());

  std::sort(vec.begin(), vec.end(), [](const auto &a, const auto &b) {
    return a.second < b.second; // Use '>' for descending order
  });

  for (const auto &[key, val] : vec) {
    std::cout << key << ": " << val << '\n';
  }

  return 0;
}
