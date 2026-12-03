#ifndef READ_PRODUCT_HANDLER_HPP
#define READ_PRODUCT_HANDLER_HPP

#include <iostream>
#include <iomanip>
#include "../repo/bst.repo.hpp"
#include "../repo/avl.repo.hpp"
#include "input.validator.hpp"
#include "tree_visual.hpp"

using std::cout;
using std::left;
using std::setw;

static void print_row(const product &p)
{
  cout << left
       << setw(6) << p.id
       << setw(32) << p.name
       << setw(16) << p.category
       << setw(14) << p.price
       << setw(8) << p.stock
       << "\n";
}

static void print_header()
{
  cout << left
       << setw(6) << "ID"
       << setw(32) << "Nama Komponen"
       << setw(16) << "Kategori"
       << setw(14) << "Harga"
       << setw(8) << "Stok"
       << "\n";
  cout << string(76, '-') << "\n";
}

static void display_inorder(node *n, int &count)
{
  if (n == nullptr)
  {
    return;
  }

  display_inorder(n->left, count);
  print_row(n->data);
  count++;
  display_inorder(n->right, count);
}

static void select_all(node *bst, node *avl)
{
  cout << "\n[ Tampilkan Komponen ]\n\n";

  if (bst == nullptr && avl == nullptr)
  {
    cout << "Inventaris kosong.\n";
    return;
  }

  cout << "--- Data Komponen ---\n\n";
  print_header();
  int count = 0;
  display_inorder(avl != nullptr ? avl : bst, count);
  cout << string(76, '-') << "\n";
  cout << "Total: " << count << " komponen\n\n";

  print_tree(bst, "Struktur Tree (BST)");
  print_tree(avl, "Struktur Tree (AVL)");
  print_bst_avl_comparison(bst, avl, -1, -1, "View");
}

static void select(node *bst, node *avl)
{
  cout << "\n[ Cari Komponen ]\n\n";

  if (avl == nullptr)
  {
    cout << "Inventaris kosong.\n";
    return;
  }

  int id = input_int("Masukkan ID: ");
  node *target = get_by_id_avl(avl, id);

  if (target == nullptr)
  {
    cout << "\nKomponen ID '" << id << "' tidak ditemukan.\n";
    return;
  }

  int bst_steps = 0, avl_steps = 0;
  trace_both_trees(bst, avl, id, "Search", "Ditemukan", bst_steps, avl_steps);

  cout << "\nID       : " << target->data.id << "\n";
  cout << "Nama     : " << target->data.name << "\n";
  cout << "Kategori : " << target->data.category << "\n";
  cout << "Harga    : Rp" << target->data.price << "\n";
  cout << "Stok     : " << target->data.stock << "\n\n";

  print_tree(bst, "Struktur Tree (BST)");
  print_tree(avl, "Struktur Tree (AVL)");
  print_bst_avl_comparison(bst, avl, bst_steps, avl_steps, "Search");
}

#endif
