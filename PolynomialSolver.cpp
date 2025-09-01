#include <bits/stdc++.h>
using namespace std;

long long toDecimal(const string &value, int base) {
    long long result = 0;
    for (char c : value) {
        int digit;
        if (isdigit(c)) digit = c - '0';
        else digit = tolower(c) - 'a' + 10;
        result = result * base + digit;
    }
    return result;
}

int main() {
    ifstream file("input.json");
    if (!file.is_open()) {
        cerr << "Error: input.json not found!" << endl;
        return 1;
    }

    stringstream buffer;
    buffer << file.rdbuf();
    string json = buffer.str();
    file.close();

    regex rk("\"k\"\\s*:\\s*(\\d+)");
    smatch m;
    int k = 0;
    if (regex_search(json, m, rk)) k = stoi(m[1]);
    int degree = k;
    regex re("\\{\\s*\"base\"\\s*:\\s*\"(\\d+)\",\\s*\"value\"\\s*:\\s*\"([0-9a-z]+)\"\\s*\\}");
    vector<long long> roots;
    auto begin = sregex_iterator(json.begin(), json.end(), re);
    auto end = sregex_iterator();

    for (auto it = begin; it != end; ++it) {
        int base = stoi((*it)[1]);
        string value = (*it)[2];
        long long decimalValue = toDecimal(value, base);
        roots.push_back(decimalValue);
    }

    if ((int)roots.size() < k) {
        cerr << "Error: not enough roots in JSON." << endl;
        return 1;
    }
    roots.resize(k);

    vector<long long> coeffs(1, 1);

    for (long long r : roots) {
        vector<long long> newCoeffs(coeffs.size() + 1, 0);
        for (int i = 0; i < coeffs.size(); i++) {
            newCoeffs[i] += coeffs[i]; 
            newCoeffs[i + 1] -= coeffs[i] * r;
        }
        coeffs = newCoeffs;
    }
    cout << "Polynomial: F(x) = ";
    for (int i = 0; i < coeffs.size(); i++) {
        int power = coeffs.size() - 1 - i;
        long long c = coeffs[i];
        if (c == 0) continue;

        if (i != 0 && c > 0) cout << "+ ";
        cout << c;
        if (power > 0) cout << "x";
        if (power > 1) cout << "^" << power;
        cout << " ";
    }
    cout << endl;
    cout << "Constant term (c): " << coeffs.back() << endl;

    return 0;
}
