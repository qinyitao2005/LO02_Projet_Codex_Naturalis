#ifndef CARD_H
#define CARD_H

#include <array>
#include <string_view>
#include <utility>
#include <variant>
#include <vector>

// 槽位的属性
enum class CornerContent {
    Empty = 0,
    Plant = 1,
    Animal = 2,
    Fungus = 3,
    Insect = 4,
    Quill = 5,
    Inkwell = 6,
    Manuscript = 7,
    Dead = 8
};

// 槽位属性的表示
inline constexpr std::array<std::string_view, 9> cornerContentNames{
    "Empty corner", "Plant", "Animal", "Fungus", "Insect",
    "Quill", "Inkwell", "Manuscript", "Dead corner"
};

// 群系
enum class Kingdom {
    Plant = 1,
    Animal = 2,
    Fungus = 3,
    Insect = 4
};

// Both sides list corners in this order: top left, top right, bottom right, bottom left.
struct CardFront {
    CornerContent front1 = CornerContent::Empty;
    CornerContent front2 = CornerContent::Empty;
    CornerContent front3 = CornerContent::Empty;
    CornerContent front4 = CornerContent::Empty;
};

struct CardBack {
    CornerContent back1 = CornerContent::Empty;
    CornerContent back2 = CornerContent::Empty;
    CornerContent back3 = CornerContent::Empty;
    CornerContent back4 = CornerContent::Empty;
    std::vector<Kingdom> centralResources;
};

enum class CardType {
    Starting,
    Resource,
    Gold
};

// 虚父类
class Card {
public:
    virtual ~Card() = default;

    [[nodiscard]] const CardFront& getFront() const noexcept { return front; }
    [[nodiscard]] const CardBack& getBack() const noexcept { return back; }
    [[nodiscard]] virtual CardType getType() const noexcept = 0;

protected:
    Card(CardFront front, CardBack back)
        : front(front), back(std::move(back)) {}

private:
    CardFront front;
    CardBack back;
};

// 初始牌
class StartingCard : public Card {
public:
    StartingCard(CardFront front, CardBack back)
        : Card(front, std::move(back)) {}

    [[nodiscard]] CardType getType() const noexcept override { return CardType::Starting; }
};


// 普通资源牌
class ResourceCard : public Card {
public:
    ResourceCard(CardFront front, CardBack back, int frontPoints)
        : Card(front, std::move(back)), frontPoints(frontPoints) {}

    [[nodiscard]] CardType getType() const noexcept override { return CardType::Resource; }
    [[nodiscard]] int getFrontPoints() const noexcept { return frontPoints; }

private:
    int frontPoints;
};


// 黄金资源牌
class GoldCard : public Card {
public:
    // The required counts are ordered as plant, animal, fungus, insect.
    GoldCard(CardFront front, CardBack back, int frontPoints,
             std::array<int, 4> frontConditions)
        : Card(front, std::move(back)), frontPoints(frontPoints),
          frontConditions(frontConditions) {}

    [[nodiscard]] CardType getType() const noexcept override { return CardType::Gold; }
    [[nodiscard]] int getFrontPoints() const noexcept { return frontPoints; }
    [[nodiscard]] const std::array<int, 4>& getFrontConditions() const noexcept {
        return frontConditions;
    }

private:
    int frontPoints;
    std::array<int, 4> frontConditions;
};

struct ThreeSameResources {
    Kingdom kingdom;
};

struct TwoSameItems {
    CornerContent item; // Quill, Inkwell, or Manuscript.
};

struct OneOfEachItem {};

struct ObjectivePatternPosition {
    // Card-center offset from the pattern anchor. x goes right and y goes down.
    int dx;
    int dy;
    // The required main kingdom is read from the card's back center.
    Kingdom kingdom;
};

struct ThreeCardPattern {
    std::array<ObjectivePatternPosition, 3> positions;
};

using ObjectiveCondition = std::variant<ThreeSameResources, TwoSameItems,
                                        OneOfEachItem, ThreeCardPattern>;

class ObjectiveCard {
public:
    ObjectiveCard(int pointsPerGroup, ObjectiveCondition condition)
        : pointsPerGroup(pointsPerGroup), condition(std::move(condition)) {}

    [[nodiscard]] int getPointsPerGroup() const noexcept { return pointsPerGroup; }
    [[nodiscard]] const ObjectiveCondition& getCondition() const noexcept { return condition; }

private:
    int pointsPerGroup;
    ObjectiveCondition condition;
};

[[nodiscard]] std::vector<ObjectiveCard> generateObjectiveCards();

#endif
