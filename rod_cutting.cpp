#include <cstddef>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>
// TODO: include <chrono> once it's to time DP on bigger rod lengths

struct RodCutResult {
    int maxRevenue;
    std::vector<int> cuts;
};

// bottom-up DP for rod cutting:
// recurrence is R[0] = 0 and R[j] = max_{1 <= i <= j} (prices[i - 1] + R[j - i])
// also saves the first cut that gave the best revenue at each length so we can rebuild the plan at the end
// TODO: for the report -> explain why this is bottom-up and why R[0..j-1] is all we need to compute R[j]
// TODO: for the report -> state and justify worst-case time O(n^2) and aux space O(n) (not counting the input prices vector)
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

    // TODO: for the report: write the induction proof (base case j=0 + inductive step) showing maxRevenue[0..n] is optimal
    for (int subLength = 1; subLength <= rodLength; ++subLength) {
        int bestRevenue = std::numeric_limits<int>::min();
        int bestFirstCut = 1;

        // try every possible first piece length from 1 up to subLength (including selling subLength whole)
        // TODO: for the report: explain why checking all firstPiece in 1..subLength covers every valid cutting plan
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
    // TODO: for the report: explain how firstCut[] rebuilds the plan and trace one full worked example
    std::vector<int> optimalCuts;
    int remaining = rodLength;
    while (remaining > 0) {
        int piece = firstCut[remaining];
        optimalCuts.push_back(piece);
        remaining -= piece;
    }

    return {maxRevenue[rodLength], optimalCuts};
}

// sanity check: make sure the piece lengths actually add up to rodLength and their prices add up to maxRevenue
// TODO: for the report: also show this verification explicitly on our worked example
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

int main() {
    // TODO: add stdin or flag support so a user can type in custom n and prices without editing code

    // required common test instance from the project sheet
    runDPTestCase("Common Test Instance (n = 5)", 5, {2, 5, 7, 8, 10});

    // optimal solution sells the whole rod with no cuts
    runDPTestCase("No-Cut Optimal Case (n = 4)", 4, {1, 3, 5, 10});

    // optimal solution splits into multiple pieces ([2, 2, 2])
    runDPTestCase("Multi-Piece Optimal Case (n = 6)", 6, {2, 6, 7, 8, 10, 12});

    // edge case: shortest positive rod length
    runDPTestCase("Edge Case (n = 1)", 1, {7});

    // TODO: add timing benchmarks on increasing rod lengths (same machine/env) and format one clean comparison table
    // TODO: write the 3-5 page report (overview, recurrence & complexity, test cases & table, worked reconstruction example, conclusion, contribution statement)
    // TODO: update README with exact local compiler version once everything is finalized
    // TODO: zip up all source code, README.md, and report PDF and submit on Canvas before the deadline

    return 0;
}