#include <iostream> 
#include <vector> 
#include <climits> 
using namespace std; 
#define MAX 100 
int m[MAX][MAX]; 
int s[MAX][MAX]; 
void matrix_chain_order(const vector<int>& p, int n) { 
    for (int i = 1; i <= n; i++) 
        m[i][i] = 0; 
    // Chain length 
    for (int l = 2; l <= n; l++) { 
        for (int i = 1; i <= n - l + 1; i++) { 
            int j = i + l - 1; 
            m[i][j] = INT_MAX; 
            for (int k = i; k < j; k++) { 
                int q = m[i][k] + m[k + 1][j] + p[i - 1] * p[k] * p[j]; 
                if (q < m[i][j]) { 
                    m[i][j] = q; 
                    s[i][j] = k; 
                } 
            } 
        } 
 
    } 
} 
void print_optimal_parens(int i, int j) { 
    if (i == j) { 
        cout << "A" << i; 
    } else { 
        cout << "("; 
        print_optimal_parens(i, s[i][j]); 
        print_optimal_parens(s[i][j] + 1, j); 
        cout << ")"; 
    } 
} 
int main() { 
    int n; 
    cout << "--- Matrix Chain Multiplication ---\n"; 
    cout << "Enter number of matrices: "; 
    cin >> n; 
    vector<int> p(n + 1); 
    cout << "Enter " << n + 1 << " dimensions:\n"; 
    for (int i = 0; i <= n; i++) { 
        cin >> p[i]; 
    } 
    matrix_chain_order(p, n); 
    cout << "\nMinimum number of multiplications: " 
         << m[1][n] << endl; 

    cout << "Optimal Parenthesization: "; 
    print_optimal_parens(1, n); 
    cout << endl; 
    return 0; 
} 