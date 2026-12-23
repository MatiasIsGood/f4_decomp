// src/f4staging/f4blk_142380000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x14238b020
namespace f4m_14238b020 {
namespace Scaleform { namespace Render {

struct TessBase { char pad00[8]; };
struct StrokerTypes {};

template <class T, unsigned S, unsigned PageSize>
class ArrayPaged
{
public:
    void PushBack(const T& val)
    {
        size_t pageIdx = Size >> 4;
        if (pageIdx >= NumPages)
            allocPage(pageIdx);
        Pages[pageIdx][Size & 15] = val;
        ++Size;
    }
    size_t GetSize() const { return Size; }

private:
    void allocPage(size_t pageIdx);

    size_t MaxPages;        // 0x00
    size_t Size;            // 0x08
    size_t NumPages;        // 0x10
    size_t Reserved;        // 0x18
    T** Pages;              // 0x20
};

class StrokerAA : public TessBase
{
public:
    struct VertexType
    {
        float x, y;
        unsigned short style, alpha;
    };

    unsigned int addVertex(float x, float y, unsigned int style, unsigned int alpha);

    char pad08[0x68 - 8 - 0x8 + 0x8];
    ArrayPaged<VertexType, 4, 16> Vertices;     // 0x68
    char pad90[216 - 0x68 - 40];
};

// src: PC_PDB_2019 0x14238b020
unsigned int StrokerAA::addVertex(float x, float y, unsigned int style, unsigned int alpha)
{
    VertexType v;
    v.x = x;
    v.y = y;
    v.style = (unsigned short)style;
    v.alpha = (unsigned short)alpha;
    Vertices.PushBack(v);
    return (unsigned int)Vertices.GetSize() - 1;
}


}}
}   // namespace f4m_14238b020

// @f4 0x14238b0c0
namespace f4m_14238b0c0 {
extern void* FUN_14207ffe0(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSizeC0_14238b0c0(uintptr_t* fields, size_t index) {
    if (index >= fields[3]) {
        if (fields[4]) {
            void* table = FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 16 * fields[3]);
            memcpy(table, reinterpret_cast<const void*>(fields[4]), 8 * fields[2]);
            fields[4] = reinterpret_cast<uintptr_t>(table);
            fields[3] *= 2;
        } else {
            fields[3] = 0x10;
            fields[4] = reinterpret_cast<uintptr_t>(FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 0x80));
        }
    }
    void* entry = FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 0xc0);
    reinterpret_cast<void**>(fields[4])[index] = entry;
    ++fields[2];
}
}   // namespace f4m_14238b0c0

// @f4 0x14238b160
namespace f4m_14238b160 {
extern void* FUN_14207ffe0(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSizeC0_14238b160(uintptr_t* fields, size_t index) {
    if (index >= fields[3]) {
        if (fields[4]) {
            void* table = FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 16 * fields[3]);
            memcpy(table, reinterpret_cast<const void*>(fields[4]), 8 * fields[2]);
            fields[4] = reinterpret_cast<uintptr_t>(table);
            fields[3] *= 2;
        } else {
            fields[3] = 0x10;
            fields[4] = reinterpret_cast<uintptr_t>(FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 0x80));
        }
    }
    void* entry = FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 0xc0);
    reinterpret_cast<void**>(fields[4])[index] = entry;
    ++fields[2];
}
}   // namespace f4m_14238b160

// @f4 0x14238b200
namespace f4m_14238b200 {
struct Point { float x, y; };
struct StrokeWidths {
    float solidWidth[2], totalWidth;
    float aaWidth[2], totalAA, halfWidth;
    float ratio[2], solidLimit[2], aaLimit[2];
    bool solid[2], fringe[2], separateStyles;
};
struct EdgeOffsets { Point solid, fringe, nextSolid, nextFringe; Point edge; Point normal; };
struct Join {
    EdgeOffsets side[2];
    float solidDistance[4], cornerState[6];
    Point fringePoint[2]; float fringeLength[2]; Point construction[3];
    Point solidPoint[2]; float solidLength[2]; unsigned short joinState;
    bool cornerFlags[5], leftTurn, transition, splitStart, splitEnd;
};
struct Stroker {
    void* pathState[3]; unsigned style[2]; float strokeState[4]; float tolerance;
    unsigned char tessellationState[0x84]; unsigned solidVertex[2], fringeVertex[2];
};
unsigned FUN_14238b020(Stroker*, float, float, unsigned, unsigned);
void FUN_14238afa0(Stroker*, unsigned, unsigned, unsigned);
static inline float Interpolate(float start, float end, float factor) {
    return (end - start) * factor + start;
}
static inline float Span(float end, float start) {
    float delta = end - start;
    return delta == 0.0f ? 1.0f : delta;
}
// Builds the solid and antialiased triangles of a stroke join.
// src: reasoned from mirrored edge offsets and triangle winding
void FUN_14238b200(Stroker* stroker, const Point* vertex, const StrokeWidths* widths, const Join* join, int mode) {
    float coreFactor = 0.0f, fringeFactor = 0.0f;
    bool split = join->splitStart | join->splitEnd;
    if (join->leftTurn) {
        float edgeX, edgeY;
        if (split) {
            edgeX = (join->side[1].fringe.x + vertex->x);
            edgeY = (join->side[1].fringe.y + vertex->y);
        } else {
            edgeX = join->fringePoint[1].x;
            edgeY = join->fringePoint[1].y;
        }
        float solidX = Interpolate(vertex->x, edgeX, widths->ratio[1]);
        float solidY = Interpolate(vertex->y, edgeY, widths->ratio[1]);
        unsigned core;
        if (mode == 0) {
            float inner = join->solidDistance[0];
            float span = Span(join->solidLength[0], inner);
            float excess = widths->aaLimit[0] - inner - widths->aaWidth[0] + widths->solidWidth[0];
            if (excess > span) excess = span;
            coreFactor = (widths->solidLimit[0] - inner + excess) / (2 * span);
            float fringe = join->solidDistance[1];
            float fringeSpan = join->fringeLength[0] - fringe;
            if (fringeSpan == 0.0f) fringeSpan = 1.0f;
            fringeFactor = (widths->solidLimit[0] - fringe + widths->aaWidth[0] - widths->solidWidth[0] +
                (widths->aaLimit[0] - fringe)) / (2 * fringeSpan);
            float startX = (vertex->x - join->side[0].solid.x);
            float startY = (vertex->y - join->side[0].solid.y);
            core = FUN_14238b020(stroker,
                Interpolate(startX, join->solidPoint[0].x, coreFactor),
                Interpolate(startY, join->solidPoint[0].y, coreFactor), stroker->style[0], 1);
        } else {
            core = FUN_14238b020(stroker,
                (vertex->x - join->side[0].solid.x),
                (vertex->y - join->side[0].solid.y), stroker->style[0], 1);
            float fringe = join->solidDistance[1];
            float fringeSpan = join->fringeLength[0] - fringe;
            if (fringeSpan == 0.0f) fringeSpan = 1.0f;
            fringeFactor = (join->solidDistance[0] + widths->aaWidth[0] - widths->solidWidth[0] - fringe) /
                fringeSpan;
        }
        unsigned fringe;
        if (widths->fringe[0]) {
            float startX = (vertex->x - join->side[0].fringe.x);
            float startY = (vertex->y - join->side[0].fringe.y);
            fringe = FUN_14238b020(stroker,
                Interpolate(startX, join->fringePoint[0].x, fringeFactor),
                Interpolate(startY, join->fringePoint[0].y, fringeFactor), stroker->style[0], 0);
        } else {
            fringe = core;
        }
        unsigned opposite = widths->separateStyles ? FUN_14238b020(stroker, solidX, solidY, stroker->style[1], 1) : core;
        unsigned oppositeFringe = widths->fringe[1] ? FUN_14238b020(stroker,
            edgeX, edgeY, stroker->style[1], 0) : opposite;
        if (widths->solid[0] || widths->solid[1]) {
            FUN_14238afa0(stroker, stroker->solidVertex[0], opposite, core);
            FUN_14238afa0(stroker, stroker->solidVertex[0], stroker->solidVertex[1], opposite);
        }
        if (widths->fringe[0]) {
            FUN_14238afa0(stroker, stroker->fringeVertex[0], stroker->solidVertex[0], core);
            FUN_14238afa0(stroker, stroker->fringeVertex[0], core, fringe);
        }
        if (widths->fringe[1]) {
            FUN_14238afa0(stroker, stroker->solidVertex[1], oppositeFringe, opposite);
            FUN_14238afa0(stroker, stroker->solidVertex[1], stroker->fringeVertex[1], oppositeFringe);
        }
        stroker->solidVertex[0] = core;
        stroker->solidVertex[1] = opposite;
        stroker->fringeVertex[1] = oppositeFringe;
        stroker->fringeVertex[0] = fringe;
        if (split) {
            stroker->solidVertex[1] = FUN_14238b020(stroker,
                (join->side[1].nextSolid.x + vertex->x), (join->side[1].nextSolid.y + vertex->y), stroker->style[1], 1);
            stroker->fringeVertex[1] = widths->fringe[1] ? FUN_14238b020(stroker,
                (join->side[1].nextFringe.x + vertex->x), (join->side[1].nextFringe.y + vertex->y), stroker->style[1], 0) : opposite;
        }
        if (widths->aaWidth[0] - join->solidDistance[1] > stroker->tolerance * 0.25f * 0.25f) {
            if (widths->separateStyles) {
                if (mode == 0) {
                    float startX = (vertex->x - join->side[0].nextSolid.x);
                    float startY = (vertex->y - join->side[0].nextSolid.y);
                    core = FUN_14238b020(stroker,
                        Interpolate(startX, join->solidPoint[0].x, coreFactor),
                        Interpolate(startY, join->solidPoint[0].y, coreFactor), stroker->style[0], 1);
                } else {
                    core = FUN_14238b020(stroker,
                        (vertex->x - join->side[0].nextSolid.x), (vertex->y - join->side[0].nextSolid.y), stroker->style[0], 1);
                }
            }
            if (widths->fringe[0]) {
                float startX = (vertex->x - join->side[0].nextFringe.x);
                float startY = (vertex->y - join->side[0].nextFringe.y);
                fringe = FUN_14238b020(stroker,
                    Interpolate(startX, join->fringePoint[0].x, fringeFactor),
                    Interpolate(startY, join->fringePoint[0].y, fringeFactor), stroker->style[0], 0);
            } else {
                fringe = core;
            }
            if (widths->solid[0]) FUN_14238afa0(stroker, stroker->solidVertex[1], core, stroker->solidVertex[0]);
            if (widths->fringe[0]) {
                FUN_14238afa0(stroker, stroker->solidVertex[0], core, stroker->fringeVertex[0]);
                FUN_14238afa0(stroker, stroker->fringeVertex[0], core, fringe);
            }
            stroker->solidVertex[0] = core;
            stroker->fringeVertex[0] = fringe;
        }
    } else {
        float edgeX, edgeY;
        if (split) {
            edgeX = (vertex->x - join->side[0].fringe.x);
            edgeY = (vertex->y - join->side[0].fringe.y);
        } else {
            edgeX = join->fringePoint[0].x;
            edgeY = join->fringePoint[0].y;
        }
        float solidX = Interpolate(vertex->x, edgeX, widths->ratio[0]);
        float solidY = Interpolate(vertex->y, edgeY, widths->ratio[0]);
        unsigned core;
        if (mode == 0) {
            float inner = join->solidDistance[2];
            float span = Span(join->solidLength[1], inner);
            float excess = widths->aaLimit[1] - inner - widths->aaWidth[1] + widths->solidWidth[1];
            if (excess > span) excess = span;
            coreFactor = (widths->solidLimit[1] - inner + excess) / (2 * span);
            float fringe = join->solidDistance[3];
            float fringeSpan = join->fringeLength[1] - fringe;
            if (fringeSpan == 0.0f) fringeSpan = 1.0f;
            fringeFactor = (widths->solidLimit[1] - fringe + widths->aaWidth[1] - widths->solidWidth[1] +
                (widths->aaLimit[1] - fringe)) / (2 * fringeSpan);
            float startX = (join->side[1].solid.x + vertex->x);
            float startY = (join->side[1].solid.y + vertex->y);
            core = FUN_14238b020(stroker,
                Interpolate(startX, join->solidPoint[1].x, coreFactor),
                Interpolate(startY, join->solidPoint[1].y, coreFactor), stroker->style[1], 1);
        } else {
            core = FUN_14238b020(stroker,
                (join->side[1].solid.x + vertex->x),
                (join->side[1].solid.y + vertex->y), stroker->style[1], 1);
            float fringe = join->solidDistance[3];
            float fringeSpan = join->fringeLength[1] - fringe;
            if (fringeSpan == 0.0f) fringeSpan = 1.0f;
            fringeFactor = (join->solidDistance[2] + widths->aaWidth[1] - widths->solidWidth[1] - fringe) /
                fringeSpan;
        }
        unsigned fringe;
        if (widths->fringe[1]) {
            float startX = (join->side[1].fringe.x + vertex->x);
            float startY = (join->side[1].fringe.y + vertex->y);
            fringe = FUN_14238b020(stroker,
                Interpolate(startX, join->fringePoint[1].x, fringeFactor),
                Interpolate(startY, join->fringePoint[1].y, fringeFactor), stroker->style[1], 0);
        } else {
            fringe = core;
        }
        unsigned opposite = widths->separateStyles ? FUN_14238b020(stroker, solidX, solidY, stroker->style[0], 1) : core;
        unsigned oppositeFringe = widths->fringe[0] ? FUN_14238b020(stroker,
            edgeX, edgeY, stroker->style[0], 0) : opposite;
        if (widths->solid[0] || widths->solid[1]) {
            FUN_14238afa0(stroker, stroker->solidVertex[1], core, opposite);
            FUN_14238afa0(stroker, stroker->solidVertex[1], opposite, stroker->solidVertex[0]);
        }
        if (widths->fringe[1]) {
            FUN_14238afa0(stroker, stroker->fringeVertex[1], core, stroker->solidVertex[1]);
            FUN_14238afa0(stroker, stroker->fringeVertex[1], fringe, core);
        }
        if (widths->fringe[0]) {
            FUN_14238afa0(stroker, stroker->solidVertex[0], opposite, oppositeFringe);
            FUN_14238afa0(stroker, stroker->solidVertex[0], oppositeFringe, stroker->fringeVertex[0]);
        }
        stroker->solidVertex[0] = opposite;
        stroker->fringeVertex[0] = oppositeFringe;
        stroker->solidVertex[1] = core;
        stroker->fringeVertex[1] = fringe;
        if (split) {
            stroker->solidVertex[0] = FUN_14238b020(stroker,
                (vertex->x - join->side[0].nextSolid.x), (vertex->y - join->side[0].nextSolid.y), stroker->style[0], 1);
            stroker->fringeVertex[0] = widths->fringe[0] ? FUN_14238b020(stroker,
                (vertex->x - join->side[0].nextFringe.x), (vertex->y - join->side[0].nextFringe.y), stroker->style[0], 0) : opposite;
        }
        if (widths->aaWidth[1] - join->solidDistance[3] > stroker->tolerance * 0.25f * 0.25f) {
            if (widths->separateStyles) {
                if (mode == 0) {
                    float startX = (join->side[1].nextSolid.x + vertex->x);
                    float startY = (join->side[1].nextSolid.y + vertex->y);
                    core = FUN_14238b020(stroker,
                        Interpolate(startX, join->solidPoint[1].x, coreFactor),
                        Interpolate(startY, join->solidPoint[1].y, coreFactor), stroker->style[1], 1);
                } else {
                    core = FUN_14238b020(stroker,
                        (join->side[1].nextSolid.x + vertex->x), (join->side[1].nextSolid.y + vertex->y), stroker->style[1], 1);
                }
            }
            if (widths->fringe[1]) {
                float startX = (join->side[1].nextFringe.x + vertex->x);
                float startY = (join->side[1].nextFringe.y + vertex->y);
                fringe = FUN_14238b020(stroker,
                    Interpolate(startX, join->fringePoint[1].x, fringeFactor),
                    Interpolate(startY, join->fringePoint[1].y, fringeFactor), stroker->style[1], 0);
            } else {
                fringe = core;
            }
            if (widths->solid[1]) FUN_14238afa0(stroker, stroker->solidVertex[0], stroker->solidVertex[1], core);
            if (widths->fringe[1]) {
                FUN_14238afa0(stroker, stroker->solidVertex[1], stroker->fringeVertex[1], core);
                FUN_14238afa0(stroker, stroker->fringeVertex[1], fringe, core);
            }
            stroker->solidVertex[1] = core;
            stroker->fringeVertex[1] = fringe;
        }
    }
}
}   // namespace f4m_14238b200

// @f4 0x14238bcc0
namespace f4m_14238bcc0 {
namespace Scaleform {
namespace Render {

// src: PDB 1.10.155
struct StrokeVertex
{
    float x;
    float y;
    float dist;
};

// src: PDB 1.10.155
struct WidthsType
{
    float solidWidthL;
    float solidWidthR;
    float solidWidth;
    float totalWidthL;
    float totalWidthR;
    float totalWidth;
    float widthCoeff;
    float solidCoeffL;
    float solidCoeffR;
    float solidLimitL;
    float solidLimitR;
    float totalLimitL;
    float totalLimitR;
    bool solidFlagL;
    bool solidFlagR;
    bool aaFlagL;
    bool aaFlagR;
    bool solidFlag;
    bool rightSideCalc;
};

// src: PDB 1.10.155
class StrokerAA
{
public:
    char unknown00[0x18];
    unsigned int StyleLeft;
    unsigned int StyleRight;
    char unknown20[0x98];
    unsigned int SolidL;
    unsigned int SolidR;
    unsigned int TotalL;
    unsigned int TotalR;

    void calcButtCap(const StrokeVertex& v0, const StrokeVertex& v1,
                     float len, const WidthsType& w, bool endFlag);

private:
    unsigned int addVertex(float x, float y, unsigned int style, unsigned int alpha);
    void addTriangle(unsigned int v1, unsigned int v2, unsigned int v3);
};

} // namespace Render
} // namespace Scaleform

extern "C" const float DAT_142c4b1a0;

template <class T>
static inline void SwapElements(T& a, T& b)
{
    T temp = a;
    a = b;
    b = temp;
}

// Scaleform::Render::StrokerAA::calcButtCap  // src: PC_PDB_2019 0x14238bcc0
void Scaleform::Render::StrokerAA::calcButtCap(
    const Scaleform::Render::StrokeVertex& v0,
    const Scaleform::Render::StrokeVertex& v1,
    float len,
    const Scaleform::Render::WidthsType& w,
    bool endFlag)
{
    float solidWidthL = endFlag ? w.solidWidthR : w.solidWidthL;
    float solidWidthR = endFlag ? w.solidWidthL : w.solidWidthR;
    float totalWidthL = endFlag ? w.totalWidthR : w.totalWidthL;
    float totalWidthR = endFlag ? w.totalWidthL : w.totalWidthR;

    float dx = (v1.y - v0.y) / len;
    float dy = (v0.x - v1.x) / len;

    float dxSolidL = dx * solidWidthL;
    float dySolidL = dy * solidWidthL;

    float dxSolidR = dx * solidWidthR;
    float dySolidR = dy * solidWidthR;

    float dxTotalL = dx * totalWidthL;
    float dyTotalL = dy * totalWidthL;

    float dxTotalR = dx * totalWidthR;
    float dyTotalR = dy * totalWidthR;

    dx = ((dyTotalL - dySolidL) + (dyTotalR - dySolidR)) * 0.5f;
    dy = ((dxSolidL - dxTotalL) + (dxSolidR - dxTotalR)) * 0.5f;

    unsigned buttSolidL = 0, buttSolidR = 0;
    unsigned buttTotalL = 0, buttTotalR = 0;

    bool aaFlagL = endFlag ? w.aaFlagR : w.aaFlagL;
    bool aaFlagR = endFlag ? w.aaFlagL : w.aaFlagR;

    if (w.aaFlagL || w.aaFlagR)
    {
        buttSolidL = addVertex(v0.x - dxSolidL + dx, v0.y - dySolidL + dy, StyleLeft, 0);
        buttSolidR = w.solidFlag ?
                     addVertex(v0.x + dxSolidR + dx, v0.y + dySolidR + dy, StyleRight, 0) :
                     buttSolidL;

        buttTotalL = aaFlagL ?
                     addVertex(v0.x - dxTotalL + dx, v0.y - dyTotalL + dy, StyleLeft, 0) :
                     buttSolidL;

        buttTotalR = aaFlagR ?
                     addVertex(v0.x + dxTotalR + dx, v0.y + dyTotalR + dy, StyleRight, 0) :
                     buttSolidR;
    }

    if (!endFlag)
    {
        SolidL = addVertex(v0.x - dxSolidL, v0.y - dySolidL, StyleLeft, 1);
        TotalL = w.aaFlagL ?
                   addVertex(v0.x - dxTotalL, v0.y - dyTotalL, StyleLeft, 0) :
                   SolidL;

        SolidR = w.solidFlag ?
                   addVertex(v0.x + dxSolidR, v0.y + dySolidR, StyleRight, 1) :
                   SolidL;

        TotalR = w.aaFlagR ?
                   addVertex(v0.x + dxTotalR, v0.y + dyTotalR, StyleRight, 0) :
                   SolidR;
    }
    else
    {
        SwapElements(TotalL, TotalR);
        SwapElements(SolidL, SolidR);
    }

    if ((w.aaFlagL || w.aaFlagR) && (w.solidFlagL || w.solidFlagR))
    {
        addTriangle(buttSolidL, buttSolidR, SolidL);
        addTriangle(SolidL, buttSolidR, SolidR);
    }

    if (aaFlagL)
    {
        addTriangle(SolidL, TotalL, buttTotalL);
        addTriangle(SolidL, buttTotalL, buttSolidL);
    }

    if (aaFlagR)
    {
        addTriangle(SolidR, buttTotalR, TotalR);
        addTriangle(SolidR, buttSolidR, buttTotalR);
    }
}
}   // namespace f4m_14238bcc0
