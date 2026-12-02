#include "display_playable_card.h"

#include <ostream>
#include <string>
#include <utility>

namespace codex::display {
namespace {

std::string goldRequirements(const GoldCardRecord& gold) {
    std::string text = u8"Req 需求";
    const auto& conditions = gold.card.getFrontConditions();
    for (std::size_t index = 0; index < conditions.size(); ++index) {
        if (conditions[index] > 0) {
            const auto resource = static_cast<CornerContent>(index + static_cast<std::size_t>(Kingdom::Plant));
            text += ' ';
            text += cornerSymbol(resource);
            text += ':';
            text += std::to_string(conditions[index]);
        }
    }
    return text;
}

std::string frontScore(const PlayableCard& card) {
    const auto* gold = std::get_if<GoldCardRecord>(&card);
    if (!gold) {
        return u8"Score 分 +" + std::to_string(std::get<ResourceCard>(card).getFrontPoints());
    }

    switch (gold->scoringMode) {
    case GoldScoringMode::Fixed:
        return u8"Score 分 +" + std::to_string(gold->card.getFrontPoints());
    case GoldScoringMode::PerItem:
        if (gold->scoringItem) {
            return "+" + std::to_string(gold->pointsPerUnit.value_or(0))
                   + u8" per 每个 " + cornerSymbol(*gold->scoringItem);
        }
        break;
    case GoldScoringMode::PerCoveredCorner:
        return "+" + std::to_string(gold->pointsPerUnit.value_or(0)) + u8" / corner 覆盖角";
    }
    return {};
}

std::string centerResources(const CardBack& back) {
    if (back.centralResources.empty()) {
        return {};
    }
    std::string text = u8"Center 中央资源";
    for (const auto resource : back.centralResources) {
        text += ' ';
        text += cornerSymbol(static_cast<CornerContent>(resource));
    }
    return text;
}

CardPanel makePlayableBackPanel(const PlayableCard& card) {
    const auto* gold = std::get_if<GoldCardRecord>(&card);
    const auto& back = gold ? gold->card.getBack() : std::get<ResourceCard>(card).getBack();
    auto panel = makeCornerPanel(u8"Back 背面", {back.back1, back.back2, back.back3, back.back4});
    panel.body[2] = centerOnCard(centerResources(back));
    return panel;
}

} // namespace

std::string_view playableTypeName(const PlayableCard& card) {
    return std::holds_alternative<GoldCardRecord>(card) ? u8"Gold 黄金牌" : u8"Resource 资源牌";
}

CardPanel makePlayableFrontPanel(const PlayableCard& card, std::string title) {
    const auto* gold = std::get_if<GoldCardRecord>(&card);
    const auto& front = gold ? gold->card.getFront() : std::get<ResourceCard>(card).getFront();
    auto panel = makeCornerPanel(std::move(title), {front.front1, front.front2, front.front3, front.front4});
    if (gold) {
        panel.body[1] = centerOnCard(goldRequirements(*gold));
    }
    panel.body[2] = centerOnCard(frontScore(card));
    return panel;
}

void printPlayedCard(const PlayableCard& card, CardSide side, std::ostream& output) {
    const auto panel = side == CardSide::Front ? makePlayableFrontPanel(card, u8"Front 正面")
                                               : makePlayableBackPanel(card);
    printCard(panel, output);
}

void printPlayableCardPair(const PlayableCard& card, std::ostream& output) {
    printCardPair(makePlayableFrontPanel(card, u8"Front 正面"), makePlayableBackPanel(card), output);
}

void printPlayableLegend(std::ostream& output) {
    output << kingdomLegend << u8"\nQ=Quill 羽毛   K=Inkwell 墨水瓶   M=Manuscript 手稿   "
                               u8".=Empty 空角   #=Dead 死角\n";
}

} // namespace codex::display
