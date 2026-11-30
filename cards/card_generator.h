#ifndef CARD_GENERATOR_H
#define CARD_GENERATOR_H

#include "card.h"

#include <optional>
#include <random>
#include <vector>

enum class GoldScoringMode {
    Fixed,
    PerItem,
    PerCoveredCorner
};

struct GoldCardRecord {
    GoldCard card;
    GoldScoringMode scoringMode;
    std::optional<int> pointsPerUnit = std::nullopt;
    std::optional<CornerContent> scoringItem = std::nullopt;
};

struct CardDecks {
    std::vector<StartingCard> starting;
    std::vector<ResourceCard> resource;
    std::vector<GoldCardRecord> gold;
    std::vector<ObjectiveCard> objective;
};

[[nodiscard]] std::vector<StartingCard> generateStartingCards(std::mt19937& rng);
[[nodiscard]] std::vector<ResourceCard> generateResourceCards(std::mt19937& rng);
[[nodiscard]] std::vector<GoldCardRecord> generateGoldCards(std::mt19937& rng);

#endif
