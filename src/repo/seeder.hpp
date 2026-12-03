#ifndef SEEDER_HPP
#define SEEDER_HPP

#include "../repo/bst.repo.hpp"
#include "../repo/avl.repo.hpp"

static void seed(node *&bst, node *&avl)
{
  const product items[] = {
      product(10, "Intel Core i5-13400F", "Processor", 3250000, 15),
      product(20, "AMD Ryzen 5 7600X", "Processor", 3800000, 12),
      product(30, "NVIDIA RTX 4060 8GB", "Kartu Grafis", 5100000, 10),
      product(40, "AMD Radeon RX 7600", "Kartu Grafis", 4500000, 8),
      product(50, "ASUS B760M-PLUS TUF", "Motherboard", 2650000, 14),
      product(25, "Corsair Vengeance DDR5 32GB", "RAM", 1850000, 25),
      product(35, "Samsung 980 Pro NVMe 1TB", "Penyimpanan", 1600000, 30),
      product(5, "Seasonic Focus GX-650W Gold", "Power Supply", 1550000, 18),
      product(15, "NZXT H5 Flow Black", "Casing", 1300000, 10),
      product(60, "DeepCool AK400 Digital", "Pendingin", 550000, 20)
  };

  int total = sizeof(items) / sizeof(items[0]);
  for (int i = 0; i < total; i++)
  {
    bst = insert_bst(bst, items[i]);
    avl = insert_avl(avl, items[i]);
  }
}

#endif
