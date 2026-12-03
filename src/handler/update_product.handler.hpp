#ifndef UPDATE_PRODUCT_HANDLER_HPP
#define UPDATE_PRODUCT_HANDLER_HPP

#include <iostream>
#include "../repo/bst.repo.hpp"
#include "../repo/avl.repo.hpp"
#include "input.validator.hpp"
#include "tree_visual.hpp"

using std::cout;

static void update_product(node *bst, node *avl)
{
  cout << "\n[ Perbarui Komponen ]\n\n";

  if (avl == nullptr)
  {
    cout << "Inventaris kosong.\n";
    return;
  }

  int id = input_int("Masukkan ID: ");
  node *curr = get_by_id_avl(avl, id);

  if (curr == nullptr)
  {
    cout << "\nKomponen ID '" << id << "' tidak ditemukan.\n";
    return;
  }

  cout << "\nData Saat Ini (ID: " << curr->data.id << "):\n";
  cout << "Nama     : " << curr->data.name << "\n";
  cout << "Kategori : " << curr->data.category << "\n";
  cout << "Harga    : " << curr->data.price << "\n";
  cout << "Stok     : " << curr->data.stock << "\n\n";

  string name = input_string_opt("Nama baru     : ");
  string category = input_string_opt("Kategori baru : ");
  int price = input_int_opt("Harga baru    : ");
  int stock = input_int_opt("Stok baru     : ");

  int bst_steps = 0, avl_steps = 0;
  trace_both_trees(bst, avl, id, "Update", "Perbarui", bst_steps, avl_steps);

  bool ok_bst = update_bst(bst, id, name, category, price, stock);
  bool ok_avl = update_avl(avl, id, name, category, price, stock);

  if (!ok_bst || !ok_avl)
  {
    cout << "\nGagal memperbarui komponen.\n";
    return;
  }

  cout << "\nKomponen berhasil diperbarui pada BST dan AVL.\n\n";
  print_tree(bst, "Struktur Tree Terbaru (BST)");
  print_tree(avl, "Struktur Tree Terbaru (AVL)");
  print_bst_avl_comparison(bst, avl, bst_steps, avl_steps, "Update");
}

#endif
