#include <bits/stdc++.h>
using namespace std;
#define debug(X) cout << #X << '=' << X << ' '

struct Absolute {
    int x, y;
};
struct Relative {
    int dx, dy;
    string other;
};
struct Between {
    string a, b;
};

using Description = variant<Absolute, Relative, Between>;
using Position = pair<int, int>;

unordered_map<string, Description> info;

void parse_info() {
    string line;
    while (getline(cin, line)) {
        stringstream ss(line);
        string name, _, arg1;
        ss >> name >> _ >> arg1; // <NAME> is (at|<coord>|between)

        auto read_pair = [](string s) -> pair<int, int> {
            stringstream ss(s);
            int first, second;
            char ch;
            ss >> first >> ch >> second;
            return {first, second};
        };

        if (arg1 == "at") { // Absolute
            ss >> arg1;     // x,y
            auto [x, y] = read_pair(arg1);
            info[name] = Absolute(x, y);
        } else if (arg1 == "between") { // Between
            string a, b;
            ss >> a >> _ >> b;
            info[name] = Between(a, b);
        } else { // Relative
            auto [dx, dy] = read_pair(arg1);
            string other;
            ss >> _ >> other;
            info[name] = Relative(dx, dy, other);
        }
    }
}

unordered_map<string, Position> location;
Position find(string name) {
    if (location.count(name))
        return location.at(name);

    auto desc = info.at(name);
    if (auto *a = get_if<Absolute>(&desc)) {
        return location[name] = {a->x, a->y};
    } else if (auto *r = get_if<Relative>(&desc)) {
        auto [x, y] = find(r->other);
        return location[name] = {x + r->dx, y + r->dy};
    } else if (auto *b = get_if<Between>(&desc)) {
        auto [xa, ya] = find(b->a);
        auto [xb, yb] = find(b->b);
        return location[name] = {(xa + xb) / 2, (ya + yb) / 2};
    } else { // Impossible
        return {0, 0};
    }
}

int main() {
    parse_info();

    auto loc = find("SHOVEL");
    cout << loc.first << ',' << loc.second;

    return 0;
}
