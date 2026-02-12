#include<iostream> 
#include<vector> 
#include<cstdlib> 
#include<ctime> 
#include<cmath> 
 
using namespace std; 
 
/* ---------------- GCD ---------------- */ 
int gcd(int a, int b) { 
    while (b != 0) { 
        int t = b; 
        b = a % b; 
        a = t; 
    } 
    return a; 
} 
/* ---------------- Modular Inverse ---------------- */ 
int mod_inverse(int e, int phi) { 
    for (int d = 1; d < phi; d++) { 
        if ((d * e) % phi == 1) 
            return d; 
    } 
    return -1; 
} 
 
/* ---------------- Modular Exponentiation ---------------- */ 
long long mod_exp(long long base, long long exp, long long mod) { 
    long long result = 1; 
    base = base % mod; 
 
    while (exp > 0) { 
        if (exp % 2 == 1) 
            result = (result * base) % mod; 
 
        base = (base * base) % mod; 
        exp /= 2; 
    } 
    return result; 
} 

/* ---------------- Prime Check ---------------- */ 
bool is_prime(int n) { 
    if (n < 2) return false; 
    for (int i = 2; i * i <= n; i++) { 
        if (n % i == 0) 
            return false; 
    } 
    return true; 
} 
 
/* ---------------- Key Generation ---------------- */ 
void generate_keys(int p, int q, 
                   pair<int, int>& public_key, 
                   pair<int, int>& private_key) { 
 
    int n = p * q; 
    int phi = (p - 1) * (q - 1); 
 
    int e; 
    do { 
        e = rand() % (phi - 2) + 2; 
    } while (gcd(e, phi) != 1); 
 
    int d = mod_inverse(e, phi); 
 
    public_key = {e, n}; 
    private_key = {d, n}; 
} 
 
/* ---------------- Encrypt ---------------- */ 
vector<long long> encrypt(pair<int, int> public_key, const string& message) { 
    int e = public_key.first; 
    int n = public_key.second; 
 
    vector<long long> cipher; 
    for (char ch : message) { 
        cipher.push_back(mod_exp(ch, e, n)); 
    } 
    return cipher; 
} 
 
/* ---------------- Decrypt ---------------- */ 
string decrypt(pair<int, int> private_key, const vector<long long>& cipher) { 
    int d = private_key.first; 

    int n = private_key.second; 
 
    string message; 
    for (long long c : cipher) { 
        message += char(mod_exp(c, d, n)); 
    } 
    return message; 
} 
 
/* ---------------- Main ---------------- */ 
int main() { 
    srand(time(0)); 
 
    int p, q; 
    cout << "Enter prime p: "; 
    cin >> p; 
    cout << "Enter prime q: "; 
    cin >> q; 
 
    if (!is_prime(p) || !is_prime(q) || p == q) { 
        cout << "Invalid prime numbers\n"; 
        return 0; 
    } 
 
    pair<int, int> public_key, private_key; 
    generate_keys(p, q, public_key, private_key); 
 
    cout << "Public Key : (" << public_key.first 
         << ", " << public_key.second << ")\n"; 
    cout << "Private Key: (" << private_key.first 
         << ", " << private_key.second << ")\n"; 
 
    cin.ignore(); 
    string message; 
    cout << "Enter message: "; 
    getline(cin, message); 
 
    vector<long long> encrypted = encrypt(public_key, message); 
 
    cout << "Encrypted: "; 
    for (long long x : encrypted) 
        cout << x << " "; 
    cout << endl; 
 
    string decrypted = decrypt(private_key, encrypted); 

    cout << "Decrypted: " << decrypted << endl; 
 
    return 0; 
} 
 
 
 