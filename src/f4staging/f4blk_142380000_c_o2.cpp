// src/f4staging/f4blk_142380000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14238c120
namespace f4m_14238c120 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_StrokerAA.cpp, StrokerAA::calcButtJoin
// src: PC_PDB_2019 0x14238c120

namespace Scaleform { namespace Render {

typedef float CoordType;

struct StrokeVertex { CoordType x, y, dist; };

class StrokerAA
{
public:
    struct WidthsType
    {
        CoordType solidWidthL, solidWidthR, solidWidth;
        CoordType totalWidthL, totalWidthR, totalWidth;
        CoordType widthCoeff, solidCoeffL, solidCoeffR;
        CoordType solidLimitL, solidLimitR, totalLimitL, totalLimitR;
        bool solidFlagL, solidFlagR, aaFlagL, aaFlagR, solidFlag, rightSideCalc;
    };

    struct JoinParamType
    {
        CoordType dx1SolidL, dy1SolidL, dx1SolidR, dy1SolidR;
        CoordType dx1TotalL, dy1TotalL, dx1TotalR, dy1TotalR;
    };

    void calcButtJoin(const StrokeVertex& v0, const StrokeVertex& v1, CoordType len,
                      const WidthsType& w);

private:
    unsigned addVertex(CoordType x, CoordType y, unsigned style, unsigned alpha = 1);
    void     addTriangle(unsigned v1, unsigned v2, unsigned v3);

    char         pad0[24];
    unsigned     StyleLeft;
    unsigned     StyleRight;
    char         pad1[152];
    unsigned     SolidL, SolidR, TotalL, TotalR;
};

void StrokerAA::calcButtJoin(const StrokeVertex& v0,
                             const StrokeVertex& v1,
                             CoordType len,
                             const WidthsType& w)
{
    CoordType dx = (v1.y - v0.y) / len;
    CoordType dy = (v0.x - v1.x) / len;

    JoinParamType p;
    p.dx1SolidL = dx * w.solidWidthL;
    p.dy1SolidL = dy * w.solidWidthL;
    p.dx1SolidR = dx * w.solidWidthR;
    p.dy1SolidR = dy * w.solidWidthR;
    p.dx1TotalL = dx * w.totalWidthL;
    p.dy1TotalL = dy * w.totalWidthL;
    p.dx1TotalR = dx * w.totalWidthR;
    p.dy1TotalR = dy * w.totalWidthR;

    unsigned newSolidL, newTotalL, newSolidR, newTotalR;

    newSolidL = addVertex(v1.x - p.dx1SolidL, v1.y - p.dy1SolidL, StyleLeft);
    newTotalL = w.aaFlagL ?
                addVertex(v1.x - p.dx1TotalL, v1.y - p.dy1TotalL, StyleLeft, 0) :
                newSolidL;

    newSolidR = w.solidFlag ?
                addVertex(v1.x + p.dx1SolidR, v1.y + p.dy1SolidR, StyleRight) :
                newSolidL;

    newTotalR = w.aaFlagR ?
                addVertex(v1.x + p.dx1TotalR, v1.y + p.dy1TotalR, StyleRight, 0) :
                newSolidR;

    if (w.solidFlagL || w.solidFlagR)
    {
        addTriangle(SolidL, newSolidR, newSolidL);
        addTriangle(SolidL, SolidR, newSolidR);
    }

    if (w.aaFlagL)
    {
        addTriangle(TotalL, SolidL, newSolidL);
        addTriangle(TotalL, newSolidL, newTotalL);
    }

    if (w.aaFlagR)
    {
        addTriangle(SolidR, newTotalR, newSolidR);
        addTriangle(SolidR, TotalR, newTotalR);
    }

    SolidL = newSolidL;
    TotalL = newTotalL;
    SolidR = newSolidR;
    TotalR = newTotalR;
}

}}
}   // namespace f4m_14238c120

// @f4 0x14238c4d0
namespace f4m_14238c4d0 {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned int u8;
};

void FUN_14238c570(Object*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);
void FUN_14238b200(Object*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);
unsigned __int64 FUN_14238d8d0(Object*, unsigned __int64, unsigned __int64, unsigned __int64);
unsigned __int64 FUN_14238ce90(Object*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

void FUN_14238c4d0(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5)
{
	FUN_14238c570(apThis, auiArg1, auiArg2, auiArg3, auiArg4, auiArg5);
	unsigned int v0 = apThis->u8;
	if ((int)v0 >= 0)
	{
	unsigned __int64 v1;
	if ((int)v0 > 1)
	{
	if (v0 != 2)
	{
	if (v0 == 3)
	{
	FUN_14238b200(apThis, auiArg1, auiArg4, auiArg5, v0);
	}
	return;
	}
	unsigned __int64 r2 = FUN_14238d8d0(apThis, auiArg1, auiArg4, auiArg5);
	v1 = r2;
	}
	else
	{
	unsigned __int64 r3 = FUN_14238ce90(apThis, auiArg1, auiArg4, auiArg5, v0);
	v1 = r3;
	}
	}
}
}   // namespace f4m_14238c4d0

// @f4 0x14238c570
namespace f4m_14238c570 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_StrokerAA.cpp, StrokerAA::calcJoinParam
// src: PC_PDB_2019 0x14238c570

extern "C" float sqrtf(float);
extern "C" double fabs(double);

namespace Scaleform { namespace Render {

typedef float CoordType;
typedef size_t UPInt;

struct StrokeVertex { CoordType x, y, dist; };

namespace Math2D {
bool FUN_142373780(CoordType ax, CoordType ay, CoordType bx, CoordType by,
                   CoordType cx, CoordType cy, CoordType dx, CoordType dy,
                   CoordType* x, CoordType* y, CoordType epsilon);
inline CoordType Distance(CoordType x1, CoordType y1, CoordType x2, CoordType y2)
{
    CoordType dx = x2 - x1;
    CoordType dy = y2 - y1;
    return sqrtf(dx * dx + dy * dy);
}
inline CoordType CrossProduct(CoordType x1, CoordType y1, CoordType x2, CoordType y2, CoordType x, CoordType y)
{
    return (x - x2)*(y2 - y1) - (y - y2)*(x2 - x1);
}
template<class V1, class V2, class V3>
inline CoordType CrossProduct(const V1& v1, const V2& v2, const V3& v)
{
    return (v.x - v2.x)*(v2.y - v1.y) - (v.y - v2.y)*(v2.x - v1.x);
}
}

class StrokerAA
{
public:
    struct WidthsType
    {
        CoordType solidWidthL;
        CoordType solidWidthR;
        CoordType solidWidth;
        CoordType totalWidthL;
        CoordType totalWidthR;
        CoordType totalWidth;
        CoordType widthCoeff;
        CoordType solidCoeffL;
        CoordType solidCoeffR;
        CoordType solidLimitL;
        CoordType solidLimitR;
        CoordType totalLimitL;
        CoordType totalLimitR;
        bool solidFlagL;
        bool solidFlagR;
        bool aaFlagL;
        bool aaFlagR;
        bool solidFlag;
        bool rightSideCalc;
    };
    struct JoinParamType
    {
        CoordType dx1SolidL;
        CoordType dy1SolidL;
        CoordType dx1TotalL;
        CoordType dy1TotalL;
        CoordType dx2SolidL;
        CoordType dy2SolidL;
        CoordType dx2TotalL;
        CoordType dy2TotalL;
        CoordType dx3SolidL;
        CoordType dy3SolidL;
        CoordType dx3TotalL;
        CoordType dy3TotalL;
        CoordType dx1SolidR;
        CoordType dy1SolidR;
        CoordType dx1TotalR;
        CoordType dy1TotalR;
        CoordType dx2SolidR;
        CoordType dy2SolidR;
        CoordType dx2TotalR;
        CoordType dy2TotalR;
        CoordType dx3SolidR;
        CoordType dy3SolidR;
        CoordType dx3TotalR;
        CoordType dy3TotalR;
        CoordType dbSolidL;
        CoordType dbTotalL;
        CoordType dbSolidR;
        CoordType dbTotalR;
        CoordType xMiterPrevL;
        CoordType yMiterPrevL;
        CoordType xMiterPrevR;
        CoordType yMiterPrevR;
        CoordType dMiterPrevL;
        CoordType dMiterPrevR;
        CoordType xMiterThisL;
        CoordType yMiterThisL;
        CoordType xMiterThisR;
        CoordType yMiterThisR;
        CoordType dMiterThisL;
        CoordType dMiterThisR;
        CoordType xMiterNextL;
        CoordType yMiterNextL;
        CoordType xMiterNextR;
        CoordType yMiterNextR;
        CoordType dMiterNextL;
        CoordType dMiterNextR;
        CoordType xSolidMiterL;
        CoordType ySolidMiterL;
        CoordType xSolidMiterR;
        CoordType ySolidMiterR;
        CoordType dSolidMiterL;
        CoordType dSolidMiterR;
        bool badMiterPrevL;
        bool badMiterPrevR;
        bool badMiterThisL;
        bool badMiterThisR;
        bool badMiterNextL;
        bool badMiterNextR;
        bool rightTurnPrev;
        bool rightTurnThis;
        bool rightTurnNext;
        bool overlapPrev;
        bool overlapThis;
    };
    void calcJoinParam(const StrokeVertex& v1, const StrokeVertex& v2, const StrokeVertex& v3,
                       const WidthsType& w, JoinParamType& p);
    static bool FUN_14238a9a0(CoordType ax, CoordType ay, CoordType bx, CoordType by,
                              CoordType cx, CoordType cy, CoordType dx, CoordType dy,
                              CoordType epsilon);
private:
    void* vfptr;
    unsigned LineJoin;
    unsigned StartLineCap;
    unsigned EndLineCap;
    CoordType MiterLimit;
    unsigned StyleLeft;
    unsigned StyleRight;
    CoordType WidthLeft;
    CoordType WidthRight;
    CoordType AaWidthLeft;
    CoordType AaWidthRight;
    CoordType Tolerance;
    CoordType IntersectionEpsilon;
};

void StrokerAA::calcJoinParam(const StrokeVertex& v1,
                              const StrokeVertex& v2,
                              const StrokeVertex& v3,
                              const WidthsType& w,
                              JoinParamType& p)
{
    // Shift dx2->dx1 and dx3->dx2, etc
    //-------------------
    p.dx1SolidL = p.dx2SolidL;
    p.dy1SolidL = p.dy2SolidL;
    p.dx1SolidR = p.dx2SolidR;
    p.dy1SolidR = p.dy2SolidR;

    p.dx1TotalL = p.dx2TotalL;
    p.dy1TotalL = p.dy2TotalL;
    p.dx1TotalR = p.dx2TotalR;
    p.dy1TotalR = p.dy2TotalR;

    p.dx2SolidL = p.dx3SolidL;
    p.dy2SolidL = p.dy3SolidL;
    p.dx2SolidR = p.dx3SolidR;
    p.dy2SolidR = p.dy3SolidR;

    p.dx2TotalL = p.dx3TotalL;
    p.dy2TotalL = p.dy3TotalL;
    p.dx2TotalR = p.dx3TotalR;
    p.dy2TotalR = p.dy3TotalR;

    // Calculate new dx3, etc
    //-------------------
    CoordType dx = (v3.y - v2.y) / v2.dist;
    CoordType dy = (v2.x - v3.x) / v2.dist;
    p.dx3SolidL = dx * w.solidWidthL;
    p.dy3SolidL = dy * w.solidWidthL;
    p.dx3SolidR = dx * w.solidWidthR;
    p.dy3SolidR = dy * w.solidWidthR;

    p.dx3TotalL = dx * w.totalWidthL;
    p.dy3TotalL = dy * w.totalWidthL;
    p.dx3TotalR = dx * w.totalWidthR;
    p.dy3TotalR = dy * w.totalWidthR;

    // Shift This->Prev
    //-------------------
    p.xMiterPrevL = p.xMiterThisL;
    p.yMiterPrevL = p.yMiterThisL;
    p.xMiterPrevR = p.xMiterThisR;
    p.yMiterPrevR = p.yMiterThisR;
    p.dMiterPrevL = p.dMiterThisL;
    p.dMiterPrevR = p.dMiterThisR;

    p.xMiterThisL = p.xMiterNextL;
    p.yMiterThisL = p.yMiterNextL;
    p.xMiterThisR = p.xMiterNextR;
    p.yMiterThisR = p.yMiterNextR;
    p.dMiterThisL = p.dMiterNextL;
    p.dMiterThisR = p.dMiterNextR;

    p.badMiterPrevL = p.badMiterThisL;
    p.badMiterPrevR = p.badMiterThisR;
    p.badMiterThisL = p.badMiterNextL;
    p.badMiterThisR = p.badMiterNextR;

    // Estimate intersection epsilon. Not quite correct, but fair.
    //-------------------
    CoordType epsilon = (v2.dist + v3.dist) * IntersectionEpsilon;
    bool intersectionFailed = true;

    // Calculate the intersection points and other values
    //-------------------
    if(w.rightSideCalc)
    {
        // Calculate the distance between the bevel midpoint and v1.
        // "db" refers to "distance bevel"
        //-------------------
        dx = (p.dx1TotalR + p.dx2TotalR) / 2;
        dy = (p.dy1TotalR + p.dy2TotalR) / 2;
        p.dbTotalR = sqrtf(dx * dx + dy * dy);
        p.dbSolidR = p.dbTotalR * w.solidCoeffR;
        p.dbTotalL = p.dbTotalR * w.widthCoeff;
        p.dbSolidL = p.dbTotalL * w.solidCoeffL;

        if(Math2D::FUN_142373780(v1.x + p.dx2TotalR, v1.y + p.dy2TotalR,
                                v2.x + p.dx2TotalR, v2.y + p.dy2TotalR,
                                v2.x + p.dx3TotalR, v2.y + p.dy3TotalR,
                                v3.x + p.dx3TotalR, v3.y + p.dy3TotalR,
                                &p.xMiterNextR, &p.yMiterNextR, epsilon))
        {
            p.dMiterNextR = Math2D::Distance(v2.x, v2.y,
                                             p.xMiterNextR,
                                             p.yMiterNextR);
            p.dMiterNextL = p.dMiterNextR * w.widthCoeff;
            p.xMiterNextL = v2.x - (p.xMiterNextR - v2.x) * w.widthCoeff;
            p.yMiterNextL = v2.y - (p.yMiterNextR - v2.y) * w.widthCoeff;
            intersectionFailed = p.badMiterNextL = p.badMiterNextR = false;
        }
    }
    else
    {
        // Calculate the distance between the bevel midpoint and v1.
        // "db" refers to "distance bevel"
        //-------------------
        dx = (p.dx1TotalL + p.dx2TotalL) / 2;
        dy = (p.dy1TotalL + p.dy2TotalL) / 2;
        p.dbTotalL = sqrtf(dx * dx + dy * dy);
        p.dbSolidL = p.dbTotalL * w.solidCoeffL;
        p.dbTotalR = p.dbTotalL * w.widthCoeff;
        p.dbSolidR = p.dbTotalR * w.solidCoeffR;

        if(Math2D::FUN_142373780(v1.x - p.dx2TotalL, v1.y - p.dy2TotalL,
                                v2.x - p.dx2TotalL, v2.y - p.dy2TotalL,
                                v2.x - p.dx3TotalL, v2.y - p.dy3TotalL,
                                v3.x - p.dx3TotalL, v3.y - p.dy3TotalL,
                                &p.xMiterNextL, &p.yMiterNextL, epsilon))
        {
            p.dMiterNextL = Math2D::Distance(v2.x, v2.y, p.xMiterNextL, p.yMiterNextL);
            p.dMiterNextR = p.dMiterNextL * w.widthCoeff;
            p.xMiterNextR = v2.x - (p.xMiterNextL - v2.x) * w.widthCoeff;
            p.yMiterNextR = v2.y - (p.yMiterNextL - v2.y) * w.widthCoeff;
            intersectionFailed = p.badMiterNextL = p.badMiterNextR = false;
        }
    }

    p.rightTurnPrev = p.rightTurnThis;
    p.rightTurnThis = p.rightTurnNext;
    p.rightTurnNext = Math2D::CrossProduct(v1, v2, v3) > 0;

    if(intersectionFailed)
    {
        // CalcIntersection failed. Collinear case
        //---------------
        dx = w.rightSideCalc ? v2.x + p.dx2TotalR : v2.x - p.dx2TotalL;
        dy = w.rightSideCalc ? v2.y + p.dy2TotalR : v2.y - p.dy2TotalL;
        if((Math2D::CrossProduct(v1.x, v1.y, v2.x, v2.y, dx, dy) < 0) ==
           (Math2D::CrossProduct(v2.x, v2.y, v3.x, v3.y, dx, dy) < 0))
        {
            p.xMiterNextL = v2.x - p.dx2TotalL;
            p.yMiterNextL = v2.y - p.dy2TotalL;
            p.dMiterNextL = w.totalLimitL;
            p.xMiterNextR = v2.x + p.dx2TotalR;
            p.yMiterNextR = v2.y + p.dy2TotalR;
            p.dMiterNextR = w.totalLimitR;
            p.badMiterNextL = p.badMiterNextR = false;
        }
        else
        {
            dx = v2.x - (v1.x + v3.x) / 2;
            dy = v2.y - (v1.y + v3.y) / 2;
            if(p.rightTurnNext)
            {
                p.xMiterNextR = v2.x + p.dx2TotalR;
                p.yMiterNextR = v2.y + p.dy2TotalR;
                p.dMiterNextR = w.totalLimitR;
                p.badMiterNextR = true;
                p.xMiterNextL = v2.x + dx * 1024;
                p.yMiterNextL = v2.y + dy * 1024;
                p.dMiterNextL = Math2D::Distance(v2.x, v2.y, p.xMiterNextL, p.yMiterNextL);
                p.badMiterNextL = false;
            }
            else
            {
                p.xMiterNextL = v2.x - p.dx2TotalL;
                p.yMiterNextL = v2.y - p.dy2TotalL;
                p.dMiterNextL = w.totalLimitL;
                p.badMiterNextL = true;
                p.xMiterNextR = v2.x + dx * 1024;
                p.yMiterNextR = v2.y + dy * 1024;
                p.dMiterNextR = Math2D::Distance(v2.x, v2.y, p.xMiterNextR, p.yMiterNextR);
                p.badMiterNextR = false;
            }
        }
    }

    p.overlapPrev = p.overlapThis;
    p.overlapThis = p.rightTurnThis ? p.badMiterThisR : p.badMiterThisL;

    if(!p.overlapThis)
    {
        p.overlapThis = FUN_14238a9a0(p.xMiterThisL, p.yMiterThisL,
                                        p.xMiterThisR, p.yMiterThisR,
                                        p.xMiterNextL, p.yMiterNextL,
                                        p.xMiterNextR, p.yMiterNextR, 
                                        epsilon);
    }

    p.xSolidMiterL = v1.x + (p.xMiterThisL - v1.x) * w.solidCoeffL;
    p.ySolidMiterL = v1.y + (p.yMiterThisL - v1.y) * w.solidCoeffL;
    p.xSolidMiterR = v1.x + (p.xMiterThisR - v1.x) * w.solidCoeffR;
    p.ySolidMiterR = v1.y + (p.yMiterThisR - v1.y) * w.solidCoeffR;
    p.dSolidMiterL = p.dMiterThisL * w.solidCoeffL;
    p.dSolidMiterR = p.dMiterThisR * w.solidCoeffR;
}

}}
}   // namespace f4m_14238c570

// @f4 0x14238ce90
namespace f4m_14238ce90 {
// Scaleform::Render::StrokerAA::calcMiterJoin
// src: PDB 1.10.155 (0x14238ce90)

namespace Scaleform {
namespace Render {

struct StrokeVertex
{
    float x;   // +0x00
    float y;   // +0x04
};

namespace StrokerTypes {

enum LineJoinType : unsigned int
{
    LineJoin_None,
    LineJoin_Miter,
    LineJoin_Bevel,
    LineJoin_Round
};

} // namespace StrokerTypes

class StrokerAA
{
public:
    struct WidthsType
    {
        uint8_t unk00[0x1c];   // +0x00
        float   f1c;           // +0x1c
        float   f20;           // +0x20
        uint8_t unk24[0x08];   // +0x24
        float   f2c;           // +0x2c
        float   f30;           // +0x30
        bool    f34;           // +0x34
        bool    f35;           // +0x35
        bool    f36;           // +0x36
        bool    f37;           // +0x37
        bool    f38;           // +0x38
    };

    struct JoinParamType
    {
        uint8_t unk00[0x08];   // +0x00
        float   f08;           // +0x08
        float   f0c;           // +0x0c
        float   f10;           // +0x10
        float   f14;           // +0x14
        float   f18;           // +0x18
        float   f1c;           // +0x1c
        uint8_t unk20[0x18];   // +0x20
        float   f38;           // +0x38
        float   f3c;           // +0x3c
        float   f40;           // +0x40
        float   f44;           // +0x44
        float   f48;           // +0x48
        float   f4c;           // +0x4c
        uint8_t unk50[0x38];   // +0x50
        float   f88;           // +0x88
        float   f8c;           // +0x8c
        float   f90;           // +0x90
        float   f94;           // +0x94
        float   f98;           // +0x98
        float   f9c;           // +0x9c
        uint8_t unkA0[0x37];   // +0xa0
        bool    fD7;           // +0xd7
        uint8_t unkD8;         // +0xd8
        bool    fD9;           // +0xd9
        bool    fDA;           // +0xda
    };

    void calcMiterJoin(const StrokeVertex& v, const WidthsType& w,
                       const JoinParamType& jp, StrokerTypes::LineJoinType joinType);

private:
    unsigned int addVertex(float x, float y, unsigned int a, unsigned int b);
    void addTriangle(unsigned int a, unsigned int b, unsigned int c);
    void calcBevelJoin(const StrokeVertex& v, const WidthsType& w,
                       const JoinParamType& jp, StrokerTypes::LineJoinType joinType);

    uint8_t      unk00[0x18];  // +0x00
    unsigned int m18;          // +0x18
    unsigned int m1c;          // +0x1c
    uint8_t      unk20[0x98];  // +0x20
    unsigned int mB8;          // +0xb8
    unsigned int mBC;          // +0xbc
    unsigned int mC0;          // +0xc0
    unsigned int mC4;          // +0xc4
};

void StrokerAA::calcMiterJoin(const StrokeVertex& v, const WidthsType& w,
                              const JoinParamType& jp, StrokerTypes::LineJoinType joinType)
{
    const bool b = jp.fD9 | jp.fDA;

    float x1, y1, x2, y2;
    float ax, ay, bx, by;

    if (jp.fD7)
    {
        ax = jp.f88;
        ay = jp.f8c;
        x1 = (ax - v.x) * w.f1c + v.x;
        y1 = (ay - v.y) * w.f1c + v.y;
        if (jp.f98 > w.f2c && joinType <= 1)
        {
            calcBevelJoin(v, w, jp, joinType);
            return;
        }
        bx = b ? v.x + jp.f38 : jp.f90;
        by = b ? v.y + jp.f3c : jp.f94;
        x2 = (bx - v.x) * w.f20 + v.x;
        y2 = (by - v.y) * w.f20 + v.y;
    }
    else
    {
        bx = jp.f90;
        by = jp.f94;
        x2 = (bx - v.x) * w.f20 + v.x;
        y2 = (by - v.y) * w.f20 + v.y;
        if (jp.f9c > w.f30 && joinType <= 1)
        {
            calcBevelJoin(v, w, jp, joinType);
            return;
        }
        ax = b ? v.x - jp.f08 : jp.f88;
        ay = b ? v.y - jp.f0c : jp.f8c;
        x1 = (ax - v.x) * w.f1c + v.x;
        y1 = (ay - v.y) * w.f1c + v.y;
    }

    unsigned int i = addVertex(x1, y1, m18, 1);
    unsigned int j = w.f36 ? addVertex(ax, ay, m18, 0) : i;
    unsigned int k = w.f38 ? addVertex(x2, y2, m1c, 1) : i;
    unsigned int l = w.f37 ? addVertex(bx, by, m1c, 0) : k;

    if (w.f34 || w.f35)
    {
        addTriangle(mB8, k, i);
        addTriangle(mB8, mBC, k);
    }
    if (w.f36)
    {
        addTriangle(mC0, mB8, i);
        addTriangle(mC0, i, j);
    }
    if (w.f37)
    {
        addTriangle(mBC, l, k);
        addTriangle(mBC, mC4, l);
    }

    mC4 = l;
    mC0 = j;
    mB8 = i;
    mBC = k;

    if (b)
    {
        if (jp.fD7)
        {
            mBC = addVertex(jp.f40 + v.x, jp.f44 + v.y, m1c, 1);
            if (w.f37)
                k = addVertex(jp.f48 + v.x, jp.f4c + v.y, m1c, 0);
            mC4 = k;
        }
        else
        {
            mB8 = addVertex(v.x - jp.f10, v.y - jp.f14, m18, 1);
            if (w.f36)
                i = addVertex(v.x - jp.f18, v.y - jp.f1c, m18, 0);
            mC0 = i;
        }
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14238ce90
