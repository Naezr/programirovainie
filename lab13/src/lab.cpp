#include <iostream>

#include "Vector.hpp"

int main() {
  Vector<int> intV;
  for (int i = 0; i < 10; ++i) intV.push_back(i);

  Vector<double> doubleV;
  for (double i = 0.0; i < 1; i += 0.1) doubleV.push_back(i);

  Vector<char> charV;
  for (char c : "aboba aboba") charV.push_back(c);

  Vector<std::string> stringV;
  for (std::string s : {"aboba", "bebebe", "test"})
    stringV.push_back(s);

  std::cout << "intV    = " << intV << "\n"
            << "doubleV = " << doubleV << "\n"
            << "charV   = " << charV << "\n"
            << "stringV = " << stringV << "\n";

  Vector<int> intV2;
  for (int i = 10; i > 0; --i) intV2.push_back(i);

  std::cout << std::endl;
  std::cout << "intV2        = " << intV2 << "\n"
            << "intV + intV2 = " << intV + intV2 << "\n"
            << "intV - intV2 = " << intV - intV2 << "\n"
            << "intV * intV2 = " << intV * intV2 << "\n";

  std::cout << std::endl;
  for (int i = 0; i < 5; ++i) intV2.pop_back();
  std::cout << "intV2 after 5 pop_back = " << intV2 << "\n";
  stringV.pop_back();
  std::cout << "stringV after pop_back = " << stringV << "\n";

  std::cout << std::endl;
  Vector<std::string> stringV2;
  for (std::string s : {"_aaa", "_bbb"}) stringV2.push_back(s);

  std::cout << "stringV2           = " << stringV2 << "\n"
            << "stringV + stringV2 = " << stringV + stringV2 << "\n";

  std::cout << std::endl;
  std::cout << "push 20 numbers:\n";
  Vector<int> pusher;
  for (int i = 0; i < 20; ++i) {
    pusher.push_back(i);
    std::cout << pusher << "; cap = " << pusher.capacity() << "\n";
  }

  Vector<Vector<Vector<int>>> a, b;
  a + b;
}
