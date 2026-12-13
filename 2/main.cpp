#include <fstream>
#include <iostream>
#include <unordered_map>

int diff_calc(int diff) {
  int res = {};
  if (diff == 0) {
    res += 6;
  } else if (diff < 0) {
    res += 6 + diff;
  } else {
    res += diff;
  }

  return res;
}

int main() {
  std::ifstream input("input.txt");

  std::unordered_map<char, int> index;
  std::unordered_map<char, int> count;
  ++count['r'];

  index['r'] = 0;
  index['o'] = 1;
  index['y'] = 2;
  index['g'] = 3;
  index['b'] = 4;
  index['v'] = 5;

  int current_index = 0;
  int res = 0;

  char x = {};
  while (input >> x) {
    ++count[x];
    int diff = index[x] - current_index;
    res += diff_calc(diff);
  }

  auto print_key_value = [](const auto &key, const auto &value) {
    std::cout << "Key:[" << key << "] Value:[" << value << "]\n";
  };

  for (const std::pair<const char, int> &n : count)
    print_key_value(n.first, n.second);

  int max = 0;
  max += (count['r'] - 1) * 6;

  char curr = 'r';

  char order[] = {'v', 'b', 'g', 'y', 'o'};

  // roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv
  for (auto waypoint : order) {
    if (count.contains(waypoint)) {
      int diff = diff_calc(index[waypoint] - index[curr]);
      std::cout << diff << '\n';
      max += diff;
      curr = waypoint;

      max += (count[curr] - 1) * 6;
    }
  }

  std::cout << max << '\n';
  return 0;
}
