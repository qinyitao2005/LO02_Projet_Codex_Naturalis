#ifndef CODEX_CARD_PANEL_H
#define CODEX_CARD_PANEL_H

#include "cards/card.h"

#include <array>
#include <cstddef>
#include <iosfwd>
#include <string>
#include <string_view>

namespace codex::display {

inline constexpr std::size_t cardWidth = 25;
inline constexpr std::string_view kingdomLegend = u8"P=Plant 植物   A=Animal 动物   F=Fungus 真菌   I=Insect 昆虫";
inline constexpr std::array<std::string_view, 9> chineseCornerNames{
    u8"空角", u8"植物", u8"动物", u8"真菌", u8"昆虫", u8"羽毛", u8"墨水瓶", u8"手稿", u8"死角"
};

struct CardPanel {
    std::string title;
    std::array<std::string, 5> body;
};

[[nodiscard]] char cornerSymbol(CornerContent content);
[[nodiscard]] std::string centerOnCard(std::string_view text);
[[nodiscard]] CardPanel makeCornerPanel(std::string title, const std::array<CornerContent, 4>& corners);
void printCard(const CardPanel& panel, std::ostream& output);
void printCardPair(const CardPanel& left, const CardPanel& right, std::ostream& output);

} // namespace codex::display

#endif
