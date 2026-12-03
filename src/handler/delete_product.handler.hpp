#ifndef DELETE_PRODUCT_HANDLER_HPP
#define DELETE_PRODUCT_HANDLER_HPP

#include <iostream>
#include "../repo/bst.repo.hpp"
#include "../repo/avl.repo.hpp"
#include "input.validator.hpp"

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

  bst = delete_bst(bst, id);
  avl = delete_avl(avl, id);

  cout << "\nKomponen (ID: " << id << ") berhasil dihapus dari BST dan AVL.\n";
}

#endif
