#include <algorithm>
#include <chrono>
#include <cstddef>
#include <exception>
#include <iomanip>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

using std::vector;
using std::max;

struct RodCutResult {
    int maxRevenue;
    std::vector<int> cuts;
};

struct VerificationReport {
    bool valid;
    int lengthSum;
    int revenueSum;
};

// ============================================================================ //
// 1. Direct Recursive Algorithm
// ============================================================================ //

// recursively find maximum value of rod cutting (slow)
// size         the size of the rod being cut
// prices       price of rod length i
static int rodVal(int size, vector<int>& prices)
{
    // R(0)=0
    if (size <= 0) return 0;

    // R(n)=max{p[i]+R(n-i)}
    int val = prices[1] + rodVal(size - 1, prices);

    for (int i = size; i >= 2; --i)
    {
        val = max(prices[i] + rodVal(size - i, prices), val);
    }

    return val;
}

// ============================================================================ //
// 2. Bottom-Up Dynamic Programming Algorithm
// ============================================================================ //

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

    const std::size_t tableSize = static_cast<std::size_t>(rodLength) + 1;
    std::vector<int> maxRevenue(tableSize, 0); // base case: maxRevenue[0] = 0
    std::vector<int> firstCut(tableSize, 0);   // optimal first piece length for each subproblem j

    // fill the DP table bottom-up from subproblem length 1 to rodLength.
    for (int subLength = 1; subLength <= rodLength; ++subLength) {
        int bestRevenue = std::numeric_limits<int>::min();
        int bestFirstCut = 1;

        // evaluate every possible first piece length i in [1, subLength],
        // including i == subLength (selling the rod of length subLength whole)
        for (int firstPiece = 1; firstPiece <= subLength; ++firstPiece) {
            const std::size_t priceIdx = static_cast<std::size_t>(firstPiece - 1);
            const std::size_t remIdx = static_cast<std::size_t>(subLength - firstPiece);
            const int candidateRevenue = prices[priceIdx] + maxRevenue[remIdx];

            if (candidateRevenue > bestRevenue) {
                bestRevenue = candidateRevenue;
                bestFirstCut = firstPiece;
            }
        }

        const std::size_t subIdx = static_cast<std::size_t>(subLength);
        maxRevenue[subIdx] = bestRevenue;
        firstCut[subIdx] = bestFirstCut;
    }

    // create one optimal cutting plan by repeatedly taking firstCut[remaining]
    // and reducing remaining length until the entire rod has been accounted for.
    std::vector<int> optimalCuts;
    int remaining = rodLength;
    while (remaining > 0) {
        const int piece = firstCut[static_cast<std::size_t>(remaining)];
        optimalCuts.push_back(piece);
        remaining -= piece;
    }

    return {maxRevenue[static_cast<std::size_t>(rodLength)], optimalCuts};
}

// ============================================================================ //
// 3. Greedy Heuristic Algorithm
// ============================================================================ //

// greedy recurssion to find maximum value of rod cutting
// size         the size of the rod being cut
// prices       price of rod length i
static int greedyRod(int size, vector<int>& prices)
{
    if (size <= 0) return 0;

    int maxRatio = 1;

    for (int i = 2; i <= size; ++i) {
        if (static_cast<double>(prices[i]) / i > static_cast<double>(prices[maxRatio]) / maxRatio)
        {
            maxRatio = i;
        }
    }

    return prices[maxRatio] + greedyRod(size - maxRatio, prices);
}

// ============================================================================ //
// Helpers, Verification, Test Suite, Benchmarks
// ============================================================================ //

// converts a 0-indexed price vector to the 1-indexed format so nothing breaks
std::vector<int> toOneIndexedPrices(const std::vector<int>& prices) {
    std::vector<int> padded;
    padded.reserve(prices.size() + 1);
    padded.push_back(0);
    padded.insert(padded.end(), prices.begin(), prices.end());
    return padded;
}

// Verifies that a reconstructed cutting plan is valid:
//   1. Every piece length lies in [1, rodLength].
//   2. The piece lengths sum to rodLength.
//   3. The prices of the pieces sum to result.maxRevenue.
VerificationReport verifyCutPlan(int rodLength, const std::vector<int>& prices, const RodCutResult& result) {
    if (rodLength < 0 || static_cast<std::size_t>(rodLength) > prices.size()) {
        return {false, 0, 0};
    }

    int totalLength = 0;
    int totalRevenue = 0;

    for (int piece : result.cuts) {
        if (piece < 1 || piece > rodLength) {
            return {false, totalLength, totalRevenue};
        }
        totalLength += piece;
        totalRevenue += prices[static_cast<std::size_t>(piece - 1)];
    }

    const bool isValid = (totalLength == rodLength) && (totalRevenue == result.maxRevenue);
    return {isValid, totalLength, totalRevenue};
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

constexpr int MAX_RECURSIVE_N = 25;

bool runTestCase(const std::string& label, int rodLength, const std::vector<int>& prices) {
    const RodCutResult dpResult = rodCutBottomUpDP(rodLength, prices);
    const VerificationReport check = verifyCutPlan(rodLength, prices, dpResult);

    std::vector<int> oneIndexed = toOneIndexedPrices(prices);
    const int greedyRevenue = greedyRod(rodLength, oneIndexed);

    bool recursiveMatches = true;
    int recursiveRevenue = 0;
    const bool ranRecursive = (rodLength <= MAX_RECURSIVE_N);
    if (ranRecursive) {
        recursiveRevenue = rodVal(rodLength, oneIndexed);
        recursiveMatches = (recursiveRevenue == dpResult.maxRevenue);
    }

    std::cout << label << "\n";
    std::cout << "  n = " << rodLength << ", prices = " << formatList(prices) << "\n";
    if (ranRecursive) {
        std::cout << "  Direct recursive rev : " << recursiveRevenue
                  << (recursiveMatches ? " (matches DP)" : " (MISMATCH!)") << "\n";
    } else {
        std::cout << "  Direct recursive rev : N/A (skipped for n > " << MAX_RECURSIVE_N << ")\n";
    }
    std::cout << "  DP max revenue       : " << dpResult.maxRevenue << "\n";
    std::cout << "  DP cutting plan      : " << formatList(dpResult.cuts) << "\n";
    std::cout << "  DP plan verified     : " << (check.valid ? "PASS" : "FAIL")
              << " (length sum = " << check.lengthSum
              << ", revenue sum = " << check.revenueSum << ")\n";
    std::cout << "  Greedy revenue       : " << greedyRevenue
              << (greedyRevenue == dpResult.maxRevenue ? " (matches optimal)" : " (SUBOPTIMAL)") << "\n\n";

    return check.valid && recursiveMatches;
}

// builds a price table starting with the common instance {2, 5, 7, 8, 10}, p[i] = 2 * i for i > 5.
std::vector<int> buildBenchmarkPrices(int maxLength) {
    const std::vector<int> base = {2, 5, 7, 8, 10};
    std::vector<int> prices;
    prices.reserve(static_cast<std::size_t>(maxLength));

    for (int len = 1; len <= maxLength; ++len) {
        if (static_cast<std::size_t>(len) <= base.size()) {
            prices.push_back(base[static_cast<std::size_t>(len - 1)]);
        } else {
            prices.push_back(2 * len);
        }
    }
    return prices;
}

// std::chrono::steady_clock measures average execution time across increasing rod lengths.
bool runBenchmarks() {
    const std::vector<int> sizes = {5, 10, 15, 20, 25, 100, 500, 1000};
    const std::vector<int> prices = buildBenchmarkPrices(sizes.back());
    std::vector<int> oneIndexed = toOneIndexedPrices(prices);

    const std::ios::fmtflags savedFlags = std::cout.flags();
    const std::streamsize savedPrecision = std::cout.precision();

    std::cout << "=== Timing Benchmark (Direct Recursive vs. Bottom-Up DP vs. Greedy) ===\n";
    std::cout << "(Prices extend the common instance {2, 5, 7, 8, 10} with p[i] = 2*i for i > 5)\n";
    std::cout << std::right
              << std::setw(6) << "n"
              << std::setw(10) << "Rec Rev"
              << std::setw(10) << "DP Rev"
              << std::setw(12) << "Greedy Rev"
              << std::setw(15) << "Rec Time(us)"
              << std::setw(14) << "DP Time(us)"
              << std::setw(16) << "Greedy Time(us)"
              << std::setw(10) << "Verified" << "\n";
    std::cout << std::string(93, '-') << "\n";

    volatile int preventOptimize = 0;
    bool allPassed = true;

    for (int n : sizes) {
        // direct recresive timing (for n <= MAX_RECURSIVE_N)
        bool ranRec = (n <= MAX_RECURSIVE_N);
        int recRev = 0;
        double recAvgUs = 0.0;
        if (ranRec) {
            const int recTrials = (n <= 15) ? 100 : ((n <= 20) ? 5 : 1);
            if (n <= 20) {
                recRev = rodVal(n, oneIndexed);
                preventOptimize = recRev;
            }
            const auto recStart = std::chrono::steady_clock::now();
            for (int t = 0; t < recTrials; ++t) {
                recRev = rodVal(n, oneIndexed);
                preventOptimize = recRev;
            }
            const auto recEnd = std::chrono::steady_clock::now();
            recAvgUs = std::chrono::duration<double, std::micro>(recEnd - recStart).count()
                       / static_cast<double>(recTrials);
        }

        // bottom-up DP timing
        const int dpTrials = (n <= 100) ? 1000 : 100;
        RodCutResult lastDP = rodCutBottomUpDP(n, prices);
        preventOptimize = lastDP.maxRevenue;

        const auto dpStart = std::chrono::steady_clock::now();
        for (int t = 0; t < dpTrials; ++t) {
            lastDP = rodCutBottomUpDP(n, prices);
            preventOptimize = lastDP.maxRevenue;
        }
        const auto dpEnd = std::chrono::steady_clock::now();
        const double dpAvgUs = std::chrono::duration<double, std::micro>(dpEnd - dpStart).count()
                               / static_cast<double>(dpTrials);

        // greedy timing
        const int greedyTrials = (n <= 100) ? 1000 : 100;
        int greedyRev = greedyRod(n, oneIndexed);
        preventOptimize = greedyRev;

        const auto greedyStart = std::chrono::steady_clock::now();
        for (int t = 0; t < greedyTrials; ++t) {
            greedyRev = greedyRod(n, oneIndexed);
            preventOptimize = greedyRev;
        }
        const auto greedyEnd = std::chrono::steady_clock::now();
        const double greedyAvgUs = std::chrono::duration<double, std::micro>(greedyEnd - greedyStart).count()
                                   / static_cast<double>(greedyTrials);

        const VerificationReport check = verifyCutPlan(n, prices, lastDP);
        const bool recOk = !ranRec || (recRev == lastDP.maxRevenue);
        const bool rowOk = check.valid && recOk;
        allPassed = allPassed && rowOk;

        std::cout << std::right << std::setw(6) << n;
        if (ranRec) {
            std::cout << std::setw(10) << recRev;
        } else {
            std::cout << std::setw(10) << "N/A";
        }
        std::cout << std::setw(10) << lastDP.maxRevenue
                  << std::setw(12) << greedyRev;
        if (ranRec) {
            std::cout << std::setw(15) << std::fixed << std::setprecision(2) << recAvgUs;
        } else {
            std::cout << std::setw(15) << "N/A";
        }
        std::cout << std::setw(14) << std::fixed << std::setprecision(2) << dpAvgUs
                  << std::setw(16) << std::fixed << std::setprecision(2) << greedyAvgUs
                  << std::setw(10) << (rowOk ? "PASS" : "FAIL") << "\n";
    }

    (void)preventOptimize;
    std::cout.flags(savedFlags);
    std::cout.precision(savedPrecision);
    std::cout << "\n";

    return allPassed;
}

// parses an int strictly — rejects partial junk like "12abc"
bool parseStrictInt(const std::string& token, int& out) {
    try {
        std::size_t idx = 0;
        const int value = std::stoi(token, &idx);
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
              << "  " << programName << "                       Run built-in tests and benchmarks (Recursive, DP, Greedy)\n"
              << "  " << programName << " --custom              Enter rod length and prices interactively\n"
              << "  " << programName << " <n> <p1> ... <pn>     Run algorithms on a custom rod length and prices\n"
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
    return runTestCase("Custom Interactive Input", rodLength, prices) ? 0 : 1;
}

int main(int argc, char* argv[]) {
    try {
        if (argc == 2) {
            const std::string flag = argv[1];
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

            return runTestCase("Custom CLI Input", rodLength, prices) ? 0 : 1;
        }

        std::cout << "=== Built-In Test Cases (Direct Recursive, Bottom-Up DP, Greedy) ===\n";

        bool allPassed = true;

        // test cases
        allPassed = runTestCase("Common Test Instance (n = 5)", 5, {2, 5, 7, 8, 10}) && allPassed;
        allPassed = runTestCase("No-Cut Optimal Case (n = 4)", 4, {1, 3, 5, 10}) && allPassed;
        allPassed = runTestCase("Multi-Piece Optimal Case (n = 6)", 6, {2, 6, 7, 8, 10, 12}) && allPassed;
        allPassed = runTestCase("Greedy Counterexample (n = 4)", 4, {1, 5, 8, 9}) && allPassed;
        allPassed = runTestCase("Edge Case (n = 1, p = [7])", 1, {7}) && allPassed;
        allPassed = runTestCase("Edge Case (n = 1, p = [1])", 1, {1}) && allPassed;
        allPassed = runTestCase("Base Case Edge Test (n = 0)", 0, {}) && allPassed;
        allPassed = runTestCase("Additional Case 1 (n = 5)", 5, {1, 2, 3, 2, 1}) && allPassed;
        allPassed = runTestCase("Additional Case 2 (n = 4)", 4, {1, 1, 1, 1}) && allPassed;
        allPassed = runTestCase("Additional Case 3 (n = 10)", 10, {0, 1, 0, 0, 0, 0, 0, 0, 0, 2}) && allPassed;

        allPassed = runBenchmarks() && allPassed;

        return allPassed ? 0 : 1;
    } catch (const std::exception& ex) {
        std::cerr << "Fatal error: " << ex.what() << "\n";
        return 1;
    }
}
