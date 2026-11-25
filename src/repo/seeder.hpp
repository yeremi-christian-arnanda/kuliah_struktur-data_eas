#ifndef SEEDER_HPP
#define SEEDER_HPP

#include "../repo/bst.repo.hpp"
#include "../repo/avl.repo.hpp"

static void seed(node *&bst, node *&avl)
{
  const product items[] = {
      product(create_id(), "CPU-001", "Intel Core i5-13400F", "Processor", 3250000, 15),
      product(create_id(), "CPU-002", "AMD Ryzen 5 7600X", "Processor", 3800000, 12),
      product(create_id(), "GPU-001", "NVIDIA RTX 4060 8GB", "Kartu Grafis", 5100000, 10),
      product(create_id(), "GPU-002", "AMD Radeon RX 7600", "Kartu Grafis", 4500000, 8),
      product(create_id(), "MB-001", "ASUS B760M-PLUS TUF", "Motherboard", 2650000, 14),
      product(create_id(), "RAM-001", "Corsair Vengeance DDR5 32GB", "RAM", 1850000, 25),
      product(create_id(), "SSD-001", "Samsung 980 Pro NVMe 1TB", "Penyimpanan", 1600000, 30),
      product(create_id(), "PSU-001", "Seasonic Focus GX-650W Gold", "Power Supply", 1550000, 18),
      product(create_id(), "CAS-001", "NZXT H5 Flow Black", "Casing", 1300000, 10),
      product(create_id(), "CLR-001", "DeepCool AK400 Digital", "Pendingin", 550000, 20)
  };

  int total = sizeof(items) / sizeof(items[0]);
  for (int i = 0; i < total; i++)
  {
    bst = insert_bst(bst, items[i]);
    avl = insert_avl(avl, items[i]);
  }
}

#endif
