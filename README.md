# Codex Naturalis · LO02 小组项目

C++17 项目。目前可以运行游戏启动和玩家初始化，也可生成 **6 张起始牌、40 张资源牌、40 张黄金牌和 16 张目标牌**并运行牌组演示。单回合的输入、返回、确认和落牌流程已经接入库，依赖的展示、放置判定与计分接口还待实现。

对局接线和占位接口见 [待完成程序.md](待完成程序.md)。两天的开发记录见 [秦逸涛笔记.md](秦逸涛笔记.md)。

## GitHub 和 Gitee 同步（给秦逸涛的 AI）

`group_project_new` 是正式项目的本地目录。秦逸涛要求同步或上传最新版时，**GitHub 和 Gitee 都要同步**。

1. 先将正式项目推送到 GitHub 的 `main` 分支。GitHub 仓库根目录只放正式项目文件。[GitHub 仓库](https://github.com/qinyitao2005/LO02_Projet_Codex_Naturalis)
2. 以 Gitee 最新的 `master` 为基础，在临时检出中用刚推到 GitHub 的版本更新正式项目文件。保留 Gitee 根目录下的 `old_project/` 和原有提交历史。首次归档时从本地 `old_project/` 复制旧版项目文件。用普通推送更新 `master`。[Gitee 仓库](https://gitee.com/qin-yitao/group_project)
3. 推送后核对两个远程分支。Gitee 除 `old_project/` 外的文件应与 GitHub 一致。如果 Gitee 需要秦逸涛手动认证，准备好待推送提交，并说明还差哪一步。

## 构建与运行

```sh
cmake -S . -B cmake-build-debug
cmake --build cmake-build-debug --config Debug
```

构建生成两个可执行程序。单配置构建通常输出到 `cmake-build-debug/`，Visual Studio 多配置构建通常输出到 `cmake-build-debug/Debug/`。

- `codex_game` 是试玩程序。先生成四类牌，再在欢迎页按 Enter，输入 `1–4` 人和真人姓名。选 `1` 自动进入单人模式。完成个人目标、起始牌和公共目标的初始化后，打印 `Demo over. 体验结束` 并退出。游戏提示在同一行先显示英文，再显示中文。
- `card_demo` 打印四类牌的数量，以及部分牌面和计分参数。

## 游戏启动函数

| 函数 | 功能 | 实现情况 |
|---|---|---|
| [`main()`](main.cpp) | 生成四类牌，读取人数、模式和姓名，调用游戏初始化。初始化成功后打印「体验结束」。 | 已实现，`codex_game` 的入口 |
| [`codex::readGameSetup()`](game_start.h) | 显示欢迎页并等待 Enter，读取人数和姓名，设置模式与全局人数，并返回 `GameSetup`。输入结束时返回空值。 | 已实现 |
| [`readPlayerCount()`](game_start.cpp) | 读取 `1–4` 之间的整数，遇到无效输入时提示重试。 | 已实现，启动模块内部使用 |
| [`trimWhitespace()`](game_start.cpp) | 去掉输入首尾的空白，保留姓名中间的空格。 | 已实现，启动模块内部使用 |
| `ConsoleOutput::ConsoleOutput()` | 在 Windows 控制台启用终端清屏序列和 UTF-8 输出。 | 已实现，游戏入口内部使用 |
| `ConsoleOutput::~ConsoleOutput()` | 刷新输出并恢复原来的 Windows 控制台设置。 | 已实现，游戏入口内部使用 |

### 全局游戏人数 `codex::playerCount`

`codex::playerCount` 在 [game_start.h](game_start.h) 中声明，在 [game_start.cpp](game_start.cpp) 中定义。初始值为 `0`。启动程序收齐所有姓名后、调用 `initializeGame()` 前，将它设为 `1–4`。

它记录真人玩家数。单人模式下值为 `1`。其他子程序可以包含 `game_start.h`，在启动完成后读取 `codex::playerCount`。启动模块负责写入。

## 游戏初始化函数

按输入姓名的顺序交接终端。每位玩家按 Enter 后，从两张个人目标牌中保留一张，另一张弃置。程序清屏后，玩家选择起始牌朝向，起始牌落在个人桌面的 `(0,0)`。之后从剩余牌中抽两张公共目标，打印「请大家记录」，等待 Enter。

`GameState::players` 保存按座位排列的姓名、个人目标和玩家桌面。`commonObjectives` 保存两张公共目标，`decks` 保存剩余的牌，包括后续发初始手牌和补公共候选区所需的资源牌与黄金牌。

| 函数 | 功能 | 实现情况 |
|---|---|---|
| [`codex::initializeGame()`](initialization/game_initialization.h) | 接收主程序已生成的牌组，分别洗好目标牌和起始牌，处理个人目标、起始牌朝向和公共目标。返回的 `GameState` 包含玩家桌面和剩余牌组。 | 已实现 |
| `takeTopCard()` | 取走牌堆顶部的一张牌。 | 已实现，初始化模块内部使用 |
| `waitForEnter()` | 提示终端交接或记录公共目标，并等待读入一行。 | 已实现，初始化模块内部使用 |
| `readSelection()` | 读取 `1` 或 `2`，无效时提示重输。 | 已实现，初始化模块内部使用 |
| `clearPrivateView()` | 在个人目标选择后向终端发送清屏序列。 | 已实现，需要终端支持清屏序列 |

## 牌面展示函数

目标牌、起始牌的展示代码位于 [`display/`](display/)。两张目标牌以 `[1]`、`[2]` 并排显示，每张都标注每组分值和对应条件。起始牌左边是 `[1]` 正面，右边是 `[2]` 背面，背面中央列出永久资源。

| 函数 | 功能 | 实现情况 |
|---|---|---|
| [`codex::displayObjectiveCards()`](display/display_objective_cards.cpp) | 展示两张目标牌，供个人目标选择和公共目标展示共用。 | 已实现 |
| `makeObjectivePanel()` | 把目标分值、所需的资源或物品、以及牌面图案排进卡片。内部的两个 lambda 分别读取符号名称和处理条件类型。 | 已实现，目标展示内部使用 |
| `drawPattern()` | 按向右 `x`、向下 `y` 的坐标画出三张牌的位置和群系。点号代表该格没有条件。 | 已实现，目标展示内部使用 |
| [`codex::displayStartingCard()`](display/display_starting_card.cpp) | 并排展示起始牌的正反面，标出四角和背面中央资源。 | 已实现 |
| `makeSidePanel()` | 把同一面的四角排到上排和下排。 | 已实现，起始牌展示内部使用 |
| `makeCornerRow()` | 生成一行，左、右两端分别放角位符号。 | 已实现，起始牌展示内部使用 |
| [`codex::display::printCardPair()`](display/card_panel.cpp) | 用相同宽度画边框，逐行输出两张并排的卡片。 | 已实现 |
| `codex::display::cornerSymbol()` | 把角位属性转换为单字符符号。 | 已实现 |
| `codex::display::centerOnCard()` | 将图案行或中央资源文字居中。 | 已实现 |
| `padRight()` | 在文字右侧补空格，使并排卡片对齐。 | 已实现，排版内部使用 |
| `textColumns()` | 计算英文字母和中文标签在等宽终端中占用的列数。 | 已实现，排版内部使用 |

## 牌组生成函数

牌的定义和四类牌的生成代码集中在 [`cards/`](cards/)。其他模块可以包含 `cards/card.h` 读取牌的类型，包含 `cards/card_generator.h` 使用牌组生成入口。

前三个生成函数接收调用方传入的 `std::mt19937`。目标牌按固定顺序生成。黄金牌的按物品和按覆盖角计分只生成参数，实际得分由对局模块计算。

| 函数 | 功能 | 实现情况 |
|---|---|---|
| [`generateStartingCards()`](cards/starting_card_generator.cpp) | 生成 6 张起始牌，遍历背面中央的双群系组合，并随机排列角位。 | 已实现 |
| [`generateResourceCards()`](cards/resource_card_generator.cpp) | 每个群系生成 10 张资源牌，设置四角、背面中央资源和正面分值。 | 已实现 |
| `generateResourceCards()` 内的 `addCard` | 打乱一张资源牌的正面四角，组装牌面并加入牌组。 | 已实现 |
| [`generateGoldCards()`](cards/gold_card_generator.cpp) | 每个群系生成 10 张黄金牌，保存放置门槛及固定分、按物品或按覆盖角的计分参数。 | 已实现 |
| `generateGoldCards()` 内的 `makeCard` | 打乱黄金牌的正面四角，填入主、副群系的放置门槛，然后构造一张黄金牌。 | 已实现 |
| [`generateObjectiveCards()`](cards/objective_card_generator.cpp) | 生成 16 张目标牌，包含同类资源、同类物品、三种物品各一个及三牌图案。 | 已实现牌组数据，匹配与结算待实现 |

## 牌类的成员函数

以下函数定义在 [cards/card.h](cards/card.h)。`Card` 是起始牌、资源牌、黄金牌的抽象基类。`ObjectiveCard` 独立存储目标条件和分值。

| 函数 | 功能 | 实现情况 |
|---|---|---|
| `Card::Card(CardFront, CardBack)` | 用传入的正反面数据初始化基类部分，供派生类构造时调用。 | 已实现 |
| `Card::~Card()` | 提供虚析构，允许通过基类指针正确销毁派生对象。 | 使用默认实现 |
| `Card::getFront()` | 读取正面的四角数据。 | 已实现 |
| `Card::getBack()` | 读取背面的四角和中央资源。 | 已实现 |
| `Card::getType()` | 提供统一的牌种查询接口。 | 纯虚函数，三种派生牌均已实现 |
| `StartingCard::StartingCard(CardFront, CardBack)` | 构造起始牌并保存正反面。 | 已实现 |
| `StartingCard::getType()` | 返回起始牌类型。 | 已实现 |
| `ResourceCard::ResourceCard(CardFront, CardBack, int)` | 构造资源牌并保存正反面和正面分值。 | 已实现 |
| `ResourceCard::getType()` | 返回资源牌类型。 | 已实现 |
| `ResourceCard::getFrontPoints()` | 读取资源牌的正面分值。 | 已实现 |
| `GoldCard::GoldCard(CardFront, CardBack, int, std::array<int, 4>)` | 构造黄金牌，保存正反面、正面固定分值及四个群系的放置门槛。 | 已实现 |
| `GoldCard::getType()` | 返回黄金牌类型。 | 已实现 |
| `GoldCard::getFrontPoints()` | 读取正面固定分值。动态计分牌的该字段目前为 `0`，倍率和目标物品在 `GoldCardRecord` 中。 | 已实现 |
| `GoldCard::getFrontConditions()` | 读取正面放置门槛，顺序为植物、动物、真菌、昆虫。 | 已实现 |
| `ObjectiveCard::ObjectiveCard(int, ObjectiveCondition)` | 保存目标的每组分值和条件。 | 已实现 |
| `ObjectiveCard::getPointsPerGroup()` | 读取达成一组目标所获分值。 | 已实现 |
| `ObjectiveCard::getCondition()` | 读取资源、物品或三牌图案条件。 | 已实现 |

## 单回合函数

对局控制器调用 `codex::playPlayerTurn()`，传入该玩家的手牌、桌面、分数和共享候选区。手牌为空时强制抽牌。有手牌时可以跳过抽牌。选位置后先预览将被覆盖的角，按 `n` 返回选位置，按 `y` 才提交放牌。完整调用顺序及接线示例见 [待完成程序.md](待完成程序.md)。

| 函数 | 功能 | 实现情况 |
|---|---|---|
| [`codex::playPlayerTurn()`](turn/player_turn.h) | 调度抽牌、展示手牌、选择手牌及放置流程，返回已放牌、无牌可用或输入结束。 | 主流程已实现，依赖下表的五个占位接口 |
| [`codex::PlacedCard::corners()`](turn/turn_state.h) | 读取已放牌当前朝向的原始四角内容。角位是否被盖住由 `PlacedCard::covered` 记录。 | 已实现 |
| [`readChoice()`](turn/player_turn.cpp) | 反复读取数字选项，检查格式与范围，输入结束时返回空值。 | 已实现，回合模块内部使用 |
| [`readYesNo()`](turn/player_turn.cpp) | 读取 `y/n`，接受大写或小写，输入结束时返回空值。 | 已实现，回合模块内部使用 |
| [`drawCard()`](turn/player_turn.cpp) | 调用候选牌展示，询问要拿哪一张，将选中的牌移入手牌并清空候选槽。 | 抽牌交互与状态更新已实现，候选展示和补牌待接入 |
| [`showCoveredCorners()`](turn/player_turn.cpp) | 根据单点检测结果显示将被盖住的牌、坐标、角位及原来的角内容。 | 已实现，依赖检测结果 |
| [`playSelectedCard()`](turn/player_turn.cpp) | 处理选正反面、选位置、覆盖预览和确认。确认后更新桌面与覆盖标记、移出手牌并调用计分。 | 交互与状态更新已实现，依赖扫描、检测和计分接口 |

`player_turn.cpp` 内还有三个直接使用的匿名 lambda，分别用于检查候选区是否还有牌、从牌型变体中读取牌面对象、把选中的手牌转换为桌面牌。三处均已实现。

### 五个待实现的接口

| 函数 | 功能 | 实现情况 |
|---|---|---|
| [`codex::displayDrawCandidates()`](turn/display_draw_candidates.cpp) | 展示公共候选区，前两格是资源牌，后两格是黄金牌，编号 `1–4`。 | 占位，目前没有展示内容 |
| [`codex::displayHand()`](turn/display_hand.cpp) | 抽牌阶段结束后，按顺序展示玩家现有手牌和编号。 | 占位，目前没有展示内容 |
| [`codex::scanLegalPositions()`](turn/scan_legal_positions.cpp) | 扫描桌面，对候选坐标调用单点检测，返回去重后的合法坐标。 | 占位，目前返回空列表 |
| [`codex::checkPlacement()`](turn/check_placement.cpp) | 检查指定牌和朝向能否放到指定坐标，返回合法性和将被盖住的旧牌角位。 | 占位，目前返回不合法和空覆盖记录 |
| [`codex::recordPlacementScore()`](turn/record_placement_score.cpp) | 放牌成功后根据牌面、桌面和覆盖记录计算本次得分，并累加到玩家分数。 | 占位，计分逻辑待实现 |

## 演示入口

| 函数 | 功能 | 实现情况 |
|---|---|---|
| [`main()`](card_demo.cpp) | 以固定种子生成牌组，输出四类牌数量、部分正反面、黄金牌计分参数和目标图案示例。 | 已实现，`card_demo` 的入口 |
| `main()` 内的 `name` | 把角位内容或群系枚举转换成显示名称。 | 已实现 |
| `main()` 内的 `printFront` | 按左上、右上、右下、左下依次输出一张牌的正面四角。 | 已实现 |

完整对局还需要初始手牌与玩家轮转、公共候选补牌、目标匹配、终局结算及单人模式的对手流程。牌组生成的详细配额见 [秦逸涛笔记.md](秦逸涛笔记.md)。
