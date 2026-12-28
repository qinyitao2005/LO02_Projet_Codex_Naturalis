# Codex Naturalis · LO02 小组项目

C++17 控制台项目。Windows 可选用 [GUI 只读显示窗口](gui/README.md)，左侧终端输入，右侧同步显示棋盘、双面卡牌和结算。支持单人对 Tybor Kwelein 和 2–4 人本地对打。两种模式都能完成开局、抽牌、合法落牌检查、即时计分、终局目标结算和胜负判定。基础牌组包含 **6 张起始牌、40 张资源牌、40 张黄金牌和 16 张目标牌**。灵魂卡为课程选做项。

**快速索引** · [构建与运行](#构建与运行) · [按键和一局流程](#按键和一局流程) · [计分和结束条件](#计分和结束条件) · [单人 AI](#单人-ai) · [代码结构](#从哪里读代码) · [验收与课程交付](#验收与课程交付)

## 项目文档

- [提交说明](作业说明/Projet-2026.md) 与 [课程要求](作业说明/LO02_Projet_A26_FR_ZH.md) 列出交付格式和评分标准。

- [人人对打试玩](规则指南/人人对打试玩.md) 记录两人从开局到终局结算的操作。
- [游戏 AI · Tybor Kwelein](<Tybor_Kwelein/游戏ai-Tybor Kwelein.md>) 记录单人模式、AI 决策和子程序。
- [对局主控](controller/对局主控.md) 说明 `main()`、统一对局入口、轮转和结算的调用关系。
- [真人回合](turn/player_turn.cpp) 和 [回合执行器](turn/turn_executor.cpp) 分别负责选择动作与执行动作。
- [积分规则](规则指南/积分规则.md) 记录官方原版和项目规则。
- [秦逸涛笔记](秦逸涛笔记.md) 保留当时的开发和验收记录，不作为现行规则说明。
- [GUI 使用与实现](gui/README.md) 包含分屏录制、双面牌布局、落点编号和状态同步说明。
- [UML 图](UML/) 包含 [入口依赖](UML/01_main.svg)、[主控流程](UML/04_controller.svg) 和 [GUI 线程与快照时序](UML/10_gui.svg)。

## 构建与运行

需要 CMake 3.16 或更高版本，以及支持 C++17 的编译器，例如 MSVC、MinGW 或 GCC。项目和测试都无需第三方依赖。Windows 版通过系统控制台接口设置 UTF-8 和清屏。

首次获取项目可以从 GitHub 克隆。已有源码时，直接在包含 `CMakeLists.txt` 的根目录构建。

```sh
git clone https://github.com/qinyitao2005/LO02_Projet_Codex_Naturalis.git
cd LO02_Projet_Codex_Naturalis
```

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
```

构建保留静态库 `group_project_new` 和游戏目标 `codex_game`，默认还构建供 CTest 运行的 `codex_tests`。使用 Ninja 或 MinGW Makefiles 单配置构建时，在项目根目录的 PowerShell 启动游戏：

```powershell
.\build\codex_game.exe
```

使用 Visual Studio 多配置生成器时运行 `.\build\Debug\codex_game.exe`；在 Ubuntu 上用单配置生成器构建时运行 `./build/codex_game`。在 CLion 中打开项目并选择 `codex_game` 运行目标；CLion 配置可能使用自己的构建目录（例如 `cmake-build-debug`），与这里的 `build` 无关。

### Windows 双窗口演示

默认构建只生成纯终端游戏和已启用的测试。要同时打开终端和右侧显示窗口，在上述配置后显式构建 `codex_gui`。游戏输入仍全部在终端完成。

```powershell
cmake --build build --config Debug --target codex_gui
.\build\codex_gui.exe
```

Visual Studio 多配置构建请运行 `.\build\Debug\codex_gui.exe`。已有本地 VS Code 配置时，也可以选择 `Debug codex_gui (CMake)` 后按 F5。详见 [GUI 启动与分屏](gui/README.md#启动和分屏)。

### 自动化测试

运行自动测试（从项目根目录开始）：

```sh
cd build
ctest -C Debug --output-on-failure
```

## 按键和一局流程

### 开局

1. 欢迎页按 Enter。输入 `1` 进入人机模式，或输入 `2` 到 `4` 进入本地人人对打，再依次输入真人姓名。
2. 输入正整数作为本局结算门槛，直接回车使用默认的 20 分。快速试玩时可以选 `1`。
3. 每位真人接手终端后按 Enter，从两张个人目标中输入 `1` 或 `2` 保留一张。程序清屏后，输入 `1` 让起始牌正面朝上，或输入 `2` 让背面朝上。起始牌放在个人棋盘的 `(0, 0)`。
4. 每个座位拿两张资源牌和一张黄金牌，并共用四格公开候选。两张公共目标只供真人计分。看完公共目标后按 Enter 开始第一轮。单人模式中的 Tybor 自动开局，不领秘密目标。

### 真人回合

本项目保留先抽后打、只从公开候选抽牌的变体，不直接从牌堆抽牌。

| 提示 | 操作 |
| --- | --- |
| 抽牌 | 有一到两张手牌且有公开候选时，输入 `y` 抽牌，或输入 `n` 跳过。空手时有牌可抽就选候选槽，三张手牌时直接选牌。 |
| 选候选 | 输入 `1`–`4`。前两槽是资源牌，后两槽是黄金牌。抽空的槽由主控在回合结束后从同类牌堆补上。 |
| 选手牌和朝向 | 输入手牌编号。再输入 `1` 选正面、`2` 选背面、`0` 返回选手牌。黄金牌正面缺资源时，界面逐项列出差额。 |
| 选落点 | 输入棋盘上的编号。`0` 返回选朝向。`A` 表示已有牌，`O` 表示不可选格，`X` 表示角槽被挡。 |
| 预览和确认 | 看完被覆盖的旧牌角及损失后，输入 `y` 落牌，或输入 `n` 重选落点。成功落牌后显示本次得分和累计分。 |

棋盘没有合法落点，或手牌和公开候选都空时，程序结束该玩家的回合。多人模式换座位时，下一位真人按 Enter 后继续。单人模式中，真人行动后 Tybor 自动出牌。 [人人对打试玩](规则指南/人人对打试玩.md) · [单人试玩](<Tybor_Kwelein/游戏ai-Tybor Kwelein.md>)

### 牌面符号

- 四种资源用 `P` 植物、`A` 动物、`F` 真菌、`I` 昆虫表示。
- 三种物品用 `Q` 羽毛、`K` 墨水瓶、`M` 手稿表示。
- 牌面上 `.` 是空角，`#` 是死角。图案目标里的 `.` 表示该坐标没有指定牌。

## 计分和结束条件

每次确认落牌后立即计算落牌分。黄金牌正面的资源门槛按落牌前的个人棋盘检查。下表适用于真人，物品型得分按落牌后的棋盘计算；Tybor 只记黄金牌正面印的固定数字分。

| 落下的牌 | 即时计分 |
| --- | --- |
| 资源牌正面 | 按牌面记 0 或 1 分。 |
| 固定分黄金牌正面 | 读取牌面标注分值。 |
| 物品型黄金牌正面 | 落牌后每个可见的指定物品记 1 分。 |
| 覆盖型黄金牌正面 | 本次每覆盖一个旧牌角记 2 分。 |
| 资源牌或黄金牌背面 | 记 0 分，背面中央资源计入棋盘资源。 |

任一座位的累计落牌分达到或超过预设门槛，或资源与黄金两个抽牌堆都为空时，先走完当前轮，再额外进行一轮，让每位玩家各有一次最后行动机会。牌堆为空不要求公开候选槽也为空。任意一轮无人成功落牌，则直接进入结算。

结算时，每位真人用自己的最终棋盘计算两张公共目标和一张秘密目标；Tybor 不计目标分。可见的资源或物品只能按完整组计分。三牌图案按目标指定的相对坐标和主群系匹配，资源牌和黄金牌的主群系从背面中央数据读取。起始牌可以提供可见资源，但不参与图案匹配。同一目标内有几种重叠摆法时，选能同时成立且不重复用牌的最多组。

| 目标类别 | 完成一组的条件 | 每组得分 |
| --- | --- | --- |
| 同类资源 | 三个指定的资源符号 | 2 |
| 同类物品 | 两个指定的物品符号 | 2 |
| 混合物品 | 羽毛、墨水瓶、手稿各一个 | 3 |
| 三牌图案 | 三张牌满足牌面坐标和主群系要求 | 2 或 3，见牌面 |

程序按座位打印「落牌分 + 目标分 = 总分」。多人模式总分高者获胜，总分相同就比目标分，两项都相同时并列。单人模式中，真人的总分必须严格高于 Tybor；总分相同则 Tybor 获胜。以下是多人模式的同分示例。

```text
Player 1 玩家1：小秦：20 + 8 = 28
Player 2 玩家2：小李：18 + 10 = 28
Winner 获胜者：小李
```

完整的项目积分规则和官方规则链接见 [积分规则](规则指南/积分规则.md)。

## 单人 AI

Tybor 和真人共用公开抽牌槽和落牌合法性检查，但计分规则不同。Tybor 有独立的手牌和棋盘，起始牌背面朝上，每轮在真人之后行动。Tybor 满足资源门槛后放下黄金牌正面时，只记牌上印的固定数字；资源牌、背面和物品或覆盖角倍率都不给 Tybor 加分。

AI 在棋盘副本上试算每张手牌和可用公开候选的正反面及合法落点。黄金牌正面缺资源时只考虑背面。候选方案按 Tybor 的即时分、剩余可见资源总数、剩余合法落点数依次比较。手牌不足三张时，AI 选择最佳公开候选，再比较新牌和原手牌的最佳方案。AI 仅提交动作，由执行器实际抽牌和落牌；界面显示抽牌槽、牌面、坐标、本次得分和累计分。 [Tybor 设计说明](<Tybor_Kwelein/游戏ai-Tybor Kwelein.md>)

## 从哪里读代码

`main.cpp` 中的 `runConsole()` 读取 `GameSetup` 并初始化 `GameState`，为各座位创建代理后调用统一入口 `playGame()`。`HumanAgent` 和 `TyborAgent` 通过 `PlayerAgent` 返回可能带有 `TurnAction` 的 `AgentDecision`，不直接修改对局状态。`executeTurn()` 先验证完整动作，再应用抽牌、落牌和即时计分。对局结束后，`runConsole()` 调用终局计分和结果展示。 [对局主控](controller/对局主控.md) · [回合执行器](turn/turn_executor.cpp) · [终局结算](scoring/final_score.cpp)

| 路径 | 内容 |
| --- | --- |
| [CMakeLists.txt](CMakeLists.txt) | C++17 构建配置。`codex_game` 和启用 `BUILD_TESTING` 时的 `codex_tests` 均链接静态库 `group_project_new`。 |
| [main.cpp](main.cpp)、[initialization/game_start.cpp](initialization/game_start.cpp) | 游戏入口、终端设置、人数姓名和结算门槛。 |
| [game/](game/) | `GameSetup`、`GameState`、`PlayerAgent` 接口与默认代理工厂。 |
| [cards/](cards/) | 牌类、正反面和目标条件，以及四类牌的生成。 |
| [initialization/](initialization/) | 洗牌、发牌、设置个人棋盘和创建 `GameState`。 |
| [controller/game_controller.cpp](controller/game_controller.cpp) | 轮转、候选槽补牌、判断最后一轮。 |
| [turn/](turn/) | 真人输入、棋盘状态、落点检查、动作验证与执行、即时计分。 |
| [gui/](gui/README.md) | 可选的 Windows 只读窗口、状态快照与绘制。 |
| [display/](display/) | 终端中的起始牌、目标牌、资源牌和黄金牌的卡框及符号。 |
| [Tybor_Kwelein/](Tybor_Kwelein/) | Tybor 的候选动作比较和自动回合。 |
| [scoring/objective_score.cpp](scoring/objective_score.cpp)、[scoring/final_score.cpp](scoring/final_score.cpp) | 单张目标牌匹配、终局汇总和胜负判定。 |

## 游戏启动函数

| 函数 | 功能 | 实现情况 |
|---|---|---|
| [`main()`](main.cpp) | 纯终端版直接调用 `runConsole()`，GUI 版调用 `runWindow(runConsole)`。 | 已实现 |
| [`runConsole()`](main.cpp) | 读取开局设置、初始化、创建代理，调用 `playGame()`，再按返回结果决定是否结算。 | 已接好入口流程 |
| [`codex::playGame()`](controller/game_controller.h) | 两种模式共用的入口，负责座位轮转、补公共候选和终局触发。 | 已实现 |
| [`codex::calculateFinalScore()`](scoring/final_score.h) | 结算所有玩家的落牌分和目标分，并标记胜者。 | 已实现 |
| [`codex::calculateObjectiveScore()`](scoring/objective_score.h) | 根据一名玩家的最终棋盘计算一张目标牌的得分。 | 已实现 |
| [`codex::announceWinner()`](scoring/final_score.cpp) | 按座位显示落牌分、目标分和总分，并公布胜者。 | 已实现 |
| [`codex::readGameSetup()`](initialization/game_start.h) | 显示欢迎页，读取人数、姓名和结算门槛，返回 `GameSetup`。输入结束时返回空值。 | 已实现 |
| [`readPlayerCount()`](initialization/game_start.cpp) | 读取 `1–4` 之间的整数，遇到无效输入时提示重试。 | 已实现，启动模块内部使用 |
| [`trimWhitespace()`](initialization/game_start.cpp) | 去掉输入首尾的空白，保留姓名中间的空格。 | 已实现，启动模块内部使用 |
| `ConsoleOutput::ConsoleOutput()` | 在 Windows 控制台启用终端清屏序列和 UTF-8 输入、输出。 | 已实现，游戏入口内部使用 |
| `ConsoleOutput::~ConsoleOutput()` | 刷新输出并恢复原来的 Windows 控制台设置。 | 已实现，游戏入口内部使用 |

真人数由 [`GameSetup::playerNames`](game/game_setup.h) 得出；实际座位数读取 [`GameState::players`](game/game_state.h)，单人模式下包含 Tybor。

## 游戏初始化函数

按输入姓名的顺序交接终端。每位真人按 Enter 后，从两张个人目标牌中保留一张，另一张弃置。程序清屏后，玩家选择起始牌朝向，起始牌落在个人桌面的 `(0,0)`。单人模式下程序自动给 Tybor 发手牌并放置起始牌，不发秘密目标。之后从剩余牌中抽两张公共目标，打印「请大家记录」，等待 Enter。

`GameState::players` 按座位保存姓名、操控类型、可选的个人目标和 `PlayerTurnState`。后者包含手牌、棋盘和即时分。`commonObjectives` 保存两张公共目标，`decks` 保存剩余牌组，`drawCandidates` 保存全员共用的四格候选牌，`finalRoundScore` 保存本局结算门槛。

| 函数 | 功能 | 实现情况 |
|---|---|---|
| [`codex::initializeGame()`](initialization/game_initialization.h) | 洗牌，为每人设置起始牌和目标牌、发两张资源牌和一张黄金牌，并填好公共候选区。 | 已实现 |
| [`codex::refillDrawCandidates()`](initialization/game_initialization.h) | 从同类牌堆补空槽，牌堆为空时保留空槽。 | 已实现 |
| `dealStartingTurn()` | 给真人或电脑设置起始牌和三张初始手牌。 | 已实现，初始化模块内部使用 |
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
| [`codex::display::printPlayedCard()`](display/display_playable_card.cpp) | 显示 Tybor 落下的资源牌或黄金牌当前朝上的一面。 | 已实现 |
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

以下函数定义在 [cards/card.h](cards/card.h)。保留原有 `Card` 继承结构：`Card` 是起始牌、资源牌、黄金牌的抽象基类。正反面分别保留四个命名角位 `front1` 到 `front4`、`back1` 到 `back4`。[`GoldCardRecord`](cards/card_generator.h) 使用 `GoldScoringMode` 保存黄金牌计分方式；`ObjectiveCard` 独立存储分值和以 `std::variant` 表达的 `ObjectiveCondition`。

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

控制器按座位调用 `executeTurn()`。真人代理先显示资源和物品，在临时手牌中预览所选抽牌，再让玩家选牌、朝向和落点。按 `n` 重选落点；按 `y` 提交动作，只有整回合通过验证后执行器才更新正式状态。`TurnAction` 记录可选的公开槽、抽牌后的手牌索引、朝向和坐标。 [真人输入](turn/player_turn.cpp) · [验证与执行](turn/turn_executor.cpp)

| 函数 | 功能 | 实现情况 |
|---|---|---|
| [`HumanAgent::decide()`](turn/player_turn.cpp) | 读取输入并预览覆盖，返回待执行动作或无动作的结果。 | 已实现 |
| [`TyborAgent::decide()`](Tybor_Kwelein/tybor_turn.cpp) | 在棋盘副本中比较着法，返回待执行动作或无动作的结果。 | 已实现 |
| [`codex::executeTurn()`](turn/turn_executor.cpp) | 取得代理决策，检查抽牌和着法；合法时执行、计分并展示结果。 | 已实现 |
| [`codex::PlacedCard::corners()`](turn/turn_state.h) | 读取已放牌当前朝向的原始四角内容。角位是否被盖住由 `PlacedCard::covered` 记录。 | 已实现 |
| [`readChoice()`](turn/player_turn.cpp) | 反复读取数字选项，检查格式与范围，输入结束时返回空值。 | 已实现，回合模块内部使用 |
| [`readYesNo()`](turn/player_turn.cpp) | 读取 `y/n`，接受大写或小写，输入结束时返回空值。 | 已实现，回合模块内部使用 |
| [`showCoveredCorners()`](turn/player_turn.cpp) | 显示受影响的旧牌角，汇总损失的资源和物品。 | 已实现 |
| [`codex::missingGoldResources()`](turn/card_actions.cpp) | 计算黄金牌正面放置所缺的四类资源，真人和 AI 共用。 | 已实现 |
| [`codex::takeDrawCandidate()`](turn/card_actions.cpp) | 检查手牌上限和候选槽，再移动牌并清空槽位。 | 已实现 |
| [`codex::applyCardPlacement()`](turn/card_actions.cpp) | 对已检查过的着法更新棋盘和覆盖角，返回即时分，可用于 AI 试算。 | 已实现 |
| [`codex::placeHandCard()`](turn/card_actions.cpp) | 正式放下选中的手牌，移出手牌并把即时分加到玩家累计分。 | 已实现 |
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

## 牌组验证记录

独立牌组演示程序 `card_demo` 已完成牌组数量、牌面和计分参数的验证任务，现已删除。正式游戏继续使用 `cards/` 中的牌组生成代码。

牌组生成的详细配额见 [秦逸涛笔记.md](秦逸涛笔记.md)。

## 扩展方式

- **增加现有类型的目标。** 用 `ObjectiveCard` 的现有条件和新参数在牌组生成器添加一张牌，发牌、展示和终局流程仍通过相同接口处理。 [目标牌生成器](cards/objective_card_generator.cpp)
- **引入新的目标条件。** 在 `ObjectiveCondition` 增加一种条件，同时为其补上牌面展示和计算分数的分支，最后在牌组生成时使用新条件。 [目标数据](cards/card.h) · [目标牌展示](display/display_objective_cards.cpp) · [目标计分](scoring/objective_score.cpp)
- **新增或更换电脑策略。** 实现 [`PlayerAgent`](game/player_agent.h) 的 `decide()`，从只读状态返回 `AgentDecision`，再到 [`game/agent_factory.cpp`](game/agent_factory.cpp) 的代理工厂中注册该策略的构造方式。不在代理里写入棋盘、手牌或分数，继续使用 `executeTurn()` 的共用验证和执行。 [Tybor 示例](Tybor_Kwelein/tybor_turn.cpp)

## 小组协作记录

鲍宸子在 `refactor-player-agent-tests` 分支提出并实现了玩家策略接口与统一回合执行、终局与 Tybor 单人计分修正，以及配套的测试和文档。Gitee `master` 采纳的是选择性整合版：保留这些改进，同时沿用原有的 `Card` 继承、牌组及目标牌模型，不纳入原重构分支的牌类改写。后续 GUI 扩展已更新相关 UML，并新增 [GUI 时序图](UML/10_gui.svg)。

## 验收与课程交付

GUI 需要单独构建和[手动验收](gui/README.md#关闭与验收)。`codex_tests` 通过 CTest 运行，覆盖牌组、摆放和计分、目标匹配及对局流程。GitHub Actions 配置在 Windows 和 Ubuntu 上构建和运行测试；尚未在 GitHub Actions 上验证。

以下为旧版的历史验收记录，不代表本次重构后的规则或测试结果：

- CMake Debug 正常构建 `codex_game`。
- 实测 2、3、4 人从开局到公布胜者，包括回合交接、重选落点和首位玩家达标后走完本轮。
- 实测单人模式的自动行动、从公共候选抽牌和终局结算，包括真人先达标和 Tybor 先达到默认 10 分两个场景。
- 用独立用例检查了黄金牌门槛、无合法落点、被覆盖符号、重叠目标图案、同分比较和并列获胜。 [开发与验收记录](秦逸涛笔记.md)

课程要求提交源码、20–25 页 PDF 报告和带语音的演示视频。源码不含可执行文件和目标文件，视频最多 10 分钟、99 MB。报告需说明功能覆盖、架构与扩展、UML、实际进度，以及各组员的贡献比例和估计工时。交付截止为 12 月 28 日 23:59（AoE）。 [课程交付要求](作业说明/LO02_Projet_A26_FR_ZH.md#5-livrable-attendu)

## Windows 视频录制版

课程演示需要重录时，在 VS Code 选择 **Recording codex_gui (CMake)**，按 F5 自动构建并启动。OBS 只采集控制台和 Field Journal，独立的 Recording Controller 可以移开或最小化。关闭控制器或展示窗口会退出录制版。正式版和默认构建不包含录制工具。

也可在项目根目录运行（使用 PATH 中的 CMake 和 MinGW）：

```powershell
cmake -S . -B build-recording -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build-recording --target codex_recording -j 4
.\build-recording\codex_recording.exe
```

- 每次 Enter 记一步，包括空行和无效输入。Undo / Redo 按步回放，AI 随真人输入恢复。撤销后提交新输入会丢弃后续分支。结算后仍可撤销。
- Save 覆盖当前工作目录的单个手动存档 `codex-recording.sav`，保存种子、全部输入和当前位置。重启后在相同目录点击 Load，可继续重做。请使用同一版本和工具链，避免洗牌实现差异。未提交的输入不保存。
- New Game 重新洗牌并清空当前历史，保留手动存档。录制版控制台支持逐字输入和退格，建议用 Enter 逐行提交。
- VS Code 录制项复用原 GUI 的 CLion CMake、Ninja 和 MinGW 配置，输出到 `cmake-build-vscode-debug/codex_recording.exe`。宿主机和虚拟机请使用不同的构建目录，避免 CMake 缓存中的绝对路径冲突。
