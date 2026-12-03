#ifndef CREATE_PRODUCT_HANDLER_HPP
#define CREATE_PRODUCT_HANDLER_HPP

#include <iostream>
#include "../repo/bst.repo.hpp"
#include "../repo/avl.repo.hpp"
#include "input.validator.hpp"

using std::cout;

static void create_product(node *&bst, node *&avl)
{
  cout << "\n[ Tambah Komponen ]\n\n";

  string name = input_string("Nama     : ");
  string category = input_string("Kategori : ");
  int price = input_int("Harga    : ");
  int stock = input_int("Stok     : ");

  product p(create_id(), name, category, price, stock);

  try
  {
    bst = insert_bst(bst, p);
    avl = insert_avl(avl, p);
    cout << "\nKomponen berhasil ditambahkan ke BST dan AVL (ID: " << p.id << ").\n";
  }
  catch (const err_product_duplication &err)
  {
    cout << "\nGagal: " << err.what() << "\n";
  }
}

#endif
