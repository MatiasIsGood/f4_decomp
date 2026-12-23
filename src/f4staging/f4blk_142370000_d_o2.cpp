// src/f4staging/f4blk_142370000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14237dcc0
namespace f4m_14237dcc0 {
// src: PC_PDB_2019 0x14237dcc0 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, virtual slots, template arguments)
namespace Scaleform
{
    namespace Render
    {
        class LinearHeap;

        // src: PDB 1.10.155 (members, PushBack, GetSize, operator[], allocPage)
        template <class T, int Bits, int Grow>
        class ArrayPaged
        {
        public:
            void PushBack(const T& value)
            {
                unsigned __int64 page = Size >> Bits;
                if (page >= NumPages)
                {
                    allocPage(page);
                }
                Pages[page][Size & ((1 << Bits) - 1)] = value;
                Size++;
            }

            unsigned __int64 GetSize() const { return Size; }
            T& operator[](unsigned __int64 index) { return Pages[index >> Bits][index & ((1 << Bits) - 1)]; }

            LinearHeap* pHeap;
            unsigned __int64 Size;
            unsigned __int64 NumPages;
            unsigned __int64 MaxPages;
            T** Pages;

        private:
            void allocPage(unsigned __int64 page);
        };

        // src: PDB 1.10.155 (members)
        struct TessVertex
        {
            float x;
            float y;
            unsigned int Idx;
            unsigned short Styles[2];
            unsigned short Flags;
            unsigned short Mesh;
        };

        // src: PDB 1.10.155 (slot 0)
        class TessBase
        {
        public:
            virtual ~TessBase();
        };

        // src: PDB 1.10.155 (base, member, verIdx, emitVertex)
        class Tessellator : public TessBase
        {
        public:
            static unsigned int verIdx(unsigned int v) { return v & 0x0fffffff; }

            uint8_t unknown008[0x310];
            ArrayPaged<TessVertex, 4, 16> MeshVertices;

        private:
            unsigned int emitVertex(unsigned int meshIdx, unsigned int ver, unsigned int style, unsigned int flags);
        };

        unsigned int Tessellator::emitVertex(unsigned int meshIdx, unsigned int ver, unsigned int style, unsigned int flags)
        {
            ver = verIdx(ver);
            TessVertex* vertex = &MeshVertices[ver];
            if (vertex->Idx == ~0U)
            {
                // the vertex's first use
                vertex->Idx = ver;
                vertex->Styles[0] = vertex->Styles[1] = (unsigned short)style;
                vertex->Flags = (unsigned short)flags;
                vertex->Mesh = (unsigned short)meshIdx;
                return ver;
            }

            if (vertex->Mesh == meshIdx && vertex->Styles[0] == style)
            {
                return ver;
            }

            // follow the chain of copies of this vertex
            while (vertex->Idx != ver)
            {
                ver = vertex->Idx;
                vertex = &MeshVertices[ver];
                if (vertex->Mesh == meshIdx && vertex->Styles[0] == style)
                {
                    return ver;
                }
            }

            // none fits: append a copy and link it into the chain
            ver = vertex->Idx = (unsigned int)MeshVertices.GetSize();

            TessVertex v2 = *vertex;
            v2.Idx = ver;
            v2.Styles[0] = v2.Styles[1] = (unsigned short)style;
            v2.Flags = (unsigned short)flags;
            v2.Mesh = (unsigned short)meshIdx;
            MeshVertices.PushBack(v2);
            return ver;
        }
    }
}
}   // namespace f4m_14237dcc0

// @f4 0x14237de50
namespace f4m_14237de50 {
// src: PC_PDB_2019 0x14237de50

namespace Scaleform {
namespace Render {

struct LinearHeap;

struct TessVertex {
	float x;
	float y;
	unsigned int Next;
	unsigned short Style1;
	unsigned short Style2;
	unsigned short Flags;
	unsigned short Mesh;

	bool Matches(unsigned int meshIdx, unsigned int style1, unsigned int style2, unsigned int flags, bool strictStyle) const
	{
		return Mesh == meshIdx && Style1 == style1 && Style2 == style2 && (!strictStyle || Flags == flags);
	}
};

template<class T, int S, int P>
class ArrayPaged {
public:
	LinearHeap* pHeap;
	unsigned __int64 Size;
	unsigned __int64 NumPages;
	unsigned __int64 MaxPages;
	T** Pages;

	T& operator[](unsigned __int64 i) { return Pages[i >> S][i & ((1 << S) - 1)]; }
	void PushBack(const T& v)
	{
		unsigned __int64 page = Size >> S;
		if (page >= NumPages)
			allocPage(page);
		Pages[page][Size & ((1 << S) - 1)] = v;
		++Size;
	}
private:
	void allocPage(unsigned __int64 page);
};

template<class T>
struct ArrayUnsafe {
	LinearHeap* pHeap;
	unsigned __int64 Size;
	T* Array;
};

struct TessBase {
	void* unk00;
};

class Tessellator : public TessBase {
public:
	unsigned int emitVertex(unsigned int meshIdx, unsigned int ver, unsigned int style1, unsigned int style2, unsigned int flags, bool strictStyle);

	struct PathType;
	struct SrcVertexType;
	struct EdgeType;
	struct MonoChainType;
	struct IntersectionType;
	struct ScanChainType;
	struct BaseLineType;
	struct PendingEndType;
	struct MonotoneType;
	struct MonoVertexType;
	enum FillRuleType {
		FillNonZero,
		FillEvenOdd
	};

	LinearHeap* pHeap1;
	LinearHeap* pHeap2;
	FillRuleType FillRule;
	float Epsilon;
	bool HasEpsilon;
	bool StrokerMode;
	bool InvasiveMerge;
	bool HasComplexFill;
	unsigned int VertexLimit;
	ArrayUnsafe<unsigned __int64> ComplexFlags;
	unsigned int MaxStyle;
	ArrayPaged<PathType, 4, 4> Paths;
	ArrayPaged<SrcVertexType, 4, 16> SrcVertices;
	unsigned int LastVertex;
	ArrayPaged<EdgeType, 4, 16> Edges;
	ArrayPaged<MonoChainType, 4, 16> MonoChains;
	ArrayUnsafe<MonoChainType*> MonoChainsSorted;
	ArrayPaged<unsigned int, 4, 16> Scanbeams;
	ArrayPaged<MonoChainType*, 4, 8> ActiveChains;
	ArrayPaged<MonoChainType*, 4, 8> InteriorChains;
	ArrayPaged<unsigned int, 4, 16> ValidChains;
	ArrayPaged<unsigned int, 4, 16> InteriorOrder;
	ArrayPaged<IntersectionType, 4, 4> Intersections;
	ArrayUnsafe<int> StyleCounts;
	float LastX;
	float MinX;
	float MinY;
	float MaxX;
	float MaxY;
	ArrayPaged<ScanChainType, 4, 8> ChainsBelow;
	ArrayPaged<ScanChainType, 4, 8> ChainsAbove;
	ArrayPaged<BaseLineType, 4, 4> BaseLines;
	ArrayPaged<PendingEndType, 4, 4> PendingEnds;
	ArrayPaged<MonotoneType, 4, 16> Monotones;
	ArrayPaged<MonoVertexType, 4, 16> MonoVertices;
	ArrayPaged<TessVertex, 4, 16> MeshVertices;
};

unsigned int Tessellator::emitVertex(unsigned int meshIdx, unsigned int ver, unsigned int style1, unsigned int style2, unsigned int flags, bool strictStyle)
{
	ver &= 0xfffffff;
	TessVertex* v = &MeshVertices[ver];
	unsigned int next = v->Next;
	if (next == 0xffffffff) {
		v->Next = ver;
		v->Style1 = (unsigned short)style1;
		v->Style2 = (unsigned short)style2;
		v->Mesh = (unsigned short)meshIdx;
		v->Flags = (unsigned short)flags;
		return ver;
	}
	if (v->Matches(meshIdx, style1, style2, flags, strictStyle))
		return ver;
	if (next != ver) {
		do {
			next = v->Next;
			v = &MeshVertices[next];
			if (v->Matches(meshIdx, style1, style2, flags, strictStyle))
				return next;
		} while (v->Next != next);
	}
	unsigned __int64 newIdx = MeshVertices.Size;
	v->Next = (unsigned int)newIdx;
	TessVertex v2 = *v;
	v2.Next = (unsigned int)newIdx;
	v2.Style1 = (unsigned short)style1;
	v2.Style2 = (unsigned short)style2;
	v2.Mesh = (unsigned short)meshIdx;
	v2.Flags = (unsigned short)flags;
	MeshVertices.PushBack(v2);
	return (unsigned int)newIdx;
}

}
}
}   // namespace f4m_14237de50
