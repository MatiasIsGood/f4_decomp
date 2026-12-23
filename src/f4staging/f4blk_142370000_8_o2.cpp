// src/f4staging/f4blk_142370000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1423787b0
namespace f4m_1423787b0 {
namespace Scaleform {
namespace Render {

class LinearHeap;

template <class T, unsigned PageShift, unsigned PtrPoolInc>
class ArrayPaged
{
public:
    typedef T ValueType;

    size_t GetSize() const { return Size; }
    T& operator[](size_t i) { return Pages[i >> PageShift][i & PageMask]; }
    const T& operator[](size_t i) const { return Pages[i >> PageShift][i & PageMask]; }
    T& Back() { return (*this)[Size - 1]; }

    void PopBack()
    {
        if (Size)
            --Size;
    }

    void CutAt(size_t size)
    {
        if (size < Size)
            Size = size;
    }

    void PushBack(const T& value)
    {
        size_t page = Size >> PageShift;
        if (page >= NumPages)
            allocPage(page);
        Pages[page][Size & PageMask] = value;
        ++Size;
    }

private:
    enum { PageMask = (1 << PageShift) - 1 };
    void allocPage(size_t page);

    LinearHeap* pHeap;
    size_t Size;
    size_t NumPages;
    size_t MaxPages;
    T** Pages;
};

template <class Chains>
class TessBaseLineIterator
{
public:
    typedef typename Chains::ValueType ChainType;

    template <class BaseLine>
    TessBaseLineIterator(const Chains& chains, const BaseLine* base, const ChainType* initial, int style)
        : Pending(&chains), ChainIndex(base->firstChain), Remaining(base->numChains),
          RightVertex(base->vertexRight), Chain(initial), Vertex1(base->vertexLeft),
          Vertex2(chains[base->firstChain].vertex), Style(style), First(true)
    {}

    template <class GetStyle>
    bool Next(GetStyle getStyle)
    {
        First = false;
        if (!Remaining)
            return false;
        --Remaining;
        Vertex1 = Vertex2;
        Chain = &(*Pending)[ChainIndex++];
        Vertex2 = Remaining ? (*Pending)[ChainIndex].vertex : RightVertex;
        Style = getStyle(Chain);
        return true;
    }

    const Chains* Pending;
    unsigned ChainIndex;
    unsigned Remaining;
    unsigned RightVertex;
    const ChainType* Chain;
    unsigned Vertex1;
    unsigned Vertex2;
    int Style;
    bool First;
};

template <class Pending>
int pendingStyle(const Pending* pending)
{
    return pending->monotone ? pending->monotone->style : 0;
}

class Tessellator
{
    enum { LeftFlag = 0x80000000u };
    static const unsigned InvalidVertex = ~0u;

    struct BaseLineType
    {
        float y;
        unsigned styleLeft;
        unsigned vertexLeft;
        unsigned vertexRight;
        unsigned firstChain;
        unsigned numChains;
        unsigned upperVertex;
    };

    struct MonoVertexType
    {
        unsigned srcVer;
        unsigned aaVer;
        MonoVertexType* next;

        explicit MonoVertexType(unsigned vertex) : srcVer(vertex), aaVer(vertex), next(0) {}
    };

    struct MonotoneType
    {
        MonoVertexType* start;
        unsigned lastIdx;
        unsigned prevIdx1;
        unsigned prevIdx2;
        unsigned style;
        BaseLineType* lowerBase;
    };

    struct MonoChainType;
    struct ScanChainType
    {
        MonoChainType* chain;
        MonotoneType* monotone;
        unsigned vertex;
    };

    struct PendingEndType
    {
        unsigned vertex;
        MonotoneType* monotone;

        PendingEndType(unsigned v, MonotoneType* m) : vertex(v), monotone(m) {}
    };

    MonotoneType* startMonotone(unsigned style);

    void connectPendingToRight(ScanChainType* scan, unsigned vertex);

    unsigned char unknownBeforePending[0x278];
    ArrayPaged<BaseLineType, 4, 4> BaseLines;
    ArrayPaged<PendingEndType, 4, 4> PendingEnds;
    ArrayPaged<MonotoneType, 4, 16> Monotones;
    ArrayPaged<MonoVertexType, 4, 16> MonoVertices;
};

// src: PC_PDB_2019 0x1423787b0
void Tessellator::connectPendingToRight(ScanChainType* scan, unsigned vertex)
{
    MonotoneType* monotone = scan->monotone;
    BaseLineType* base = monotone->lowerBase;
    unsigned style = monotone->style;
    monotone->lowerBase = 0;

    PendingEndType first(base->vertexLeft, scan->monotone);
    TessBaseLineIterator<ArrayPaged<PendingEndType, 4, 4> > it(PendingEnds, base, &first, style);

    // Close the incoming monotone at the first pending endpoint and the new right vertex.
    {
        MonotoneType* segment = scan->monotone;
        unsigned vertexIndex = it.Vertex2;
        MonoVertexType newVertex(vertexIndex);
        if (!segment->start) {
            MonoVertices.PushBack(newVertex);
            segment->start = &MonoVertices.Back();
            segment->prevIdx1 = segment->prevIdx2 = InvalidVertex;
            segment->lastIdx = static_cast<unsigned>(MonoVertices.GetSize() - 1);
        } else {
            MonoVertexType* last = &MonoVertices[segment->lastIdx];
            if (last->srcVer != vertexIndex) {
                MonoVertices.PushBack(newVertex);
                last->next = &MonoVertices.Back();
                segment->prevIdx2 = segment->prevIdx1;
                segment->prevIdx1 = segment->lastIdx;
                segment->lastIdx = static_cast<unsigned>(MonoVertices.GetSize() - 1);
            }
        }
    }
    {
        MonotoneType* segment = scan->monotone;
        unsigned vertexIndex = vertex;
        MonoVertexType newVertex(vertexIndex);
        if (!segment->start) {
            MonoVertices.PushBack(newVertex);
            segment->start = &MonoVertices.Back();
            segment->prevIdx1 = segment->prevIdx2 = InvalidVertex;
            segment->lastIdx = static_cast<unsigned>(MonoVertices.GetSize() - 1);
        } else {
            MonoVertexType* last = &MonoVertices[segment->lastIdx];
            if (last->srcVer != vertexIndex) {
                MonoVertices.PushBack(newVertex);
                last->next = &MonoVertices.Back();
                segment->prevIdx2 = segment->prevIdx1;
                segment->prevIdx1 = segment->lastIdx;
                segment->lastIdx = static_cast<unsigned>(MonoVertices.GetSize() - 1);
            }
        }
    }

    while (it.Next(pendingStyle<PendingEndType>)) {
        PendingEndType* pending = const_cast<PendingEndType*>(it.Chain);
        if (it.Vertex1 != it.Vertex2) {
            // Seed a fresh monotone when this interval belongs to a different style.
            if (static_cast<unsigned>(it.Style) != style || !pending->monotone) {
                pending->monotone = startMonotone(style);
                MonotoneType* segment = pending->monotone;
                if (it.Vertex1 != InvalidVertex) {
                    unsigned vertexIndex = it.Vertex1 | LeftFlag;
                    MonoVertexType newVertex(vertexIndex);
                    if (!segment->start) {
                        MonoVertices.PushBack(newVertex);
                        segment->start = &MonoVertices.Back();
                        segment->prevIdx1 = segment->prevIdx2 = InvalidVertex;
                        segment->lastIdx = static_cast<unsigned>(MonoVertices.GetSize() - 1);
                    } else {
                        MonoVertexType* last = &MonoVertices[segment->lastIdx];
                        if (last->srcVer != vertexIndex) {
                            MonoVertices.PushBack(newVertex);
                            last->next = &MonoVertices.Back();
                            segment->prevIdx2 = segment->prevIdx1;
                            segment->prevIdx1 = segment->lastIdx;
                            segment->lastIdx = static_cast<unsigned>(MonoVertices.GetSize() - 1);
                        }
                    }
                }
                if (it.Vertex2 != InvalidVertex) {
                    unsigned vertexIndex = it.Vertex2 & ~LeftFlag;
                    MonoVertexType newVertex(vertexIndex);
                    if (!segment->start) {
                        MonoVertices.PushBack(newVertex);
                        segment->start = &MonoVertices.Back();
                        segment->prevIdx1 = segment->prevIdx2 = InvalidVertex;
                        segment->lastIdx = static_cast<unsigned>(MonoVertices.GetSize() - 1);
                    } else {
                        MonoVertexType* last = &MonoVertices[segment->lastIdx];
                        if (last->srcVer != vertexIndex) {
                            MonoVertices.PushBack(newVertex);
                            last->next = &MonoVertices.Back();
                            segment->prevIdx2 = segment->prevIdx1;
                            segment->prevIdx1 = segment->lastIdx;
                            segment->lastIdx = static_cast<unsigned>(MonoVertices.GetSize() - 1);
                        }
                    }
                }
            }
            {
                // The new vertex is both sides of each surviving interval.
                MonotoneType* segment = pending->monotone;
                if (vertex != InvalidVertex) {
                    unsigned vertexIndex = vertex | LeftFlag;
                    MonoVertexType newVertex(vertexIndex);
                    if (!segment->start) {
                        MonoVertices.PushBack(newVertex);
                        segment->start = &MonoVertices.Back();
                        segment->prevIdx1 = segment->prevIdx2 = InvalidVertex;
                        segment->lastIdx = static_cast<unsigned>(MonoVertices.GetSize() - 1);
                    } else {
                        MonoVertexType* last = &MonoVertices[segment->lastIdx];
                        if (last->srcVer != vertexIndex) {
                            MonoVertices.PushBack(newVertex);
                            last->next = &MonoVertices.Back();
                            segment->prevIdx2 = segment->prevIdx1;
                            segment->prevIdx1 = segment->lastIdx;
                            segment->lastIdx = static_cast<unsigned>(MonoVertices.GetSize() - 1);
                        }
                    }
                }
                if (vertex != InvalidVertex) {
                    unsigned vertexIndex = vertex & ~LeftFlag;
                    MonoVertexType newVertex(vertexIndex);
                    if (!segment->start) {
                        MonoVertices.PushBack(newVertex);
                        segment->start = &MonoVertices.Back();
                        segment->prevIdx1 = segment->prevIdx2 = InvalidVertex;
                        segment->lastIdx = static_cast<unsigned>(MonoVertices.GetSize() - 1);
                    } else {
                        MonoVertexType* last = &MonoVertices[segment->lastIdx];
                        if (last->srcVer != vertexIndex) {
                            MonoVertices.PushBack(newVertex);
                            last->next = &MonoVertices.Back();
                            segment->prevIdx2 = segment->prevIdx1;
                            segment->prevIdx1 = segment->lastIdx;
                            segment->lastIdx = static_cast<unsigned>(MonoVertices.GetSize() - 1);
                        }
                    }
                }
            }
        }
    }

    // The pending array is stack-like; only the newest baseline can release its tail.
    if (base == &BaseLines.Back()) {
        PendingEnds.CutAt(base->firstChain);
        BaseLines.PopBack();
    }
}

}
}
}   // namespace f4m_1423787b0
