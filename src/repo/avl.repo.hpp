#ifndef AVL_REPO_HPP
#define AVL_REPO_HPP

#include "model.hpp"
#include <vector>
#include <string>

using std::string;
using std::to_string;
using std::vector;

static bool avl_track_rotations = false;
static vector<string> avl_rotation_logs;

static int avl_get_height(node *n)
{
  return n == nullptr ? 0 : 1 + max(avl_get_height(n->left), avl_get_height(n->right));
}

static int avl_count_nodes(node *n)
{
  return n == nullptr ? 0 : 1 + avl_count_nodes(n->left) + avl_count_nodes(n->right);
}

static int avl_assign_cols(node *n, int level, int &idx, int spacing, vector<string> &canvas)
{
  if (n == nullptr)
    return -1;
  int left_col = avl_assign_cols(n->left, level + 1, idx, spacing, canvas);
  int my_col = idx * spacing;
  idx++;
  int right_col = avl_assign_cols(n->right, level + 1, idx, spacing, canvas);

  int row = level * 2;
  string label = to_string(n->data.id);
  int start_col = my_col - (int)label.size() / 2;
  for (int i = 0; i < (int)label.size(); i++)
  {
    int c = start_col + i;
    if (c >= 0 && c < (int)canvas[row].size())
      canvas[row][c] = label[i];
  }
  if (left_col != -1 && row + 1 < (int)canvas.size())
  {
    int slash_col = (my_col + left_col) / 2;
    if (slash_col >= 0 && slash_col < (int)canvas[row + 1].size())
      canvas[row + 1][slash_col] = '/';
  }
  if (right_col != -1 && row + 1 < (int)canvas.size())
  {
    int bslash_col = (my_col + right_col) / 2;
    if (bslash_col >= 0 && bslash_col < (int)canvas[row + 1].size())
      canvas[row + 1][bslash_col] = '\\';
  }
  return my_col;
}

static string capture_subtree_visual(node *root, const string &indent = "    ")
{
  if (root == nullptr)
    return indent + "(kosong)\n";
  int h = avl_get_height(root);
  int total = avl_count_nodes(root);
  int rows = h * 2 - 1;
  int spacing = 4;
  int width = total * spacing + 4;
  vector<string> canvas(rows, string(width, ' '));
  int idx = 0;
  avl_assign_cols(root, 0, idx, spacing, canvas);

  string out;
  for (const string &line : canvas)
  {
    size_t last = line.find_last_not_of(' ');
    if (last != string::npos)
    {
      out += indent + line.substr(0, last + 1) + "\n";
    }
  }
  return out;
}

static void start_avl_rotation_tracking()
{
  avl_rotation_logs.clear();
  avl_track_rotations = true;
}

static vector<string> stop_avl_rotation_tracking()
{
  avl_track_rotations = false;
  return avl_rotation_logs;
}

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
      string before_vis = avl_track_rotations ? capture_subtree_visual(n) : "";
      int left_id = n->left->data.id;
      int node_id = n->data.id;
      n->left = left_rotate_avl(n->left);
      node *res = right_rotate_avl(n);
      if (avl_track_rotations)
      {
        string msg = "Rotasi LR (Left-Right): Left Rotate pada [" + to_string(left_id) + "], lalu Right Rotate pada [" + to_string(node_id) + "]\n";
        msg += "  Sebelum:\n" + before_vis;
        msg += "  Sesudah:\n" + capture_subtree_visual(res);
        avl_rotation_logs.push_back(msg);
      }
      return res;
    }
    else
    {
      string before_vis = avl_track_rotations ? capture_subtree_visual(n) : "";
      int node_id = n->data.id;
      node *res = right_rotate_avl(n);
      if (avl_track_rotations)
      {
        string msg = "Rotasi LL (Right Rotate) pada [" + to_string(node_id) + "]\n";
        msg += "  Sebelum:\n" + before_vis;
        msg += "  Sesudah:\n" + capture_subtree_visual(res);
        avl_rotation_logs.push_back(msg);
      }
      return res;
    }
  }

  if (bf < -1)
  {
    if (get_balance_avl(n->right) > 0)
    {
      string before_vis = avl_track_rotations ? capture_subtree_visual(n) : "";
      int right_id = n->right->data.id;
      int node_id = n->data.id;
      n->right = right_rotate_avl(n->right);
      node *res = left_rotate_avl(n);
      if (avl_track_rotations)
      {
        string msg = "Rotasi RL (Right-Left): Right Rotate pada [" + to_string(right_id) + "], lalu Left Rotate pada [" + to_string(node_id) + "]\n";
        msg += "  Sebelum:\n" + before_vis;
        msg += "  Sesudah:\n" + capture_subtree_visual(res);
        avl_rotation_logs.push_back(msg);
      }
      return res;
    }
    else
    {
      string before_vis = avl_track_rotations ? capture_subtree_visual(n) : "";
      int node_id = n->data.id;
      node *res = left_rotate_avl(n);
      if (avl_track_rotations)
      {
        string msg = "Rotasi RR (Left Rotate) pada [" + to_string(node_id) + "]\n";
        msg += "  Sebelum:\n" + before_vis;
        msg += "  Sesudah:\n" + capture_subtree_visual(res);
        avl_rotation_logs.push_back(msg);
      }
      return res;
    }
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
