#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
using namespace std;
class KVStore {
private:
    unordered_map<string, string> data;

public:
    void set(const string& key, const string& value) {
        data[key] = value;
    }

    bool get(const string& key, string& value) const {
        auto it = data.find(key);
        if (it == data.end()) return false;
        value = it->second;
        return true;
    }

    bool del(const string& key) {
        return data.erase(key) > 0;
    }
};
int main() {
    KVStore db;
    string line;

    cout << "mini-kv v0.2 (SET key value | GET key | DEL key | EXIT)\n> ";

    while (getline(cin, line)) {
        istringstream in(line);
        string cmd, key, val;
        in >> cmd >> key;

        if (cmd == "SET") {
            if (!(in >> val) || key.empty()) {
                cout << "ERR usage: SET key value\n";
            } else {
                db.set(key, val);
                cout << "OK\n";
            }
        } else if (cmd == "GET") {
            if (db.get(key, val)) cout << val << "\n";
            else cout << "(nil)\n";
        } else if (cmd == "DEL") {
            cout << (db.del(key) ? 1 : 0) << "\n";
        } else if (cmd == "EXIT") {
            break;
        } else if (!cmd.empty()) {
            cout << "ERR unknown command\n";
        }
        cout << "> ";
    }
    return 0;
}