#include "../UnorderedMap/unordered_map.h"

using namespace std;

int main() {
    string text; 
    getline(cin, text);

    unordered_map<string, int> fr;

    string cur;
    for (char c : text) {
        if (c != ' ') {
            cur += c;
        } else {
            if (fr.contains(cur)) {
                fr.change(cur, fr.get(cur)+1);
            } else {
                fr.push(cur, 1);
            }
            cur = "";
        }
    }
    if (!cur.empty()) {
    if (fr.contains(cur)) {
            fr.change(cur, fr.get(cur)+1);
        } else {
            fr.push(cur, 1);
        }
    }

    if (fr.tree_state) fr.build_list();

    for (int hsh = 0; hsh < fr.bucket_count; hsh++) {
        for (auto & [k, v] : fr.table[hsh]) {
            cout << k << ' ' << v << '\n';
        }
    }

}