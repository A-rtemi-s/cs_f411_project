#include <chrono>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

struct RodCutResult {
    int maxRevenue;
    std::vector<int> cuts;
};

// TODO: add the direct recursive function here in its own separate function using R(0) = 0 and R(n) = max_{1<=i<=n} {p[i] + R(n - i)}
// TODO: for the report -> explain what each term in the recursive recurrence represents
// TODO: for the report -> analyze the recursive running time and explain why subproblems get solved over and over

// bottom-up DP for rod cutting:
// recurrence is R[0] = 0 and R[j] = max_{1 <= i <= j} (prices[i - 1] + R[j - i])
// also saves the first cut that gave the best revenue at each length so we can rebuild the plan at the end
// TODO: for the report -> explain why this is bottom-up and why R[0..j-1] is all we need to compute R[j]
// TODO: for the report -> state and justify worst-case time O(n^2) and aux space O(n) (not counting the input prices vector), and contrast it with direct recursion
RodCutResult rodCutBottomUpDP(int rodLength, const std::vector<int>& prices) {
    if (rodLength < 0) {
        throw std::invalid_argument("rodLength cannot be negative");
    }
    if (static_cast<std::size_t>(rodLength) > prices.size()) {
        throw std::invalid_argument("prices array is shorter than rodLength");
    }
    if (rodLength == 0) {
        return {0, {}};
    }

    std::vector<int> maxRevenue(rodLength + 1, 0); // base case R[0] = 0
    std::vector<int> firstCut(rodLength + 1, 0);   // first piece length that gave maxRevenue[j]

    // TODO: for the report -> write the induction proof (base case j=0 + inductive step) showing maxRevenue[0..n] is optimal
    for (int subLength = 1; subLength <= rodLength; ++subLength) {
        int bestRevenue = std::numeric_limits<int>::min();
        int bestFirstCut = 1;

        // try every possible first piece length from 1 up to subLength (including selling subLength whole)
        // TODO: for the report -> explain why checking all firstPiece in 1..subLength covers every valid cutting plan
        for (int firstPiece = 1; firstPiece <= subLength; ++firstPiece) {
            int candidateRevenue = prices[firstPiece - 1] + maxRevenue[subLength - firstPiece];
            if (candidateRevenue > bestRevenue) {
                bestRevenue = candidateRevenue;
                bestFirstCut = firstPiece;
            }
        }

        maxRevenue[subLength] = bestRevenue;
        firstCut[subLength] = bestFirstCut;
    }

    // walk backwards from rodLength using firstCut[] to pull out one optimal cutting plan
    // TODO: for the report -> explain how firstCut[] rebuilds the plan and trace one full worked example
    std::vector<int> optimalCuts;
    int remaining = rodLength;
    while (remaining > 0) {
        int piece = firstCut[remaining];
        optimalCuts.push_back(piece);
        remaining -= piece;
    }

    return {maxRevenue[rodLength], optimalCuts};
}

// TODO: add the greedy heuristic in its own separate function picking the fitting piece with best p[i] / i until remaining == 0
// TODO: for the report -> describe the greedy choice at each step, report its output on n=5 and the n=4 counterexample, and state that greedy isn't always optimal
// TODO: for the report -> state and justify greedy worst-case time and aux space (explain per-step selection cost and any sorting/data-structure assumptions, matching the real code)

// sanity check: make sure the piece lengths actually add up to rodLength and their prices add up to maxRevenue
// TODO: for the report -> also show this length-sum and revenue-sum verification explicitly on our worked example
bool verifyCutPlan(int rodLength, const std::vector<int>& prices, const RodCutResult& result) {
    if (rodLength < 0 || static_cast<std::size_t>(rodLength) > prices.size()) {
        return false;
    }

    int totalLength = 0;
    int totalRevenue = 0;

    for (int piece : result.cuts) {
        if (piece < 1 || piece > rodLength) {
            return false;
        }
        totalLength += piece;
        totalRevenue += prices[piece - 1];
    }

    return totalLength == rodLength && totalRevenue == result.maxRevenue;
}

std::string formatList(const std::vector<int>& values) {
    std::string out = "[";
    for (std::size_t i = 0; i < values.size(); ++i) {
        if (i > 0) {
            out += ", ";
        }
        out += std::to_string(values[i]);
    }
    out += "]";
    return out;
}

void runDPTestCase(const std::string& label, int rodLength, const std::vector<int>& prices) {
    RodCutResult result = rodCutBottomUpDP(rodLength, prices);
    bool valid = verifyCutPlan(rodLength, prices, result);

    std::cout << label << "\n";
    std::cout << "  n = " << rodLength << ", prices = " << formatList(prices) << "\n";
    std::cout << "  DP max revenue : " << result.maxRevenue << "\n";
    std::cout << "  DP cutting plan: " << formatList(result.cuts) << "\n";
    std::cout << "  Plan verified  : " << (valid ? "PASS" : "FAIL") << "\n\n";
}

// builds a deterministic price table starting with the common instance {2, 5, 7, 8, 10}
std::vector<int> buildBenchmarkPrices(int maxLength) {
    const std::vector<int> base = {2, 5, 7, 8, 10};
    std::vector<int> prices;
    prices.reserve(static_cast<std::size_t>(maxLength));

    for (int len = 1; len <= maxLength; ++len) {
        if (len <= static_cast<int>(base.size())) {
            prices.push_back(base[static_cast<std::size_t>(len - 1)]);
        } else {
            prices.push_back(2 * len);
        }
    }
    return prices;
}

// times DP across increasing rod lengths using steady_clock
// TODO: unify recursive and greedy
// TODO: for the report -> discuss how the runtimes grow as n increases and whether greedy always matches the optimal answer
void runDPBenchmarks() {
    const std::vector<int> sizes = {5, 10, 15, 20, 25, 100, 500, 1000};
    const std::vector<int> prices = buildBenchmarkPrices(sizes.back());

    std::cout << "=== Bottom-Up DP Timing Benchmark ===\n";
    std::cout << "(Prices extend the common instance {2, 5, 7, 8, 10} with p[i] = 2*i for i > 5)\n";
    std::cout << std::right
              << std::setw(7) << "n"
              << std::setw(12) << "DP Revenue"
              << std::setw(16) << "Avg Time (us)"
              << std::setw(10) << "Verified" << "\n";
    std::cout << std::string(45, '-') << "\n";

    volatile int preventOptimize = 0;

    for (int n : sizes) {
        const int trials = (n <= 100) ? 1000 : 100;
        RodCutResult lastResult{0, {}};

        auto start = std::chrono::steady_clock::now();
        for (int t = 0; t < trials; ++t) {
            lastResult = rodCutBottomUpDP(n, prices);
            preventOptimize = lastResult.maxRevenue;
        }
        auto end = std::chrono::steady_clock::now();

        double totalUs = std::chrono::duration<double, std::micro>(end - start).count();
        double avgUs = totalUs / trials;
        bool valid = verifyCutPlan(n, prices, lastResult);

        std::cout << std::right
                  << std::setw(7) << n
                  << std::setw(12) << lastResult.maxRevenue
                  << std::setw(16) << std::fixed << std::setprecision(2) << avgUs
                  << std::setw(10) << (valid ? "PASS" : "FAIL") << "\n";
    }

    (void)preventOptimize;
    std::cout << "\n";
}

bool parseStrictInt(const std::string& token, int& out) {
    try {
        std::size_t idx = 0;
        int value = std::stoi(token, &idx);
        if (idx != token.size()) {
            return false;
        }
        out = value;
        return true;
    } catch (const std::exception&) {
        return false;
    }
}

void printUsage(const std::string& programName) {
    std::cout << "Usage:\n"
              << "  " << programName << "                       Run built-in DP tests and benchmarks\n"
              << "  " << programName << " --custom              Enter rod length and prices interactively\n"
              << "  " << programName << " <n> <p1> ... <pn>     Run DP on a custom rod length and prices\n"
              << "  " << programName << " --help                Show this help message\n";
}

int runInteractiveMode() {
    int rodLength = 0;
    std::cout << "Enter rod length n (>= 0): ";
    if (!(std::cin >> rodLength) || rodLength < 0) {
        std::cerr << "Error: rod length must be a non-negative integer.\n";
        return 1;
    }

    std::vector<int> prices(static_cast<std::size_t>(rodLength), 0);
    if (rodLength > 0) {
        std::cout << "Enter " << rodLength << " space-separated prices p[1]..p[" << rodLength << "]: ";
        for (int i = 0; i < rodLength; ++i) {
            if (!(std::cin >> prices[static_cast<std::size_t>(i)])) {
                std::cerr << "Error: expected " << rodLength << " integer prices.\n";
                return 1;
            }
        }
    }

    std::cout << "\n";
    runDPTestCase("Custom Interactive Input", rodLength, prices);
    return 0;
}

int main(int argc, char* argv[]) {
    if (argc == 2) {
        std::string flag = argv[1];
        if (flag == "--help" || flag == "-h") {
            printUsage(argv[0]);
            return 0;
        }
        if (flag == "--custom" || flag == "-i" || flag == "--interactive") {
            return runInteractiveMode();
        }
    }

    if (argc > 1) {
        int rodLength = 0;
        if (!parseStrictInt(argv[1], rodLength) || rodLength < 0) {
            std::cerr << "Error: rod length must be a non-negative integer.\n";
            printUsage(argv[0]);
            return 1;
        }
        if (argc != rodLength + 2) {
            std::cerr << "Error: expected " << rodLength << " prices after n = " << rodLength
                      << ", got " << (argc - 2) << ".\n";
            printUsage(argv[0]);
            return 1;
        }

        std::vector<int> prices;
        prices.reserve(static_cast<std::size_t>(rodLength));
        for (int i = 0; i < rodLength; ++i) {
            int price = 0;
            if (!parseStrictInt(argv[i + 2], price)) {
                std::cerr << "Error: invalid integer price '" << argv[i + 2] << "'.\n";
                return 1;
            }
            prices.push_back(price);
        }

        runDPTestCase("Custom CLI Input", rodLength, prices);
        return 0;
    }

    std::cout << "=== Built-In Bottom-Up DP Test Cases ===\n";

    // required common test instance from the project sheet
    // TODO: once recursive and greedy are added, print and compare all three on this n=5 instance too
    runDPTestCase("Common Test Instance (n = 5)", 5, {2, 5, 7, 8, 10});

    // optimal solution sells the whole rod with no cuts
    runDPTestCase("No-Cut Optimal Case (n = 4)", 4, {1, 3, 5, 10});

    // optimal solution splits into multiple pieces ([2, 2, 2])
    runDPTestCase("Multi-Piece Optimal Case (n = 6)", 6, {2, 6, 7, 8, 10, 12});

    // edge case: shortest positive rod length
    runDPTestCase("Edge Case (n = 1)", 1, {7});

    // TODO: add the Q3 greedy counterexample test case (n = 4, p = {1, 5, 8, 9}) once greedy is implemented
    // TODO: test direct recursive on at least three small inputs and report those results too

    runDPBenchmarks();

    return 0;
}