#ifndef UPDATE_PRODUCT_HANDLER_HPP
#define UPDATE_PRODUCT_HANDLER_HPP

#include <iostream>
#include "../repo/bst.repo.hpp"
#include "../repo/avl.repo.hpp"
#include "input.validator.hpp"

using std::cout;

static void update_product(node *bst, node *avl)
{
  cout << "\n[ Perbarui Komponen ]\n\n";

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

  cout << "\nData Saat Ini (" << curr->data.code << "):\n";
  cout << "Nama     : " << curr->data.name << "\n";
  cout << "Kategori : " << curr->data.category << "\n";
  cout << "Harga    : " << curr->data.price << "\n";
  cout << "Stok     : " << curr->data.stock << "\n\n";

  string name = input_string_opt("Nama baru     : ");
  string category = input_string_opt("Kategori baru : ");
  int price = input_int_opt("Harga baru    : ");
  int stock = input_int_opt("Stok baru     : ");

  bool ok_bst = update_bst(bst, code, name, category, price, stock);
  bool ok_avl = update_avl(avl, code, name, category, price, stock);

  if (!ok_bst || !ok_avl)
  {
    cout << "\nGagal memperbarui komponen.\n";
    return;
  }

  cout << "\nKomponen berhasil diperbarui pada BST dan AVL.\n";
}

#endif
