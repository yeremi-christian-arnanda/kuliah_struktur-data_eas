#ifndef INPUT_VALIDATOR_HPP
#define INPUT_VALIDATOR_HPP

#include <iostream>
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
    cin >> val;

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
  string val;
  cout << msg;
  std::getline(cin, val);

  if (val.empty())
  {
    return -1;
  }

  int num = std::stoi(val);
  if (num < 0)
  {
    return -1;
  }

  return num;
}

#endif
