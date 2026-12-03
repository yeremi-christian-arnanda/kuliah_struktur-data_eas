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

product make_product(int id, const string &name = "Prod", int price = 1000, int stock = 10)
{
  return product(id, name, "TestCat", price, stock);
}

void collect_ids(node *root, vector<int> &ids)
{
  if (!root)
    return;
  collect_ids(root->left, ids);
  ids.push_back(root->data.id);
  collect_ids(root->right, ids);
}

bool is_sorted_id(node *root)
{
  vector<int> ids;
  collect_ids(root, ids);
  for (size_t i = 1; i < ids.size(); ++i)
  {
    if (ids[i - 1] >= ids[i])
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

void test_bst()
{
  cout << "Testing Pure BST... ";
  node *root = nullptr;
  root = insert_bst(root, make_product(1, "A"));
  root = insert_bst(root, make_product(2, "B"));
  root = insert_bst(root, make_product(3, "C"));

  assert(root->data.id == 1);
  assert(root->right->data.id == 2);
  assert(root->right->right->data.id == 3);
  assert(get_height_bst(root) == 3);
  assert(is_sorted_id(root));

  node *found = get_by_id_bst(root, 2);
  assert(found != nullptr && found->data.id == 2);

  bool ok = update_bst(root, 2, "New BST Name");
  assert(ok);
  assert(get_by_id_bst(root, 2)->data.name == "New BST Name");

  root = delete_bst(root, 2);
  assert(get_by_id_bst(root, 2) == nullptr);
  assert(root->right->data.id == 3);
  assert(get_height_bst(root) == 2);
  cout << "PASSED" << endl;
}

void test_avl()
{
  cout << "Testing AVL Tree... ";
  node *root = nullptr;
  root = insert_avl(root, make_product(1, "A"));
  root = insert_avl(root, make_product(2, "B"));
  root = insert_avl(root, make_product(3, "C"));

  assert(root->data.id == 2);
  assert(root->left->data.id == 1);
  assert(root->right->data.id == 3);
  assert(get_height_avl(root) == 2);
  assert(is_balanced_avl(root));
  assert(is_sorted_id(root));

  node *found = get_by_id_avl(root, 2);
  assert(found != nullptr && found->data.id == 2);

  bool ok = update_avl(root, 2, "New AVL Name");
  assert(ok);
  assert(get_by_id_avl(root, 2)->data.name == "New AVL Name");

  root = delete_avl(root, 2);
  assert(get_by_id_avl(root, 2) == nullptr);
  assert(is_balanced_avl(root));
  assert(is_sorted_id(root));
  cout << "PASSED" << endl;
}

int main()
{
  cout
      << "=== Running Unit Tests for UAS ===" << endl
      << endl;

  test_bst();
  test_avl();

  cout
      << endl
      << "=== ALL TESTS PASSED ===" << endl;
  return 0;
}
