#ifndef AVL_REPO_HPP
#define AVL_REPO_HPP

#include "model.hpp"

static int get_height_avl(node *n)
{
  if (n == nullptr)
  {
    return 0;
  }
  return n->height;
}

static void update_height_avl(node *n)
{
  if (n == nullptr)
  {
    return;
  }
  n->height = max(get_height_avl(n->left), get_height_avl(n->right)) + 1;
}

static int get_balance_avl(node *n)
{
  if (n == nullptr)
  {
    return 0;
  }
  return get_height_avl(n->left) - get_height_avl(n->right);
}

static node *left_rotate_avl(node *root)
{
  node *new_root = root->right;
  node *transfer = new_root->left;

  new_root->left = root;
  root->right = transfer;

  update_height_avl(root);
  update_height_avl(new_root);

  return new_root;
}

static node *right_rotate_avl(node *root)
{
  node *new_root = root->left;
  node *transfer = new_root->right;

  new_root->right = root;
  root->left = transfer;

  update_height_avl(root);
  update_height_avl(new_root);

  return new_root;
}

static node *rebalance_avl(node *n)
{
  if (n == nullptr)
  {
    return nullptr;
  }

  update_height_avl(n);

  int bf = get_balance_avl(n);

  if (bf > 1)
  {
    if (get_balance_avl(n->left) < 0)
    {
      n->left = left_rotate_avl(n->left);
    }
    return right_rotate_avl(n);
  }

  if (bf < -1)
  {
    if (get_balance_avl(n->right) > 0)
    {
      n->right = right_rotate_avl(n->right);
    }
    return left_rotate_avl(n);
  }

  return n;
}

static node *insert_avl(node *n, product p)
{
  if (n == nullptr)
  {
    return new node(p);
  }

  int cmp = compare_code(p.code, n->data.code);

  if (cmp == 0)
  {
    throw err_product_duplication("Terjadi duplikasi produk (AVL).");
  }

  if (cmp < 0)
  {
    n->left = insert_avl(n->left, p);
    return rebalance_avl(n);
  }

  n->right = insert_avl(n->right, p);
  return rebalance_avl(n);
}

static node *get_by_code_avl(node *n, const string &code)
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

static node *delete_avl(node *n, const string &code)
{
  if (n == nullptr)
  {
    return nullptr;
  }

  int cmp = compare_code(code, n->data.code);

  if (cmp < 0)
  {
    n->left = delete_avl(n->left, code);
    return rebalance_avl(n);
  }

  if (cmp > 0)
  {
    n->right = delete_avl(n->right, code);
    return rebalance_avl(n);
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
  n->right = delete_avl(n->right, succ->data.code);
  return rebalance_avl(n);
}

static bool update_avl(node *root, const string &code, string name = "", string category = "", int price = -1, int stock = -1)
{
  node *target = get_by_code_avl(root, code);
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
