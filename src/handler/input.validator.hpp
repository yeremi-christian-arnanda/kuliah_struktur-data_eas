#ifndef INPUT_VALIDATOR_HPP
#define INPUT_VALIDATOR_HPP

#include <iostream>
#include <limits>
#include <string>

using std::cin;
using std::cout;
using std::string;

static string input_string(const string &msg)
{
  string val;
  cout << msg;
  std::getline(cin >> std::ws, val);
  return val;
}

static string input_string_opt(const string &msg)
{
  string val;
  cout << msg;
  std::getline(cin, val);
  return val;
}

static int input_int(const string &msg)
{
  int val = 0;
  while (true)
  {
    cout << msg;
    if (!(cin >> val))
    {
      cin.clear();
      cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      cout << "Input harus berupa angka. Coba lagi.\n\n";
      continue;
    }
    cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (val < 0)
    {
      cout << "Nilai tidak boleh negatif. Coba lagi.\n\n";
      continue;
    }

    return val;
  }
}

static int input_int_opt(const string &msg)
{
  while (true)
  {
    string val;
    cout << msg;
    std::getline(cin, val);

    if (val.empty())
    {
      return -1;
    }

    try
    {
      int num = std::stoi(val);
      if (num < 0)
      {
        cout << "Nilai tidak boleh negatif. Coba lagi.\n";
        continue;
      }
      return num;
    }
    catch (...)
    {
      cout << "Input harus berupa angka (atau kosongkan untuk tidak mengubah).\n";
    }
  }
}

#endif
