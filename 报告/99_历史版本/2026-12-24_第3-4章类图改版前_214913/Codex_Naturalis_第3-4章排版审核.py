# -*- coding: utf-8 -*-
# Python 3 + reportlab，Windows 微软雅黑。与相邻的 02_报告素材 目录配套使用。
from pathlib import Path
from reportlab.pdfgen.canvas import Canvas
from reportlab.pdfbase import pdfmetrics as fm
from reportlab.pdfbase.ttfonts import TTFont
from reportlab.lib.colors import HexColor
from reportlab.lib.utils import ImageReader
for f,s in [('R',''),('B','bd')]: fm.registerFont(TTFont(f,'C:/Windows/Fonts/msyh'+s+'.ttc'))
path=Path(__file__).resolve()
c=Canvas(str(path.with_suffix('.pdf')),pagesize=(595.28,841.89))
c.setTitle('Codex Naturalis  |  第三、四章')
ink='#203435';green='#12594E';gray='#486264';gold='#92601E';light='#EAF3EF';white='#FFFFFF'
L=48;W=499
def box(x,y,w,h,col):
 c.setFillColor(HexColor(col));c.rect(x,842-y-h,w,h,fill=1,stroke=0)
def t(x,y,s,z=10.6,f='R',col=ink):
 c.setFont(f,z);c.setFillColor(HexColor(col));c.drawString(x,842-y,s)
def head(n,title):
 global y
 t(L,37,'CODEX NATURALIS',10,'B',green);t(411,37,'算法与编程    /    课程项目报告',9,'R',gray)
 box(L,47,W,1,green);box(L,47,36,2,'#C58D3A')
 t(L,82,title,20,'B',green);y=97
 box(L,794,W,.6,'#A9BFBA');t(L,812,'第三章    软件架构与设计' if n<=12 else '第四章    可扩展性论证',9,'R',gray)
 t(520,813,f'{n:02}',11,'B',green)
def end():
 print(y);c.showPage()
def h(s):
 global y
 t(L,y+16,s,13,'B',green);y+=26
def cap(s):
 global y
 t(L,y+12,s,9,'R',gray);y+=24
def table(widths,rows,dy=26):
 global y
 for j,row in enumerate(rows):
  box(L,y,W,dy,green if not j else light if j%2 else '#F6F8F7')
  x=L
  for w,s in zip(widths,row.split('|')):
   f='B' if not j or x==L else 'R'
   z=min(9.8,(w-12)/fm.stringWidth(s,f,1))
   if z<8.7:print('small',s,z)
   t(x+7,y+dy/2+3.4,s,z,f,white if not j else ink);x+=w
  y+=dy
 y+=10
def pic(i,x,top,w,r=(0,0,1,1)):
 a,b,d,e=r
 im=ImageReader(str(next((path.parent.parent/'02_报告素材').glob('图'+str(i)+'*.png'))))
 iw,ih=im.getSize();ww=w/(d-a);hh=ww*ih/iw
 c.saveState();q=c.beginPath();q.rect(x,842-top-hh*(e-b),w,hh*(e-b));c.clipPath(q,stroke=0)
 c.drawImage(im,x-a*ww,842-top-(1-b)*hh,ww,hh);c.restoreState()
 return hh*(e-b)
import re
from math import atan2,cos,sin
def p(s):
 global y
 line=''
 for a in re.findall(r'[A-Za-z0-9_:./()<>]+|.',s):
  if fm.stringWidth(line+a,'R',10.6)>W-6 and a not in '，。；、）”：':
   t(L,y+12,line);y+=18;line=''
  line+=a
 t(L,y+12,line);y+=26
def mid(x,v,s,w=145,z=10,f='B',color=green):
 z=min(z,w/fm.stringWidth(s,f,1))
 if z<8:print('tiny',s,z)
 t(x-fm.stringWidth(s,f,z)/2,v,s,z,f,color)
def edge(x,v,u,b,kind='arrow'):
 c.setLineWidth(1);c.setStrokeColor(HexColor(gray));c.line(x,842-v,u,842-b)
 if kind=='line':return
 a=atan2(b-v,u-x)
 q=c.beginPath();q.moveTo(u,842-b)
 for d in [-.45,.45]:q.lineTo(u-9*cos(a+d),842-b+9*sin(a+d))
 q.close();c.setFillColor(HexColor(white if kind=='base' else gray));c.drawPath(q,fill=1)
def tree(title,detail,children,rel='arrow'):
 global y
 x=297;w=W/len(children)
 box(x-123,y,246,44,green);mid(x,y+17,title,236,11,'B',white);mid(x,y+34,detail,233,9,'R',white)
 edge(L+w/2,y+61,L+W-w/2,y+61,'line')
 if rel=='base':edge(x,y+61,x,y+44,'base')
 else:edge(x,y+44,x,y+61,'line')
 for j,(a,b) in enumerate(children):
  u=L+w*(j+.5)
  edge(u,y+61,u,y+80,'line' if rel=='base' else 'arrow')
  box(u-w/2+2,y+80,w-4,46,light);mid(u,y+98,a,w-12);mid(u,y+116,b,w-12,9,'R',ink)
 y+=131
def seq(names,items):
 global y
 w=W/len(names);xs=[L+w*(i+.5) for i in range(len(names))]
 for x,s in zip(xs,names):
  box(x-w/2+2,y,w-4,25,green);mid(x,y+16,s,w-12,9.8,'B',white)
  box(x-.4,y+25,.8,len(items)*29+8,'#98B8AD')
 y+=25
 for i,j,s in items:
  a,b=xs[i],xs[j]
  if abs(i-j)>1:box((a+b)/2-71,y+3,142,15,white)
  mid((a+b)/2,y+15,s,abs(a-b)-6,9,'R',ink)
  edge(a,y+21,b,y+21)
  y+=29
 y+=12
def code(*ls):
 global y
 box(L,y,W,17*len(ls)+13,light);box(L,y,2,17*len(ls)+13,gold)
 for i,s in enumerate(ls):t(L+12,y+17+17*i,s,9.5,'R',green)
 y+=17*len(ls)+21
def note(s):
 global y
 assert y<772,y; y=766;box(L,y,W,.5,'#B8CECA');t(L,y+15,s,8.7,'R',gray);y+=20
head(6,'第三章　软件架构与设计')
h('3.1　分层与模块职责')
p('项目将一局游戏分成三个层次。入口创建牌组与对局，主控安排座位和轮次，回合执行器决定一次操作能否改变棋盘。终端和辅助窗口分别承担输入与展示，二者共用同一份对局结果。')
tree('runConsole()','生成牌组、读取配置并串联对局阶段',[('initializeGame','发牌并建立 GameState'),('playGame','调度各座位的回合'),('calculateFinalScore','正常结束后计算总分')])
cap('图 3-1　控制台流程的三个主要调用。由左至右表示执行阶段，箭头表示调用关系。')
h('两条启动路径如何汇合')
p('默认目标 codex_game 由 main() 直接调用 runConsole()。Windows 下显式构建的 codex_gui 定义了 CODEX_GUI，入口将同一个函数交给 runWindow(runConsole)。窗口主线程处理消息，控制台线程继续读取输入并驱动整局游戏。')
cap('表 3-1　以一次出牌为线索划分模块职责')
table([111,190,198],['模块|接收与产出|职责边界','初始化|读取配置、洗牌并建立玩家状态|确定座位和初始资源，不调度回合','对局主控|座位顺序、执行结果与终局条件|处理交接、补槽和最后行动轮','策略与执行器|只读局面、候选动作和校验结果|策略选动作，执行器提交合法动作','规则与计分|落点、覆盖角和可见符号|计算落牌分与终局目标分','显示模块|卡牌面板、提示与对局快照|解释规则结果，不提交落牌'],29)
h('结束路径决定能否进入结算')
p('主控返回 ReadyForFinalScore 后，入口只计算一次终局成绩。终端据此宣布胜者，窗口也从这份结果生成成绩页。若初始化或回合输入提前结束，入口退出而不对半局棋盘结算。这个分支使输入中断与正常终局具有不同含义。')
note('实现依据　main.cpp、CMakeLists.txt、controller/game_controller.cpp、UML/01_main.svg')
end()
head(7,'对局状态与数据所有权')
h('3.2　核心状态模型')
p('一个座位每轮都要取回上轮留下的手牌、棋盘和累计分。程序将这些跨回合数据放在玩家对象内，由对局统一持有；公开候选和牌堆则由所有座位共享。')
tree('GameState','模式、结算门槛与共享状态',[('players','多个 InitializedPlayer'),('decks / drawCandidates','四副牌与四个公开槽'),('commonObjectives','两张公共目标')])
cap('图 3-2　GameState 的主要成员。箭头代表按值持有，玩家集合按座位顺序排列。')
h('从玩家定位到一个旧牌角')
p('每个 InitializedPlayer 保存姓名、控制方式、可选秘密目标和一个 PlayerTurnState。后者含有手牌、棋盘和落牌分。秘密目标使用可选值，因而可以直接表达 Tybor 没有秘密目标的状态。')
code('using Board = std::vector<PlacedCard>;','struct PlayerTurnState {','    Hand hand;     Board board;     int score = 0;','};')
p('PlacedCard 将牌本身与本局的位置、朝向和四个覆盖标记放在一起。CoveredCorner 用棋盘中的牌索引和角名定位旧角。棋盘在落牌时追加元素，原有索引仍有效。若将来允许移除旧牌，便要重新考虑索引的有效期。')
cap('表 3-2　同一局面在执行、试算和显示阶段的数据范围')
table([116,177,206],['对象|保留的数据|修改的后果','正式 GameState|所有座位、牌堆、候选及目标|合法动作影响后续回合','Tybor 的 trialBoard|本次试放所需的棋盘副本|舍弃副本即可放弃候选','窗口 Snapshot|显示所需的棋盘、符号及阶段信息|预览变化不写回真实手牌'],30)
p('三种表示都可包含棋盘，但用途不同。值复制让候选动作之间互不影响，代价是棋盘增长后，每次试放和窗口更新都要复制更多数据。')
note('实现依据　game/game_state.h、turn/turn_state.h、Tybor_Kwelein/tybor_turn.cpp、gui/game_snapshot.h')
end()
head(8,'从策略决策到正式落牌')
h('3.3　策略接口与统一回合执行器')
p('工厂 makeDefaultAgents() 按座位创建策略对象，使用独占智能指针管理其生命周期。主控通过 PlayerAgent 引用调用策略，真人输入和计算机搜索最终交付同一种 AgentDecision。')
tree('PlayerAgent','decide(const GameState&, std::size_t)',[('HumanAgent','读取终端输入，允许取消预览'),('TyborAgent','枚举候选，在棋盘副本上试放')],'base')
cap('图 3-3　两种策略实现同一抽象接口。空心三角指向基类，决策函数只读对局状态。')
h('抽到的牌能否在本回合直接打出')
p('设原手牌有两张，策略选择第 3 个公开槽，并立即打出新牌。动作中的 drawSlot 和 handIndex 均为 2，前者索引公开区，后者索引抽牌后的手牌。执行器先按三张手牌检查索引，直接从候选槽读取待检牌，此时正式手牌仍只有两张。')
seq(['主控','executeTurn','PlayerAgent','回合状态'],[(0,1,'传入座位与策略'),(1,2,'decide'),(2,1,'返回候选动作'),(1,3,'校验通过后抽牌、落牌与记分'),(1,0,'返回 Played')])
cap('图 3-4　一次成功出牌的时序。若没有合法落点或无牌可用，执行器会在调用策略之前返回。')
h('非法动作在何处被拒绝')
p('执行器依次检查槽位、手牌容量、索引、朝向与黄金牌门槛，再核对坐标是否属于合法落点。任一检查失败就返回 InvalidAction，主控跳过该次补槽。只有全部通过，才从公开槽移牌、标记覆盖角、移除已打出的手牌并累计得分。')
note('实现依据　game/player_agent.h、game/agent_factory.cpp、turn/turn_executor.cpp、turn/card_actions.cpp')
end()
head(9,'卡牌的共性与计分差异')
h('3.4　卡牌与黄金牌计分模型')
p('棋盘需要统一读取每张牌的正反面和牌种，手牌却只允许容纳资源牌与黄金牌。程序分别用继承描述共享接口，用变体限制一个容器中允许出现的具体类型。')
tree('Card','抽象基类，getType() 为纯虚函数',[('StartingCard','棋盘起点'),('ResourceCard','正面资源与分值'),('GoldCard','资源门槛与正面分值')],'base')
cap('图 3-5　可落在棋盘上的三类牌。目标牌 ObjectiveCard 独立保存条件与分值，不属于该继承树。')
p('黄金牌进入手牌时，使用 GoldCardRecord 将 GoldCard 与计分模式组合起来。资源牌则直接存入变体。这样可以保留卡牌的具体数据，又不必为每种倍率建立一个黄金牌子类。')
code('using PlayableCard = std::variant<ResourceCard, GoldCardRecord>;','using BoardCard = std::variant<StartingCard, ResourceCard, GoldCardRecord>;')
cap('表 3-3　标准计分下，黄金牌正面由 GoldScoringMode 决定取值方式')
table([122,179,198],['模式|所需数据|取值时点','Fixed|牌面固定分 getFrontPoints()|读取本次打出的黄金牌','PerItem|scoringItem 与 pointsPerUnit|统计落牌后仍可见的指定物品','PerCoveredCorner|覆盖角列表与 pointsPerUnit|仅计算本次遮住的旧角'],30)
h('计分时点决定参数的含义')
p('落牌前，missingGoldResources() 用当前符号核对正面要求。通过后，applyCardPlacement() 追加新牌并标记旧角，随后才调用 recordPlacementScore()。因此新牌上的墨水瓶可以立即贡献物品分，旧牌被遮住的墨水瓶则不再计入。')
p('计分记录中的倍率和物品都是可选字段。缺少倍率时实现取零，物品型缺少指定物品也不会加分。这允许固定分记录省略无关参数，却要求生成器和测试共同检查动态计分记录是否完整。')
note('实现依据　cards/card.h、cards/card_generator.h、turn/record_placement_score.cpp、UML/02_cards.svg')
end()
head(10,'目标条件的表示与分派')
h('3.5　目标条件、计分与展示分派')
p('每张目标牌都要回答两个问题：怎样算完成一组，以及每组值多少分。ObjectiveCard 分开保存条件和分值。相同的计数组合可以赋予不同奖励，计分器只需先求完整组数，再乘以每组分数。')
code('using ObjectiveCondition = std::variant<ThreeSameResources, TwoSameItems,','                                        OneOfEachItem, ThreeCardPattern>;')
tree('ObjectiveCondition','每张目标只持有四种条件中的一种',[('终局计分','std::visit 计算组数'),('终端展示','std::visit 生成牌面说明'),('窗口绘制','std::get_if 识别条件')])
cap('图 3-6　同一条件的三条使用路径。窗口自行选择符号或图案，终局得分统一来自计分模块。')
cap('表 3-4　各条件携带的数据和求组数的方法')
table([132,136,231],['条件类型|条件中保存的内容|求组数的方法','ThreeSameResources|一种资源群系|相应可见资源数整除 3','TwoSameItems|一种物品|相应可见物品数整除 2','OneOfEachItem|无额外参数|取羽毛、墨水瓶和手稿数量的最小值','ThreeCardPattern|三组偏移量和群系|枚举匹配，取互不共用牌的最多组数'],29)
h('为何图案匹配不能只看资源总量')
p('两块棋盘可能拥有相同的可见资源，却只有一块满足指定的斜线图案。程序先排除起始牌，按坐标保存其余牌的群系。以一个候选起点平移整组偏移量后，三个坐标的群系必须全部相符，才能形成一组候选。')
p('对于相互重叠的候选，计分器比较选入与舍弃一个组合后可获得的组数。一个组合若最多只与另一个冲突，选入它不会降低最优组数，可省去另一分支。图案越密集，需比较的冲突组合可能越多。')
p('新增条件时还要检查显示端的默认处理。即使计分器已算出正确分数，窗口也可能把未知条件画成三种物品，导致玩家依据错误图标制定计划。')
note('实现依据　scoring/objective_score.cpp、display/display_objective_cards.cpp、gui/renderer.cpp')
end()
head(11,'只读窗口如何同步对局')
h('3.6　辅助可视化与状态同步')
p('当终端等待玩家输入时，窗口仍须响应拖动、重绘和关闭操作。runWindow() 在主线程运行窗口消息循环，另起控制台线程执行对局。两个线程通过值快照传递画面所需的数据，绘制函数不直接访问正在变化的 GameState。')
seq(['Observer','发布回调','窗口线程','绘制模块'],[(0,1,'发布 Snapshot'),(1,2,'SendMessageW'),(2,3,'绘制 visible'),(3,2,'返回缓冲画面'),(2,1,'返回更新状态'),(1,0,'继续终端流程')])
cap('图 3-7　正常更新时的同步调用。发布回调在发送消息前释放锁，窗口线程接收后再取走快照。')
h('待显示数据与当前画面')
p('发布回调持锁将快照复制到 pending，释放互斥锁后发送更新消息。窗口线程取得同一把锁，将待显示数据移入 visible，清空 pending，再触发重绘。若发送方持锁等待接收方处理消息，而接收方也需要这把锁，两个线程便可能互相等待。')
p('窗口收到 WM_PAINT 时先在位图缓冲区绘制完整画面，再拷贝到屏幕。同步消息保证控制台可以等待窗口处理交接状态，但也意味着窗口处理过慢时，控制台的下一步会延迟。')
cap('表 3-5　对局阶段决定快照中的私人信息与展示方式')
table([99,166,234],['阶段|窗口内容|数据边界','Draw|当前真人的手牌与目标|只提供当前座位的私人数据','Pass|接手者姓名与公共目标|发送交接画面后才提示按回车','Automatic|计算机行动状态|不复制 Tybor 的手牌与秘密目标','Results|各座位成绩与胜者|复用入口已计算的结算结果'],26)
note('实现依据　gui/game_snapshot.h、gui/window.cpp、gui/renderer.cpp、UML/10_gui.svg')
end()
head(12,'预览、交接与设计取舍')
h('3.6　辅助可视化与状态同步（续）')
p('真人选择落点时，终端和窗口共用本次选择的合法位置列表。编号 5 对应索引 4。选择后，观察者将预览索引和临时手牌写入快照。取消时重新发布选点画面，正式棋盘从未写入这张牌，因此无需反向撤销计分。')
for i,x in [(10,L),(11,L+253)]:a=pic(i,x,y,246,(.506,.232,.84,.69))
y+=a+3
cap('图 3-8　同一回合的第 5 个落点。左图预览黄金牌，右图取消后真菌角重新可见，两图真菌数均为 2。')
p('执行器与真人策略各自扫描合法落点。窗口沿用策略的编号，执行器独立校验坐标。')
a=pic(9,L,y,200,(.548,.268,.956,.685))
pic(9,L+208,y+22,291,(0,.853,.496,.979))
y+=a+3
cap('图 3-9　交给 elise 时，窗口只展示公共目标和交接提示。终端仍有历史输出，交接页无法清除其记录。')
h('3.7　设计取舍小结')
cap('表 3-6　四种设计机制的适用范围与维护成本')
table([94,199,206],['机制|解决的问题|主要代价','策略多态|不同决策方式复用统一执行器|策略仍需遵守动作和索引约定','值语义|试算或预览不污染正式状态|棋盘增长带来更多复制成本','枚举|明确限定黄金牌计分方式|新增模式需核对多处分支','变体|限制每种容器可持有的牌种|新类型需逐一检查计分和展示'],24)
note('实机记录　evelyn 单人第 3 轮的确认与取消画面，以及 nathan 向 elise 交接的多人第 1 轮画面。')
end()
head(13,'第四章　可扩展性论证')
h('4.1　新增 AI 与难度等级')
p('当前单人模式由 TyborAgent 比较即时分、可见资源总量和剩余合法落点数。若增加入门难度，可以保留相同的计分与落位规则，只改变从合法动作中挑选方案的方式。以下入门策略属于设计方案，当前版本没有难度菜单。')
tree('PlayerAgent','统一返回 AgentDecision',[('HumanAgent','现有：读取终端'),('TyborAgent','现有：比较候选收益'),('SimpleAgent','拟新增：首个可行动作')],'base')
cap('图 4-1　拟新增的入门策略与现有策略并列。执行器继续通过 PlayerAgent 接收决策。')
h('让难度改变选择，而不改变判定')
p('入门策略可依次检查原手牌、正反面和合法位置，选取首个满足条件的动作。若手牌为空，再按公开槽顺序抽取首张可用牌。黄金牌正面条件不足时继续尝试背面。固定顺序便于复现决策，但可能错过更高分的位置。')
cap('表 4-1　从难度输入到执行动作的拟议改动')
table([118,190,191],['位置|需要增加的内容|保持不变的部分','game_setup.h|增加难度字段，默认沿用 Tybor|模式、姓名与结算门槛','game_start.cpp|仅在单人模式读取难度|多人模式的输入顺序','agent_factory.cpp|由入口传入难度并选择计算机策略|真人策略与座位顺序','新增策略与构建|实现 decide 并加入构建目标|沿用合法落点和资源检查函数','turn_executor.cpp|相同玩法下无需增加难度分支|抽牌、落牌、计分与拒绝逻辑'],28)
h('怎样证明扩展没有改变游戏规则')
p('构造一个固定局面，使首个合法动作得到 0 分，稍后的一张固定分黄金牌能得 3 分。两种策略读取同一初始局面，各在独立副本上执行。预期入门策略选前者，现有策略选后者。另以越界索引和非法坐标验证两者仍受同一执行器约束。')
p('若难度改变得分方式，试算与提交都要同步调整 TyborSolo 分支。')
note('设计参照　game/agent_factory.cpp、game/player_agent.h、Tybor_Kwelein/tybor_turn.cpp、tests/game_tests.cpp')
end()
head(14,'新增目标牌的两种成本')
h('4.2　新增目标牌类型')
p('增加一张目标牌，首先要判断现有条件能否表达它。改变坐标和群系只会产生新的匹配数据；改变成组规则则会影响条件类型、计分函数及两种显示方式。下面用两种设计比较实际修改范围。')
h('方案一　沿用三牌图案')
p('例如新增一张沿另一条对角线排列的目标，依次要求植物、动物、植物。用非负偏移量表示三个位置，可继续使用当前按坐标绘制的窗口和按相对位置匹配的计分器。')
box(L,y,W,124,light)
for k,v in enumerate(['植物','动物','植物']):
 x=L+25+k*47;b=y+79-32*k
 box(x,b,56,32,green if k!=1 else '#37668A');mid(x+28,b+20,v,45,10,'B',white)
for k,s in enumerate(['植物   (0, 2)','动物   (1, 1)','植物   (2, 0)']):
 t(267,y+33+k*28,s,10,'B',green)
t(377,y+46,'坐标原点位于左上方',10,'R',gray);t(377,y+72,'向右为 x 正向，向下为 y 正向',9,'R',gray)
y+=128
cap('图 4-2　拟新增的三牌图案。偏移量从左下向右上排列，卡牌的群系随坐标一起保存。')
p('在 generateObjectiveCards() 中增加一条记录即可生成该牌。若保留原有 16 张，新增后总数变为 17，须更新牌数断言并核对发牌分布。若只替换一张，则总数不变，仍要检查替换后的图案与其他记录是否重复。')
h('方案二　两类资源配对成组')
p('假设每组需要 1 个植物和 1 个动物，可新增保存两个不同群系的条件类型。组数取两类可见数量的较小值。例如植物有 5 个、动物有 2 个，则完成 2 组。原有同类资源条件无法表示这一约束。')
cap('表 4-2　两种扩展的修改范围与验证重点')
table([94,187,218],['检查项|新增三牌图案|新增资源配对条件','类型与生成|复用 ThreeCardPattern|扩充 ObjectiveCondition 和生成器','计分|复用现有坐标匹配|新增分支，检查一类数量为零的情形','终端与窗口|确认方向与相对位置|分别显示两种符号，避免落入默认图标','验证|平移应匹配，方向错误不匹配|交换资源顺序不应改变组数'],27)
note('设计参照　cards/objective_card_generator.cpp、scoring/objective_score.cpp、tests/card_tests.cpp')
end()
head(15,'计分扩展与额外动作')
h('4.3　新增黄金牌计分方式')
p('假设新增一种黄金牌，按落牌后可见的指定资源数量得分，每个资源值 1 分。它和物品倍率共享计数过程，却需要明确指定资源群系，以免把资源误画成物品或覆盖角。以下方案尚未实现。')
tree('PerResource（拟新增）','规则参数：目标群系与每单位分值',[('生成器','构造合法的资源倍率记录'),('落牌计分','统计落牌后的可见资源'),('终端与窗口','标明群系和每单位分值')])
cap('图 4-3　新增模式需要同步处理数据、规则和展示。三条箭头表示修改涉及的模块。')
p('可在 GoldScoringMode 中增加枚举值，并给 GoldCardRecord 增加可选群系字段。生成器负责填入群系和倍率。标准计分在 recordPlacementScore() 中读取覆盖后的符号数量，复用已有的计数函数。窗口当前把缺少物品参数的动态模式显示为覆盖角，因此要显式区分新模式。')
p('验证时可令原棋盘有 3 个植物，新牌遮住 1 个并提供 1 个，预期仍计 3 分。背面应为 0 分。若维持单人规则，Tybor 只读取固定分，新增倍率不生效。若允许它使用倍率，则需同时核对试放和提交所选的计分方式。')
h('4.4　灵魂卡扩展方案')
p('灵魂卡为课程选做项，当前牌组未实现。其修改范围取决于效果是否改变一次回合允许执行的动作数量。下表给出两种假设效果及验证方法。')
cap('表 4-3　灵魂卡效果的设计假设与实现边界')
table([100,207,192],['假设效果|拟增加的数据与接入位置|复用和验证','降低资源要求|玩家持有效果记录，统一修正门槛|预览、试算与提交的缺口应一致','本次额外得分|提交成功时计入奖励并消耗效果|取消和拒绝动作均不消耗次数','允许再出一张|主控记录剩余动作与补牌时点|验证第二次无牌、终局触发和交接'],29)
p('额外动作可以复用单次落位校验，但必须先规定何时补槽、是否允许再次抽牌，以及何时检查终局。若主控仍在首次成功后立即换人，单独增加一种牌就无法表达完整效果。')
note('设计参照　cards/card_generator.h、turn/card_actions.cpp、turn/record_placement_score.cpp、gui/renderer.cpp')
end()
head(16,'辅助窗口的实际接入与边界')
h('4.5　实际扩展案例与边界')
p('Windows 辅助窗口已经接入现有控制台流程。它复用了规则算法，同时要求初始化、主控、真人策略和结算入口在恰当时刻发布状态。由此可以区分新增显示模块的成本与原有流程需要承担的改动。')
cap('表 4-4　现有辅助窗口的接入位置')
table([133,191,175],['文件或位置|增加的职责|沿用的实现','CMakeLists.txt、入口|增加 Windows 目标与线程入口|runConsole 主流程','game_snapshot.h|定义阶段、快照与观察者|棋盘数据与可见符号计算','window.cpp|消息循环、快照交接、窗口关闭|原有终端输入','renderer.cpp|绘制牌面、落点与成绩|已有合法位置与结算结果','初始化、主控、真人策略|发布开局、交接、选择和预览状态|原有发牌、轮转与提交顺序'],28)
h('关闭显示与关闭输入的区别')
for i,x in [('12.1',L),('12.2',L+253)]:a=pic(i,x,y,246)
y+=a+3
cap('图 4-4　左为关闭前，右为关闭后。两图均停在第 4 轮抽牌提示，未记录此后是否成功出牌。')
p('窗口处理 WM_CLOSE 时先隐藏并清空画面。控制台下一次发布若收到失败返回值，就解除观察者，仍可执行终端逻辑。若终端输入关闭，主控则返回 InputClosed，不进入正常结算。前者移除显示渠道，后者中断对局所需的输入。')
h('存档与回放还缺少什么')
p('快照不含完整牌堆和其他玩家的私人信息，无法直接恢复对局。回合边界存档还应保存牌堆顺序、各座位状态、公开槽、当前座位、轮次和最后行动标记。回放可从确定的初始局面重放已接受的动作，并逐轮比对棋盘与得分。若要重现取消预览，还须另存输入事件。')
note('实现依据　main.cpp、gui/window.cpp、controller/game_controller.cpp。图中为 evelyn 单人局的同一输入阶段。')
end()
c.save()
