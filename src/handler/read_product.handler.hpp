#ifndef READ_PRODUCT_HANDLER_HPP
#define READ_PRODUCT_HANDLER_HPP

#include <iostream>
#include <iomanip>
#include "../repo/bst.repo.hpp"
#include "../repo/avl.repo.hpp"
#include "input.validator.hpp"

using std::cout;
using std::left;
using std::setw;

static void print_row(const product &p)
{
  cout << left
       << setw(6) << p.id
       << setw(12) << p.code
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
       << setw(12) << "Kode"
       << setw(32) << "Nama Komponen"
       << setw(16) << "Kategori"
       << setw(14) << "Harga"
       << setw(8) << "Stok"
       << "\n";
  cout << string(88, '-') << "\n";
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

  cout << "1. Melalui Binary Search Tree (BST)\n";
  cout << "2. Melalui AVL Tree\n\n";

  int opt = input_int("Pilih [1-2]: ");
  cout << "\n";

  if (opt == 1)
  {
    cout << "--- Data Komponen (BST) ---\n\n";
    print_header();
    int count = 0;
    display_inorder(bst, count);
    cout << string(88, '-') << "\n";
    cout << "Total: " << count << " komponen\n";
    return;
  }

  if (opt == 2)
  {
    cout << "--- Data Komponen (AVL Tree) ---\n\n";
    print_header();
    int count = 0;
    display_inorder(avl, count);
    cout << string(88, '-') << "\n";
    cout << "Total: " << count << " komponen\n";
    return;
  }

  cout << "Pilihan tidak valid.\n";
}

static void select(node *bst, node *avl)
{
  cout << "\n[ Cari Komponen ]\n\n";

  if (avl == nullptr)
  {
    cout << "Inventaris kosong.\n";
    return;
  }

  string code = input_string("Masukkan Kode: ");
  node *target = get_by_code_avl(avl, code);

  if (target == nullptr)
  {
    cout << "\nKomponen kode '" << code << "' tidak ditemukan.\n";
    return;
  }

  cout << "\nID       : " << target->data.id << "\n";
  cout << "Kode     : " << target->data.code << "\n";
  cout << "Nama     : " << target->data.name << "\n";
  cout << "Kategori : " << target->data.category << "\n";
  cout << "Harga    : Rp" << target->data.price << "\n";
  cout << "Stok     : " << target->data.stock << "\n";
}

#endif
