# Codex Naturalis · LO02 小组项目

C++17 控制台项目。支持单人对 Tybor Kwelein 和 2–4 人本地对打。两种模式都能完成开局、抽牌、合法落牌检查、即时计分、终局目标结算和胜负判定。基础牌组包含 **6 张起始牌、40 张资源牌、40 张黄金牌和 16 张目标牌**。灵魂卡为课程选做项。

- [人人对打试玩](规则指南/人人对打试玩.md) 记录两人从开局到终局结算的操作。
- [游戏 AI · Tybor Kwelein](<游戏ai-Tybor Kwelein.md>) 记录单人模式、AI 决策和子程序。
- [对局主控](对局主控.md) 说明 `main()`、模式入口、轮转和结算的调用关系。
- [当前全部完成](当前全部完成.md) 汇总已完成的功能和回合调用顺序。
- [积分规则](规则指南/积分规则.md) 记录官方原版和项目规则。
- [秦逸涛笔记](秦逸涛笔记.md) 保存开发记录，最新一节记录终局计分、Tybor 和验收结果。

## GitHub 和 Gitee 同步（给秦逸涛的 AI）

`group_project_new` 是正式项目的本地目录。秦逸涛要求同步或上传最新版时，**GitHub 和 Gitee 都要同步**。

1. 先将正式项目推送到 GitHub 的 `main` 分支。GitHub 仓库根目录只放正式项目文件。[GitHub 仓库](https://github.com/qinyitao2005/LO02_Projet_Codex_Naturalis)
2. 以 Gitee 最新的 `master` 为基础，在临时检出中用刚推到 GitHub 的版本更新正式项目文件。保留 Gitee 根目录下的 `old_project/` 和原有提交历史。首次归档时从本地 `old_project/` 复制旧版项目文件。用普通推送更新 `master`。[Gitee 仓库](https://gitee.com/qin-yitao/group_project)
3. 推送后核对两个远程分支。Gitee 除 `old_project/` 外的文件应与 GitHub 一致。如果 Gitee 需要秦逸涛手动认证，准备好待推送提交，并说明还差哪一步。

## 构建与运行

需要 CMake 3.16 或更高版本，以及支持 C++17 的编译器。也可以在 CLion 中打开本目录并运行 `codex_game` 目标。

```sh
cmake -S . -B cmake-build-debug
cmake --build cmake-build-debug --config Debug
```

构建生成两个可执行程序。单配置构建通常输出到 `cmake-build-debug/`，Visual Studio 多配置构建通常输出到 `cmake-build-debug/Debug/`。

Windows 单配置构建完成后，可以从项目根目录运行以下命令。

```powershell
.\cmake-build-debug\codex_game.exe
```

- `codex_game` 开局选择 1 人进入人机模式，选择 2–4 人进入人人对打。结算门槛默认 10 分，可在开局调整。达标后走完本轮，再显示各方的「落牌分 + 目标分 = 总分」和获胜者。 [人人对打试玩](规则指南/人人对打试玩.md) · [单人试玩](<游戏ai-Tybor Kwelein.md>)
- `card_demo` 打印四类牌的数量，以及部分牌面和计分参数。

## 从哪里读代码

`main.cpp` 调用初始化和对局主控。主控按座位从真人输入或 Tybor 的决策取得行动，两者通过 `turn/card_actions.cpp` 共用抽牌、落牌和即时计分。轮末由 `final_score.cpp` 汇总分数，每张目标牌的分数交给 `objective_score.cpp` 独立计算。 [对局主控](对局主控.md) · [AI 决策](Tybor_Kwelein/tybor_turn.cpp) · [落牌操作](turn/card_actions.cpp) · [终局结算](final_score.cpp)

## 游戏启动函数

| 函数 | 功能 | 实现情况 |
|---|---|---|
| [`main()`](main.cpp) | 读取开局设置并初始化，进入选定模式，按对局返回的状态清算分数并公布结果。 | 已接好入口流程 |
| [`codex::playHumanVsHuman()`](game_controller.h) | 按座位调用真实回合并补公共候选。有人达到本局结算门槛后，走完本轮再返回清算状态。 | 已实现 |
| [`codex::playHumanVsAI()`](game_controller.h) | 真人和 Tybor 轮流行动，使用同一套终局规则。 | 已实现 |
| [`codex::tybor::playTurn()`](Tybor_Kwelein/tybor_turn.h) | 自动抽牌，按即时分、资源数和可用落点选择落牌。 | 已实现 |
| [`codex::calculateFinalScore()`](final_score.h) | 结算所有玩家的落牌分和目标分，并标记胜者。 | 已实现 |
| [`codex::calculateObjectiveScore()`](objective_score.h) | 根据一名玩家的最终棋盘计算一张目标牌的得分。 | 已实现 |
| [`codex::announceWinner()`](final_score.cpp) | 按座位显示落牌分、目标分和总分，并公布胜者。 | 已实现 |
| [`codex::readGameSetup()`](game_start.h) | 显示欢迎页，读取人数、姓名和结算门槛，返回 `GameSetup`。输入结束时返回空值。 | 已实现 |
| [`readPlayerCount()`](game_start.cpp) | 读取 `1–4` 之间的整数，遇到无效输入时提示重试。 | 已实现，启动模块内部使用 |
| [`trimWhitespace()`](game_start.cpp) | 去掉输入首尾的空白，保留姓名中间的空格。 | 已实现，启动模块内部使用 |
| `ConsoleOutput::ConsoleOutput()` | 在 Windows 控制台启用终端清屏序列和 UTF-8 输出。 | 已实现，游戏入口内部使用 |
| `ConsoleOutput::~ConsoleOutput()` | 刷新输出并恢复原来的 Windows 控制台设置。 | 已实现，游戏入口内部使用 |

### 全局游戏人数 `codex::playerCount`

`codex::playerCount` 在 [game_start.h](game_start.h) 中声明，在 [game_start.cpp](game_start.cpp) 中定义。初始值为 `0`。启动程序收齐所有姓名后、调用 `initializeGame()` 前，将它设为 `1–4`。

它记录真人玩家数。单人模式下值为 `1`。其他子程序可以包含 `game_start.h`，在启动完成后读取 `codex::playerCount`。启动模块负责写入。

## 游戏初始化函数

按输入姓名的顺序交接终端。每位真人按 Enter 后，从两张个人目标牌中保留一张，另一张弃置。程序清屏后，玩家选择起始牌朝向，起始牌落在个人桌面的 `(0,0)`。单人模式下程序自动给 Tybor 发牌并放置起始牌。之后从剩余牌中抽两张公共目标，打印「请大家记录」，等待 Enter。

`GameState::players` 保存姓名、个人目标、手牌、棋盘和即时分。`commonObjectives` 保存两张公共目标，`decks` 保存剩余牌组，`drawCandidates` 保存全员共用的四格候选牌，`finalRoundScore` 保存本局结算门槛。

| 函数 | 功能 | 实现情况 |
|---|---|---|
| [`codex::initializeGame()`](initialization/game_initialization.h) | 洗牌，为每人设置起始牌和目标牌、发两张资源牌和一张黄金牌，并填好公共候选区。 | 已实现 |
| [`codex::refillDrawCandidates()`](initialization/game_initialization.h) | 从同类牌堆补空槽，牌堆为空时保留空槽。 | 已实现 |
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
| `makeCornerPanel()` | 把一面的四角排进卡框。 | 已实现，起始牌和手牌共用 |
| `makeCornerRow()` | 生成卡框的上排或下排，左右两端放角位符号。 | 已实现，卡框模块内部使用 |
| [`codex::display::printCardPair()`](display/card_panel.cpp) | 用相同宽度画边框，逐行输出两张并排的卡片。 | 已实现 |
| `codex::display::cornerSymbol()` | 把角位属性转换为单字符符号。 | 已实现 |
| `codex::display::centerOnCard()` | 将图案行或中央资源文字居中。 | 已实现 |
| `padRight()` | 在文字右侧补空格，使并排卡片对齐。 | 已实现，排版内部使用 |
| `textColumns()` | 计算英文字母和中文标签在等宽终端中占用的列数。 | 已实现，排版内部使用 |

## 牌组生成函数

牌的定义和四类牌的生成代码集中在 [`cards/`](cards/)。其他模块可以包含 `cards/card.h` 读取牌的类型，包含 `cards/card_generator.h` 使用牌组生成入口。

前三个生成函数接收调用方传入的 `std::mt19937`。目标牌按固定顺序生成。黄金牌生成器保存按物品和按覆盖角的计分参数，单回合的即时计分函数按这些参数计算。

| 函数 | 功能 | 实现情况 |
|---|---|---|
| [`generateStartingCards()`](cards/starting_card_generator.cpp) | 生成 6 张起始牌，遍历背面中央的双群系组合，并随机排列角位。 | 已实现 |
| [`generateResourceCards()`](cards/resource_card_generator.cpp) | 每个群系生成 10 张资源牌，设置四角、背面中央资源和正面分值。 | 已实现 |
| `generateResourceCards()` 内的 `addCard` | 打乱一张资源牌的正面四角，组装牌面并加入牌组。 | 已实现 |
| [`generateGoldCards()`](cards/gold_card_generator.cpp) | 每个群系生成 10 张黄金牌，保存放置门槛及固定分、按物品或按覆盖角的计分参数。 | 已实现 |
| `generateGoldCards()` 内的 `makeCard` | 打乱黄金牌的正面四角，填入主、副群系的放置门槛，然后构造一张黄金牌。 | 已实现 |
| [`generateObjectiveCards()`](cards/objective_card_generator.cpp) | 生成 16 张目标牌，包含同类资源、同类物品、三种物品各一个及三牌图案。 | 已实现 |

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

对局控制器调用 `codex::playPlayerTurn()`，传入该玩家的状态和共享候选区。回合开头显示当前资源和物品。手牌为零时必须抽牌，有一到两张时可选抽牌，三张时直接选手牌。输入落点后，程序报告覆盖和损失。按 `y` 放牌计分，按 `n` 重选落点。人人模式换座位时，下一位按 Enter 才开始回合。 [完整调用顺序](当前全部完成.md#回合调用顺序)

| 函数 | 功能 | 实现情况 |
|---|---|---|
| [`codex::playPlayerTurn()`](turn/player_turn.h) | 显示资源、调度抽牌、选牌、落牌和计分，返回已出牌、无牌、无落点或输入结束。 | 已实现 |
| [`codex::PlacedCard::corners()`](turn/turn_state.h) | 读取已放牌当前朝向的原始四角内容。角位是否被盖住由 `PlacedCard::covered` 记录。 | 已实现 |
| [`readChoice()`](turn/player_turn.cpp) | 反复读取数字选项，检查格式与范围，输入结束时返回空值。 | 已实现，回合模块内部使用 |
| [`readYesNo()`](turn/player_turn.cpp) | 读取 `y/n`，接受大写或小写，输入结束时返回空值。 | 已实现，回合模块内部使用 |
| [`drawCard()`](turn/player_turn.cpp) | 询问要拿哪一张，将选中的牌移入手牌并清空候选槽。 | 已实现 |
| [`showCoveredCorners()`](turn/player_turn.cpp) | 显示受影响的旧牌角，汇总损失的资源和物品。 | 已实现 |
| [`playSelectedCard()`](turn/player_turn.cpp) | 选择朝向，检查黄金牌正面门槛，预览覆盖并确认落牌，再更新桌面、手牌和即时分。 | 已实现 |
| [`codex::recordPlacementScore()`](turn/record_placement_score.cpp) | 按牌面、落牌后的棋盘和本次覆盖记录计算并累加即时分。 | 已实现 |

### 牌面和棋盘接口

| 函数 | 功能 | 实现情况 |
|---|---|---|
| [`codex::displayDrawCandidates()`](turn/display_draw_candidates.cpp) | 两排卡框展示编号 `1–4` 的公共候选正面，上排资源牌，下排黄金牌。 | 已实现 |
| [`codex::displayHand()`](turn/display_hand.cpp) | 每张手牌一组卡框，正面在左、背面在右。 | 已实现 |
| [`codex::displayBoardPreview()`](turn/display_board_preview.h) | 用 `A`、`O`、`X` 和数字显示棋盘。 | 已实现 |
| [`codex::scanLegalPositions()`](turn/scan_legal_positions.cpp) | 扫描对角候选点，返回合法和角槽被挡的位置。 | 已实现 |
| [`codex::checkPlacement()`](turn/check_placement.cpp) | 判断坐标能否接牌，列出一次落牌会盖住的全部旧牌角。 | 已实现 |
| [`codex::countVisibleSymbols()`](turn/board_symbols.cpp) | 统计可见资源和物品，供落牌门槛、物品即时分和终局目标计分共用。 | 已实现 |

## 演示入口

| 函数 | 功能 | 实现情况 |
|---|---|---|
| [`main()`](card_demo.cpp) | 以固定种子生成牌组，输出四类牌数量、部分正反面、黄金牌计分参数和目标图案示例。 | 已实现，`card_demo` 的入口 |
| `main()` 内的 `name` | 把角位内容或群系枚举转换成显示名称。 | 已实现 |
| `main()` 内的 `printFront` | 按左上、右上、右下、左下依次输出一张牌的正面四角。 | 已实现 |

牌组生成的详细配额见 [秦逸涛笔记.md](秦逸涛笔记.md)。
