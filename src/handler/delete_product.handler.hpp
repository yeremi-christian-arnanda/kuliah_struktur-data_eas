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

  string code = input_string("Masukkan Kode: ");
  node *curr = get_by_code_avl(avl, code);

  if (curr == nullptr)
  {
    cout << "\nKomponen kode '" << code << "' tidak ditemukan.\n";
    return;
  }

  bst = delete_bst(bst, code);
  avl = delete_avl(avl, code);

  cout << "\nKomponen (" << code << ") berhasil dihapus dari BST dan AVL.\n";
}

#endif
