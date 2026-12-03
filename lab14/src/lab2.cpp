#include <iostream>
#include <stack>
#include <string>

using namespace std;

int main() {
  while (true) {
    string str;
    cout << "input: ";
    cin >> str;
    if (str == "exit") break;

    stack<char> s;
    bool        isValid = true;
    for (char c : str) {
      if (c == '(' || c == '{') s.push(c);
      if ((c == ')' || c == '}') && s.empty()) {
        isValid = false;
        break;
      }
      if (c == ')' && s.top() == '(') s.pop();
      if (c == '}' && s.top() == '{') s.pop();
    }
    isValid = s.empty();
    cout << str << "\n\n" << (isValid ? "" : "in") << "valid\n";
  }
}