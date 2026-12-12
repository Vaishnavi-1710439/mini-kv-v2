#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <unordered_map>
using namespace std;

class KVStore {
private:
    unordered_map<string, string> data;
    string filename;
    ofstream log;

    void load() {
        ifstream file(filename);
        string line;
        while (getline(file, line)) {
            istringstream in(line);
            string cmd, key, val;
            in >> cmd >> key;
            if (cmd == "SET") {
                in >> val;
                data[key] = val;
            } else if (cmd == "DEL") {
                data.erase(key);
            }
        }
    }

public:
    KVStore(const string& file) : filename(file) {
        load();
        log.open(filename, ios::app);
    }

    void set(const string& key, const string& value) {
        data[key] = value;
        log << "SET " << key << " " << value << "\n";
        log.flush();
    }

    bool get(const string& key, string& value) const {
        auto it = data.find(key);
        if (it == data.end()) return false;
        value = it->second;
        return true;
    }

    bool del(const string& key) {
        bool existed = data.erase(key) > 0;
        if (existed) {
            log << "DEL " << key << "\n";
            log.flush();
        }
        return existed;
    }
};

int main() {
    KVStore db("data.aof");
    string line;

    cout << "mini-kv v0.3 (SET key value | GET key | DEL key | EXIT)\n> ";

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