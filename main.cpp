#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
using namespace std;

int main() {
    unordered_map<string, string> store;
    string line;

    cout << "mini-kv v0.1 (SET key value | GET key | DEL key | EXIT)\n> ";

    while (getline(cin, line)) {
        istringstream in(line);
        string cmd, key, val;
        in >> cmd >> key;

        if (cmd == "SET") {
            if (!(in >> val) || key.empty()) {
                cout << "ERR usage: SET key value\n";
            } else {
                store[key] = val;
                cout << "OK\n";
            }
        } else if (cmd == "GET") {
            auto it = store.find(key);
            if (it == store.end()) cout << "(nil)\n";
            else cout << it->second << "\n";
        } else if (cmd == "DEL") {
            cout << store.erase(key) << "\n";
        } else if (cmd == "EXIT") {
            break;
        } else if (!cmd.empty()) {
            cout << "ERR unknown command\n";
        }
        cout << "> ";
    }
    return 0;
}