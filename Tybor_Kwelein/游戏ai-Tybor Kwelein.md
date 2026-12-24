# 游戏 AI · Tybor Kwelein

## 单人模式怎么开始

运行 `codex_game`，或在 Windows 上运行带[只读显示窗口](../gui/README.md)的 `codex_gui`。两种版本都在终端操作，Tybor 自动行动，窗口不展示它的手牌。人数输入 `1`，再输入姓名和本局结算门槛（直接回车为 20 分）。真人选择秘密目标和起始牌朝向。Tybor 自动坐到第二个座位，不领秘密目标，起始牌背面朝上放在自己的棋盘 `(0, 0)`。双方各拿两张资源牌和一张黄金牌，共用四个公开抽牌槽。两张公共目标只供真人计分。

每轮真人先走，Tybor 随后自动行动。有人达到门槛或两个抽牌堆都为空时，先走完当前轮，再进行一轮最后行动；整轮双方都没能落牌则直接结算。Tybor 不计目标分。真人用落牌分加上两张公共目标和一张秘密目标的得分，严格超过 Tybor 才获胜；同分由 Tybor 获胜。

## Tybor 怎么选牌

1. 找出棋盘上的合法落点。对每张牌试算正面和背面。黄金牌正面缺资源时，只试背面。
2. 每种摆法在自己的棋盘副本上计算。先比本次落牌即时分，再比落牌后可见的四类资源总量，最后比剩余合法落点数量。三项相同就保留先试到的方案。Tybor 的即时分只取黄金牌正面印的固定数字，资源牌、背面以及按物品或覆盖角计算的倍率均不计分。
3. 手牌不足三张时，用同样的顺序评价公开候选，抽取评价最高的一张。新牌的最佳摆法优于现有手牌时，就打出新牌。三项评价都相同时，优先使用原手牌。
4. `TyborAgent` 返回 `AgentDecision`：能出牌时提供 `TurnAction`，不能出牌时只报告结果。代理不直接修改棋盘、手牌或累计分。`executeTurn()` 验证动作后才正式抽牌、落牌、计分，并显示抽牌槽、牌面、坐标和本次得分。

## 子程序放在哪里

| 文件 | 职责 |
|---|---|
| [Tybor_Kwelein/tybor_turn.cpp](tybor_turn.cpp) | 枚举摆法、比较方案，返回 Tybor 的动作 |
| [game/player_agent.h](../game/player_agent.h) 和 [game/agent_factory.cpp](../game/agent_factory.cpp) | 定义决策接口，为电脑座位创建 Tybor 代理 |
| [turn/turn_executor.cpp](../turn/turn_executor.cpp) | 验证与执行动作，并显示回合结果 |
| [turn/card_actions.cpp](../turn/card_actions.cpp) | 真人和电脑共用黄金牌门槛、抽牌、更新牌角和即时计分 |
| [initialization/game_initialization.cpp](../initialization/game_initialization.cpp) | 给双方发起始牌和手牌，只给真人发秘密目标 |
| [controller/game_controller.cpp](../controller/game_controller.cpp) | 按座位轮转、补公共候选，在轮末决定是否结算 |
| [scoring/final_score.cpp](../scoring/final_score.cpp) | 汇总落牌分和真人目标分，按单人规则公布胜者 |

想快速检查从开局到结算的流程，可以把结算门槛设为 `1`。Tybor 行动时无需输入，看到下一次真人出牌提示后再继续。
