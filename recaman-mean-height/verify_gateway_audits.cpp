// Reproduce the finite audits in Sections 9.16–9.17 of the Recamán preprint.
// c++ -std=c++17 -O3 verify_gateway_audits.cpp -o verify_gateway_audits
// ./verify_gateway_audits
#include <array>
#include <cstdint>
#include <iostream>
#include <stdexcept>
#include <vector>

using Int = std::int64_t;
constexpr Int recovery_limit = 3'000'000;
constexpr Int gateway_limit = 30'000'000;

class History {
    // Two bits per value: visited, and visited by adding from quotient zero.
    std::vector<std::uint8_t> data = std::vector<std::uint8_t>(1024);
public:
    unsigned flags(Int value) const {
        if (value < 0) return 0;
        const auto index = static_cast<std::size_t>(value / 4);
        return index < data.size() ? (data[index] >> (2 * (value % 4))) & 3u : 0u;
    }
    void mark(Int value, bool shadow) {
        const auto index = static_cast<std::size_t>(value / 4);
        while (index >= data.size()) data.resize(2 * data.size());
        data[index] |= (shadow ? 3u : 1u) << (2 * (value % 4));
    }
};

struct Recovery { Int g = 0; bool predicted = false; };
struct Gateways { Int candidates = 0, blocked = 0, shadows = 0; };

int main() {
    History history;
    Int a = 0;
    history.mark(a, false);
    std::array<Recovery, 6> pending{};
    std::array<Gateways, 2> gateways{};
    Int tests = 0, offers = 0, hits = 0;

    for (Int n = 1; n <= gateway_limit; ++n) {
        const Int before = a;
        const Int target = before - n;
        const bool subtract = target >= 0 && !history.flags(target);
        // A six-slot ring tests a case before reusing its slot.
        auto& recovery = pending[n % pending.size()];
        if (recovery.g != 0) {
            const bool offered = target == recovery.g - 9;
            if (offered != recovery.predicted)
                throw std::logic_error("Six-step recovery disagrees with the recurrence");
            ++tests;
            offers += offered;
            hits += offered && subtract;
            recovery = {};
        }
        if (n + 6 <= recovery_limit && subtract && target > 9 && target < n
            && history.flags(target - 1)) {
            const Int x = target + 2*n + 2;
            const Int y = target + n - 3;
            recovery = {target, !history.flags(x) && !history.flags(y)};
        }

        a = subtract ? target : before + n;
        history.mark(a, !subtract && n > 1 && before < n - 1);

        if (2*n <= a && a < 3*n) {
            const Int g = a - 2*n - 3;
            if (g >= 0 && !history.flags(g) && history.flags(g + 1)) {
                auto& counts = gateways[n > recovery_limit];
                ++counts.candidates;
                const unsigned prior = history.flags(a - n - 1);
                counts.blocked += (prior & 1u) != 0;
                counts.shadows += (prior & 2u) != 0;
            }
        }
    }
    std::cout << "Recovery: cases=" << tests << " offers=" << offers << " hits=" << hits << '\n';
    std::cout << "Gateways: candidates blocked shadows\n";
    for (const auto& c : gateways)
        std::cout << c.candidates << ' ' << c.blocked << ' ' << c.shadows << '\n';

    return !(tests == 1011 && offers == 115 && hits == 6
        && gateways[0].candidates == 522 && gateways[0].blocked == 272 && gateways[0].shadows == 246
        && gateways[1].candidates == 1054 && gateways[1].blocked == 565 && gateways[1].shadows == 520);
}
