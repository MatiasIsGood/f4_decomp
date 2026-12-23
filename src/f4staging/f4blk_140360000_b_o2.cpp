// src/f4staging/f4blk_140360000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>
#include <stdint.h>
#include <intrin.h>

// @f4 0x14036b010
namespace f4m_14036b010 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458e3f90;
extern SingletonSource DAT_145975e70;
Singleton* FUN_140364710(SingletonSource* source);

// Creates the global object on first use.
void FUN_14036b010()
{
    if (!DAT_1458e3f90)
        DAT_1458e3f90 = FUN_140364710(&DAT_145975e70);
}
}   // namespace f4m_14036b010

// @f4 0x14036b040
namespace f4m_14036b040 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458e3f80;
extern SingletonSource DAT_1459747a0;
Singleton* FUN_140362c70(SingletonSource* source);

// Creates the global object on first use.
void FUN_14036b040()
{
    if (!DAT_1458e3f80)
        DAT_1458e3f80 = FUN_140362c70(&DAT_1459747a0);
}
}   // namespace f4m_14036b040

// @f4 0x14036b070
namespace f4m_14036b070 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d08a8;
extern SingletonSource DAT_1458e3fa0;
Singleton* FUN_140362ce0(SingletonSource* source);

// Creates the global object on first use.
void FUN_14036b070()
{
    if (!DAT_1458d08a8)
        DAT_1458d08a8 = FUN_140362ce0(&DAT_1458e3fa0);
}
}   // namespace f4m_14036b070

// @f4 0x14036b0a0
namespace f4m_14036b0a0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458e3f88;
extern SingletonSource DAT_145975e30;
Singleton* FUN_140363cb0(SingletonSource* source);

// Creates the global object on first use.
void FUN_14036b0a0()
{
    if (!DAT_1458e3f88)
        DAT_1458e3f88 = FUN_140363cb0(&DAT_145975e30);
}
}   // namespace f4m_14036b0a0

// @f4 0x14036b0d0
namespace f4m_14036b0d0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458e3f90;
extern SingletonSource DAT_145975e70;
Singleton* FUN_140364710(SingletonSource* source);

// Creates the global object on first use.
void FUN_14036b0d0()
{
    if (!DAT_1458e3f90)
        DAT_1458e3f90 = FUN_140364710(&DAT_145975e70);
}
}   // namespace f4m_14036b0d0

// @f4 0x14036b170
namespace f4m_14036b170 {
namespace BGSCombinedCellGeometryDB { class Data; struct DBTraits {}; }

namespace BSResource {
template <class T, class U> class Entry {};
template <class T> class EntryDB {};
template <class T, class U> struct EntryDBTraits { struct CArgs {}; };
template <class T, class U> class RHandleType {};

template <class HandleT, uint32_t N>
struct StreamerTraits {
    struct StreamRequest {
        uint64_t KeyHigh;
        uint64_t KeyLow;
        StreamRequest* pLeft;
        StreamRequest* pRight;
        StreamRequest** ppRoot;
        uint64_t ParentAndBlack;
        StreamRequest** ppTableSlot;
        void* pEntry;
    };

    struct StreamRequestKey {
        const StreamRequest* pReq;

        explicit StreamRequestKey(const StreamRequest* req) : pReq(req) {}

        bool operator<(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow < o.pReq->KeyLow)) | (pReq->KeyHigh < o.pReq->KeyHigh);
        }

        bool operator>(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow > o.pReq->KeyLow)) | (pReq->KeyHigh > o.pReq->KeyHigh);
        }
    };

    struct RBTNodeAccess {
        static StreamRequest* GetLeftChild(const StreamRequest* n) { return n->pLeft; }
        static StreamRequest* GetRightChild(const StreamRequest* n) { return n->pRight; }
        static void SetLeftChild(StreamRequest* n, StreamRequest* c) { n->pLeft = c; }
        static void SetRightChild(StreamRequest* n, StreamRequest* c) { n->pRight = c; }
        static StreamRequest* GetParent(const StreamRequest* n) {
            return reinterpret_cast<StreamRequest*>(n->ParentAndBlack & ~static_cast<uintptr_t>(1));
        }
        static bool IsRed(const StreamRequest* n) {
            return (~n->ParentAndBlack & 1) != 0;
        }
        static StreamRequestKey GetKey(const StreamRequest* n);
    };
};

}  // namespace BSResource

typedef BSResource::StreamerTraits<
    BSResource::RHandleType<
        BSResource::Entry<
            BGSCombinedCellGeometryDB::Data*,
            BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits, BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CArgs>,
        BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >,
    2> Traits_14036b170;

extern "C" const Traits_14036b170::StreamRequest DAT_1436d42c0;

template <>
inline Traits_14036b170::StreamRequestKey Traits_14036b170::RBTNodeAccess::GetKey(const Traits_14036b170::StreamRequest* n) {
    return n ? StreamRequestKey(n) : StreamRequestKey(&DAT_1436d42c0);
}

template <class Node, class Key, class Access>
class BSTIntrusiveRBTree {
    struct LeftRight {};
    struct RightLeft {};

    template <class Dir>
    static bool ResolveInsertUpwards(Node*& arpTreeRoot, Node*& apCurrent, Node*& apParent, Node* apGrandParent);

public:
    static void Insert(Node*& arpTreeRoot, Node* apInsertNode, Node*& arpCurrent);
};

// src: PC_PDB_2019 0x14036b170
template <>
void BSTIntrusiveRBTree<
    Traits_14036b170::StreamRequest,
    Traits_14036b170::StreamRequestKey,
    Traits_14036b170::RBTNodeAccess>::Insert(
    Traits_14036b170::StreamRequest*& arpTreeRoot,
    Traits_14036b170::StreamRequest* apInsertNode,
    Traits_14036b170::StreamRequest*& arpCurrent) {
    if (!arpTreeRoot) {
        apInsertNode->ParentAndBlack = 1;
        apInsertNode->ppRoot = &arpTreeRoot;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    Traits_14036b170::StreamRequest* pparent;
    Traits_14036b170::StreamRequest* pcurrent = arpTreeRoot;
    const Traits_14036b170::StreamRequestKey& insertKey = Traits_14036b170::RBTNodeAccess::GetKey(apInsertNode);
    bool found = false;
    do {
        pparent = pcurrent;
        const Traits_14036b170::StreamRequestKey& curKey = Traits_14036b170::RBTNodeAccess::GetKey(pcurrent);
        if (insertKey < curKey) {
            pcurrent = pcurrent->pLeft;
        } else if (insertKey > curKey) {
            pcurrent = pcurrent->pRight;
        } else {
            arpCurrent = pcurrent;
            found = true;
        }
    } while (pcurrent && !found);

    if (!found) {
        Traits_14036b170::StreamRequest* cur = apInsertNode;
        Traits_14036b170::StreamRequest* par = pparent;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->ParentAndBlack = reinterpret_cast<uintptr_t>(par) & ~static_cast<uintptr_t>(1);
        cur->ppRoot = &arpTreeRoot;
        if (insertKey < Traits_14036b170::RBTNodeAccess::GetKey(par)) {
            par->pLeft = apInsertNode;
        } else {
            par->pRight = apInsertNode;
        }
        if (Traits_14036b170::RBTNodeAccess::IsRed(par)) {
            for (;;) {
                Traits_14036b170::StreamRequest* grandParent = Traits_14036b170::RBTNodeAccess::GetParent(par);
                bool done = (par == grandParent->pLeft)
                    ? ResolveInsertUpwards<LeftRight>(arpTreeRoot, cur, pparent, grandParent)
                    : ResolveInsertUpwards<RightLeft>(arpTreeRoot, cur, pparent, grandParent);
                if (done) {
                    break;
                }
                par = pparent;
            }
        }
        arpCurrent = apInsertNode;
    }
}
}   // namespace f4m_14036b170

// @f4 0x14036b360
namespace f4m_14036b360 {
namespace BGSCombinedCellGeometryDB {
class CDXInfoKey {
    uint64_t HighBits, LowBits;
public:
    CDXInfoKey(const CDXInfoKey& key) : HighBits(key.HighBits), LowBits(key.LowBits) {}
    CDXInfoKey& operator=(const CDXInfoKey& key) {
        HighBits = key.HighBits;
        LowBits = key.LowBits;
        return *this;
    }
};
}

namespace BSBTreeFile {
template<class Entry, class Key, unsigned PageBytes>
struct PGFSEDL {
    enum { Half = (PageBytes - sizeof(uint32_t)) / sizeof(Entry) / 2 };
    struct LeafNode {
        Entry EntryA[2 * Half];
        void SetCount(unsigned count) {
            reinterpret_cast<uint32_t*>(this)[PageBytes / sizeof(uint32_t) - 1] = 0x80000000u | count;
        }
    };
    static void CopyEntries(Entry* dest, const Entry* src, unsigned count) {
        if (count) {
            unsigned bytes = count * unsigned(sizeof(Entry));
            memcpy_s(dest, bytes, src, bytes);
        }
    }
    static void InsertSplit(LeafNode* __restrict dest, LeafNode* __restrict src, const Entry& entry, unsigned pos, Key& split);
};

typedef BGSCombinedCellGeometryDB::CDXInfoKey CDXKey;
// src: PC_PDB_2019 0x14036b360
template<>
void PGFSEDL<CDXKey, CDXKey, 4096>::InsertSplit(LeafNode* __restrict dest, LeafNode* __restrict src, const CDXKey& entry, unsigned pos, CDXKey& split)
{
    if (pos < Half) {
        CopyEntries(dest->EntryA, src->EntryA + Half, Half);
        const unsigned count = Half - pos;
        if (count) {
            size_t bytes = count * unsigned(sizeof(CDXKey));
            CDXKey* first = src->EntryA + pos;
            memmove_s(first + 1, bytes, first, bytes);
        }
        new (src->EntryA + pos) CDXKey(entry);
        src->SetCount(Half + 1);
        dest->SetCount(Half);
        split = src->EntryA[Half];
    } else {
        pos -= Half;
        CopyEntries(dest->EntryA, src->EntryA + Half, pos);
        new (dest->EntryA + pos) CDXKey(entry);
        const unsigned count = Half - pos;
        if (count) {
            size_t bytes = count * unsigned(sizeof(CDXKey));
            const CDXKey* first = src->EntryA + (pos + Half);
            memcpy_s(dest->EntryA + (pos + 1), bytes, first, bytes);
        }
        src->SetCount(Half);
        dest->SetCount(Half + 1);
        split = src->EntryA[Half - 1];
    }
}
}
}   // namespace f4m_14036b360

// @f4 0x14036b4c0
namespace f4m_14036b4c0 {
namespace BGSCombinedCellGeometryDB {
class CDXInfoKey {
public:
	unsigned __int64 HighBits;
	unsigned __int64 LowBits;
	CDXInfoKey(const CDXInfoKey& key) : HighBits(key.HighBits), LowBits(key.LowBits) {}
	CDXInfoKey& operator=(const CDXInfoKey& key) {
		HighBits = key.HighBits;
		LowBits = key.LowBits;
		return *this;
	}
};
}

namespace BSBTreeFile {
template <class K, unsigned int PageSize>
struct PageBasics {
	struct InteriorNode {
		K KeyA[170];
		unsigned __int64 uiPageIndexA[171];
		unsigned int uiFlags;
		unsigned int uiCount;
	};
	static void MoveToNode(InteriorNode* __restrict apDest, unsigned int auiDest, InteriorNode* __restrict apSrc, unsigned int auiSrc, unsigned int auiCount);
	static void ShiftRight(InteriorNode* apNode, unsigned int auiPos, unsigned int auiCount);
	static void InsertSplit(InteriorNode* __restrict apDest, InteriorNode* __restrict apSrc, K& arKeySplit, unsigned __int64 auiPageIndex, unsigned int auiPos);
};

// src: PC_PDB_2019 0x14036b4c0
template <>
void PageBasics<BGSCombinedCellGeometryDB::CDXInfoKey, 4096>::InsertSplit(InteriorNode* __restrict apDest, InteriorNode* __restrict apSrc, BGSCombinedCellGeometryDB::CDXInfoKey& arKeySplit, unsigned __int64 auiPageIndex, unsigned int auiPos)
{
	typedef BGSCombinedCellGeometryDB::CDXInfoKey Key;
	unsigned __int64 firstIndex = auiPageIndex;
	if (auiPos < 85) {
		Key key = arKeySplit;
		arKeySplit = apSrc->KeyA[84];
		firstIndex = apSrc->uiPageIndexA[85];
		memcpy_s(apDest->KeyA, 0x550, &apSrc->KeyA[85], 0x550);
		memcpy_s(&apDest->uiPageIndexA[1], 0x2a8, &apSrc->uiPageIndexA[86], 0x2a8);
		ShiftRight(apSrc, auiPos, 84);
		new (&apSrc->KeyA[auiPos]) Key(key);
		apSrc->uiPageIndexA[auiPos + 1] = auiPageIndex;
		} else {
		unsigned int idx = 0;
		auiPos -= 85;
		if (auiPos != 0) {
			Key key = arKeySplit;
			arKeySplit = apSrc->KeyA[85];
			firstIndex = apSrc->uiPageIndexA[86];
			unsigned int n = auiPos - 1;
			MoveToNode(apDest, idx, apSrc, idx + 86, n);
			new (&apDest->KeyA[n]) Key(key);
			apDest->uiPageIndexA[n + 1] = auiPageIndex;
			idx = auiPos;
		}
		if (idx < 85)
			MoveToNode(apDest, idx, apSrc, idx + 85, 85 - idx);
	}
	apDest->uiCount = 85;
	apDest->uiPageIndexA[0] = firstIndex;
	apSrc->uiCount = 85;
}
}
}   // namespace f4m_14036b4c0

// @f4 0x14036b660
namespace f4m_14036b660 {
// BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBGSCombinedCellGeometryDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBGSCombinedCellGeometryDB_DBTraits();
};

extern BSResource_EntryDBBGSCombinedCellGeometryDB_DBTraits* g_1458e3f80;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits>,BSTSingletonSDMOpStaticBuffer>
struct BSResource_EntryDBBGSCombinedCellGeometryDB_DBTraitsSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBGSCombinedCellGeometryDB_DBTraitsSingleton::KillSDM()
{
    if (g_1458e3f80) {
        g_1458e3f80->~BSResource_EntryDBBGSCombinedCellGeometryDB_DBTraits();
        g_1458e3f80 = nullptr;
    }
}
}   // namespace f4m_14036b660

// @f4 0x14036b690
namespace f4m_14036b690 {
// BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBGSCombinedCellGeometryDB_ModelDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBGSCombinedCellGeometryDB_ModelDB_DBTraits();
};

extern BSResource_EntryDBBGSCombinedCellGeometryDB_ModelDB_DBTraits* g_1458d08a8;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>,BSTSingletonSDMOpStaticBuffer>
struct BSResource_EntryDBBGSCombinedCellGeometryDB_ModelDB_DBTraitsSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBGSCombinedCellGeometryDB_ModelDB_DBTraitsSingleton::KillSDM()
{
    if (g_1458d08a8) {
        g_1458d08a8->~BSResource_EntryDBBGSCombinedCellGeometryDB_ModelDB_DBTraits();
        g_1458d08a8 = nullptr;
    }
}
}   // namespace f4m_14036b690

// @f4 0x14036b6c0
namespace f4m_14036b6c0 {
extern void* DAT_1458e3f90;
void FUN_140365a70(void*);

void FUN_14036b6c0()
{
    if (DAT_1458e3f90 != 0)
    {
        FUN_140365a70(DAT_1458e3f90);
        DAT_1458e3f90 = 0;
    }
}
}   // namespace f4m_14036b6c0

// @f4 0x14036b6f0
namespace f4m_14036b6f0 {
// BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBGSCombinedCellGeometryDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBGSCombinedCellGeometryDB_DBTraits();
};

extern BSResource_EntryDBBGSCombinedCellGeometryDB_DBTraits* g_1458e3f80;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits>>>>
struct BSResource_EntryDBBGSCombinedCellGeometryDB_DBTraitsSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBGSCombinedCellGeometryDB_DBTraitsSDMBase::KillSDM()
{
    if (g_1458e3f80) {
        g_1458e3f80->~BSResource_EntryDBBGSCombinedCellGeometryDB_DBTraits();
        g_1458e3f80 = nullptr;
    }
}
}   // namespace f4m_14036b6f0

// @f4 0x14036b720
namespace f4m_14036b720 {
// BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBGSCombinedCellGeometryDB_ModelDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBGSCombinedCellGeometryDB_ModelDB_DBTraits();
};

extern BSResource_EntryDBBGSCombinedCellGeometryDB_ModelDB_DBTraits* g_1458d08a8;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>>>>
struct BSResource_EntryDBBGSCombinedCellGeometryDB_ModelDB_DBTraitsSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBGSCombinedCellGeometryDB_ModelDB_DBTraitsSDMBase::KillSDM()
{
    if (g_1458d08a8) {
        g_1458d08a8->~BSResource_EntryDBBGSCombinedCellGeometryDB_ModelDB_DBTraits();
        g_1458d08a8 = nullptr;
    }
}
}   // namespace f4m_14036b720

// @f4 0x14036b750
namespace f4m_14036b750 {
extern void* DAT_1458e3f90;
void FUN_140365a70(void*);

void FUN_14036b750()
{
    if (DAT_1458e3f90 != 0)
    {
        FUN_140365a70(DAT_1458e3f90);
        DAT_1458e3f90 = 0;
    }
}
}   // namespace f4m_14036b750

// @f4 0x14036b960
#pragma push_macro("memmove_s")
namespace f4m_14036b960 {
extern int (__cdecl *DAT_142c18040)(void*, size_t, const void*, size_t);
#define memmove_s DAT_142c18040

struct Block_14036b960
{
    char pad[0xaa8];
    char small[1];

    void FUN_14036b960(uint32_t to, uint32_t from, uint32_t count);
};

void Block_14036b960::FUN_14036b960(uint32_t to, uint32_t from, uint32_t count)
{
    if (from == to) return;
    if (count == 0) return;
    uint32_t bytes = count << 4;
    uint32_t bytes8 = count * 8;
    memmove_s((char*)this + (uint64_t)to * 16, bytes, (char*)this + (uint64_t)from * 16, bytes);
    memmove_s((char*)this + 0xaa8 + (uint64_t)to * 8, bytes8, (char*)this + 0xaa8 + (uint64_t)from * 8, bytes8);
}
}   // namespace f4m_14036b960
#pragma pop_macro("memmove_s")

// @f4 0x14036ba40
namespace f4m_14036ba40 {
// FUN_14036ba40: shifts two parallel element arrays when an entry moves index.
void FUN_14036ba40(char* base, uint32_t oldIndex, uint32_t newIndex, uint32_t count)
{
    if (newIndex == oldIndex)
        return;
    if (count == 0)
        return;

    uint32_t count16 = count * 16;
    uint32_t count8 = count * 8;
    memmove_s(base + (size_t)newIndex * 16, count16, base + (size_t)oldIndex * 16, count16);
    memmove_s(base + (size_t)newIndex * 8 + 0xaa8, count8, base + (size_t)oldIndex * 8 + 0xaa8, count8);
}
}   // namespace f4m_14036ba40

// @f4 0x14036bae0
namespace f4m_14036bae0 {
// Copies a run of elements to the destination, then the matching run seven elements further on.
void FUN_14036bae0(uint64_t* destination, uint32_t destinationIndex, const uint64_t* source, uint32_t sourceIndex, uint32_t count)
{
    if (count != 0) {
        size_t bytes = count * sizeof(uint64_t);
        size_t to = destinationIndex;
        size_t from = sourceIndex;
        memcpy_s(&destination[to], bytes, &source[from], bytes);
        memcpy_s(&destination[to + 7], bytes, &source[from + 7], bytes);
    }
}
}   // namespace f4m_14036bae0

// @f4 0x14036bb60
namespace f4m_14036bb60 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

extern "C" void FUN_14036bb60(void* dst, uint32_t dstIndex, const void* src, uint32_t srcIndex, uint32_t count)
{
    if (count == 0) {
        return;
    }
    uint32_t bytes = count << 4;
    memcpy_s(static_cast<uint8_t*>(dst) + (static_cast<uint64_t>(dstIndex) << 4), bytes,
             static_cast<const uint8_t*>(src) + (static_cast<uint64_t>(srcIndex) << 4), bytes);
}
}   // namespace f4m_14036bb60

// @f4 0x14036bbb0
namespace f4m_14036bbb0 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

extern "C" void FUN_14036bbb0(void* self, uint32_t a2, void* a3, uint32_t a4, uint32_t count)
{
    if (count == 0) {
        return;
    }
    uint32_t eax = count << 4;
    uint32_t ebx = a4;
    uint32_t edi = a2;
    uint32_t r8d = a4;
    uint32_t ecx = edi;
    uint32_t edx = eax;
    uint64_t rcx = static_cast<uint64_t>(ecx) << 4;
    uint64_t r8 = static_cast<uint64_t>(r8d) << 4;
    uint32_t r9d = eax;
    rcx += reinterpret_cast<uint64_t>(self);
    r8 += reinterpret_cast<uint64_t>(a3);
    uint32_t esi = count * 8;
    memcpy_s(reinterpret_cast<void*>(rcx), edx, reinterpret_cast<void*>(r8), r9d);
    uint64_t rdi = static_cast<uint64_t>(edi) + 0x155;
    uint64_t r8b = static_cast<uint64_t>(ebx) * 8 + 0xaa8;
    uint64_t rcx2 = reinterpret_cast<uint64_t>(self) + rdi * 8;
    uint32_t edx2 = esi;
    uint32_t r9d2 = esi;
    r8b += reinterpret_cast<uint64_t>(a3);
    memcpy_s(reinterpret_cast<void*>(rcx2), edx2, reinterpret_cast<void*>(r8b), r9d2);
}
}   // namespace f4m_14036bbb0

// @f4 0x14036bc50
namespace f4m_14036bc50 {
extern void* FUN_141b138a0(void* pool, uint32_t size);

void* FUN_14036bc50(void* pool)
{
    uint8_t* node = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(pool) + 0x18);
    if (node != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(pool) + 0x18) =
            *reinterpret_cast<void**>(node + 0x30);
    } else {
        node = static_cast<uint8_t*>(FUN_141b138a0(pool, 0x80));
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pool) + 0xc) += 6;
    }
    *reinterpret_cast<void**>(node + 0x30) = nullptr;
    *reinterpret_cast<uint32_t*>(node + 0x68) = 0;
    return node;
}
}   // namespace f4m_14036bc50

// @f4 0x14036bca0
namespace f4m_14036bca0 {
uint64_t FUN_141b59dd0(uint64_t, uint64_t);

uint64_t FUN_14036bca0(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    outputValue1 = 0;
    const uint64_t callResult1 = FUN_141b59dd0(value1, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value4 = outputValue1;
    *reinterpret_cast<uint64_t*>(arg2) = value4;
    return callResult1;
}
}   // namespace f4m_14036bca0

// @f4 0x14036bcd0
namespace f4m_14036bcd0 {
struct Object;
struct Local20;
struct Local8;
struct Arg1;
struct Type4_8;

struct Object
{
	unsigned __int64 u0;
	Type4_8* p8;
	char pad10[0xc];
	unsigned int u1c;
};

struct Local20
{
	unsigned __int64 u0;
};

struct Local8
{
	unsigned __int64 u0;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

struct Type4_8
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	char pad10[0xa90];
	unsigned __int64 uaa0;
	unsigned __int64 uaa8;
	char padab0[0x54c];
	unsigned int uffc;
};

unsigned char FUN_141b59dd0(unsigned __int64, void*, void*);
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void*, size_t, const void*, size_t);

void FUN_14036bcd0(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2)
{
	Local8 kLocal8;
	Local20 kLocal20;
	unsigned __int64 v0 = apThis->u0;
	kLocal20.u0 = 0;
	kLocal8.u0 = 0;
	unsigned char r0 = FUN_141b59dd0(v0, &kLocal8, &kLocal20);
	if ((unsigned char)r0)
	{
	memcpy_s((void*)kLocal8.u0, 0x1000, apThis->p8, 0x1000);
	Type4_8* v1 = apThis->p8;
	unsigned __int64 v2 = kLocal20.u0;
	if (v1)
	{
	v1->u0 = apArg1->u0;
	unsigned __int64 v3 = apArg1->u8;
	v1->u8 = v3;
	}
	v1->uaa0 = v2;
	v1->uaa8 = auiArg2;
	v1->uffc = 1;
	++apThis->u1c;
	}
}
}   // namespace f4m_14036bcd0

// @f4 0x14036bd70
namespace f4m_14036bd70 {
struct RingQueueCursor14036bd70 {
    __declspec(align(128)) volatile long sequence;
};

struct PointerRingQueue14036bd70 {
    static const uint32_t capacity = 2048;
    void* slots[capacity];
    RingQueueCursor14036bd70 readClaimed;
    RingQueueCursor14036bd70 readCompleted;
    RingQueueCursor14036bd70 writeCompleted;
};

// src: reasoned name from claiming a readable ring slot and advancing the completed reads.
void* PopPointerRingQueue_14036bd70(PointerRingQueue14036bd70* queue)
{
    const uint32_t slotMask = PointerRingQueue14036bd70::capacity - 1;
    long claimed = queue->readClaimed.sequence;
    while (claimed != queue->writeCompleted.sequence) {
        const long next = static_cast<long>(static_cast<uint32_t>(claimed) + 1);
        if (_InterlockedCompareExchange(&queue->readClaimed.sequence, next, claimed) == claimed) {
            const uint32_t index = static_cast<uint32_t>(claimed) & slotMask;
            void*& slot = queue->slots[index];
            void* item = slot;
            slot = nullptr;

            long completed = queue->readCompleted.sequence;
            while (!queue->slots[static_cast<uint32_t>(queue->readCompleted.sequence) & slotMask]) {
                if (queue->readCompleted.sequence == queue->readClaimed.sequence) {
                    break;
                }
                const long nextCompleted = static_cast<long>(static_cast<uint32_t>(completed) + 1);
                if (_InterlockedCompareExchange(&queue->readCompleted.sequence, nextCompleted, completed) != completed) {
                    break;
                }
                completed = queue->readCompleted.sequence;
            }
            return item;
        }
        claimed = queue->readClaimed.sequence;
    }

    return nullptr;
}
}   // namespace f4m_14036bd70

// @f4 0x14036be30
namespace f4m_14036be30 {
struct LockFreeQueue_14036be30 {
    void* items[0x4000];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeHead;

    void* FUN_14036be30();
};

// Pops the next item from a lock-free ring buffer and advances the read tail.
// src: reasoned name
void* LockFreeQueue_14036be30::FUN_14036be30() {
    for (;;) {
        long head = readHead;
        if (head == writeHead) {
            return nullptr;
        }
        if (_InterlockedCompareExchange(&readHead, head + 1, head) == head) {
            void* item = items[head & 0x3fff];
            items[head & 0x3fff] = nullptr;
            long tail = readTail;
            if (!items[readTail & 0x3fff]) {
                do {
                    if (readTail == readHead) {
                        break;
                    }
                    if (_InterlockedCompareExchange(&readTail, tail + 1, tail) != tail) {
                        break;
                    }
                    tail = readTail;
                } while (!items[readTail & 0x3fff]);
            }
            return item;
        }
    }
}
}   // namespace f4m_14036be30

// @f4 0x14036bef0
namespace f4m_14036bef0 {
struct QueueEntry;

struct ConcurrentQueue
{
    QueueEntry* entries[4];
    __declspec(align(128)) volatile long readIndex;
    __declspec(align(128)) volatile long retireIndex;
    __declspec(align(128)) volatile long publishIndex;
};

QueueEntry* FUN_14036bef0(ConcurrentQueue* queue)
{
    long readIndex = queue->readIndex;
    while (readIndex != queue->publishIndex)
    {
        if (_InterlockedCompareExchange(&queue->readIndex, static_cast<long>(static_cast<unsigned long>(readIndex) + 1), readIndex) == readIndex)
        {
            goto claimed;
        }
        readIndex = queue->readIndex;
    }
    return 0;

claimed:

    size_t slot = static_cast<unsigned long>(readIndex) & 3;
    QueueEntry* entry = queue->entries[slot];
    queue->entries[slot] = 0;

    long retireIndex = queue->retireIndex;
    while (!queue->entries[static_cast<unsigned long>(queue->retireIndex) & 3])
    {
        if (queue->retireIndex == queue->readIndex)
        {
            break;
        }
        if (_InterlockedCompareExchange(&queue->retireIndex, static_cast<long>(static_cast<unsigned long>(retireIndex) + 1), retireIndex) != retireIndex)
        {
            break;
        }
        retireIndex = queue->retireIndex;
    }
    return entry;
}
}   // namespace f4m_14036bef0

// @f4 0x14036bfa0
namespace f4m_14036bfa0 {
// addr: 0x14036bfa0
// src: reasoned name

struct FileId14036bfa0
{
    unsigned int uiFile;  // 00
    unsigned int uiExt;   // 04

    FileId14036bfa0& operator=(const FileId14036bfa0& o)
    {
        unsigned __int64 q = ((unsigned __int64)o.uiExt << 32) | o.uiFile;
        uiFile = (unsigned int)q;
        uiExt = (unsigned int)(q >> 32);
        return *this;
    }
};

struct OutId14036bfa0 : public FileId14036bfa0
{
    unsigned int uiDir;   // 08
};

struct Key14036bfa0
{
    unsigned __int64 HighBits;  // 00
    unsigned __int64 LowBits;   // 08
};

struct Iter14036bfa0
{
    void* vtbl;                 // 00
    Key14036bfa0 StartKey;      // 08
    Key14036bfa0 WorkingKey;    // 18
    void* pTr;                  // 28
    void* pCursor;              // 30
};

extern "C" bool FUN_140369ab0(void* tree, void* cursor, Key14036bfa0* key);
extern "C" unsigned int FUN_1403721c0(unsigned int type);
extern "C" void FUN_141b6efb0(FileId14036bfa0* self, unsigned int file, unsigned int ext);

bool FUN_14036bfa0(Iter14036bfa0* self, OutId14036bfa0* out)
{
    Key14036bfa0& key = self->WorkingKey;
    bool bResult = false;
    if (FUN_140369ab0(self->pTr, self->pCursor, &key) && key.HighBits == self->StartKey.HighBits) {
        unsigned int uiExt = FUN_1403721c0((unsigned int)key.HighBits & 0x7F);
        unsigned int uiDir = (unsigned int)(key.LowBits >> 32);
        OutId14036bfa0 tmp;
        FUN_141b6efb0(&tmp, (unsigned int)key.LowBits, uiExt);
        tmp.uiDir = uiDir;
        bResult = true;
        out->uiDir = tmp.uiDir;
        out->FileId14036bfa0::operator=(tmp);
    }
    return bResult;
}
}   // namespace f4m_14036bfa0
