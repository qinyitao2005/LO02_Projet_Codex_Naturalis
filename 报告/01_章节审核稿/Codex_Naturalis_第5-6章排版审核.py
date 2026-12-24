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
c.setTitle('Codex Naturalis  |  第五、六章')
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
 box(L,794,W,.6,'#A9BFBA');t(L,812,'第五章    测试、构建与健壮性' if n<=18 else '第六章    项目规划与实际执行',9,'R',gray)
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
   z=min(9.8,(w-12)/max(.01,fm.stringWidth(s,f,1)))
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
 z=min(z,w/max(.01,fm.stringWidth(s,f,1)))
 if z<8:print('tiny',s,z)
 t(x-fm.stringWidth(s,f,z)/2,v,s,z,f,color)
def finish(s):
 global y
 print('content',round(y))
 box(L,765,W,.5,'#B8CECA');t(L,780,s,8.7,'R',gray);c.showPage()

head(17,'第五章　测试、构建与健壮性')
h('5.1　自动化测试')
p('12 月 24 日，Windows 本地 Debug 构建通过 CTest 运行 codex_tests。CTest 注册了一个测试程序，程序内部依次执行 20 个用例，全部通过。测试日志记录的运行时间为 0.12 秒，不含编译时间。')
for j,(n,s) in enumerate([('6 项','牌组、落位与即时计分'),('4 项','目标条件与图案匹配'),('10 项','开局、回合与终局判定')]):
 x=L+j*168;box(x,y,163,52,light);mid(x+81,y+22,n,152,15);mid(x+81,y+40,s,152,9.5,'R',gray)
y+=64
cap('表 5-1　代表性自动化用例。实测结果由测试断言与本次运行日志交叉核对。')
table([76,161,191,71],['检查对象|输入或局面|预期结果|实测结果','牌组生成|按相同种子重复生成牌组|数量一致，牌面数据可复现|通过','落位冲突|落点接触死角或已覆盖角|拒绝落位，返回 BlockedCorner|通过','资源遮挡|遮住羽毛，保留中央植物|羽毛为 0，植物为 1|通过','即时计分|打出正面值 1 分的资源牌|手牌移除，累计分增加 1|通过','非法动作|越界索引、非法坐标、资源不足|拒绝执行，原有状态不变|通过','图案目标|多组候选共用部分卡牌|最大不重叠组数与穷举结果一致|通过','单人计分|计算机分别打资源牌和固定分牌|资源牌得 0 分，固定分牌得 3 分|通过','终局轮转|两人对局，门槛设为 1 分|完成当前轮和最后一轮，各行动两次|通过'],30)
h('用穷举结果校验图案匹配')
p('只检查一个斜线图案能否得分，很难发现多组图案共享卡牌时的重复计数。测试以固定种子 987654321 进行 150 次随机生成，在 4 × 4 的坐标范围内最多放置 10 张牌，少于 3 张时跳过该次比较。')
p('测试把每组候选使用的卡牌编码为位集合，穷举互不相交的组合，再与正式算法的结果比较。每组分值设为 1，得分便直接等于组数。这些随机比较归入同一个测试用例。')
y+=pic('13.2',L,y,499,(0,.902,.49,.997))+3
cap('图 5-1　测试程序末段输出。可见符号和即时计分用例通过，汇总为 20 项、0 项失败。')
finish('验证依据　tests/card_tests.cpp、tests/objective_tests.cpp、tests/game_tests.cpp、CTest 的 LastTest.log')
head(18,'构建验证与异常处理')
h('5.2　构建与持续集成')
p('本地使用 Windows PowerShell、GNU C++ 16.2.0 和 Ninja。CMake 生成 Debug 构建目录后，先完成默认构建并运行测试，再显式构建 Windows 专用目标 codex_gui。Ninja 日志记录了窗口源文件的编译和可执行文件的链接。')
y+=pic('13.1',L,y,W,(0,.148,.723,.198))+4
y+=pic(14,L,y,W)+2
cap('图 5-2　上为本地工具链与配置参数，下为独立构建 codex_gui 的命令和最终链接记录。')
p('GitHub Actions 在推送或提交合并请求时触发。工作流为 Ubuntu 和 Windows 配置 Release 构建与 CTest。截图中的 5 次运行均成功，最近一次对应 main 分支提交 8b6bcc0，耗时 1 分 34 秒。默认构建不包含辅助窗口，因此还需单独验证 GUI。')
y+=pic(15,L,y,W,(.281,.34,.903,.544))+3
cap('图 5-3　Build and test 运行记录节选。第 5 次运行对应文档与报告更新，第 4 次对应 GUI 接入。')
h('5.3　输入与异常处理')
table([105,281,113],['情形|程序响应|核对依据','编号超出范围|提示重新输入，不用非法编号访问候选项|输入逻辑','黄金牌资源不足|列出缺口，允许换牌或改用背面|实机图 2-3','取消落点预览|返回选点阶段，棋盘与得分保持不变|实机图 3-8','终端输入结束|中止未完成的对局，不进入正常结算|主控与入口源码','关闭辅助窗口|隐藏窗口并保留控制台，后续发布可解除观察者|图 4-4 与源码'],27)
h('5.4　已知局限')
p('单人模式采用独立棋盘变体，Tybor 只比较下一步收益。现有用例覆盖其计分约束，无法评价长期决策质量。窗口仅支持 Windows，交接与预览依靠人工核对，尚缺少连续关闭、快速切换和不同显示缩放比例下的自动化验证。')
finish('验证依据　CMakeLists.txt、.github/workflows/ci.yml、build-report-check/.ninja_log、12 月 24 日实机记录')
head(19,'第六章　项目规划与实际执行')
h('6.1　任务分解与优先级')
p('第 24 组共四人。课程交付截止时间为 12 月 28 日 23:59。按交付依赖倒推，演示视频需要稳定的可玩版本，报告中的测试结论需要可追溯的运行记录，两项工作都依赖能够完成整局游戏的控制台程序。')
p('秦逸涛承担主要开发与整合工作，负责 Windows 辅助窗口、UML 绘制与演示视频。鲍宸子负责策略重构与回归测试。两人共同参与规则设计、核心功能开发和报告编写。表中优先级与复杂度根据任务依赖和实际开发过程回顾整理。')
cap('表 6-1　第 24 组任务与参与人。工时列单位为小时，空白表示尚无确认数据。')
table([109,134,46,46,119,45],['工作内容|参与人|优先级|复杂度|前置条件|工时','规则梳理与架构设计|秦逸涛、鲍宸子|必做|高|课程要求与游戏规则|','卡牌与牌组生成|秦逸涛、鲍宸子|必做|中|牌面字段与数量约束|','落位及即时计分|秦逸涛、鲍宸子|必做|高|卡牌模型、坐标约定|','初始化与多人轮转|秦逸涛、鲍宸子|必做|高|手牌、棋盘与公开槽|','单人 AI 与终局计分|秦逸涛、鲍宸子|必做|高|合法动作与目标条件|','策略重构与回归测试|鲍宸子|重要|高|可运行的完整对局|','Windows 辅助窗口|秦逸涛|额外|高|回合阶段与只读状态|','UML 绘制与更新|秦逸涛|重要|中|类关系及调用顺序|','项目文档与报告|秦逸涛、鲍宸子|必做|中|源码、图示与测试证据|','演示视频|秦逸涛|必做|中|稳定版本与演示对局|'],34)
h('进度安排中的依赖关系')
p('落位规则同时影响真人选择、计算机试算和计分。若在三个模块中分别实现，修改一个死角判定就要同步调整三处。因此先统一规则函数，再让不同策略共用同一个执行器，可以缩小后期修正范围。')
p('辅助窗口依赖稳定的状态接口，安排在控制台对局打通之后。交付前若时间不足，优先保留整局回归、报告核对和视频录制所需时间，暂停增加新的显示功能。')
finish('资料依据　课程任务书、第 24 组分工说明、项目开发笔记。任务参与范围不代表个人贡献比例。')
head(20,'开发里程碑与协作复盘')
h('6.2　实际时间线与里程碑')
p('项目先完成可运行的控制台对局，再集中处理规则修正、界面展示和交付材料。现存记录可以核对主要里程碑，但缺少逐项原始计划工时，因此用阶段目标和实际结果对照，不估算提前或延期天数。')
labels=['11.29','11.30','12.01','12.02','12.19','12.21','12.22','12.23','12.24','12.28']
rows=[('卡牌与开局',[0,1]),('对局、AI 与结算',[2,3]),('整理、整合与测试',[4,5,8]),('UML 与辅助窗口',[4,6,7]),('报告与交付准备',[6,8])]
box(L,y,W,24,green)
t(L+7,y+16,'工作阶段',9,'B',white)
for j,s in enumerate(labels):mid(181+j*38.4,y+16,s,36,8.7,'B',white)
y+=24
for k,(s,dates) in enumerate(rows):
 box(L,y,W,23,light if k%2==0 else '#F6F8F7');t(L+7,y+15,s,9.5)
 for d in dates:box(163+d*38.4,y+6,36,11,green if k<3 else '#427A89')
 box(526,y,1.2,23,gold);y+=23
y+=4
cap('图 6-1　按开发记录整理的里程碑图。色块标出有记录的日期，金线为截止日，列间距不代表时长。')
cap('表 6-2　主要阶段的目标与可核实成果')
table([100,115,284],['日期|阶段目标|实际进展','11 月 29–30 日|建立可用牌组|完成四类牌的数据结构、生成与开局试玩。','12 月 1–2 日|贯通两种模式|先完成多人试玩，再接入单人对战与终局计分。','12 月 19 日|冻结核心功能|整理目录和 UML，移除阶段性演示入口。','12 月 21 日|修正规则与执行流程|选择性整合策略重构，保留原有卡牌模型。','12 月 22–23 日|更新展示材料|提交报告初稿与 UML，随后加入只读窗口。','12 月 24 日|复核交付版本|更新文档与前四章，完成本地测试和 GUI 构建。'],29)
h('6.3　协作与复盘')
p('12 月 19 日的提交记录提出代码冻结，但策略重构还涉及终局和单人计分。若整条分支直接合并，牌类也会随之改写。小组在 12 月 21 日选择性整合鲍宸子的策略接口、回合执行和规则修正，保留原有牌类，再用测试核对两种模式的差异。')
p('报告初稿早于 GUI 接入，原有架构图和操作说明随即需要更新。仅用默认构建的成功记录无法证明窗口能编译。12 月 24 日的验证因此增加了独立链接窗口目标的步骤，报告也将控制台测试、窗口构建和人工操作分开记录。视频的实际完成时间尚待确认。')
finish('时间依据　秦逸涛笔记.md、Git 提交 e4d3f46、718d8aa、a1553df、8b6bcc0 及本地构建记录。')
c.save()
