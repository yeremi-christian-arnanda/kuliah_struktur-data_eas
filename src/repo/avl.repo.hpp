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

  if (p.id == n->data.id)
  {
    throw err_product_duplication("Terjadi duplikasi produk (AVL).");
  }

  if (p.id < n->data.id)
  {
    n->left = insert_avl(n->left, p);
    return rebalance_avl(n);
  }

  n->right = insert_avl(n->right, p);
  return rebalance_avl(n);
}

static node *get_by_id_avl(node *n, int id)
{
  node *curr = n;
  while (curr != nullptr)
  {
    if (id == curr->data.id)
    {
      return curr;
    }

    if (id < curr->data.id)
    {
      curr = curr->left;
      continue;
    }

    curr = curr->right;
  }

  return nullptr;
}

static node *delete_avl(node *n, int id)
{
  if (n == nullptr)
  {
    return nullptr;
  }

  if (id < n->data.id)
  {
    n->left = delete_avl(n->left, id);
    return rebalance_avl(n);
  }

  if (id > n->data.id)
  {
    n->right = delete_avl(n->right, id);
    return rebalance_avl(n);
  }

  // id == n->data.id
  if (n->left == nullptr && n->right == nullptr)
  {
    delete n;
    return nullptr;
  }

  if (n->left == nullptr)
  {
    node *child = n->right;
    delete n;
    return rebalance_avl(child);
  }

  if (n->right == nullptr)
  {
    node *child = n->left;
    delete n;
    return rebalance_avl(child);
  }

  node *succ = get_min_node(n->right);
  n->data = succ->data;
  n->right = delete_avl(n->right, succ->data.id);
  return rebalance_avl(n);
}

static bool update_avl(node *root, int id, string name = "", string category = "", int price = -1, int stock = -1)
{
  node *target = get_by_id_avl(root, id);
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
