#ifndef MODEL_HPP
#define MODEL_HPP

#include <string>
#include <stdexcept>

using std::max;
using std::string;

class err_product_duplication : public std::runtime_error
{
  using std::runtime_error::runtime_error;
};

struct product
{
  int id;
  string code;
  string name;
  string category;
  int price;
  int stock;

  product(int id = 0, string code = "", string name = "", string category = "", int price = 0, int stock = 0)
  {
    this->id = id;
    this->code = code;
    this->name = name;
    this->category = category;
    this->price = price;
    this->stock = stock;
  }
};

struct node
{
  int height;
  node *left;
  node *right;
  product data;

  node(product data, int height = 1, node *left = nullptr, node *right = nullptr)
  {
    this->height = height;
    this->left = left;
    this->right = right;
    this->data = data;
  }
};

static int create_id()
{
  static int id = 0;
  return id++;
}

static int compare_code(const string &a, const string &b)
{
  if (a.length() < b.length())
  {
    return -1;
  }

  if (a.length() > b.length())
  {
    return 1;
  }

  for (size_t i = 0; i < a.length(); i++)
  {
    unsigned char ca = static_cast<unsigned char>(a[i]);
    unsigned char cb = static_cast<unsigned char>(b[i]);

    if (ca < cb)
    {
      return -1;
    }

    if (ca > cb)
    {
      return 1;
    }
  }

  return 0;
}

static node *get_min_node(node *n)
{
  if (n == nullptr)
  {
    return nullptr;
  }

  node *curr = n;
  while (curr->left != nullptr)
  {
    curr = curr->left;
  }

  return curr;
}

#endif
