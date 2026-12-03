#ifndef CREATE_PRODUCT_HANDLER_HPP
#define CREATE_PRODUCT_HANDLER_HPP

#include <iostream>
#include "../repo/bst.repo.hpp"
#include "../repo/avl.repo.hpp"
#include "input.validator.hpp"
#include "tree_visual.hpp"

using std::cout;

static void create_product(node *&bst, node *&avl)
{
  cout << "\n[ Tambah Komponen ]\n\n";

  int id = input_int("ID       : ");
  if (get_by_id_avl(avl, id) != nullptr)
  {
    cout << "\nGagal: Komponen dengan ID '" << id << "' sudah terdaftar.\n";
    return;
  }

  string name = input_string("Nama     : ");
  string category = input_string("Kategori : ");
  int price = input_int("Harga    : ");
  int stock = input_int("Stok     : ");

  product p(id, name, category, price, stock);

  try
  {
    int bst_steps = 0, avl_steps = 0;
    trace_both_trees(bst, avl, p.id, "Create", "Sisip", bst_steps, avl_steps);

    bst = insert_bst(bst, p);
    start_avl_rotation_tracking();
    avl = insert_avl(avl, p);
    vector<string> rot_logs = stop_avl_rotation_tracking();
    cout << "\nKomponen berhasil ditambahkan ke BST dan AVL (ID: " << p.id << ").\n\n";

    print_avl_rotations(rot_logs);
    print_tree(bst, "Struktur Tree Terbaru (BST)");
    print_tree(avl, "Struktur Tree Terbaru (AVL)");
    print_bst_avl_comparison(bst, avl, bst_steps, avl_steps, "Create");
  }
  catch (const err_product_duplication &err)
  {
    cout << "\nGagal: " << err.what() << "\n";
  }
}

#endif
