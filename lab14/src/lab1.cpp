#include <iostream>
#include <queue>
#include <stack>

using namespace std;

int main() {
  while (true) {
    string str;
    cout << "input: ";
    cin >> str;
    if (str == "exit") break;

    stack<char> s;
    queue<char> q;
    for (char c : str) {
      s.push(c);
      q.push(c);
    }
    bool isPoly = true;
    while (!s.empty()) {
      if (s.top() != q.front()) {
        isPoly = false;
        break;
      }
      s.pop();
      q.pop();
    }
    cout << str << " is" << (isPoly ? "" : " not")
         << " a polyndrome\n";
  }
}