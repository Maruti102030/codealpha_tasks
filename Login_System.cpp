#include <array>
#include <cctype>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>
#include <sstream>
#include <string>
using namespace std;

const string DB_FILE = "users.db";   // one line per user: username salt hash

uint32_t rotr(uint32_t x, int n) { return (x >> n) | (x << (32 - n)); }

string sha256(string data) {
    static const uint32_t k[64] = {
        0x428a2f98,0x71374491,0xb5c0fbcf,0xe9b5dba5,0x3956c25b,0x59f111f1,0x923f82a4,0xab1c5ed5,
        0xd807aa98,0x12835b01,0x243185be,0x550c7dc3,0x72be5d74,0x80deb1fe,0x9bdc06a7,0xc19bf174,
        0xe49b69c1,0xefbe4786,0x0fc19dc6,0x240ca1cc,0x2de92c6f,0x4a7484aa,0x5cb0a9dc,0x76f988da,
        0x983e5152,0xa831c66d,0xb00327c8,0xbf597fc7,0xc6e00bf3,0xd5a79147,0x06ca6351,0x14292967,
        0x27b70a85,0x2e1b2138,0x4d2c6dfc,0x53380d13,0x650a7354,0x766a0abb,0x81c2c92e,0x92722c85,
        0xa2bfe8a1,0xa81a664b,0xc24b8b70,0xc76c51a3,0xd192e819,0xd6990624,0xf40e3585,0x106aa070,
        0x19a4c116,0x1e376c08,0x2748774c,0x34b0bcb5,0x391c0cb3,0x4ed8aa4a,0x5b9cca4f,0x682e6ff3,
        0x748f82ee,0x78a5636f,0x84c87814,0x8cc70208,0x90befffa,0xa4506ceb,0xbef9a3f7,0xc67178f2};
    array<uint32_t, 8> h = {0x6a09e667,0xbb67ae85,0x3c6ef372,0xa54ff53a,
                            0x510e527f,0x9b05688c,0x1f83d9ab,0x5be0cd19};
    uint64_t bits = static_cast<uint64_t>(data.size()) * 8;
    data += static_cast<char>(0x80);
    while (data.size() % 64 != 56) data += '\0';
    for (int i = 7; i >= 0; i--) data += static_cast<char>((bits >> (i * 8)) & 0xff);

    for (size_t block = 0; block < data.size(); block += 64) {
        uint32_t w[64];
        for (int i = 0; i < 16; i++) {
            w[i] = 0;
            for (int j = 0; j < 4; j++)
                w[i] = (w[i] << 8) | static_cast<unsigned char>(data[block + i * 4 + j]);
        }
        for (int i = 16; i < 64; i++) {
            uint32_t s0 = rotr(w[i-15], 7) ^ rotr(w[i-15], 18) ^ (w[i-15] >> 3);
            uint32_t s1 = rotr(w[i-2], 17) ^ rotr(w[i-2], 19) ^ (w[i-2] >> 10);
            w[i] = w[i-16] + s0 + w[i-7] + s1;
        }
        auto v = h;
        for (int i = 0; i < 64; i++) {
            uint32_t t1 = v[7] + (rotr(v[4], 6) ^ rotr(v[4], 11) ^ rotr(v[4], 25))
                        + ((v[4] & v[5]) ^ (~v[4] & v[6])) + k[i] + w[i];
            uint32_t t2 = (rotr(v[0], 2) ^ rotr(v[0], 13) ^ rotr(v[0], 22))
                        + ((v[0] & v[1]) ^ (v[0] & v[2]) ^ (v[1] & v[2]));
            for (int j = 7; j > 0; j--) v[j] = v[j-1];
            v[4] += t1;
            v[0] = t1 + t2;
        }
        for (int i = 0; i < 8; i++) h[i] += v[i];
    }
    ostringstream out;
    for (uint32_t x : h) out << hex << setw(8) << setfill('0') << x;
    return out.str();
}

// Repeated hashing slows down password guessing
string hashPassword(const string& password, const string& salt) {
    string hash = sha256(salt + password);
    for (int i = 0; i < 100000; i++) hash = sha256(hash + salt + password);
    return hash;
}

string makeSalt() {
    random_device rd;
    ostringstream out;
    for (int i = 0; i < 4; i++)
        out << hex << setw(8) << setfill('0') << static_cast<uint32_t>(rd());
    return out.str();
}

string readLine(const string& prompt) {
    cout << prompt;
    string line;
    if (!getline(cin, line)) {
        cout << "\nInput ended. Exiting.\n";
        exit(0);
    }
    return line;
}

bool findUser(const string& username, string& salt, string& hash) {
    ifstream file(DB_FILE);
    string name, s, h;
    while (file >> name >> s >> h) {
        if (name == username) {
            salt = s;
            hash = h;
            return true;
        }
    }
    return false;
}

bool validUsername(const string& name) {
    if (name.size() < 3 || name.size() > 20) return false;
    for (unsigned char c : name)
        if (!isalnum(c) && c != '_') return false;
    return true;
}

bool validPassword(const string& password) {
    bool letter = false, digit = false;
    for (unsigned char c : password) {
        if (isalpha(c)) letter = true;
        if (isdigit(c)) digit = true;
    }
    return password.size() >= 8 && letter && digit;
}

void registerUser() {
    string username = readLine("New username: ");
    if (!validUsername(username)) {
        cout << "Error: use 3-20 letters, digits or underscores.\n";
        return;
    }
    string salt, hash;
    if (findUser(username, salt, hash)) {
        cout << "Error: username already exists.\n";
        return;
    }
    string password = readLine("New password: ");
    if (!validPassword(password)) {
        cout << "Error: password needs 8+ characters with a letter and a digit.\n";
        return;
    }
    if (readLine("Confirm password: ") != password) {
        cout << "Error: passwords do not match.\n";
        return;
    }
    salt = makeSalt();
    ofstream file(DB_FILE, ios::app);
    file << username << ' ' << salt << ' ' << hashPassword(password, salt) << '\n';
    file.flush();
    cout << (file ? "Registration successful.\n" : "Error: could not save user.\n");
}

void loginUser() {
    string username = readLine("Username: ");
    string password = readLine("Password: ");
    string salt, hash;
    if (findUser(username, salt, hash) && hashPassword(password, salt) == hash)
        cout << "Login successful. Welcome, " << username << "!\n";
    else
        cout << "Error: invalid username or password.\n";
}

int main() {
    while (true) {
        cout << "\n1. Register\n2. Login\n3. Exit\n";
        string choice = readLine("Choice: ");
        if (choice == "1") registerUser();
        else if (choice == "2") loginUser();
        else if (choice == "3") break;
        else cout << "Invalid choice.\n";
    }
    return 0;
}
