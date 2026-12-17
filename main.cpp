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
    size_t records = 0;  // how many records the log file holds

    static bool readText(ifstream& in, string& out) {
        size_t len;
        if (!(in >> len) || len > 1048576) return false;
        in.get();
        out.assign(len, '\0');
        return static_cast<bool>(in.read(&out[0], static_cast<streamsize>(len)));
    }

    void load() {
        uintmax_t goodEnd = 0;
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
                if (file.get() != '\n') break;
                if (cmd == "SET") data[key] = val;
                else data.erase(key);
                ++records;
                goodEnd = static_cast<uintmax_t>(file.tellg());
            }
        }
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
        ++records;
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
            ++records;
        }
        return existed;
    }

    // Rewrite the log so it holds only the latest value of each key
    void compact() {
        string tmp = filename + ".tmp";
        {
            ofstream out(tmp, ios::trunc | ios::binary);
            for (const auto& entry : data) {
                out << "SET " << entry.first.size() << " " << entry.first << " "
                    << entry.second.size() << " " << entry.second << "\n";
            }
            out.flush();
        }
        log.close();
        filesystem::rename(tmp, filename);
        log.open(filename, ios::app | ios::binary);
        records = data.size();
    }

    size_t keyCount() const { return data.size(); }
    size_t recordCount() const { return records; }
};

int main() {
    KVStore db("data.aof");
    string line;

    cout << "mini-kv v0.5 (SET key value | GET key | DEL key | STATS | COMPACT | EXIT)\n> ";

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
        } else if (cmd == "STATS") {
            cout << "keys: " << db.keyCount()
                 << ", log records: " << db.recordCount() << "\n";
        } else if (cmd == "COMPACT") {
            db.compact();
            cout << "OK\n";
        } else if (cmd == "EXIT") {
            break;
        } else if (!cmd.empty()) {
            cout << "ERR unknown command\n";
        }
        cout << "> ";
    }
    return 0;
}