#ifndef TREE_VISUAL_HPP
#define TREE_VISUAL_HPP

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <algorithm>
#include "../repo/model.hpp"

using std::cout;
using std::left;
using std::max;
using std::setw;
using std::string;
using std::to_string;
using std::vector;

static int get_tree_height(node *n)
{
  if (n == nullptr)
  {
    return 0;
  }
  return 1 + max(get_tree_height(n->left), get_tree_height(n->right));
}

static int count_tree_nodes(node *n)
{
  if (n == nullptr)
  {
    return 0;
  }
  return 1 + count_tree_nodes(n->left) + count_tree_nodes(n->right);
}

static int assign_inorder_cols(node *n, int level, int &idx, int spacing, vector<string> &canvas)
{
  if (n == nullptr)
  {
    return -1;
  }

  int left_col = assign_inorder_cols(n->left, level + 1, idx, spacing, canvas);
  int my_col = idx * spacing;
  idx++;
  int right_col = assign_inorder_cols(n->right, level + 1, idx, spacing, canvas);

  int row = level * 2;
  string label = to_string(n->data.id);
  int start_col = my_col - (int)label.size() / 2;
  for (int i = 0; i < (int)label.size(); i++)
  {
    int c = start_col + i;
    if (c >= 0 && c < (int)canvas[row].size())
    {
      canvas[row][c] = label[i];
    }
  }

  if (left_col != -1 && row + 1 < (int)canvas.size())
  {
    int slash_col = (my_col + left_col) / 2;
    if (slash_col >= 0 && slash_col < (int)canvas[row + 1].size())
    {
      canvas[row + 1][slash_col] = '/';
    }
  }

  if (right_col != -1 && row + 1 < (int)canvas.size())
  {
    int bslash_col = (my_col + right_col) / 2;
    if (bslash_col >= 0 && bslash_col < (int)canvas[row + 1].size())
    {
      canvas[row + 1][bslash_col] = '\\';
    }
  }

  return my_col;
}

static void print_tree(node *root, const string &title)
{
  cout << "--- " << title << " ---\n";
  if (root == nullptr)
  {
    cout << "  (kosong)\n\n";
    return;
  }

  int h = get_tree_height(root);
  int total_nodes = count_tree_nodes(root);
  int rows = h * 2 - 1;
  int spacing = 4;
  int width = total_nodes * spacing + 4;

  vector<string> canvas(rows, string(width, ' '));
  int idx = 0;
  assign_inorder_cols(root, 0, idx, spacing, canvas);

  for (const string &line : canvas)
  {
    size_t last = line.find_last_not_of(' ');
    if (last != string::npos)
    {
      cout << "  " << line.substr(0, last + 1) << "\n";
    }
  }
  cout << "\n";
}

static int trace_node_steps(node *root, int id, const string &tree_name, const string &action_label)
{
  cout << "[" << tree_name << "]\n";
  if (root == nullptr)
  {
    cout << "langkah 1 : (tree kosong) -> " << action_label << " [" << id << "]\n";
    cout << "langkah node : (kosong)\n\n";
    return 0;
  }

  node *curr = root;
  int steps = 0;
  vector<int> path;

  while (curr != nullptr)
  {
    steps++;
    path.push_back(curr->data.id);
    string pos = (steps == 1) ? "Root" : "Node";

    if (id == curr->data.id)
    {
      cout << "langkah " << steps << " : " << pos << "[" << curr->data.id << "] (" << id << " == " << curr->data.id << ") -> " << action_label << " [" << id << "]\n";
      break;
    }
    else if (id < curr->data.id)
    {
      if (curr->left == nullptr)
      {
        cout << "langkah " << steps << " : " << pos << "[" << curr->data.id << "] (" << id << " < " << curr->data.id << " -> kiri kosong) -> " << action_label << " [" << id << "]\n";
        break;
      }
      cout << "langkah " << steps << " : " << pos << "[" << curr->data.id << "] (" << id << " < " << curr->data.id << " -> ke kiri)\n";
      curr = curr->left;
    }
    else
    {
      if (curr->right == nullptr)
      {
        cout << "langkah " << steps << " : " << pos << "[" << curr->data.id << "] (" << id << " > " << curr->data.id << " -> kanan kosong) -> " << action_label << " [" << id << "]\n";
        break;
      }
      cout << "langkah " << steps << " : " << pos << "[" << curr->data.id << "] (" << id << " > " << curr->data.id << " -> ke kanan)\n";
      curr = curr->right;
    }
  }

  cout << "langkah node : ";
  for (size_t i = 0; i < path.size(); i++)
  {
    if (i > 0)
    {
      cout << " -> ";
    }
    cout << path[i];
  }
  cout << "\n\n";
  return steps;
}

static void trace_both_trees(node *bst, node *avl, int id, const string &op_name, const string &action_label, int &bst_steps, int &avl_steps)
{
  cout << "\n--- Proses Langkah Node (" << op_name << ") ---\n";
  bst_steps = trace_node_steps(bst, id, "BST", action_label);
  avl_steps = trace_node_steps(avl, id, "AVL", action_label);
  cout << "  Total Langkah           : BST = " << bst_steps
       << " | AVL = " << avl_steps
       << " (Keseluruhan: " << (bst_steps + avl_steps) << " langkah)\n";
}

static void print_avl_rotations(const vector<string> &logs)
{
  cout << "--- Step Rotasi AVL ---\n";
  if (logs.empty())
  {
    cout << "  (tidak ada rotasi, tree tetap seimbang)\n\n";
    return;
  }
  for (size_t i = 0; i < logs.size(); i++)
  {
    cout << "  rotasi " << (i + 1) << " : " << logs[i] << "\n";
  }
  cout << "\n";
}

static int get_balance_factor(node *n)
{
  if (n == nullptr)
  {
    return 0;
  }
  return get_tree_height(n->left) - get_tree_height(n->right);
}

static int get_max_imbalance(node *n)
{
  if (n == nullptr)
  {
    return 0;
  }
  int bf = get_balance_factor(n);
  int abs_bf = bf < 0 ? -bf : bf;
  return max(abs_bf, max(get_max_imbalance(n->left), get_max_imbalance(n->right)));
}

static void print_bst_avl_comparison(node *bst, node *avl, int bst_steps, int avl_steps, const string &op_label)
{
  int bst_h = get_tree_height(bst);
  int avl_h = get_tree_height(avl);
  int total_nodes = count_tree_nodes(avl);
  int bst_bf = get_balance_factor(bst);
  int avl_bf = get_balance_factor(avl);
  int bst_max_bf = get_max_imbalance(bst);
  int avl_max_bf = get_max_imbalance(avl);

  string bst_status = (bst_max_bf <= 1) ? "Seimbang" : "Tidak seimbang";
  string avl_status = (avl_max_bf <= 1) ? "Seimbang" : "Tidak seimbang";

  cout << "--- Perbandingan Detail BST vs AVL (" << op_label << ") ---\n";
  cout << left
       << setw(26) << "Metrik"
       << setw(20) << "BST"
       << setw(20) << "AVL Tree"
       << "\n";
  cout << string(66, '-') << "\n";
  cout << left
       << setw(26) << "Tinggi Tree"
       << setw(20) << bst_h
       << setw(20) << avl_h
       << "\n";
  cout << left
       << setw(26) << "Jumlah Node"
       << setw(20) << total_nodes
       << setw(20) << total_nodes
       << "\n";
  cout << left
       << setw(26) << "Balance Factor Root"
       << setw(20) << bst_bf
       << setw(20) << avl_bf
       << "\n";
  cout << left
       << setw(26) << "Maks |Balance Factor|"
       << setw(20) << bst_max_bf
       << setw(20) << avl_max_bf
       << "\n";
  cout << left
       << setw(26) << "Kondisi Struktur"
       << setw(20) << bst_status
       << setw(20) << avl_status
       << "\n";
  if (bst_steps >= 0 && avl_steps >= 0)
  {
    cout << left
         << setw(26) << "Langkah Traversal"
         << setw(20) << bst_steps
         << setw(20) << avl_steps
         << "\n";
  }
  cout << string(66, '-') << "\n\n\n\n";
}

#endif
