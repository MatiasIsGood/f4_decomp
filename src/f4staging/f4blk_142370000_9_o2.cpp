// src/f4staging/f4blk_142370000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1423790b0
namespace f4m_1423790b0 {
namespace Scaleform {
namespace Render {

class LinearHeap;

template <class T, unsigned PageShift, unsigned PagePool>
class ArrayPaged {
public:
    size_t GetSize() const { return Size; }

    T& operator[](size_t index) const {
        return Pages[index >> PageShift][index & ((size_t(1) << PageShift) - 1)];
    }

    T& Back() const { return (*this)[Size - 1]; }

    void PushBack(const T& value) {
        const size_t page = Size >> PageShift;
        if (page >= NumPages)
            allocPage(page);
        T* pageData = Pages[page];
        const size_t slot = Size & ((size_t(1) << PageShift) - 1);
        pageData[slot] = value;
        ++Size;
    }

private:
    void allocPage(size_t page);

    LinearHeap* Heap;
    size_t Size;
    size_t NumPages;
    size_t MaxPages;
    T** Pages;
};

struct TessVertex {
    float X;
    float Y;
    unsigned char MeshData[12];
};

class Tessellator {
    struct MonoVertexType {
        explicit MonoVertexType(unsigned vertex) : Vertex(vertex), AAVertex(vertex), Next(0) {}

        unsigned Vertex;
        unsigned AAVertex;
        MonoVertexType* Next;
    };

    struct BaseLineType {
        float Y;
        unsigned StyleLeft;
        unsigned VertexLeft;
        unsigned VertexRight;
        unsigned FirstChain;
        unsigned NumChains;
        unsigned LeftChain;
    };

    struct MonotoneType {
        MonoVertexType* Start;
        unsigned LastIdx;
        unsigned PrevIdx;
        unsigned PrevPrevIdx;
        unsigned Style;
        BaseLineType* PendingBase;
    };

    struct MonoChainType;

    struct ScanChainType {
        MonoChainType* Chain;
        MonotoneType* Monotone;
        unsigned Vertex;
    };

    unsigned lastMonoVertex(const MonotoneType* mono) const {
        return mono->LastIdx == ~0u ? ~0u : MonoVertices[mono->LastIdx].Vertex;
    }

    void removeLastMonoVertex(MonotoneType* mono);
    void connectStarting(ScanChainType* chain, BaseLineType* base);
    void connectStartingToPending(ScanChainType* chain, BaseLineType* base);
    void connectStartingToLeft(ScanChainType* chain, BaseLineType* base, unsigned vertex);
    void connectStartingToRight(ScanChainType* chain, BaseLineType* base, unsigned vertex);

    __forceinline void growMonotone(MonotoneType* mono, unsigned vertex) {
        const MonoVertexType node(vertex);
        if (!mono->Start) {
            MonoVertices.PushBack(node);
            mono->Start = &MonoVertices.Back();
            mono->PrevIdx = mono->PrevPrevIdx = ~0u;
            mono->LastIdx = static_cast<unsigned>(MonoVertices.GetSize()) - 1;
        } else {
            MonoVertexType& last = MonoVertices[mono->LastIdx];
            if (last.Vertex != vertex) {
                MonoVertices.PushBack(node);
                last.Next = &MonoVertices.Back();
                mono->PrevPrevIdx = mono->PrevIdx;
                mono->PrevIdx = mono->LastIdx;
                mono->LastIdx = static_cast<unsigned>(MonoVertices.GetSize()) - 1;
            }
        }
    }

    unsigned char OtherTessellationState[0x2f0];
    ArrayPaged<MonoVertexType, 4, 16> MonoVertices;
    ArrayPaged<TessVertex, 4, 16> Vertices;
};

// src: PC_PDB_2019 0x1423790b0
void Tessellator::connectStarting(ScanChainType* chain, BaseLineType* base) {
    const unsigned invalidVertex = ~0u;
    const unsigned vertexMask = 0x0fffffffu;
    const unsigned leftFlag = 0x80000000u;

    if (chain && chain->Monotone) {
        unsigned vertex = lastMonoVertex(chain->Monotone);
        base->VertexLeft = base->VertexRight = invalidVertex;
        for (unsigned count = 0; count < 2; ++count) {
            if (vertex == invalidVertex || base->Y > Vertices[vertex & vertexMask].Y)
                break;
            if (vertex & leftFlag)
                base->VertexLeft = vertex & vertexMask;
            else
                base->VertexRight = vertex;
            removeLastMonoVertex(chain->Monotone);
            vertex = lastMonoVertex(chain->Monotone);
        }

        if (chain->Monotone->PendingBase)
            return connectStartingToPending(chain, base);

        if (vertex == invalidVertex) {
            if (base->VertexRight != invalidVertex) {
                vertex = base->VertexRight;
                base->VertexRight = invalidVertex;
                growMonotone(chain->Monotone, vertex);
            } else if (base->VertexLeft != invalidVertex) {
                vertex = base->VertexLeft;
                base->VertexLeft = invalidVertex;
                growMonotone(chain->Monotone, vertex);
            }
        }

        if (vertex & leftFlag)
            connectStartingToLeft(chain, base, vertex & vertexMask);
        else
            connectStartingToRight(chain, base, vertex);
    }
    base->NumChains = 0;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1423790b0

// @f4 0x142379390
namespace f4m_142379390 {
namespace Scaleform {
namespace Render {

class LinearHeap;

template <class T, unsigned PageShift, unsigned InitialPages>
class ArrayPaged {
public:
    typedef T ValueType;

    T& operator[](size_t index) {
        return Pages[index >> PageShift][index & ((size_t(1) << PageShift) - 1)];
    }

    size_t GetSize() const { return Size; }

    T& Back() { return (*this)[Size - 1]; }

    void PushBack(const T& value) {
        *dataPtr() = value;
        ++Size;
    }

private:
    T* dataPtr() {
        size_t page = Size >> PageShift;
        if (page >= NumPages)
            allocPage(page);
        return Pages[page] + (Size & ((size_t(1) << PageShift) - 1));
    }
    void allocPage(size_t page);

    LinearHeap* Heap;
    size_t Size;
    size_t NumPages;
    size_t MaxPages;
    T** Pages;
};

template <class Array>
struct TessBaseLineIterator {
    typedef typename Array::ValueType ChainType;

    template <class BaseLine>
    TessBaseLineIterator(Array& chains, BaseLine* base, ChainType* left)
        : Chains(chains), FirstChain(base->firstChain), NumChains(base->numChains), LastVertex(base->vertexRight),
          Chain(left), LeftVertex(base->vertexLeft), RightVertex(chains[base->firstChain].vertex),
          Style(base->styleLeft), First(true)
    {}

    bool IsFirst() const { return First; }
    bool IsLast() const { return NumChains == 0; }

    template <class GetStyle>
    bool Next(GetStyle getStyle)
    {
        First = false;
        if (NumChains) {
            --NumChains;
            LeftVertex = RightVertex;
            Chain = &Chains[FirstChain++];
            RightVertex = NumChains ? Chains[FirstChain].vertex : LastVertex;
            Style = getStyle(Chain);
            return true;
        }
        return false;
    }

    Array& Chains;
    unsigned FirstChain;
    unsigned NumChains;
    unsigned LastVertex;
    ChainType* Chain;
    unsigned LeftVertex;
    unsigned RightVertex;
    unsigned Style;
    bool First;
};

class Tessellator {
    static const unsigned InvalidVertex = ~0u;
    static const unsigned LeftVertexFlag = 0x80000000u;

    struct MonoVertexType {
        unsigned ver;
        unsigned aaVer;
        MonoVertexType* next;
    };

    struct BaseLineType {
        float y;
        unsigned styleLeft;
        unsigned vertexLeft;
        unsigned vertexRight;
        unsigned firstChain;
        unsigned numChains;
        unsigned leftAbove;
    };

    struct MonotoneType {
        MonoVertexType* start;
        unsigned lastIdx;
        unsigned prevIdx1;
        unsigned prevIdx2;
        unsigned style;
        BaseLineType* lowerBase;
    };

    struct MonoChainType {
        unsigned edge;
        unsigned end;
        float ySort;
        float xb;
        float xt;
        int16_t dir;
        uint16_t flags;
        uint16_t leftStyle;
        uint16_t rightStyle;
        uint16_t leftBelow;
        uint16_t leftAbove;
        uint16_t rightBelow;
        uint16_t rightAbove;
        unsigned posIntr;
        unsigned posScan;
    };

    struct ScanChainType {
        MonoChainType* chain;
        MonotoneType* monotone;
        unsigned vertex;
    };

    static int getStyleRight(const ScanChainType* chain) { return chain->chain->rightAbove; }

    void resetMonotone(MonotoneType* monotone, unsigned style)
    {
        monotone->start = 0;
        monotone->lastIdx = InvalidVertex;
        monotone->prevIdx1 = InvalidVertex;
        monotone->prevIdx2 = InvalidVertex;
        monotone->style = style;
        monotone->lowerBase = 0;
    }

    __forceinline void growMonotone(MonotoneType* monotone, unsigned vertex)
    {
        MonoVertexType node;
        node.next = 0;
        node.ver = vertex;
        node.aaVer = vertex;
        if (!monotone->start) {
            MonoVertices.PushBack(node);
            monotone->start = &MonoVertices.Back();
            monotone->prevIdx2 = InvalidVertex;
            monotone->prevIdx1 = InvalidVertex;
            monotone->lastIdx = static_cast<unsigned>(MonoVertices.GetSize()) - 1;
        } else {
            MonoVertexType& last = MonoVertices[monotone->lastIdx];
            if (last.ver != vertex) {
                MonoVertices.PushBack(node);
                last.next = &MonoVertices.Back();
                monotone->prevIdx2 = monotone->prevIdx1;
                monotone->prevIdx1 = monotone->lastIdx;
                monotone->lastIdx = static_cast<unsigned>(MonoVertices.GetSize()) - 1;
            }
        }
    }

    __forceinline void growMonotone(MonotoneType* monotone, unsigned left, unsigned right) {
        if (left != InvalidVertex)
            growMonotone(monotone, left | LeftVertexFlag);
        if (right != InvalidVertex)
            growMonotone(monotone, right & ~LeftVertexFlag);
    }

    MonotoneType* startMonotone(unsigned style);
    void replaceMonotone(ScanChainType* scan, unsigned style);
    void connectStartingToLeft(ScanChainType* scan, BaseLineType* upperBase, unsigned targetVertex);

    unsigned char sweepState[0x250];
    ArrayPaged<ScanChainType, 4, 8> ChainsAbove;
    unsigned char pendingState[0x78];
    ArrayPaged<MonoVertexType, 4, 16> MonoVertices;
};

// src: PC_PDB_2019 0x142379390
void Tessellator::connectStartingToLeft(ScanChainType* scan, BaseLineType* upperBase, unsigned targetVertex)
{
    ScanChainType* leftAbove = upperBase->leftAbove == InvalidVertex ? scan : &ChainsAbove[upperBase->leftAbove];
    TessBaseLineIterator<ArrayPaged<ScanChainType, 4, 8>> it(ChainsAbove, upperBase, scan);

    unsigned styleBelow = scan->monotone->style;
    MonotoneType* monotone = startMonotone(0);
    *monotone = *scan->monotone;
    resetMonotone(scan->monotone, styleBelow);

    do {
        if (!it.IsLast()) {
            if (it.LeftVertex != it.RightVertex) {
                replaceMonotone(it.Chain, styleBelow);
                growMonotone(it.Chain->monotone, targetVertex, targetVertex);
                growMonotone(it.Chain->monotone, it.LeftVertex, it.RightVertex);
            }
        } else {
            it.Chain->monotone = monotone;
            growMonotone(it.Chain->monotone, it.LeftVertex, it.RightVertex);
        }

        if (it.Style != styleBelow || it.Chain->monotone == 0) {
            if (!it.Style) {
                it.Chain->monotone = 0;
            } else {
                if (it.IsFirst())
                    it.Chain = leftAbove;
                replaceMonotone(it.Chain, it.Style);
                growMonotone(it.Chain->monotone, it.LeftVertex, it.RightVertex);
            }
        }
    } while (it.Next(getStyleRight));
    upperBase->numChains = 0;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142379390

// @f4 0x142379f70
namespace f4m_142379f70 {
namespace Scaleform {
namespace Render {

class LinearHeap;

template <class T, unsigned PageShift, unsigned PtrPoolInc>
class ArrayPaged
{
public:
    typedef T ValueType;

    size_t GetSize() const { return Size; }
    T& operator[](size_t index) { return Pages[index >> PageShift][index & PageMask]; }
    T& Back() { return (*this)[Size - 1]; }

    void PushBack(const T& value)
    {
        size_t page = Size >> PageShift;
        if (page >= NumPages)
            allocPage(page);
        Pages[page][Size & PageMask] = value;
        ++Size;
    }

    void CutAt(size_t size)
    {
        if (size < Size)
            Size = size;
    }

    void PopBack()
    {
        if (Size)
            --Size;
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
    TessBaseLineIterator(Chains& chains, const BaseLine* base, ChainType* initial)
        : Array(&chains), ChainIndex(base->firstChain), NumChains(base->numChains),
          EndVertex(base->vertexRight), Chain(initial), Vertex1(base->vertexLeft),
          Vertex2(chains[base->firstChain].vertex), Style(base->styleLeft)
    {
    }

    template <class GetStyle>
    bool Next(GetStyle getStyle)
    {
        if (NumChains) {
            --NumChains;
            Vertex1 = Vertex2;
            Chain = &(*Array)[ChainIndex++];
            if (NumChains)
                Vertex2 = (*Array)[ChainIndex].vertex;
            else
                Vertex2 = EndVertex;
            Style = getStyle(Chain);
            return true;
        }
        return false;
    }

    Chains* Array;
    unsigned ChainIndex;
    unsigned NumChains;
    unsigned EndVertex;
    ChainType* Chain;
    unsigned Vertex1;
    unsigned Vertex2;
    int Style;
};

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
        unsigned leftAbove;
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

        void Reset(unsigned newStyle)
        {
            start = 0;
            lastIdx = InvalidVertex;
            prevIdx1 = InvalidVertex;
            prevIdx2 = InvalidVertex;
            style = newStyle;
            lowerBase = 0;
        }
    };

    struct MonoChainType
    {
        unsigned edge;
        unsigned end;
        float ySort;
        float xb;
        float xt;
        int16_t dir;
        uint16_t flags;
        uint16_t leftStyle;
        uint16_t rightStyle;
        uint16_t leftBelow;
        uint16_t leftAbove;
        uint16_t rightBelow;
        uint16_t rightAbove;
        unsigned posIntr;
        unsigned posScan;
    };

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
    };

    typedef ArrayPaged<ScanChainType, 4, 8> ScanChainArray;
    typedef ArrayPaged<PendingEndType, 4, 4> PendingEndArray;

    static int getStyleRight(const ScanChainType* chain) { return chain->chain->rightAbove; }
    static int getPendingStyle(const PendingEndType* end) { return end->monotone ? end->monotone->style : 0; }

    MonotoneType* startMonotone(unsigned style);
    void replaceMonotone(ScanChainType* chain, unsigned style);
    void replaceMonotone(PendingEndType* end, unsigned style);

    __forceinline void growMonotone(MonotoneType* monotone, unsigned vertex)
    {
        MonoVertexType node(vertex);
        if (!monotone->start) {
            MonoVertices.PushBack(node);
            monotone->start = &MonoVertices.Back();
            monotone->prevIdx1 = InvalidVertex;
            monotone->prevIdx2 = InvalidVertex;
            monotone->lastIdx = static_cast<unsigned>(MonoVertices.GetSize() - 1);
            return;
        }
        MonoVertexType* last = &MonoVertices[monotone->lastIdx];
        if (last->srcVer != node.srcVer) {
            MonoVertices.PushBack(node);
            last->next = &MonoVertices.Back();
            monotone->prevIdx2 = monotone->prevIdx1;
            monotone->prevIdx1 = monotone->lastIdx;
            monotone->lastIdx = static_cast<unsigned>(MonoVertices.GetSize() - 1);
        }
    }

    __forceinline void growMonotone(MonotoneType* monotone, unsigned left, unsigned right)
    {
        if (left != InvalidVertex)
            growMonotone(monotone, left | LeftFlag);
        if (right != InvalidVertex)
            growMonotone(monotone, right & ~LeftFlag);
    }

    void connectStartingToPending(ScanChainType* chain, BaseLineType* upperBase);

    // Earlier sweep members do not participate in baseline connections.
    unsigned char sweepState[0x250];
    ScanChainArray ChainsAbove;
    ArrayPaged<BaseLineType, 4, 4> BaseLines;
    PendingEndArray PendingEnds;
    ArrayPaged<MonotoneType, 4, 16> Monotones;
    ArrayPaged<MonoVertexType, 4, 16> MonoVertices;
};

// src: PC_PDB_2019 0x142380ff0
void Tessellator::replaceMonotone(PendingEndType* end, unsigned style)
{
    if (style) {
        if (!end->monotone) {
            end->monotone = startMonotone(style);
            return;
        }
        if (end->monotone->style == style || !end->monotone->start) {
            end->monotone->style = style;
            return;
        }
        MonotoneType* copy = startMonotone(style);
        *copy = *end->monotone;
        end->monotone->Reset(style);
    }
}

// src: PC_PDB_2019 0x142379f70
void Tessellator::connectStartingToPending(ScanChainType* chain, BaseLineType* upperBase)
{
    BaseLineType* lowerBase = chain->monotone->lowerBase;
    unsigned style = chain->monotone->style;
    chain->monotone->lowerBase = 0;

    PendingEndType first;
    first.vertex = lowerBase->vertexLeft;
    first.monotone = chain->monotone;
    TessBaseLineIterator<PendingEndArray> pending(PendingEnds, lowerBase, &first);
    TessBaseLineIterator<ScanChainArray> starting(ChainsAbove, upperBase, chain);
    // Keep the last pending segment for the tail when there are more starting chains.
    unsigned pendingLimit = pending.NumChains < starting.NumChains;

    for (;;) {
        if (!(pending.Vertex1 == pending.Vertex2 &&
              (starting.Vertex1 == InvalidVertex || starting.Vertex2 == InvalidVertex)) &&
            !(starting.Vertex1 == starting.Vertex2 &&
              (pending.Vertex1 == InvalidVertex || pending.Vertex2 == InvalidVertex)) &&
            (pending.Vertex1 != pending.Vertex2 || starting.Vertex1 != starting.Vertex2)) {
            if (static_cast<unsigned>(pending.Style) != style) {
                replaceMonotone(pending.Chain, style);
                growMonotone(pending.Chain->monotone, pending.Vertex1, pending.Vertex2);
            }
            growMonotone(pending.Chain->monotone, starting.Vertex1, starting.Vertex2);
            starting.Chain->monotone = pending.Chain->monotone;
        }

        if (static_cast<unsigned>(starting.Style) != style || !starting.Chain->monotone) {
            if (!starting.Style) {
                starting.Chain->monotone = 0;
            } else {
                replaceMonotone(starting.Chain, starting.Style);
                growMonotone(starting.Chain->monotone, starting.Vertex1, starting.Vertex2);
            }
        }

        if (pending.NumChains == pendingLimit)
            break;
        pending.Next(getPendingStyle);
        starting.Next(getStyleRight);
    }

    // Fan the remaining starting segments out from the last valid pending endpoint.
    unsigned vertex = pending.Vertex2 != InvalidVertex ? pending.Vertex2 : pending.Vertex1;
    if (starting.NumChains && vertex != InvalidVertex) {
        MonotoneType* saved = 0;
        pending.Next(getPendingStyle);
        starting.Next(getStyleRight);

        if (pending.Chain->monotone && pending.Chain->monotone->style == style) {
            saved = startMonotone(style);
            *saved = *pending.Chain->monotone;
            pending.Chain->monotone->Reset(style);
        }

        do {
            if (!starting.NumChains) {
                starting.Chain->monotone = saved;
                if (!saved) {
                    starting.Chain->monotone = startMonotone(style);
                    growMonotone(starting.Chain->monotone, pending.Vertex1, pending.Vertex2);
                }
                growMonotone(starting.Chain->monotone, starting.Vertex1, starting.Vertex2);
            } else if (starting.Vertex1 != starting.Vertex2) {
                replaceMonotone(starting.Chain, style);
                growMonotone(starting.Chain->monotone, vertex, vertex);
                growMonotone(starting.Chain->monotone, starting.Vertex1, starting.Vertex2);
            }

            if (static_cast<unsigned>(starting.Style) != style || !starting.Chain->monotone) {
                if (!starting.Style) {
                    starting.Chain->monotone = 0;
                } else {
                    replaceMonotone(starting.Chain, starting.Style);
                    growMonotone(starting.Chain->monotone, starting.Vertex1, starting.Vertex2);
                }
            }
        } while (starting.Next(getStyleRight));
    }

    if (lowerBase == &BaseLines.Back()) {
        PendingEnds.CutAt(lowerBase->firstChain);
        BaseLines.PopBack();
    }
    upperBase->numChains = 0;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142379f70
