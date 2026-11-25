#ifndef BST_REPO_HPP
#define BST_REPO_HPP

#include "model.hpp"

static int get_height_bst(node *n)
{
  if (n == nullptr)
  {
    return 0;
  }
  return 1 + max(get_height_bst(n->left), get_height_bst(n->right));
}

static node *insert_bst(node *n, product p)
{
  if (n == nullptr)
  {
    return new node(p);
  }

  int cmp = compare_code(p.code, n->data.code);

  if (cmp == 0)
  {
    throw err_product_duplication("Terjadi duplikasi produk (BST).");
  }

  if (cmp < 0)
  {
    n->left = insert_bst(n->left, p);
    return n;
  }

  n->right = insert_bst(n->right, p);
  return n;
}

static node *get_by_code_bst(node *n, const string &code)
{
  node *curr = n;
  while (curr != nullptr)
  {
    int cmp = compare_code(code, curr->data.code);

    if (cmp == 0)
    {
      return curr;
    }

    if (cmp < 0)
    {
      curr = curr->left;
      continue;
    }

    curr = curr->right;
  }

  return nullptr;
}

static node *delete_bst(node *n, const string &code)
{
  if (n == nullptr)
  {
    return nullptr;
  }

  int cmp = compare_code(code, n->data.code);

  if (cmp < 0)
  {
    n->left = delete_bst(n->left, code);
    return n;
  }

  if (cmp > 0)
  {
    n->right = delete_bst(n->right, code);
    return n;
  }

  if (n->left == nullptr && n->right == nullptr)
  {
    delete n;
    return nullptr;
  }

  if (n->left == nullptr)
  {
    node *child = n->right;
    delete n;
    return child;
  }

  if (n->right == nullptr)
  {
    node *child = n->left;
    delete n;
    return child;
  }

  node *succ = get_min_node(n->right);
  n->data = succ->data;
  n->right = delete_bst(n->right, succ->data.code);
  return n;
}

static bool update_bst(node *root, const string &code, string name = "", string category = "", int price = -1, int stock = -1)
{
  node *target = get_by_code_bst(root, code);
  if (target == nullptr)
  {
    return false;
  }

  if (!name.empty())
  {
    target->data.name = name;
  }

  if (!category.empty())
  {
    target->data.category = category;
  }

  if (price >= 0)
  {
    target->data.price = price;
  }

  if (stock >= 0)
  {
    target->data.stock = stock;
  }

  return true;
}

#endif
