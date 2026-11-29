#include <string>
#include <vector>

using std::string;
using std::vector;

// 23. Merge k Sorted Lists
// https://leetcode.com/problems/merge-k-sorted-lists/description/

// Given an array of K linked-lists lists,
// each linked list is sorted in ascending order.
// Merge all linked lists into one sorted linked-list and return it.

struct ListNode {
  int val;
  ListNode *next;
  ListNode() : val(0), next(nullptr) {}
  ListNode(int x) : val(x), next(nullptr) {}
  ListNode(int x, ListNode *next) : val(x), next(next) {}
};

class Solution {
public:
  ListNode *mergeKLists(vector<ListNode *> &lists) {
    (void)lists;
    return {};
  }
};

static void printNodes(const ListNode *head) {
  for (const ListNode *p = head; p != nullptr; p = p->next) {
    if (p != head) {
      printf(" ");
    }
    printf("%d", p->val);
  }
  printf("\n");
}

static void freeNodes(ListNode *head) {
  while (head != nullptr) {
    ListNode *t = head;
    head = head->next;
    delete t;
  }
}

static ListNode *buildNodes(const std::initializer_list<int> &values) {
  ListNode dummy(0);
  ListNode *tail = &dummy;
  for (int x : values) {
    tail->next = new ListNode(x);
    tail = tail->next;
  }
  return dummy.next;
}

static void freeLists(std::vector<ListNode *> &lists) {
  for (ListNode *head : lists) {
    freeNodes(head);
  }
}

static std::vector<ListNode *>
buildLists(const std::vector<std::initializer_list<int>> &values) {
  std::vector<ListNode *> lists;
  lists.reserve(values.size());
  for (const auto &v : values) {
    lists.push_back(buildNodes(v));
  }
  return lists;
}

static void printCase(const std::vector<std::initializer_list<int>> &values) {
  static Solution s;
  std::vector<ListNode *> lists = buildLists(values);
  ListNode *merged = s.mergeKLists(lists);
  printNodes(merged);
  freeNodes(merged);
  freeLists(lists);
}

int main() {
  // Cases
  printCase({{1, 4, 5}, {1, 3, 4}, {2, 6}}); // expected: {1,1,2,3,4,4,5,6}
  printCase({});                             // expected: {}
  printCase({{}});                           // expected: {}
}
