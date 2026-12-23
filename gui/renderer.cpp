#include "game_snapshot.h"
#include <windows.h>
#include <objidl.h>
#include <gdiplus.h>
#include <algorithm>
#include <cmath>

namespace codex::monitor {
namespace {
using namespace Gdiplus;
using std::wstring;
using std::to_wstring;

const Color night(12, 35, 32), panel(22, 54, 48), green(28, 68, 58),
    line(61, 99, 83), cream(248, 240, 215), muted(177, 205, 183),
    gold(242, 198, 110), ink(36, 54, 47), mint(146, 235, 189);
const Color palette[] = {Color(192,184,155), Color(52,132,86), Color(56,110,161),
    Color(187,76,64), Color(122,75,147), Color(125,87,54), Color(46,65,80),
    Color(169,112,39), Color(71,72,62)};

wstring wide(const std::string& s) {
    if (s.empty()) return {};
    int n = MultiByteToWideChar(CP_UTF8, 0, s.data(), int(s.size()), nullptr, 0);
    wstring result(n, L' ');
    MultiByteToWideChar(CP_UTF8, 0, s.data(), int(s.size()), result.data(), n);
    return result;
}

PlacedCard face(const PlayableCard& card, CardSide side) {
    return {std::visit([](const auto& c) -> BoardCard { return c; }, card), {0,0}, side};
}

struct Painter {
    Graphics& g;

    void box(float x, float y, float w, float h, Color fill, Color edge,
             float radius = 12, float stroke = 1, bool dash = false) {
        float d = std::min({radius * 2, w, h});
        GraphicsPath shape;
        shape.AddArc(x,y,d,d,180.f,90.f);
        shape.AddArc(x+w-d,y,d,d,270.f,90.f);
        shape.AddArc(x+w-d,y+h-d,d,d,0.f,90.f);
        shape.AddArc(x,y+h-d,d,d,90.f,90.f);
        shape.CloseFigure();
        SolidBrush brush(fill);
        g.FillPath(&brush, &shape);
        Pen pen(edge,stroke);
        if (dash) pen.SetDashStyle(DashStyleDash);
        g.DrawPath(&pen,&shape);
    }

    void label(const wstring& value, float x, float y, float w, float h, float size,
               Color color, bool bold = false, bool center = true, bool serif = false) {
        Font font(serif ? L"Georgia" : L"Segoe UI", size,
                  bold ? FontStyleBold : FontStyleRegular, UnitPixel);
        StringFormat format;
        format.SetAlignment(center ? StringAlignmentCenter : StringAlignmentNear);
        format.SetLineAlignment(StringAlignmentCenter);
        format.SetFormatFlags(StringFormatFlagsNoWrap);
        format.SetTrimming(StringTrimmingEllipsisCharacter);
        SolidBrush brush(color);
        g.DrawString(value.c_str(), -1, &font, RectF(x,y,w,h), &format, &brush);
    }

    void dot(float x, float y, float r, Color color) {
        SolidBrush brush(color);
        g.FillEllipse(&brush, x-r, y-r, 2*r, 2*r);
    }

    // Original miniature line drawings, all in the same 20-unit square.
    void symbol(int id, float x, float y, float radius) {
        auto state = g.Save();
        g.TranslateTransform(x,y);
        g.ScaleTransform(radius/10, radius/10);
        dot(0,0,10,palette[id]);
        Pen p(cream,1.3f);
        SolidBrush b(cream);
        auto stem = [&](int a,int c,int d,int e){ g.DrawLine(&p,a,c,d,e); };
        auto oval = [&](int a,int c,int w,int h){ g.FillEllipse(&b,a,c,w,h); };
        switch (id) {
        case 1:
            g.DrawBezier(&p,-4,4,-7,-3,1,-5,5,-6);
            g.DrawBezier(&p,5,-6,6,2,2,6,-4,4);
            stem(-6,6,2,-2); break;
        case 2:
            oval(-4,0,8,6); oval(-6,-4,3,4); oval(-2,-6,4,5); oval(3,-4,3,4); break;
        case 3:
            g.FillPie(&b,-7,-6,14,11,180,180);
            oval(-2,1,4,5); break;
        case 4:
            oval(-7,-5,6,7); oval(1,-5,6,7); oval(-5,1,4,5); oval(1,1,4,5);
            stem(0,-4,0,5); break;
        case 5:
            stem(-6,7,5,-6); stem(-3,3,-2,-4); stem(-3,3,4,0);
            stem(0,0,1,-6); stem(0,0,6,-3); break;
        case 6:
            g.DrawRectangle(&p,-5,-2,10,7); stem(-3,-5,3,-5); stem(-4,2,4,2); break;
        case 7:
            g.DrawRectangle(&p,-4,-6,8,12); stem(-2,-2,2,-2); stem(-2,1,2,1); break;
        case 8:
            stem(-4,-4,4,4); stem(-4,4,4,-4); break;
        default: g.DrawEllipse(&p,-6,-6,12,12);
        }
        g.Restore(state);
    }

    void card(const PlacedCard& c, float x, float y, float width, bool focus = false) {
        auto state = g.Save();
        g.TranslateTransform(x,y);
        g.ScaleTransform(width/180, width/180);
        const Card& base = c.baseCard();
        auto* special = std::get_if<GoldCardRecord>(&c.card);
        auto* resource = std::get_if<ResourceCard>(&c.card);
        bool back = c.side == CardSide::Back;
        Color border = special ? Color(202,148,53) : Color(152,175,140);
        if (focus) box(-96,-66,192,132,green,mint,14,4);
        box(-90,-60,180,120, back ? Color(206,224,204) : cream,border,10,3);
        box(-84,-54,168,108,Color(0,0,0,0),border,7,1);
        auto corners = c.corners();
        for (int i=0; i<4; ++i) {
            if (!c.covered[i])
                symbol(int(corners[i]),cornerOffsets[i].x*69.f,cornerOffsets[i].y*41.f,14);
        }
        const auto& center = base.getBack().centralResources;
        const wchar_t* kind = special ? L"GOLD" : resource ? L"RESOURCE" : L"START";
        label(wstring(kind)+(back ? L"  B" : L"  F"),-54,-55,108,24,13,ink,true);
        if (back) {
            for (std::size_t i=0;i<center.size();++i)
                symbol(int(center[i]),(float(i)-(float(center.size())-1)/2)*32,1,15);
            label(L"BACK",-42,30,84,23,12,ink,true);
        } else {
            wstring points;
            if (resource) points = to_wstring(resource->getFrontPoints()) + L" pts";
            if (special) {
                points = to_wstring(special->card.getFrontPoints()) + L" pts";
                if (special->scoringMode != GoldScoringMode::Fixed) {
                    points = to_wstring(special->pointsPerUnit.value_or(0)) + L" / ";
                    points += special->scoringItem
                        ? wide(std::string(cornerContentNames[int(*special->scoringItem)])) : L"corner";
                }
                auto& need = special->card.getFrontConditions();
                int count = 0;
                for (auto n : need) count += n;
                int slot = 0;
                for (int k=0;k<4;++k)
                    for (int j=0;j<need[k];++j)
                        symbol(k+1,(slot++-(count-1)*.5f)*19,39,8.6f);
            }
            if (!center.empty() && (resource || special))
                dot(-42,0,6,palette[int(center.front())]);
            label(points.empty() ? L"Origin" : points,-34,-20,98,40,16,ink,true);
        }
        g.Restore(state);
    }

    void goal(const ObjectiveCard& objective, float x, float y, const wstring& title) {
        box(x,y,274,103,green,line);
        label(title,x+14,y+10,130,26,16,muted,true,false);
        label(L"+"+to_wstring(objective.getPointsPerGroup())+L" / group",
              x+14,y+40,132,40,21,gold,true,false);
        const auto& condition = objective.getCondition();
        if (auto* pattern = std::get_if<ThreeCardPattern>(&condition)) {
            for (const auto& p : pattern->positions)
                box(x+157+30*p.dx,y+17+22*p.dy,35,25,palette[int(p.kingdom)],cream,4);
        } else {
            int ids[] = {5,6,7};
            int n = 3;
            if (auto* a = std::get_if<ThreeSameResources>(&condition))
                for (auto& id : ids) id = int(a->kingdom);
            if (auto* a = std::get_if<TwoSameItems>(&condition)) {
                ids[0] = ids[1] = int(a->item);
                n = 2;
            }
            for (int i=0;i<n;++i) symbol(ids[i],x+207+(i-(n-1)*.5f)*36,y+52,16);
        }
    }

    void board(const Snapshot& s, float boardHeight) {
        // The two corner centres coincide after a (138,82) displacement.
        int left=0, right=0, top=0, bottom=0;
        auto include = [&](BoardPosition p) {
            left=std::min(left,p.x); right=std::max(right,p.x);
            top=std::min(top,p.y); bottom=std::max(bottom,p.y);
        };
        for (const auto& c : s.board) include(c.position);
        for (auto p : s.legal) include(p);
        const float k = std::min({1.48f, 650.f/(192+138*(right-left)),
                                        (boardHeight-32)/(132+82*(bottom-top))});
        auto x = [&](BoardPosition p){return 357 + (p.x-(left+right)*.5f)*138*k;};
        auto y = [&](BoardPosition p){return 140 + boardHeight/2 + (p.y-(top+bottom)*.5f)*82*k;};
        for (auto p : s.legal)
            box(x(p)-87*k,y(p)-57*k,174*k,114*k,Color(27,154,229,178),mint,
                8*k,std::max(1.f,1.8f*k),true);
        for (const auto& c : s.board)
            card(c,x(c.position),y(c.position),180*k);
        for (std::size_t i=0;i<s.legal.size();++i) {
            auto p = s.legal[i];
            const bool chosen = s.preview == i && s.selected.has_value();
            if (chosen)
                card(face(s.hand.at(*s.selected),s.side),x(p),y(p),180*k,true);
            float r = std::min(23.f,55*k);
            float cy = y(p) + (chosen ? 34*k : 0);
            dot(x(p),cy,r,chosen ? gold : mint);
            label(to_wstring(i+1),x(p)-r,cy-r,2*r,2*r,1.14f*r,night,true);
        }
    }

    void specimen(float x, float y, float scale) {
        auto state = g.Save();
        g.TranslateTransform(x,y);
        g.ScaleTransform(scale,scale);
        Pen stem(gold,1.7f);
        g.DrawBezier(&stem,0,72,-26,16,25,-11,0,-78);
        for (int i=0;i<5;++i) {
            for (int sign : {-1,1}) {
                int a=sign*(66-7*i), b=55-24*i, start=i<2 ? -5 : 7;
                g.DrawBezier(&stem,start,b,a/3,b-36,a/2,b-21,a,b-41);
                g.DrawBezier(&stem,a,b-41,a*3/4,b-5,a/3,b-9,start,b);
            }
        }
        g.Restore(state);
    }

    void opening(const Snapshot& s) {
        specimen(720,193,1.3f);
        label(s.active.empty() ? L"Codex Naturalis" : wide(s.active),
              200,302,1040,80,52,cream,true,true,true);
        wstring prompt;
        switch (s.stage) {
        case Stage::Welcome: prompt=L"Start a game in the console"; break;
        case Stage::Pass: prompt=L"Pass the console  /  Private cards hidden"; break;
        case Stage::Common: prompt=L"Common objectives"; break;
        case Stage::Objectives: prompt=L"Choose a private objective"; break;
        case Stage::Start: prompt=L"Choose your starting side"; break;
        default: break;
        }
        label(prompt,150,392,1140,56,28,gold);
        if (s.starter) {
            for (int i=0;i<2;++i) {
                float cx = 552.f+336*i;
                card({*s.starter,{0,0},i ? CardSide::Back : CardSide::Front},cx,595,284);
                label(i ? L"2   /   Back" : L"1   /   Front",cx-130,698,260,38,21,cream,true);
            }
            if (s.secret) goal(*s.secret,583,751,L"PRIVATE");
        } else {
            const auto& list = s.choices.empty() ? s.goals : s.choices;
            for (std::size_t i=0;i<list.size();++i)
                goal(list[i],427+312*float(i),520,L"No. "+to_wstring(i+1));
            if (list.empty()) {
                for (int i=1;i<=4;++i) symbol(i,720+(i-2.5f)*72,539,24);
            }
        }
    }

    void finish(const Snapshot& s) {
        specimen(720,158,.76f);
        label(L"Final scores",100,235,1240,74,48,cream,true,true,true);
        const wchar_t* headings[] = {L"PLAYER",L"PLACED",L"OBJECTIVES",L"TOTAL",L"RESULT"};
        float columns[] = {210,540,725,910,1090};
        for (int i=0;i<5;++i)
            label(headings[i],columns[i],334,i==0 ? 300 : 168,35,17,muted,true);
        int row=0;
        for (const auto& player : s.results) {
            float y=380.f+100*row++;
            box(180,y,1080,84,player.isWinner ? green : panel,player.isWinner ? gold : line);
            label(wide(player.name),210,y,300,84,25,cream,true);
            label(to_wstring(player.placementPoints),540,y,168,84,24,cream);
            label(to_wstring(player.objectivePoints),725,y,168,84,24,cream);
            label(to_wstring(player.total),910,y,168,84,32,gold,true);
            if (player.isWinner) label(L"WINNER",1090,y,168,84,19,gold,true);
        }
        label(L"Close the display to exit",0,822,1440,40,18,muted);
    }

    void table(const Snapshot& s, float height) {
        // One portrait layout. Extra height goes to the board and pool spacing.
        box(16,74,1008,52,panel,line);
        const float slot = 846.f / std::max<std::size_t>(1,s.scores.size());
        int row = 0;
        for (const auto& player : s.scores) {
            float x = 30 + slot*row++;
            label(wide(player.name),x,77,slot-61,46,20,
                  player.name==s.active ? mint : cream,true,false);
            label(to_wstring(player.points),x+slot-60,77,48,46,22,gold,true);
        }
        label(L"Target  "+to_wstring(s.target),880,77,136,46,18,muted,true);

        const float boardHeight = height-626;
        box(16,140,682,boardHeight,panel,line);
        for (int i=0;i<16;++i)
            for (float y=162;y<140+boardHeight-12;y+=40)
                dot(57+40.f*i,y,1.4f,line);
        board(s,boardHeight);

        const float inventory = height-474;
        box(16,inventory,682,76,panel,line);
        for (int id=1;id<=7;++id) {
            float x=69.f+(id-1)*96;
            symbol(id,x-14,inventory+24,15);
            label(to_wstring(s.symbols[id]),x+3,inventory+5,36,38,20,mint,true);
            label(wide(std::string(cornerContentNames[id])),x-48,inventory+42,96,27,15,cream);
        }

        const wchar_t* action = L"Hand";
        switch (s.stage) {
        case Stage::Draw: action=L"Draw from the public pool"; break;
        case Stage::HandChoice: action=L"Select a card"; break;
        case Stage::Side: action=L"Choose side   /   1  Front     2  Back"; break;
        case Stage::Positions: action=L"Choose a numbered position"; break;
        case Stage::Confirm: action=L"Preview   /   Confirm placement in console"; break;
        case Stage::Played: action=L"Placed"; break;
        case Stage::Automatic: action=L"Computer turn"; break;
        default: break;
        }
        const float handTop=height-386;
        box(16,handTop,682,370,panel,line);
        label(action,24,handTop+4,666,40,20,gold,true);
        for (std::size_t i=0;i<s.hand.size();++i) {
            const float cx=357+(float(i)-(float(s.hand.size())-1)/2)*222;
            const bool selected=s.selected==i;
            const bool choosing=selected && s.stage==Stage::Side;
            if (selected) box(cx-108,handTop+49,216,312,green,mint,13,2);
            card(face(s.hand[i],CardSide::Front),cx,handTop+133,192,
                 choosing || (selected && s.side==CardSide::Front));
            card(face(s.hand[i],CardSide::Back),cx,handTop+283,192,
                 choosing || (selected && s.side==CardSide::Back));
            dot(cx,handTop+54,16,selected ? mint : gold);
            label(to_wstring(i+1),cx-16,handTop+38,32,32,20,night,true);
        }

        const float poolHeight=height-548;
        box(712,140,312,poolHeight,panel,line);
        label(L"PUBLIC POOL",720,146,296,33,19,gold,true);
        label(L"FRONT",742,178,134,26,15,muted,true);
        label(L"BACK",882,178,134,26,15,muted,true);
        const float pitch=(poolHeight-108)/4;
        for (std::size_t i=0;i<s.pool.size();++i) {
            const float cy=205+(float(i)+.5f)*pitch;
            dot(731,cy,13,gold);
            label(to_wstring(i+1),718,cy-14,26,28,17,night,true);
            for (int col=0;col<2;++col) {
                const float cx=809.f+140*col;
                if (s.pool[i])
                    card(face(*s.pool[i],col ? CardSide::Back : CardSide::Front),cx,cy,130);
                else box(cx-65,cy-43,130,86,night,line);
            }
        }
        label(L"Resource  "+to_wstring(s.resources)+L"     Gold  "+to_wstring(s.gold),
              720,140+poolHeight-41,296,36,18,muted,true);

        const float goals=height-396;
        box(712,goals,312,380,panel,line);
        label(L"OBJECTIVES",724,goals+4,288,35,18,gold,true);
        for (std::size_t i=0;i<s.goals.size();++i)
            goal(s.goals[i],731,goals+42+float(i)*111,L"COMMON "+to_wstring(i+1));
        if (s.secret) goal(*s.secret,731,goals+264,L"PRIVATE");
    }
};
} // namespace

void render(Gdiplus::Graphics& g, int width, int height, const Snapshot& s) {
    g.Clear(night);
    g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
    g.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAliasGridFit);
    const float scale=std::min(width/1040.f,height/1100.f);
    if (scale<=0) return;
    const float pageHeight=height/scale;
    g.TranslateTransform((width-1040*scale)/2,0.f);
    g.ScaleTransform(scale,scale);
    Painter p{g};
    p.label(L"Codex Naturalis",20,6,265,60,29,cream,true,false,true);
    if (s.stage!=Stage::Welcome)
        p.label(s.mode==GameMode::Solo ? L"SOLO" : L"MULTIPLAYER",290,10,132,50,16,muted,true);
    if (s.round) {
        p.label(L"Round "+std::to_wstring(s.round),427,10,116,50,20,gold,true);
        p.label(wide(s.active),550,10,270,50,23,cream,true);
    }
    p.label(s.last ? L"FINAL ROUND" : s.triggered ? L"FINAL ROUND NEXT" : L"CONSOLE INPUT",
            826,10,198,50,16,s.last || s.triggered ? gold : muted,true);
    if (s.stage==Stage::Results || !s.round || s.stage==Stage::Pass) {
        // Centre the existing setup and results artwork below the heading.
        g.TranslateTransform(520.f,(pageHeight+68)/2);
        g.ScaleTransform(.9f,.9f);
        g.TranslateTransform(-720.f,-450.f);
        if (s.stage==Stage::Results) p.finish(s);
        else p.opening(s);
    } else p.table(s,pageHeight);
}
} // namespace codex::monitor
