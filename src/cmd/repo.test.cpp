#include <cassert>
#include <iostream>
#include <string>
#include <vector>
#include "./../repo/bst.repo.hpp"
#include "./../repo/avl.repo.hpp"

using std::cout;
using std::endl;
using std::string;
using std::vector;

product make_product(int id, const string &code, const string &name = "Prod", int price = 1000, int stock = 10)
{
  return product(id, code, name, "TestCat", price, stock);
}

void collect_codes(node *root, vector<string> &codes)
{
  if (!root)
    return;
  collect_codes(root->left, codes);
  codes.push_back(root->data.code);
  collect_codes(root->right, codes);
}

bool is_sorted_code(node *root)
{
  vector<string> codes;
  collect_codes(root, codes);
  for (size_t i = 1; i < codes.size(); ++i)
  {
    if (compare_code(codes[i - 1], codes[i]) >= 0)
      return false;
  }
  return true;
}

bool is_balanced_avl(node *root)
{
  if (!root)
    return true;
  int bal = get_balance_avl(root);
  if (bal < -1 || bal > 1)
    return false;
  return is_balanced_avl(root->left) && is_balanced_avl(root->right);
}

void test_compare_code()
{
  cout << "Testing compare_code()... ";
  assert(compare_code("A", "AA") < 0);
  assert(compare_code("AA", "A") > 0);
  assert(compare_code("CPU", "RAM-001") < 0);
  assert(compare_code("CPU-001", "CPU-002") < 0);
  assert(compare_code("CPU-001", "CPU-001") == 0);
  cout << "PASSED" << endl;
}

void test_bst()
{
  cout << "Testing Pure BST... ";
  node *root = nullptr;
  root = insert_bst(root, make_product(1, "A01"));
  root = insert_bst(root, make_product(2, "B01"));
  root = insert_bst(root, make_product(3, "C01"));

  assert(root->data.code == "A01");
  assert(root->right->data.code == "B01");
  assert(root->right->right->data.code == "C01");
  assert(get_height_bst(root) == 3);
  assert(is_sorted_code(root));

  node *found = get_by_code_bst(root, "B01");
  assert(found != nullptr && found->data.code == "B01");

  bool ok = update_bst(root, "B01", "New BST Name");
  assert(ok);
  assert(get_by_code_bst(root, "B01")->data.name == "New BST Name");

  root = delete_bst(root, "B01");
  assert(get_by_code_bst(root, "B01") == nullptr);
  assert(root->right->data.code == "C01");
  assert(get_height_bst(root) == 2);
  cout << "PASSED" << endl;
}

void test_avl()
{
  cout << "Testing AVL Tree... ";
  node *root = nullptr;
  root = insert_avl(root, make_product(1, "A01"));
  root = insert_avl(root, make_product(2, "B01"));
  root = insert_avl(root, make_product(3, "C01"));

  assert(root->data.code == "B01");
  assert(root->left->data.code == "A01");
  assert(root->right->data.code == "C01");
  assert(get_height_avl(root) == 2);
  assert(is_balanced_avl(root));
  assert(is_sorted_code(root));

  node *found = get_by_code_avl(root, "B01");
  assert(found != nullptr && found->data.code == "B01");

  bool ok = update_avl(root, "B01", "New AVL Name");
  assert(ok);
  assert(get_by_code_avl(root, "B01")->data.name == "New AVL Name");

  root = delete_avl(root, "B01");
  assert(get_by_code_avl(root, "B01") == nullptr);
  assert(is_balanced_avl(root));
  assert(is_sorted_code(root));
  cout << "PASSED" << endl;
}

int main()
{
  cout
      << "=== Running Unit Tests for UAS ===" << endl
      << endl;

  test_compare_code();
  test_bst();
  test_avl();

  cout
      << endl
      << "=== ALL TESTS PASSED ===" << endl;
  return 0;
}
