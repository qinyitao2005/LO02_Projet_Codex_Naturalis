#include "card_panel.h"

#include <algorithm>
#include <ostream>
#include <utility>

namespace codex::display {
namespace {

std::size_t textColumns(std::string_view text) {
    // Card labels contain ASCII and Chinese characters, which take one and two columns.
    std::size_t columns = 0;
    for (const unsigned char byte : text) {
        if (byte < 0x80) {
            ++columns;
        } else if (byte >= 0xC0) {
            columns += 2;
        }
    }
    return columns;
}

std::string padRight(std::string_view text, std::size_t width) {
    return std::string{text} + std::string(width - textColumns(text), ' ');
}

std::string makeCornerRow(CornerContent left, CornerContent right) {
    std::string row(cardWidth, ' ');
    row[1] = cornerSymbol(left);
    row[cardWidth - 2] = cornerSymbol(right);
    return row;
}

} // namespace

char cornerSymbol(CornerContent content) {
    constexpr std::array symbols{'.', 'P', 'A', 'F', 'I', 'Q', 'K', 'M', '#'};
    return symbols.at(static_cast<std::size_t>(content));
}

std::string centerOnCard(std::string_view text) {
    const auto indentation = (cardWidth - std::min(cardWidth, textColumns(text))) / 2;
    return std::string(indentation, ' ') + std::string{text};
}

CardPanel makeCornerPanel(std::string title, const std::array<CornerContent, 4>& corners) {
    CardPanel panel{std::move(title), {}};
    panel.body.front() = makeCornerRow(corners[0], corners[1]);
    panel.body.back() = makeCornerRow(corners[3], corners[2]);
    return panel;
}

void printCard(const CardPanel& panel, std::ostream& output) {
    auto width = std::max(cardWidth, textColumns(panel.title));
    for (const auto& row : panel.body) {
        width = std::max(width, textColumns(row));
    }
    const auto border = '+' + std::string(width, '-') + '+';
    output << panel.title << '\n' << border << '\n';
    for (const auto& row : panel.body) {
        output << '|' << padRight(row, width) << "|\n";
    }
    output << border << '\n';
}

void printCardPair(const CardPanel& left, const CardPanel& right, std::ostream& output) {
    auto width = std::max({cardWidth, textColumns(left.title), textColumns(right.title)});
    for (std::size_t row = 0; row < left.body.size(); ++row) {
        width = std::max({width, textColumns(left.body[row]), textColumns(right.body[row])});
    }
    const auto border = '+' + std::string(width, '-') + '+';

    output << padRight(left.title, width + 2) << "  " << right.title << '\n';
    output << border << "  " << border << '\n';
    for (std::size_t row = 0; row < left.body.size(); ++row) {
        output << '|' << padRight(left.body[row], width) << "|  |"
               << padRight(right.body[row], width) << "|\n";
    }
    output << border << "  " << border << '\n';
}

} // namespace codex::display
