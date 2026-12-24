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
def cls(x,v,w,n,fields,ops=(),color=green):
 height=24+sum(8+14*len(rows) for rows in (fields,ops) if rows)
 box(x,v,w,height,'#91B3AA');box(x+.7,v+.7,w-1.4,height-1.4,'#F3F8F6')
 box(x,v,w,24,color);mid(x+w/2,v+16,n,w-6,10,'B',white)
 v+=24
 for rows in (fields,ops):
  if not rows:continue
  box(x,v,w,.6,'#91B3AA')
  for i,s in enumerate(rows):
   z=min(9.3,(w-10)/fm.stringWidth(s,'R',1))
   if z<8:print('small UML',s,z)
   t(x+5,v+14+i*14,s,z)
  v+=8+14*len(rows)
 return v
def family(v,base,kids):
 u=cls(135,v,325,*base)
 w=510/len(kids);top=u+37
 edge(297,u+19,297,u,'base')
 edge(42+w/2,u+19,552-w/2,u+19,'line')
 bottoms=[]
 for i,k in enumerate(kids):
  x=42+i*w
  edge(x+w/2,u+19,x+w/2,top,'line')
  bottoms.append(cls(x+6,top,w-12,*k))
 return max(bottoms)+5
def own(x,v,u,b,num='1'):
 # Filled diamond on the owner's end.
 edge(x,v,u,b,'line')
 a=atan2(b-v,u-x);q=c.beginPath();q.moveTo(x,842-v)
 for k,m in [(6,3.4),(12,0),(6,-3.4)]:
  q.lineTo(x+k*cos(a)-m*sin(a),842-v-k*sin(a)-m*cos(a))
 q.close();c.setFillColor(HexColor(green));c.drawPath(q,fill=1,stroke=0)
 if num:t(u-7-len(num)*4 if v==b else u+5,b-5,num,8.5,'B',green)
def pair(left,right,num='1'):
 global y
 a=cls(L,y,220,*left);b=cls(327,y,220,*right)
 own(268,y+34,327,y+34,num);y=max(a,b)+6
def note(s):
 global y
 assert y<765,y;print('bottom',round(y));y=766;box(L,y,W,.5,'#B8CECA');t(L,y+15,s,8.7,'R',gray);y+=20
head(6,'第三章　软件架构与设计')
h('3.1　分层设计与课堂知识的应用')
p('同一张黄金牌在程序中有三种用途。发牌时，程序从牌堆移出一个具体对象；落位时，棋盘统一读取牌角；计分时，规则还需要黄金牌特有的门槛和倍率。项目分别用函数模板、抽象基类和对象组合处理这三类需求。')
tree('runConsole()','创建牌组与策略，管理一局游戏的生命周期',[('initializeGame','洗牌、发牌并建立 GameState'),('playGame','逐座位调用统一回合执行器'),('calculateFinalScore','从最终棋盘计算成绩')])
cap('图 3-1　程序入口的主要依赖。三个调用按阶段排列，只有正常结束的对局才进入结算。')
h('从数据模型到行为接口')
p('卡牌模块定义牌面、牌种和目标条件。初始化模块据此生成开局状态。主控决定轮到谁行动，策略对象决定如何选择，执行器统一检查并写入棋盘。分开这三项职责后，替换计算机策略无需复制抽牌和计分规则。')
cap('表 3-1　课堂 C++ 知识点与项目中的对应实现')
table([119,166,214],['课堂知识点|源码入口|解决的设计问题','抽象类与公有继承|Card、三种派生牌类|统一读取双面数据，保留牌种差异','纯虚函数与动态绑定|Card::getType()|通过基类引用识别具体牌种','封装与对象组合|GoldCardRecord|把计分参数与牌面数据组合使用','函数模板与类型推导|takeTopCard<T>()|四种牌堆复用同一段抽牌逻辑','策略模式与行为多态|PlayerAgent::decide()|让真人与计算机共享执行器','虚析构与资源管理|unique_ptr<PlayerAgent>|按实际派生类型销毁策略对象'],28)
h('同一套规则的两个入口')
p('默认目标 codex_game 直接执行 runConsole()。Windows 辅助版本将同一函数传给 runWindow()。两条路径都由入口创建策略，正常结束后只计算一次最终成绩。若输入提前中断，入口跳过结算，避免把未完成的对局视为比赛结果。')
note('实现依据　UML/01_main.svg、main.cpp、game/agent_factory.cpp、controller/game_controller.cpp')
end()
head(7,'抽象基类与卡牌继承体系')
h('3.2　用抽象类封装双面卡牌')
p('起始牌、资源牌和黄金牌都能放到棋盘上，都需要正反面与角位信息。项目把这些共同数据和读取操作放进 Card。每张可落位的牌还必须说明自己的牌种，这项职责由派生类完成。')
y=family(y,('«abstract»  Card',['− front : CardFront','− back : CardBack'],['# Card(front : CardFront, back : CardBack)','+ ~Card()  {virtual, defaulted}','+ getFront() : const CardFront&','+ getBack() : const CardBack&','+ getType() : CardType  {abstract, const}']),[
 ('StartingCard',[],['+ getType() : CardType','   {override → Starting}']),
 ('ResourceCard',['− frontPoints : int'],['+ getType() : CardType','   {override → Resource}','+ getFrontPoints() : int']),
 ('GoldCard',['− frontPoints : int','− frontConditions : array<int, 4>'],['+ getType() : CardType','   {override → Gold}','+ getFrontPoints() : int','+ getFrontConditions() :','   const array<int, 4>&'])])
cap('图 3-2　卡牌类图（节选）。空心三角指向基类，+、#、− 分别表示公有、受保护和私有成员。')
h('纯虚函数如何约束派生类')
code('[[nodiscard]] virtual CardType getType() const noexcept = 0;','// ResourceCard 中的重写','[[nodiscard]] CardType getType() const noexcept override { return CardType::Resource; }')
p('声明末尾的 = 0 使 getType() 成为纯虚函数，Card 因此是抽象类，不能直接实例化。三个派生类均采用公有继承，以 override 重写该函数。若遗漏重写，派生类仍是抽象类；若误删 const，编译器会指出签名不匹配。')
h('构造与访问权限')
p('受保护的构造函数让派生类通过初始化列表构造基类部分。牌面字段为私有，getFront() 和 getBack() 提供只读引用。资源牌和黄金牌都直接继承 Card，黄金牌另有四项资源要求，起始牌则不必携带分值。虚析构函数保证通过基类指针删除派生对象时能正确析构。')
note('类图依据　UML/02_cards.svg、cards/card.h。图中列出主要属性与方法，省略部分构造函数和限定符。')
end()
head(8,'基类引用、动态绑定与对象组合')
h('3.3　从棋盘上的一张牌追踪多态调用')
p('棋盘按值保存对象。BoardCard 可以容纳 StartingCard、ResourceCard 或 GoldCardRecord。读取牌面时，PlacedCard::baseCard() 用 std::visit 访问当前值，遇到黄金牌记录便返回其中的 card，其他两种牌则直接返回自身。三条路径都返回 const Card&。')
code('const auto& card = placed.baseCard();','const auto& resources = card.getBack().centralResources;','if (card.getType() != CardType::Starting && !resources.empty()) {','    kingdoms.emplace(Coordinate{placed.position.x, placed.position.y}, resources.front());','}')
cap('代码 3-1　图案匹配建立坐标索引时，通过基类引用调用 getType()，排除起始牌。')
p('这里的 card 始终是 const Card&。引用起始牌时，虚函数返回 Starting；引用记录中的黄金牌时，返回 Gold。调用点由对象的动态类型选择重写版本。相比之下，getBack() 直接使用基类提供的非虚访问函数。')
p('例如，背面朝上的起始牌虽然能提供中央资源，却不能充当图案中的一张牌。基类负责读取中央资源，派生类回答牌种，计分函数则决定是否将它加入坐标索引。')
h('黄金牌为什么采用组合')
pair(('«struct»  GoldCardRecord',['+ card : GoldCard','+ scoringMode : GoldScoringMode','+ pointsPerUnit : optional<int>','+ scoringItem : optional<CornerContent>']),('GoldCard',['− frontPoints : int','− frontConditions : array<int, 4>'],['+ getFrontPoints() : int','+ getType() : CardType {override}']))
cap('图 3-3　实心菱形位于整体一端。每条黄金牌记录按值持有一张黄金牌，记录还保存计分参数。')
p('公有继承使 GoldCard 可以作为 Card 使用。组合则把“这张牌如何计分”交给记录描述。固定分、物品倍率和覆盖角倍率可以共享同一牌类，新增倍率时无需重复实现牌面访问和类型识别。')
cap('表 3-2　标准模式下三种计分方式读取不同的数据')
table([127,175,197],['GoldScoringMode|计分依据|读取时点','Fixed|黄金牌正面固定分|确认打出正面后','PerItem|指定物品数量乘以单位分值|新牌加入、旧角标记完成后','PerCoveredCorner|本次覆盖角数乘以单位分值|按本次落位返回的覆盖角列表'],25)
note('实现依据　UML/02_cards.svg、UML/05_turn.svg、turn/turn_state.cpp、scoring/objective_score.cpp')
end()
head(9,'目标牌与可变的计分条件')
h('3.4　继承的边界：目标牌为何独立建模')
p('目标牌只描述终局奖励，无需选择正反面，也不参与棋盘覆盖。若让它继承 Card，就必须为没有牌角的对象构造双面数据，并为 getType() 添加一个落位规则用不到的分支。项目用独立的 ObjectiveCard 表示目标，把条件和每组分值分别封装。')
pair(('ObjectiveCard',['− pointsPerGroup : int','− condition : ObjectiveCondition'],['+ getPointsPerGroup() : int','+ getCondition() : const ObjectiveCondition&']),('«variant»  ObjectiveCondition',['ThreeSameResources','TwoSameItems','OneOfEachItem','ThreeCardPattern']))
pair(('«struct»  ThreeCardPattern',['+ positions : array<ObjectivePatternPosition, 3>']),('«struct»  ObjectivePatternPosition',['+ dx, dy : int','+ kingdom : Kingdom']),'3')
cap('图 3-4　目标牌只保存一种条件。下方展开图案条件，每组恰有三个位置，每个位置含偏移量和群系。')
h('从类型选择到分数计算')
p('ObjectiveCondition 是 std::variant 的类型别名。计分函数用 std::visit 将当前条件交给泛型 lambda，再由 if constexpr 选择对应类型的计算代码。每次访问只有一个条件生效，最终用完整组数乘以每组分值。')
cap('表 3-3　条件的表示与匹配算法')
table([133,139,227],['条件类型|携带参数|求组数的方法','ThreeSameResources|一种资源群系|可见资源数整除 3','TwoSameItems|一种物品|可见物品数整除 2','OneOfEachItem|无需参数|取三种物品数量的最小值','ThreeCardPattern|三个位置与群系|搜索互不共用卡牌的最大匹配组数'],26)
h('为什么先枚举再选择')
p('程序按群系和相对坐标枚举所有三牌组合。若一个组合与另外两个互不相交的组合都冲突，先选它可能只能得一组，舍弃它却能得两组。计分器递归比较取与舍两条分支，并排除已用卡牌。终端用 std::visit 生成说明，窗口用 std::get_if 绘制图标，两者都需跟随条件类型更新。')
note('实现依据　UML/02_cards.svg、UML/08_scoring.svg、cards/card.h、scoring/objective_score.cpp')
end()
head(10,'对象所有权与函数模板')
h('3.5　对局状态的组合关系')
p('GameState 按值持有共享牌堆和玩家集合。单人局也有两个座位，其中一个由计算机控制。每个座位的手牌、棋盘和累计分随玩家对象保存，抽牌只会改变共享候选与行动者的手牌。')
pair(('«struct»  GameState',['+ players : vector<InitializedPlayer>','+ decks : CardDecks','+ drawCandidates : DrawCandidates']),('«struct»  InitializedPlayer',['+ control : PlayerControl','+ secretObjective : optional<ObjectiveCard>','+ turn : PlayerTurnState']),'2..4')
pair(('«struct»  PlayerTurnState',['+ hand : Hand   [0..3]','+ board : Board','+ score : int']),('«struct»  PlacedCard',['+ card : BoardCard','+ side : CardSide    + position : BoardPosition','+ covered : array<bool, 4>']),'0..*')
cap('图 3-5　上图表示正常开局的座位数量，下图展开玩家的 turn 成员。Board 按值保存已放置卡牌。')
h('课堂函数模板：四种牌堆共用同一抽牌函数')
code('template <typename CardType>','CardType takeTopCard(std::vector<CardType>& deck) {','    auto card = std::move(deck.back());','    deck.pop_back();','    return card;','}')
p('编译器从实参推导模板参数。传入 decks.resource 时，返回类型为 ResourceCard；传入 decks.gold 时，返回 GoldCardRecord，连同倍率信息一起移出。这里的 CardType 是局部模板形参，与同名的牌种枚举含义不同。')
code('turn.hand.push_back(takeTopCard(decks.resource));','turn.hand.push_back(takeTopCard(decks.resource));','turn.hand.push_back(takeTopCard(decks.gold));')
cap('代码 3-2　开局发牌。前两次调用复用同一模板实例，第三次调用推导出另一种元素类型。')
p('模板通过引用修改原容器，先移出末尾元素再删除该位置。函数要求牌堆非空，因此补充公开槽之前要先检查 empty()。起始牌和目标牌也能使用同一个模板，尽管 ObjectiveCard 没有继承 Card。')
p('函数模板在编译期依据元素类型生成具体函数；虚函数则在运行时依据对象的实际类型选择实现。两种课堂机制分别服务于统一的容器操作和可变化的牌种行为。')
note('实现依据　UML/03_initialization.svg、UML/05_turn.svg、initialization/game_initialization.cpp，第 20–25 行。')
end()
head(11,'策略模式与行为多态')
h('3.6　第二组抽象类与公有继承')
p('Card 将牌种差异交给 getType()，PlayerAgent 则将决策过程交给 decide()。主控只需要一个能为指定座位返回决策的对象。真人读取终端，Tybor 在棋盘副本上试放，两者对外遵守同一个纯虚函数接口。')
y=family(y,('«abstract»  PlayerAgent',[],['+ ~PlayerAgent() {virtual, defaulted}','+ decide(state : const GameState&, seat : size_t)','   : AgentDecision {abstract}']),[('«final»  HumanAgent',['− input_ : istream&','− output_ : ostream&'],['+ decide(…) : AgentDecision {override}']),('«final»  TyborAgent',[],['+ decide(…) : AgentDecision {override}'])])
cap('图 3-6　两种派生策略均为 final。新增策略应直接实现 PlayerAgent 接口。')
code('class HumanAgent final : public PlayerAgent {  /* … */ };','class TyborAgent final : public PlayerAgent {  /* … */ };')
cap('代码 3-3　两个策略头文件中的公有继承声明，省略类体。两种对象都能通过 PlayerAgent& 使用。')
h('工厂函数决定对象类型，虚函数决定执行行为')
code('std::vector<std::unique_ptr<PlayerAgent>> agents;','// executeTurn() 通过 PlayerAgent& 调用当前策略','const AgentDecision decision = agent.decide(game, seat);')
p('makeDefaultAgents() 依照座位控制方式创建对象。容器中的 unique_ptr 独占策略对象，执行器只借用基类引用。容器销毁时，基类的虚析构函数保证实际派生对象得到正确清理。HumanAgent 借用输入输出流，不接管流的生命周期。')
h('Tybor 如何在只读局面上试算')
p('Tybor 依次比较即时分、试放后可见资源总量和剩余合法落点数。三者完全相同就保留先找到的方案。手牌未满时还要评价公开槽；即便决定抽牌，新牌也只有在优于原手牌时才会立即打出。')
p('只读引用保护了正式对局，棋盘副本隔离每次候选试算。复制成本随棋盘增长而增加，但策略无需为每次尝试手工撤销覆盖标记。')
note('实现依据　UML/05_turn.svg、UML/07_tybor_kwelein.svg、game/player_agent.h、game/agent_factory.cpp')
end()
head(12,'统一回合执行与辅助显示')
h('3.7　从决策到状态提交')
p('执行器先检查是否有合法落点和可用牌，再调用策略。若原有两张手牌，抽取第 3 槽后立即打出新牌，drawSlot 和 handIndex 都为 2。前者指向公开槽，后者指向计划抽牌后的手牌。执行器先从公开槽读取待检查的牌，校验通过后才正式移动它。')
seq(['对局主控','executeTurn','PlayerAgent','回合状态'],[(0,1,'传入座位和策略'),(1,2,'调用 decide()'),(2,1,'返回 AgentDecision'),(1,3,'校验后抽牌、落位、计分'),(1,0,'返回 Played')])
cap('图 3-7　成功动作的提交顺序。槽位、手牌索引、朝向、资源或落点不合法时，返回 InvalidAction。')
p('主控收到非法动作结果后跳过该次补槽。正常落牌时，执行器先追加新牌、设置旧角覆盖标记，再统计可见物品并更新得分。手牌和公开候选的终端展示复用 CardPanel，显示函数不参与规则判定。')
h('只读快照与预览取消')
for i,x in [(10,L),(11,L+253)]:a=pic(i,x,y,246,(.506,.239,.84,.69))
y+=a+2
cap('图 3-8　同一回合的第 5 个落点。取消后临时黄金牌消失，原真菌角重新可见，真菌数始终为 2。')
p('观察者把临时手牌和预览索引写入 Snapshot，窗口沿用真人策略提供的合法位置列表。控制台线程持锁复制到 pending，释放锁后发送同步消息。窗口线程将快照移入 visible 再重绘，取消只需切换显示状态。交接时隐藏私人信息，自动行动时不展示计算机手牌。')
note('流程依据　UML/04_controller.svg、UML/06_display.svg、UML/10_gui.svg、turn/turn_executor.cpp')
end()
head(13,'第四章　可扩展性论证')
h('4.1　新增 AI 与难度等级')
p('当前单人模式由 TyborAgent 比较即时分、可见资源总量和剩余合法落点数。若增加入门难度，可以保留相同的计分与落位规则，只改变从合法动作中挑选方案的方式。以下入门策略属于设计方案，当前版本没有难度菜单。')
y=family(y,('«abstract»  PlayerAgent',[],['+ decide(…) : AgentDecision {abstract}']),[('HumanAgent',[],['+ decide(…) {override}']),('TyborAgent',[],['+ decide(…) {override}']),('«拟新增»  SimpleAgent',[],['+ decide(…) {override}'],gold)])
cap('图 4-1　对照图 3-6，新增策略直接继承抽象类并重写纯虚函数。原有两个派生类保持不变。')
h('让难度改变选择，而不改变判定')
p('入门策略可依次检查原手牌、正反面和合法位置，选取首个满足条件的动作。若手牌为空，再按公开槽顺序抽取首张可用牌。黄金牌正面条件不足时继续尝试背面。固定顺序便于复现决策，但可能错过更高分的位置。')
cap('表 4-1　从难度输入到执行动作的拟议改动')
table([118,190,191],['位置|需要增加的内容|保持不变的部分','game_setup.h|增加难度字段，默认沿用 Tybor|模式、姓名与结算门槛','game_start.cpp|仅在单人模式读取难度|多人模式的输入顺序','agent_factory.cpp|由入口传入难度并选择计算机策略|真人策略与座位顺序','新增策略与构建|实现 decide 并加入构建目标|沿用合法落点和资源检查函数','turn_executor.cpp|相同玩法下无需增加难度分支|抽牌、落牌、计分与拒绝逻辑'],28)
h('怎样证明扩展没有改变游戏规则')
p('构造一个固定局面，使首个合法动作得到 0 分，稍后的一张固定分黄金牌能得 3 分。两种策略读取同一初始局面，各在独立副本上执行。预期入门策略选前者，现有策略选后者。另以越界索引和非法坐标验证两者仍受同一执行器约束。')
p('若难度改变得分方式，试算与提交都要同步调整 TyborSolo 分支。')
note('设计参照　game/agent_factory.cpp、game/player_agent.h、Tybor_Kwelein/tybor_turn.cpp、tests/game_tests.cpp')
end()
head(14,'新牌种与新目标的修改范围')
h('4.2　何时增加派生类，何时只增加数据')
p('假设新增一类可从手牌打出、具有双面牌角和独立牌种标识的奖励牌。它需要参与棋盘覆盖，因此可以公有继承 Card。若只是给一张资源牌调整分值和角位，修改生成数据就足够，无需新增派生类。')
y=family(y,('«abstract»  Card',[],['+ getType() : CardType {abstract}']),[('ResourceCard',['− frontPoints : int'],['+ getType() {override}']),('GoldCard',['− frontConditions : array<int, 4>'],['+ getType() {override}']),('«拟新增»  BonusCard',['− bonus : int'],['+ getType() {override}'],gold)])
cap('图 4-2　与图 3-2 对照，仅展示手牌中可出现的牌类。金色为拟新增牌种，起始牌不进入手牌。')
h('基类接口能复用到哪一步')
p('新增 Bonus 枚举值并重写 getType() 后，读取牌角仍可调用 Card 的访问接口。要让这张牌真正进入对局，还需把它加入 PlayableCard 和 BoardCard，规定如何生成、抽取和计分，并核对终端、窗口与 AI 试算中按牌种处理的分支。')
p('若单独保存一副奖励牌，takeTopCard 函数模板能够从新向量推导元素类型。但现有四个公开槽已分别对应资源牌和黄金牌，新牌的供应位置与补槽规则仍需明确。')
cap('表 4-2　目标牌的扩展不依赖 Card 继承树')
table([100,184,215],['修改位置|沿用现有三牌图案|新增植物与动物配对条件','类型和生成|只改变三个偏移量与群系|增加条件结构并扩充 ObjectiveCondition','计分函数|复用坐标匹配与冲突消解|取两种资源可见数量的较小值','终端与辅助窗口|核对图案方向与符号|分别增加两种资源并排显示的分支','回归验证|平移应匹配，方向错误不匹配|植物 5 个、动物 2 个应计 2 组'],27)
p('若在现有 16 张目标之外追加一张，还需更新牌数断言。若只是替换其中一张，则要验证新图案没有重复，并检查目标显示与计分方向是否一致。')
note('设计参照　cards/card.h、cards/objective_card_generator.cpp、turn/turn_state.h、tests/card_tests.cpp')
end()
head(15,'计分扩展与额外动作')
h('4.3　新增黄金牌计分方式')
p('假设新增一种黄金牌，按落牌后可见的指定资源数量得分，每个资源值 1 分。它和物品倍率共享计数过程，却需要明确指定资源群系，以免把资源误画成物品或覆盖角。以下方案尚未实现。')
tree('PerResource（拟新增）','规则参数：目标群系与每单位分值',[('生成器','构造合法的资源倍率记录'),('落牌计分','统计落牌后的可见资源'),('终端与窗口','标明群系和每单位分值')])
cap('图 4-3　新增模式需要同步处理数据、规则和展示。三条箭头表示修改涉及的模块。')
p('可在 GoldScoringMode 中增加枚举值，并给 GoldCardRecord 增加可选群系字段。生成器负责填入群系和倍率。标准计分在 recordPlacementScore() 中读取覆盖后的符号数量，复用已有的计数函数。窗口当前把缺少物品参数的动态模式显示为覆盖角，因此要显式区分新模式。')
p('验证时可令原棋盘有 3 个植物，新牌遮住 1 个并提供 1 个，预期仍计 3 分。背面应为 0 分。若维持单人规则，Tybor 只读取固定分，新增倍率不生效。若允许它使用倍率，则需同时核对试放和提交所选的计分方式。')
h('4.4　灵魂卡扩展方案')
p('灵魂卡为课程选做项，当前牌组未实现。若只改变玩家能力且不占据棋盘，可用独立效果对象与玩家组合，避免继承无关的牌角接口。')
cap('表 4-3　灵魂卡效果的设计假设与实现边界')
table([100,207,192],['假设效果|拟增加的数据与接入位置|复用和验证','降低资源要求|玩家持有效果记录，统一修正门槛|预览、试算与提交的缺口应一致','本次额外得分|提交成功时计入奖励并消耗效果|取消和拒绝动作均不消耗次数','允许再出一张|主控记录剩余动作与补牌时点|验证第二次无牌、终局触发和交接'],29)
p('额外动作可以复用单次落位校验，但必须先规定何时补槽、是否允许再次抽牌，以及何时检查终局。若主控仍在首次成功后立即换人，单独增加一种牌就无法表达完整效果。')
note('设计参照　cards/card_generator.h、turn/card_actions.cpp、turn/record_placement_score.cpp、gui/renderer.cpp')
end()
head(16,'扩展实例与架构评价')
h('4.5　只读窗口的接入成本')
p('Windows 版本增加了窗口入口、快照和绘制模块。初始化、主控与真人策略在状态变化时通知观察者。交接前先发布 Pass，终局则复用同一次计分结果。新增显示渠道需要修改这些发布点，原有牌类继承树、落位校验与目标匹配算法均可沿用。')
for i,x in [('12.1',L+12),('12.2',L+265)]:a=pic(i,x,y,222)
y+=a+3
cap('图 4-4　同一抽牌提示下的关闭前后画面。右图可见终端仍保留，截图未记录后续出牌。')
p('处理 WM_CLOSE 时窗口隐藏并清空画面。控制台下一次发布失败后解除观察者，仍能继续读取输入。若终端输入中断，主控则返回 InputClosed，跳过正常结算。')
h('课堂机制在不同扩展中的作用')
cap('表 4-4　以实际改动范围比较继承、组合、函数模板与变体')
table([94,185,220],['机制|能复用的部分|新增需求仍需修改的部分','抽象类与继承|Card 的双面数据和访问接口|新牌种需重写 getType 并接入容器','虚函数与多态|执行器调用 PlayerAgent::decide|难度输入和工厂创建逻辑','函数模板|takeTopCard 适用于不同牌堆|空堆判断、发牌数量和补槽顺序','组合与枚举|GoldCardRecord 保存计分参数|新倍率的取值分支和显示说明','变体与访问|目标牌统一保存条件和分值|新条件的计分及两套展示分支'],27)
p('这些改动中，替换决策算法只改变谁来选牌；新增牌种还会改变系统允许保存哪些对象。因此，评估扩展代价时，要同时检查类的接口、容器可容纳的类型和依赖具体规则的调用点。')
p('若继续增加存档或回放，显示快照不足以恢复一局游戏。还需保留牌堆顺序、各座位的私人状态、当前轮次与终局标记，并记录已接受的动作以核对重放结果。')
note('实现依据　gui/game_snapshot.h、gui/window.cpp、main.cpp、game/agent_factory.cpp、turn/turn_state.h')
end()
c.save()
