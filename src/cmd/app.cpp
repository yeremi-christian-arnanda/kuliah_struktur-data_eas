#include <iostream>
#include "../repo/bst.repo.hpp"
#include "../repo/avl.repo.hpp"
#include "../repo/seeder.hpp"
#include "../handler/input.validator.hpp"
#include "../handler/create_product.handler.hpp"
#include "../handler/read_product.handler.hpp"
#include "../handler/update_product.handler.hpp"
#include "../handler/delete_product.handler.hpp"

using std::cout;

static void print_menu()
{
  cout << "\n--- Inventaris Komputer (BST & AVL Tree) ---\n";
  cout << "1. Tampilkan Komponen\n";
  cout << "2. Tambah Komponen\n";
  cout << "3. Cari Komponen\n";
  cout << "4. Perbarui Komponen\n";
  cout << "5. Hapus Komponen\n";
  cout << "0. Keluar\n\n";
}

int main()
{
  node *bst = nullptr;
  node *avl = nullptr;

  seed(bst, avl);

  bool running = true;

  while (running)
  {
    print_menu();
    int opt = input_int("Pilih [0-5]: ");

    if (opt == 0)
    {
      cout << "\nSelesai.\n";
      running = false;
      continue;
    }

    if (opt == 1)
    {
      select_all(bst, avl);
      continue;
    }

    if (opt == 2)
    {
      create_product(bst, avl);
      continue;
    }

    if (opt == 3)
    {
      select(bst, avl);
      continue;
    }

    if (opt == 4)
    {
      update_product(bst, avl);
      continue;
    }

    if (opt == 5)
    {
      delete_product(bst, avl);
      continue;
    }

    cout << "\nPilihan tidak valid.\n";
  }

  return 0;
}
