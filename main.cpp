#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <filesystem>
using namespace std;

class KVStore {
private:
    unordered_map<string, string> data;
    string filename;
    ofstream log;

    // Reads one length-prefixed piece of text: "<length> <text>"
    static bool readText(ifstream& in, string& out) {
        size_t len;
        if (!(in >> len) || len > 1048576) return false;
        in.get();  // skip the single space after the length
        out.assign(len, '\0');
        return static_cast<bool>(in.read(&out[0], static_cast<streamsize>(len)));
    }

    void load() {
        uintmax_t goodEnd = 0;  // where the last complete record ended
        {
            ifstream file(filename, ios::binary);
            string cmd;
            while (file >> cmd) {
                string key, val;
                if (cmd == "SET") {
                    if (!readText(file, key) || !readText(file, val)) break;
                } else if (cmd == "DEL") {
                    if (!readText(file, key)) break;
                } else {
                    break;
                }
                if (file.get() != '\n') break;  // record must end with a newline
                if (cmd == "SET") data[key] = val;
                else data.erase(key);
                goodEnd = static_cast<uintmax_t>(file.tellg());
            }
        }
        // If the file ends with a half-written record, cut it off
        error_code ec;
        uintmax_t size = filesystem::file_size(filename, ec);
        if (!ec && goodEnd < size) filesystem::resize_file(filename, goodEnd, ec);
    }

public:
    KVStore(const string& file) : filename(file) {
        load();
        log.open(filename, ios::app | ios::binary);
    }

    void set(const string& key, const string& value) {
        data[key] = value;
        log << "SET " << key.size() << " " << key << " "
            << value.size() << " " << value << "\n";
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
            log << "DEL " << key.size() << " " << key << "\n";
            log.flush();
        }
        return existed;
    }
};

int main() {
    KVStore db("data.aof");
    string line;

    cout << "mini-kv v0.4 (SET key value | GET key | DEL key | EXIT)\n> ";

    while (getline(cin, line)) {
        istringstream in(line);
        string cmd, key, val;
        in >> cmd >> key;

        if (cmd == "SET") {
            getline(in >> ws, val);
            if (key.empty() || val.empty()) {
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