#ifndef DELETE_PRODUCT_HANDLER_HPP
#define DELETE_PRODUCT_HANDLER_HPP

#include <iostream>
#include "../repo/bst.repo.hpp"
#include "../repo/avl.repo.hpp"
#include "input.validator.hpp"
#include "tree_visual.hpp"

using std::cout;

static void delete_product(node *&bst, node *&avl)
{
  cout << "\n[ Hapus Komponen ]\n\n";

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

  int bst_steps = 0, avl_steps = 0;
  trace_both_trees(bst, avl, id, "Delete", "Hapus", bst_steps, avl_steps);

  bst = delete_bst(bst, id);
  start_avl_rotation_tracking();
  avl = delete_avl(avl, id);
  vector<string> rot_logs = stop_avl_rotation_tracking();

  cout << "\nKomponen (ID: " << id << ") berhasil dihapus dari BST dan AVL.\n\n";
  print_avl_rotations(rot_logs);
  print_tree(bst, "Struktur Tree Terbaru (BST)");
  print_tree(avl, "Struktur Tree Terbaru (AVL)");
  print_bst_avl_comparison(bst, avl, bst_steps, avl_steps, "Delete");
}

#endif
