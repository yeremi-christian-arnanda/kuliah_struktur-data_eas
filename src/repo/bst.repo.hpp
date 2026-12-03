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

  if (p.id == n->data.id)
  {
    throw err_product_duplication("Terjadi duplikasi produk (BST).");
  }

  if (p.id < n->data.id)
  {
    n->left = insert_bst(n->left, p);
    return n;
  }

  n->right = insert_bst(n->right, p);
  return n;
}

static node *get_by_id_bst(node *n, int id)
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

static node *delete_bst(node *n, int id)
{
  if (n == nullptr)
  {
    return nullptr;
  }

  if (id < n->data.id)
  {
    n->left = delete_bst(n->left, id);
    return n;
  }

  if (id > n->data.id)
  {
    n->right = delete_bst(n->right, id);
    return n;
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
  n->right = delete_bst(n->right, succ->data.id);
  return n;
}

static bool update_bst(node *root, int id, string name = "", string category = "", int price = -1, int stock = -1)
{
  node *target = get_by_id_bst(root, id);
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
