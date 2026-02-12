#include <iostream> 
#include <string> 
#include <chrono> 
using namespace std; 
#define d 256   // Number of characters in input alphabet 
#define q 101   // A prime number for hashing 
 
/* ---------------- Naive String Matching ---------------- */ 
void naive_search(const string& text, const string& pattern) { 
    int n = text.length(); 
    int m = pattern.length(); 
    bool found = false; 
    cout << "Pattern found at indices: "; 
    for (int i = 0; i <= n - m; i++) { 
        int j; 
        for (j = 0; j < m; j++) { 
            if (text[i + j] != pattern[j]) 
                break; 
        } 
        if (j == m) { 
            cout << i << " "; 
            found = true; 
        } 
    } 
    if (!found) 
        cout << "None"; 
    cout << endl; 
} 
 
/* ---------------- Rabin-Karp Algorithm ---------------- */ 
void rabin_karp_search(const string& text, const string& pattern) { 
    int n = text.length(); 
    int m = pattern.length(); 
 
    int p = 0; // hash value for pattern 
    int t = 0; // hash value for text 
    int h = 1; 
    bool found = false; 
 
    // Compute h = (d^(m-1)) % q 
    for (int i = 0; i < m - 1; i++) 
        h = (h * d) % q; 
 
    // Initial hash values 
    for (int i = 0; i < m; i++) { 
        p = (d * p + pattern[i]) % q; 
        t = (d * t + text[i]) % q; 
    } 
 
    cout << "Pattern found at indices: "; 
    for (int i = 0; i <= n - m; i++) { 
        if (p == t) { 
            int j; 
            for (j = 0; j < m; j++) { 
                if (text[i + j] != pattern[j]) 
                    break; 
            } 
            if (j == m) { 
                cout << i << " "; 
                found = true; 
            } 
        } 
        if (i < n - m) { 
            t = (d * (t - text[i] * h) + text[i + m]) % q; 
            if (t < 0) 
                t += q; 
        } 
    } 
 
    if (!found) 
        cout << "None"; 
    cout << endl; 
} 
/* ---------------- Main Function ---------------- */ 
int main() { 
    string text, pattern; 
    cout << "--- String Matching Algorithms ---\n"; 
    cout << "Enter the text: "; 
    getline(cin, text); 
    cout << "Enter the pattern to search: "; 
    getline(cin, pattern); 
    if (text.empty() || pattern.empty()) { 
        cout << "Text and Pattern must not be empty.\n"; 
        return 0; 
    } 
 
    /* Naive Search */ 
    cout << "\n--- Naive Search ---\n"; 
    auto start = chrono::high_resolution_clock::now(); 
    naive_search(text, pattern); 
    auto end = chrono::high_resolution_clock::now(); 
    chrono::duration<double> time_taken = end - start; 
    cout << "Time taken: " << time_taken.count() << " seconds\n"; 
 
    /* Rabin-Karp Search */ 
    cout << "\n--- Rabin-Karp Search ---\n"; 
    start = chrono::high_resolution_clock::now(); 
    rabin_karp_search(text, pattern); 
    end = chrono::high_resolution_clock::now(); 
    time_taken = end - start; 
    cout << "Time taken: " << time_taken.count() << " seconds\n"; 
    return 0; 
} 