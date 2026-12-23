// src/f4staging/f4blk_142370000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14237b850
namespace f4m_14237b850 {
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
        size_t page = Size >> PageShift;
        if (page >= NumPages)
            allocPage(page);
        Pages[page][Size & ((size_t(1) << PageShift) - 1)] = value;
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

template <class Array>
struct TessBaseLineIterator {
    typedef typename Array::ValueType ChainType;

    template <class GetStyle>
    bool Next(GetStyle getStyle)
    {
        First = false;
        if (!NumChains)
            return false;
        --NumChains;
        LeftVertex = RightVertex;
        Chain = &Chains[FirstChain++];
        RightVertex = NumChains ? Chains[FirstChain].vertex : LastVertex;
        Style = getStyle(Chain);
        return true;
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
        unsigned char edgeState[0x22];
        uint16_t rightAbove;
    };

    struct ScanChainType {
        MonoChainType* chain;
        MonotoneType* monotone;
        unsigned vertex;
    };

    static int getStyleRight(const ScanChainType* chain) { return chain->chain->rightAbove; }

    __forceinline void growMonotone(MonotoneType* monotone, unsigned vertex)
    {
        MonoVertexType node = {vertex, vertex, 0};
        if (!monotone->start) {
            MonoVertices.PushBack(node);
            monotone->start = &MonoVertices.Back();
            monotone->prevIdx1 = monotone->prevIdx2 = ~0u;
            monotone->lastIdx = static_cast<unsigned>(MonoVertices.GetSize() - 1);
        } else {
            MonoVertexType& last = MonoVertices[monotone->lastIdx];
            if (last.ver != node.ver) {
                MonoVertices.PushBack(node);
                last.next = &MonoVertices.Back();
                monotone->prevIdx2 = monotone->prevIdx1;
                monotone->prevIdx1 = monotone->lastIdx;
                monotone->lastIdx = static_cast<unsigned>(MonoVertices.GetSize() - 1);
            }
        }
    }

    __forceinline void growMonotone(MonotoneType* monotone, unsigned left, unsigned right) {
        if (left != ~0u)
            growMonotone(monotone, left | 0x80000000u);
        if (right != ~0u)
            growMonotone(monotone, right & 0x7FFFFFFFu);
    }

    void replaceMonotone(ScanChainType* chain, unsigned style);
    void connectStartingToRight(ScanChainType* chain, BaseLineType* base, unsigned vertex);

    unsigned char sweepState[0x250];
    ArrayPaged<ScanChainType, 4, 8> ChainsAbove;
    unsigned char pendingState[0x78];
    ArrayPaged<MonoVertexType, 4, 16> MonoVertices;
};

// src: PC_PDB_2019 0x14237b850
void Tessellator::connectStartingToRight(ScanChainType* chain, BaseLineType* base, unsigned vertex)
{
    ScanChainType* leftAbove = base->leftAbove == ~0u ? chain : &ChainsAbove[base->leftAbove];
    TessBaseLineIterator<ArrayPaged<ScanChainType, 4, 8>> it = {
        ChainsAbove, base->firstChain, base->numChains, base->vertexRight, chain, base->vertexLeft,
        ChainsAbove[base->firstChain].vertex, base->styleLeft, true
    };
    unsigned styleRight = chain->monotone->style;

    do {
        ScanChainType* current = it.Chain;
        if (it.First) {
            growMonotone(current->monotone, it.LeftVertex, it.RightVertex);
        } else if (it.LeftVertex != it.RightVertex) {
            replaceMonotone(current, styleRight);
            growMonotone(current->monotone, vertex, vertex);
            growMonotone(current->monotone, it.LeftVertex, it.RightVertex);
        }

        if (it.Style != styleRight || !current->monotone) {
            if (!it.Style) {
                current->monotone = 0;
            } else {
                if (it.First)
                    current = leftAbove;
                replaceMonotone(current, it.Style);
                growMonotone(current->monotone, it.LeftVertex, it.RightVertex);
            }
        }
    } while (it.Next(getStyleRight));
    base->numChains = 0;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14237b850
