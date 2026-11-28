#include <string>
#include <vector>

using std::string;
using std::vector;

// 22. Generate Parentheses
// https://leetcode.com/problems/generate-parentheses/

// Given n pairs of parentheses (1 <= n <= 8)
// Return all generated combinations of well formed parentheses
class Solution {
public:
  vector<string> generateParenthesis(int n) {
    vector<string> res;
    const size_t MAX_SIZE = 2 * (size_t)n;
    string buffer(MAX_SIZE, ' ');

    auto backtracking = [&](auto &self, size_t open, size_t close) {
      size_t pos = open + close;
      if (pos == (size_t)n * 2) {
        res.push_back(buffer);
        return;
      }
      if (open < (size_t)n) {
        buffer[pos] = '(';
        self(self, open + 1, close);
      }
      if (close < open) {
        buffer[pos] = ')';
        self(self, open, close + 1);
      }
    };

    backtracking(backtracking, 0, 0);
    return res;
  }
};

static void print_vector(const vector<string> &items) {
  for (size_t i = 0; i < items.size(); ++i) {
    if (i != 0) {
      printf(" ");
    }
    printf("%s", items[i].c_str());
  }
  printf("\n");
}

static void print_case(int num) {
  static Solution s;
  print_vector(s.generateParenthesis(num));
}

int main() {
  // Cases
  print_case(3); // expected: ["((()))","(()())","(())()","()(())","()()()"]
  print_case(1); // expected: ["()"]
  print_case(2); // expected: ["(())", "()()"]
}