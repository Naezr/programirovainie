#include <algorithm>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <vector>

using namespace std;

int cinInput(string msg, int min, int max) {
  int out;
  while ( // clang-format off
    cout << msg &&
    !(cin >> out) && (out >= min) && (out <= max)
  ) { // clang-format on
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
  }
  return out;
}

int main() {
  fstream file("data.txt");
  if (!file.is_open()) throw runtime_error("data.txt not found");

  cout << "1) find number\n"
          "2) find even numbers ans calc sum\n"
          "3) sort data\n"
          "4) swap first and last element\n";
  int choice = cinInput("select task [1-4, 0 to exit]: ", 0, 4);
  if (choice == 0) exit(0);

  int         temp;
  vector<int> data;
  while (file >> temp) data.push_back(temp);

  if (choice == 1) {
    int n = cinInput("enter n: ", -100, 100);

    /* Первый блок цикла for вызывается только один раз. Там итератор
     * задаётся как начало массива. Во втором блоке find ищет
     * следующий элемент равный n между прошлым it и концом массива.
     * Если find() не находит элемент то он возвращает last, т.е.
     * второй переданный аргумент ( в данном случае data.end() )
     * Найденное значение присваивается в it и одновременно
     * сравнивается с концом массива, что и становится условием для
     * цикла for. ++it смещает указатель на ячейку вперёд, так что в
     * следующем прогоне цикла найденный элемент не попадёт в зону
     * поиска.
     *
     * Код написан без использования ИИ, и в битве с автоматическим
     * форматированием clangd, которому я проиграл.
     */

    for ( // clang-format off
      auto it = data.begin();
      (it = find(
        it, data.end(), n
      )) != data.end();
      ++it
    ) { // clang-format on
      int line = distance(data.begin(), it) + 1;
      printf("line %d: %d\n", line, *it);
    }
  }

  else if (choice == 2) {
    int even = 0;
    int sum  = 0;
    for ( // clang-format off
      auto it = data.begin();
      (it = find_if(
        it, data.end(),
        [](int x){return x % 2 == 0;}
      )) != data.end();
      ++it
    ) { // clang-format on
      sum += *it;
      ++even;
    }
    int odd = data.size() - even;

    if (even > odd) {
      for (int i : data)
        if (i % 2 == 0) sum += i;
      printf(
        "there is more even numbers (%d) than odd (%d)\n"
        "sum of all even numbers: %d\n",
        even, odd, sum
      );
    } else {
      sum = 0;
      for (int i : data) sum += i;
      printf("sum of all numbers: %d\n", sum);
    }
  }

  else if (choice == 3) {
    vector<int> sorted(data);
    sort(sorted.begin(), sorted.end());

    for (int i : data) printf("%d ", i);
    cout << endl;
    for (int i : sorted) printf("%d ", i);
    cout << endl;
  }

  else if (choice == 4) {
    vector<int> swapped(data);
    swap(swapped.back(), swapped.front());

    for (int i : data) printf("%d ", i);
    cout << endl;
    for (int i : swapped) printf("%d ", i);
    cout << endl;
  }

  file.close();
}