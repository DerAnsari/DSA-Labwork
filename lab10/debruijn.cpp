// Lab 10, Part C: de Bruijn sequences.
// Prints a shortest sequence of digits 0 .. K-1 that contains every code of N digits,
// i.e., a shortest sequence of key presses that opens a K-key lock with any code of N digits.
// The alphabet size and code length are set by the constants K and N below.

#include <iostream>
#include <string>
#include <vector>
#include "digraph.hpp"
#include "euler-cycle.hpp"

// The keys are the digits 0, 1, ..., K-1 (2 <= K <= 10), and the codes have N digits (N >= 2).
const int K = 2;
const int N = 4;

// Print at most this many digits of the sequence.
const size_t MAX_PRINT = 60;

// K to the power n.
int power(int n) {
    int p = 1;
    for (int i = 0; i < n; i++)
        p *= K;
    return p;
}

// Does every code of N digits appear exactly once in seq, as N consecutive digits?
bool hasEveryCodeOnce(const std::string& seq) {
    std::vector<int> count(power(N), 0);
    for (size_t i = 0; i + N <= seq.size(); i++) {
        int code = 0;
        for (int j = 0; j < N; j++)
            code = code * K + (seq[i + j] - '0');
        count[code]++;
    }
    for (int c : count)
        if (c != 1)
            return false;
    return true;
}

int main() {
    // The de Bruijn digraph: its vertices are the strings of N-1 digits, numbered by their value
    // in base K, and each code of N digits is an edge, from its first N-1 digits to its last N-1.
    int M = power(N - 1);
    Digraph G(M);
    for (int v = 0; v < M; v++)
        for (int d = 0; d < K; d++)
            G.addEdge(v, (v * K + d) % M);
    std::cout << "de Bruijn digraph: " << G.V() << " vertices, " << G.E() << " edges\n";

    EulerCycle euler(G);
    if (!euler.hasEulerCycle()) {
        std::cout << "no Euler cycle: " << euler.whyNot() << "\n";
        return 1;
    }

    // The sequence: the N-1 digits of the first vertex of the cycle (vertex 0), followed by the
    // last digit of each following vertex.
    [[maybe_unused]] const std::vector<int>& c = euler.cycle();
    std::string seq(N - 1, '0');
    for (size_t i = 1; i < c.size(); i++)
        seq.push_back(char('0' + c[i] % K));

    std::cout << "sequence: " << seq.substr(0, MAX_PRINT);
    if (seq.size() > MAX_PRINT)
        std::cout << "...";
    std::cout << " (" << seq.size() << " digits)\n";
    if (hasEveryCodeOnce(seq))
        std::cout << "it contains each of the " << power(N) << " codes exactly once: "
                  << seq.size() << " key presses instead of " << N * power(N) << "\n";
    else
        std::cout << "ERROR: it does not contain every code exactly once\n";
}
