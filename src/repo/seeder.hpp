#ifndef SEEDER_HPP
#define SEEDER_HPP

#include "../repo/bst.repo.hpp"
#include "../repo/avl.repo.hpp"

static void seed(node *&bst, node *&avl)
{
  const product items[] = {
      product(create_id(), "Intel Core i5-13400F", "Processor", 3250000, 15),
      product(create_id(), "AMD Ryzen 5 7600X", "Processor", 3800000, 12),
      product(create_id(), "NVIDIA RTX 4060 8GB", "Kartu Grafis", 5100000, 10),
      product(create_id(), "AMD Radeon RX 7600", "Kartu Grafis", 4500000, 8),
      product(create_id(), "ASUS B760M-PLUS TUF", "Motherboard", 2650000, 14),
      product(create_id(), "Corsair Vengeance DDR5 32GB", "RAM", 1850000, 25),
      product(create_id(), "Samsung 980 Pro NVMe 1TB", "Penyimpanan", 1600000, 30),
      product(create_id(), "Seasonic Focus GX-650W Gold", "Power Supply", 1550000, 18),
      product(create_id(), "NZXT H5 Flow Black", "Casing", 1300000, 10),
      product(create_id(), "DeepCool AK400 Digital", "Pendingin", 550000, 20)
  };

  int total = sizeof(items) / sizeof(items[0]);
  for (int i = 0; i < total; i++)
  {
    bst = insert_bst(bst, items[i]);
    avl = insert_avl(avl, items[i]);
  }
}

#endif
