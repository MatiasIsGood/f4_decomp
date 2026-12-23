#define BSTARRAY_SPECIAL_MEMBERS
#define BSTALIGNEDHEAPARRAYALLOCATOR_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#define NDEBUG
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint4.h"
#include "NiMatrix3.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSTAlignedHeapArrayAllocator_16.h"
#include "MemoryManager.h"
#include <new>
#include <emmintrin.h>
#include <intrin.h>
#include <DirectXMath.h>

// The game's global allocation functions use the memory manager.
inline void *operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
inline void operator delete(void *memory) { MemoryManager::Instance().Deallocate(memory, false); }

inline BSFixedString::operator const char *() const { return QString(); }
inline const __m128 &Row(const NiPoint4 &row) { return reinterpret_cast<const __m128 &>(row); }
inline __m128 &Row(NiPoint4 &row) { return reinterpret_cast<__m128 &>(row); }

// A point that fills one SIMD register.
__declspec(align(16)) class AlignedPoint3 : public NiPoint3 {
public:
    AlignedPoint3() {}
    AlignedPoint3(const __m128 &v) { _mm_store_ps(&x, v); }
    const AlignedPoint3 &operator=(const AlignedPoint3 &pt) { _mm_store_ps(&x, _mm_load_ps(&pt.x)); return *this; }
    operator __m128() const { return _mm_load_ps(&x); }
    AlignedPoint3 operator-() const { return AlignedPoint3(_mm_sub_ps(_mm_setzero_ps(), *this)); }
    // Kept copies the game calls for the last piece: the SIMD assignment and the negation.
    const AlignedPoint3 &FUN_1401863e0(const AlignedPoint3 &pt) { _mm_store_ps(&x, _mm_load_ps(&pt.x)); return *this; }
    AlignedPoint3 FUN_140186690() const { return AlignedPoint3(_mm_sub_ps(_mm_setzero_ps(), *this)); }
    float pad;
};

// The engine's scaled rigid transform: rows, translation, scale.
class NiTransform {
public:
    NiTransform() : m_fScale(1.0f) {}
    NiTransform(const NiTransform &other) {
        _mm_store_ps(m_Rotate.m_pEntry[0].m_pt, _mm_load_ps(other.m_Rotate.m_pEntry[0].m_pt));
        _mm_store_ps(m_Rotate.m_pEntry[1].m_pt, _mm_load_ps(other.m_Rotate.m_pEntry[1].m_pt));
        _mm_store_ps(m_Rotate.m_pEntry[2].m_pt, _mm_load_ps(other.m_Rotate.m_pEntry[2].m_pt));
        m_fScale = 1.0f;
        _mm_store_ps(&m_Translate.x, _mm_load_ps(&other.m_Translate.x));
    }
    NiTransform &operator=(const NiTransform &other) {
        m_Rotate = other.m_Rotate;
        m_Translate.x = other.m_Translate.x;
        m_Translate.y = other.m_Translate.y;
        m_Translate.z = other.m_Translate.z;
        m_fScale = other.m_fScale;
        return *this;
    }
    const __m128 &TranslationAndScale() const { return reinterpret_cast<const __m128 &>(m_Translate); }

    NiMatrix3 m_Rotate;     // 0x00
    NiPoint3 m_Translate;   // 0x30
    float m_fScale;         // 0x3C
};
class BSSubIndexTriShape;
struct DismemberCSData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    __m128 boundMin;   // 0x60
    __m128 boundMax;   // 0x70
    uint32_t unk80;
    unsigned limbIndexCount;   // 0x84
    unsigned stumpIndexCount;   // 0x88
    unsigned limbCapIndexCount;   // 0x8C
    unsigned stumpCapIndexCount;   // 0x90
    unsigned limbCuffIndexCount;   // 0x94
    uint32_t unk98;
    unsigned hitBone;   // 0x9C
    unsigned boneMask[8];   // 0xA0
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    void * vertexDesc;   // 0xE0
    uint64_t unkE8;
    void * vertexBuffer;   // 0xF0
    unsigned vertexCount;   // 0xF8
    uint32_t unkFC;
    uint64_t unk100;
    void * originalIndexBuffer;   // 0x108
    unsigned originalIndexCount;   // 0x110
    uint32_t unk114;
    void * stumpIndexBuffer;   // 0x118
    uint64_t unk120;
    void * limbIndexBuffer;   // 0x128
    void * limbCapIndexBuffer;   // 0x130
    void * stumpCapIndexBuffer;   // 0x138
    void * limbCuffIndexBuffer;   // 0x140
    uint64_t unk148;
    NiTransform localTransform;   // 0x150
    NiTransform worldTransform;   // 0x190
    __m128 cutPos;   // 0x1D0
    __m128 cutNormal;   // 0x1E0
    NiPointer<BSSubIndexTriShape> geometry;   // 0x1F0
};
class BSGeometrySegmentData : public NiRefObject {
public:
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
    unsigned segmentCount;   // 0x34
};
class BSShaderProperty : public NiRefObject {
public:
    virtual void Vfunc10();
    virtual void Vfunc18();
    virtual void Vfunc20();
    virtual void Vfunc28();
    virtual void Vfunc30();
    virtual void Vfunc38();
    virtual void Vfunc40();
    virtual void Vfunc48();
    virtual void Vfunc50();
    virtual void Vfunc58();
    virtual void Vfunc60();
    virtual void Vfunc68();
    virtual void Vfunc70();
    virtual void Vfunc78();
    virtual void Vfunc80();
    virtual void Vfunc88();
    virtual void Vfunc90();
    virtual void Vfunc98();
    virtual void VfuncA0();
    virtual void VfuncA8();
    virtual void VfuncB0();
    virtual void VfuncB8();
    virtual void VfuncC0();
    virtual void VfuncC8();
    virtual void VfuncD0();
    virtual void VfuncD8();
    virtual void VfuncE0();
    virtual void VfuncE8();
    virtual void VfuncF0();
    virtual void VfuncF8();
    virtual void Vfunc100();
    virtual void Vfunc108();
    virtual void Vfunc110();
    virtual void Vfunc118();
    virtual void Vfunc120();
    virtual void Vfunc128();
    virtual void Vfunc130();
    virtual void Vfunc138();
    virtual void Vfunc140();
    virtual void Vfunc148();
    virtual void SetupGeometry(BSSubIndexTriShape *geometry);
};
struct BoneNode : NiRefObject {
    BSFixedString name;   // 0x10
    uint64_t unk18[11];
    NiTransform world;   // 0x70
};
struct SkinInstance {
    uint64_t unk00;
    uint64_t unk08;
    BoneNode **bones;   // 0x10
    uint64_t unk18;
    unsigned boneCount;   // 0x20
    int32_t unk24;
    NiTransform **boneWorlds;   // 0x28
};
class NiObjectNET : public NiRefObject {
protected:
    NiObjectNET();
public:
    const BSFixedString &GetName() const { return name; }

    BSFixedString name;   // 0x10
    uint64_t unk18;
    uint64_t unk20;
};
class BSGeometry : public NiObjectNET {
public:
    virtual void Vfunc10();
    virtual void Vfunc18();
    virtual void Vfunc20();
    virtual void Vfunc28();
    virtual void Vfunc30();
    virtual void Vfunc38();
    virtual void Vfunc40();
    virtual void Vfunc48();
    virtual void Vfunc50();
    virtual void Vfunc58();
    virtual void Vfunc60();
    virtual void Vfunc68();
    virtual void Vfunc70();
    virtual void Vfunc78();
    virtual void Vfunc80();
    virtual void Vfunc88();
    virtual void Vfunc90();
    virtual void Vfunc98();
    virtual void VfuncA0();
    virtual void VfuncA8();
    virtual void VfuncB0();
    virtual void VfuncB8();
    virtual void VfuncC0();
    virtual void VfuncC8();
    virtual void VfuncD0();
    virtual void VfuncD8();
    virtual void VfuncE0();
    virtual void VfuncE8();
    virtual void VfuncF0();
    virtual void VfuncF8();
    virtual void Vfunc100();
    virtual void Vfunc108();
    virtual void Vfunc110();
    virtual void Vfunc118();
    virtual void Vfunc120();
    virtual void Vfunc128();
    virtual void Vfunc130();
    virtual void Vfunc138();
    virtual void Vfunc140();
    virtual void Vfunc148();
    virtual void AttachProperty(void *property);
    virtual void Vfunc158();
    virtual void Vfunc160();
    virtual void Vfunc168();
    virtual void Vfunc170();
    virtual void Vfunc178();
    virtual void Vfunc180();
    virtual void Vfunc188();
    virtual void Vfunc190();
    virtual void Vfunc198();
    virtual void Vfunc1A0();
    virtual void Vfunc1A8();
    virtual void Vfunc1B0();
    virtual void Vfunc1B8();
    virtual void Vfunc1C0();
    virtual void Vfunc1C8();
    virtual void AttachChild(BSSubIndexTriShape *child, bool firstAvailable);
    virtual BSGeometrySegmentData *GetSegmentData();
    virtual void SetSegmentData(BSGeometrySegmentData *data);
    BSShaderProperty *QShaderProperty() const { return property; }
    BSSubIndexTriShape *parent;   // 0x28
    NiTransform local;   // 0x30
    uint64_t unk70[22];
    NiPoint3 boundCenter;   // 0x120
    uint32_t unk12C;
    uint64_t unk130;
    NiPointer<BSShaderProperty> property;   // 0x138
    SkinInstance *skin;   // 0x140
};
class BSSubIndexTriShape : public BSGeometry {};
struct BoneReference {
    BoneReference() : index(-1) {}
    NiPointer<BoneNode> root;   // 0x00
    int index;   // 0x08
};

// The bone name map: a B-tree whose nodes come from the scrap heap.
struct BoneMapEntry {
    BSFixedString kName;   // 0x00
    uint64_t unk08[5];
};
class BSTObjectArenaScrapAlloc {
public:
    void *Allocate(unsigned size) const;
private:
    void *scrapHeap;   // 0x00
};
template <class Key, class Value, class MemoryPolicy> struct BSTHashMapTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef MemoryPolicy MPol;
};
template <class Traits> class BSTHashMapBase : public Traits::MPol {
public:
    BSTHashMapBase() {}
    bool SetAtIfNotPresent(const typename Traits::KeyType &key, const typename Traits::ValueType &value) { return SetAtIfNotPresentImpl(key, value); }
};
template <class Key, class Value, class EntryType, class Alloc, unsigned PageSize, unsigned Flags> class BSTBTreePolicy {
public:
    struct Node {
        EntryType entry;   // 0x00
        Node *children[2];   // 0x30
        uint64_t unk40[5];
        unsigned count;   // 0x68
    };
    enum InsertMode { REPLACE_PRESENT, KEEP_PRESENT };
    struct NoOpFunctor {};
    template <class Functor> struct PreviousValueInvokedDetect {
        PreviousValueInvokedDetect(Functor &functor) : next(functor), added(1) {}
        Functor &next;
        unsigned added;
    };
    struct EntryAccum {
        EntryAccum() : key(static_cast<const char *>(0)), right(0) {}
        void MoveToNode(Node *node) {
            new (&node->entry.kName) Key(key);
            node->children[1] = right;
        }
        Key key;
        Node *right;
    };
    bool SetAtIfNotPresentImpl(const Key &key, const Value &value) {
        NoOpFunctor functor;
        return InsertEntryAtRoot(key, value, functor, KEEP_PRESENT);
    }
private:
    template <class Functor> bool InsertEntryAtRoot(const Key &key, const Value &value, Functor &functor, InsertMode mode) {
        if (!root) {
            root = NewNode();
            root->children[0] = 0;
        }
        return InsertEntry(root, key, value, functor, mode);
    }
public:
    template <class Functor> bool InsertEntry(Node *&top, const Key &key, const Value &value, Functor &functor, InsertMode mode) {
        EntryAccum accum;
        Node *node = top;
        unsigned splits = 0;
        PreviousValueInvokedDetect<Functor> detect(functor);
        bool inserted = FUN_1402b9c50(this, node, splits, accum, key, value, detect, mode == KEEP_PRESENT);
        if (splits) {
            Node *parent = NewNode();
            parent->count = 1;
            parent->children[0] = node;
            accum.MoveToNode(parent);
            top = parent;
        }
        used += detect.added;
        return inserted;
    }
    Node *NewNode() {
        Node *node = freeNodes;
        if (node)
            freeNodes = node->children[0];
        else {
            node = static_cast<Node *>(arena.Allocate(PageSize));
            capacity += 6;
        }
        node->children[0] = 0;
        node->count = 0;
        return node;
    }
    Alloc arena;   // 0x00
    unsigned used;   // 0x08
    unsigned capacity;   // 0x0C
    Node *root;   // 0x10
    Node *freeNodes;   // 0x18
};
template <class Key, class Value, class EntryType, class Alloc, unsigned PageSize, unsigned Flags> class BSTBTree
    : public BSTHashMapBase<BSTHashMapTraits<Key, Value, BSTBTreePolicy<Key, Value, EntryType, Alloc, PageSize, Flags> > > {
};
typedef BSTBTree<BSFixedString, unsigned, BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0> BoneNameMap;
typedef BSTBTreePolicy<BSFixedString, unsigned, BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0> BoneNamePolicy;
extern bool FUN_1402b9c50(BoneNamePolicy *, BoneNamePolicy::Node *, unsigned &, BoneNamePolicy::EntryAccum &, const BSFixedString &, const unsigned &,
    BoneNamePolicy::PreviousValueInvokedDetect<BoneNamePolicy::NoOpFunctor> &, bool);

// The clone maps of a cloning process.
class NiObject;
inline unsigned NextPowerOfTwo(unsigned value) {
    unsigned result = 1;
    unsigned bits = 31;
    while (result < value && bits-- != 0)
        result <<= 1;
    return result;
}
template <class Key, class Value> struct BSTScatterTableDefaultKVStorage {
    Key key;
    Value value;
};
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Key, class Value, template <class, class> class Storage> struct BSTScatterTableEntry : public Storage<Key, Value> {
    BSTScatterTableEntry *next;
};
template <class EntryType> struct BSTScatterTableHeapAllocator {
    BSTScatterTableHeapAllocator() {}
    void Free(EntryType *table) const { MemoryManager::Instance().Deallocate(table, false); }
    EntryType *Allocate(unsigned count) const;
};
template <class Key, class Value, template <class, class> class Storage, class Hash, class Alloc, unsigned MinSize> struct BSTScatterTableTraits {
    typedef Alloc AllocatorType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryT;
};
template <class Traits> class BSTScatterTableKernel {
protected:
    typedef typename Traits::EntryT EntryT;
    BSTScatterTableKernel() : capacity(0), freeCount(0), lastFree(0), terminator(QTerminatorAddr()) {}
    static EntryT *QTerminatorAddr();
    unsigned unk00;
    unsigned capacity;
    unsigned freeCount;
    unsigned lastFree;
    EntryT *terminator;
};
template <class Traits> class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
protected:
    BSTScatterTableBase(unsigned size) : entries(0) {
        if (size) {
            this->capacity = NextPowerOfTwo(size);
            this->freeCount = this->capacity;
            this->lastFree = this->capacity;
            entries = allocator.Allocate(this->capacity);
            for (unsigned i = 0; i < this->capacity; ++i)
                entries[i].next = 0;
        }
    }
    ~BSTScatterTableBase() {
        if (entries) {
            typename Traits::EntryT *entry = entries;
            for (unsigned i = this->capacity; i != 0; ++entry) {
                --i;
                if (entry->next)
                    entry->next = 0;
            }
            allocator.Free(entries);
            entries = 0;
        }
        this->capacity = 0;
        this->freeCount = 0;
        this->lastFree = 0;
    }
private:
    typename Traits::AllocatorType allocator;
    typename Traits::EntryT *entries;
};
template <class Key, class Value, template <class, class> class Storage, template <class> class Hash, template <class> class Alloc, unsigned MinSize>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, Storage, Hash<Key>, Alloc<BSTScatterTableEntry<Key, Value, Storage> >, MinSize> > {
    typedef BSTScatterTableBase<BSTScatterTableTraits<Key, Value, Storage, Hash<Key>, Alloc<BSTScatterTableEntry<Key, Value, Storage> >, MinSize> > Base;
protected:
    BSTScatterTable(unsigned size) : Base(size) {}
};
template <class Key, class Value, template <class, class> class Table> class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > > {
public:
    BSTHashMap() {}
};
// The clone maps start with 256 entries.
template <class Key, class Value> struct NiTCloneTable
    : public BSTScatterTable<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 256> {
    NiTCloneTable(unsigned size = 0) : BSTScatterTable<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 256>(size) {}
};
typedef BSTScatterTableTraits<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, NiObject *, BSTScatterTableDefaultKVStorage> >, 256> CloneMapTraits;
typedef BSTScatterTableTraits<NiObject *, bool, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject *>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject *, bool, BSTScatterTableDefaultKVStorage> >, 256> ProcessMapTraits;
template <class Value> class NiTCloneMap : public BSTHashMap<NiObject *, Value, NiTCloneTable> {
public:
    NiTCloneMap() {}
};
extern const unsigned DAT_1436d8ca8, DAT_1436d8cac;
template <> inline CloneMapTraits::EntryT *BSTScatterTableKernel<CloneMapTraits>::QTerminatorAddr() {
    return const_cast<EntryT *>(reinterpret_cast<const EntryT *>(&DAT_1436d8ca8));
}
template <> inline ProcessMapTraits::EntryT *BSTScatterTableKernel<ProcessMapTraits>::QTerminatorAddr() {
    return const_cast<EntryT *>(reinterpret_cast<const EntryT *>(&DAT_1436d8cac));
}
extern uint8_t DAT_1438488fc;
extern const NiPoint3 DAT_1438487d0;
enum CopyType { COPY_NONE, COPY_EXACT, COPY_UNIQUE };
extern CopyType DAT_145c08ea0;
class NiCloningProcess {
public:
    // Q14: the scale is copied field by field so all five constructor copies stay inside the inline budget.
    NiCloningProcess() : copyType(DAT_145c08ea0), appendCharacter(DAT_1438488fc) { scale.x = DAT_1438487d0.x; scale.y = DAT_1438487d0.y; scale.z = DAT_1438487d0.z; }
    static CopyType GetDefaultCopyType() { return DAT_145c08ea0; }
    static unsigned char GetDefaultAppendCharacter() { return DAT_1438488fc; }
    static const NiPoint3 &GetDefaultScale() { return DAT_1438487d0; }
    void FUN_1401c8ec0(float size) { scale.x = scale.y = scale.z = size; }

    uint64_t unk00;
    NiTCloneMap<NiObject *> cloneMap;   // 0x08
    uint64_t unk30;
    NiTCloneMap<bool> processMap;   // 0x38
    CopyType copyType;   // 0x60
    unsigned char appendCharacter;   // 0x64
    NiPoint3 scale;   // 0x68
};
class BSCloningProcess : public NiCloningProcess {
public:
    BSCloningProcess(float size) {
        FUN_1401c8ec0(size);
    }
};

// A string with 4096 characters of its own storage.
class FixedLengthMemoryManagementPol {};
template <class Char, unsigned Size, class Policy> class BSStringT {
public:
    int SPrintF(const Char *format, ...);
    operator const Char *() const { return text ? text : ""; }
protected:
    Char local[Size];
    Char *text;
    unsigned short length, capacity;
};
typedef BSStringT<char, 4096, FixedLengthMemoryManagementPol> NameBufferBase;
class NameBuffer : public NameBufferBase {
public:
    NameBuffer() { text = 0; length = 0; capacity = 0; }
    ~NameBuffer() { if (text) text = 0; }
};
// The same buffer where the game calls its constructor (0x14029f670) and destructor (0x14029ff50) out of line.
class FUN_14029f670 : public NameBufferBase {
public:
    FUN_14029f670();
    void FUN_14029ff50();
};

class NiExtraData : public NiRefObject {
public:
    NiExtraData();
    BSFixedString name;   // 0x10
};
extern void FUN_141b966c0(NiExtraData *, const BSFixedString *);
extern BSFixedString DAT_1458e2a00, DAT_1458e29e8, DAT_1458d53a0;
class BSDismembermentLimbExtraData : public NiExtraData {
public:
    enum GEOMETRY_TYPE { STUMP, LIMB, LIMB_CAP, STUMP_CAP, MEAT_CUFF };
    BSDismembermentLimbExtraData(int limbIndex, GEOMETRY_TYPE geometry) : limb(limbIndex), type(geometry) {
        FUN_141b966c0(this, &DAT_1458e2a00);
    }
    static const BSFixedString &FUN_1402c0830() { return DAT_1458e2a00; }
    virtual ~BSDismembermentLimbExtraData();
    int limb;   // 0x18
    GEOMETRY_TYPE type;   // 0x1C
};
class NiProperty;
// The flags word of a scene object; each class packs its own fields into it.
template <class T, class Owner> class NiTFlags {
public:
    NiTFlags() : bits(0) {}
    void SetBit(bool set, T mask) {
        if (set)
            bits |= mask;
        else
            bits &= ~mask;
    }
    void SetField(T value, T mask, T position) { bits = (bits & ~mask) | (value << position); }
private:
    T bits;
};
class NiAlphaProperty : public NiObjectNET {
public:
    enum AlphaFunction { ALPHA_ONE, ALPHA_ZERO, ALPHA_SRCCOLOR, ALPHA_INVSRCCOLOR, ALPHA_DESTCOLOR, ALPHA_INVDESTCOLOR, ALPHA_SRCALPHA, ALPHA_INVSRCALPHA };
    enum TestFunction { TEST_ALWAYS, TEST_LESS, TEST_EQUAL, TEST_LESSEQUAL, TEST_GREATER, TEST_NOTEQUAL, TEST_GREATEREQUAL, TEST_NEVER };
    NiAlphaProperty() {
        SetAlphaBlending(false);
        SetSrcBlendMode(ALPHA_SRCALPHA);
        SetDestBlendMode(ALPHA_INVSRCALPHA);
        flags.SetBit(false, 0x200);
        flags.SetField(TEST_ALWAYS, 0x1c00, 10);
        testRef = 0;
    }
    virtual ~NiAlphaProperty();
    void SetAlphaBlending(bool enable) { flags.SetBit(enable, 0x1); }
    void SetSrcBlendMode(AlphaFunction mode) { flags.SetField(mode, 0x1e, 1); }
    void SetDestBlendMode(AlphaFunction mode) { flags.SetField(mode, 0x1e0, 5); }
    void SetAlphaTesting(bool enable) { flags.SetBit(enable, 0x200); }
    void SetTestMode(TestFunction mode) { flags.SetField(mode, 0x1c00, 10); }
private:
    NiTFlags<unsigned short, NiProperty> flags;   // 0x28
    unsigned char testRef;   // 0x2A
};

// One severed piece queued for the game thread.
namespace BSDismember {
struct SeveredLimbData {
    SeveredLimbData() {}
    SeveredLimbData(const SeveredLimbData &other) : spGeometry(other.spGeometry), localTransform(other.localTransform),
        worldTransform(other.worldTransform) {
        _mm_store_ps(&cutPosition.x, _mm_load_ps(&other.cutPosition.x));
        _mm_store_ps(&cutNormal.x, _mm_load_ps(&other.cutNormal.x));
        meatCuff = other.meatCuff;
    }
    NiPointer<BSSubIndexTriShape> spGeometry;   // 0x00
    NiTransform localTransform;   // 0x10
    NiTransform worldTransform;   // 0x50
    AlignedPoint3 cutPosition;   // 0x90
    AlignedPoint3 cutNormal;   // 0xA0
    bool meatCuff;   // 0xB0
};
}
using BSDismember::SeveredLimbData;
struct SeveredLimbList : BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator, BSTArrayBase {
    unsigned FUN_1402bdbc0(const SeveredLimbData &item) {
        BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor functor(this);
        unsigned index = AddUninitialized(functor, iAllocSize, sizeof(SeveredLimbData));
        if (index != ~0u)
            FUN_1402b8200(index, 1, item);
        return index;
    }
    void FUN_1402b8200(unsigned index, unsigned count, const SeveredLimbData &item) {
        SeveredLimbData *items = static_cast<SeveredLimbData *>(pBuffer) + index;
        for (unsigned i = 0; i < count; ++i, ++items)
            new (items) SeveredLimbData(item);
    }
};
// The objects attached for one body part.
struct LimbObjectList : BSTArrayHeapAllocator, BSTArrayBase {
    unsigned Add(BSSubIndexTriShape *object) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        unsigned index = AddUninitialized(functor, capacity, sizeof(NiPointer<BSSubIndexTriShape>));
        if (index != ~0u)
            new (static_cast<NiPointer<BSSubIndexTriShape> *>(data) + index) NiPointer<BSSubIndexTriShape>(object);
        return index;
    }
};
struct BSDismembermentExtraData {
    uint64_t unk00[3];
    LimbObjectList limbObjects[26];   // 0x18
};

// The cut a visitor applies to every geometry of a piece.
struct CutParameters {
    NiTransform localTransform;   // 0x00
    NiTransform worldTransform;   // 0x40
    NiPoint3 origin, center, normal, planeOrigin, planeNormal;   // 0x80
    void *material;   // 0xC0
    float radius, nearLimit, farLimit;   // 0xC8
    bool inverted;   // 0xD4
};
struct CutSettings {
    NiMatrix3 rotation;   // 0x00
    uint64_t unk30[4];
    void *material;   // 0x50
    uint64_t unk58[5];
    uint32_t unk80;
    float nearLimit;   // 0x84
    float farLimit;   // 0x88
    int limb;   // 0x8C
    uint32_t unk90;
    unsigned segment;   // 0x94
    uint8_t unk98[3];
    bool flag9B;   // 0x9B
    uint8_t unk9C[2];
    bool flag9E;   // 0x9E
};
struct CutVisitor {
    CutParameters *cut;
    bool *clipped;
    const CutSettings *settings;
};
struct CutPlane {
    uint8_t unk0000[0x8440];
    AlignedPoint3 origin;   // 0x8440
    AlignedPoint3 normal;   // 0x8450
};
struct BuildContext {
    AlignedPoint3 *center;
    CutSettings *target;
    NiPoint3 *extent;
    BoneNameMap *boneNames;
    CutPlane *cutPlane;
    const char *namePrefix;
    SeveredLimbList *output;
    int operator()(DismemberCSData *task) const;
};

extern const __m128 DAT_142c68f70;
extern char DAT_1461e0900;
extern bool FUN_140244840(const NiMatrix3 *, NiMatrix3 *);
extern void FUN_141bb3440(SkinInstance *, unsigned, BoneReference *);
extern BoneNode *FUN_141ba1910(BoneNode *, int, bool *);
extern void FUN_1402ad440(DismemberCSData *);
extern void FUN_1402bd880(DismemberCSData *, int);
extern void *FUN_141d0bee0(void *, void *, void *, void *);
extern void FUN_141d0df60(void *, void *);
extern BSSubIndexTriShape *FUN_141cd4f20(void *, void *, void *, unsigned, unsigned, unsigned);
extern void FUN_141bb1a90(NiPoint3 *, unsigned, const NiPoint3 *);
extern void FUN_141cd5140(BSSubIndexTriShape *, unsigned, unsigned, unsigned, bool);
extern void FUN_141b9cd00(BSGeometrySegmentData *);
extern void FUN_141bb14c0(BSSubIndexTriShape *, SkinInstance *);
extern NiRefObject *FUN_141b94be0(NiRefObject *, NiCloningProcess *);
extern void FUN_141b97820(BSSubIndexTriShape *, BSFixedString &&);
extern void FUN_141cd52d0(BSSubIndexTriShape *, unsigned, void *);
extern unsigned FUN_141b9d810(BSGeometrySegmentData *, unsigned);
extern void FUN_141b9d510(BSGeometrySegmentData *, unsigned, int, uint8_t);
extern void *FUN_141c0f840(BSSubIndexTriShape *);
extern void FUN_141b97a60(BSSubIndexTriShape *, const BSFixedString *), FUN_141b978c0(BSSubIndexTriShape *, NiExtraData *);
extern BSDismembermentExtraData *FUN_1402b94e0(BSSubIndexTriShape *, const BSFixedString *, bool *);
extern void FUN_1402bde10(BSDismembermentExtraData *, int, BSSubIndexTriShape *);
inline BSDismembermentExtraData *FUN_1402b98a0(BSSubIndexTriShape *geometry) {
    bool created;
    return FUN_1402b94e0(geometry, &DAT_1458e29e8, &created);
}
extern void FUN_1427bc3e0(BSShaderProperty *, unsigned, bool);
// NiPointer members the game calls out of line for the last piece: two pointer reads and the assignment.
inline BSSubIndexTriShape *FUN_1402a0560(const NiPointer<BSSubIndexTriShape> *pointer) { return *pointer; }
inline BSGeometrySegmentData *FUN_1402bd440(const NiPointer<BSGeometrySegmentData> *pointer) { return *pointer; }
inline void FUN_1402bd190(NiPointer<BSSubIndexTriShape> *pointer, const NiPointer<BSSubIndexTriShape> *other) { *pointer = *other; }
extern void FUN_1402bad70(BSSubIndexTriShape *, CutVisitor *);
// Clips every geometry below a piece against the cut.
inline void ClipPiece(BSSubIndexTriShape *piece, CutParameters &cut, const CutSettings *settings, bool clipped) {
    CutVisitor visitor = {&cut, &clipped, settings};
    FUN_1402bad70(piece, &visitor);
}
extern void FUN_1402bd1d0(NiPointer<BSSubIndexTriShape> *, BSSubIndexTriShape *);

inline DirectX::XMMATRIX RotationToXMMATRIX(const NiMatrix3 &m) {
    return DirectX::XMMATRIX(_mm_load_ps(m.m_pEntry[0].m_pt), _mm_load_ps(m.m_pEntry[1].m_pt), _mm_load_ps(m.m_pEntry[2].m_pt),
                             DirectX::g_XMIdentityR3);
}
inline AlignedPoint3 Apply(const NiTransform &t, const AlignedPoint3 &v) {
    __m128 scale = _mm_shuffle_ps(t.TranslationAndScale(), t.TranslationAndScale(), 0xff);
    __m128 x = DirectX::XMVectorMultiply(_mm_load_ps(t.m_Rotate.m_pEntry[0].m_pt), DirectX::XMVectorSplatX(v));
    __m128 y = DirectX::XMVectorMultiply(_mm_load_ps(t.m_Rotate.m_pEntry[1].m_pt), DirectX::XMVectorSplatY(v));
    __m128 z = DirectX::XMVectorMultiply(_mm_load_ps(t.m_Rotate.m_pEntry[2].m_pt), DirectX::XMVectorSplatZ(v));
    return AlignedPoint3(_mm_add_ps(DirectX::XMVectorMultiply(_mm_add_ps(_mm_add_ps(y, x), z), scale), t.TranslationAndScale()));
}
// src: PC_PDB_2019 0x1402b4b90
int BuildContext::operator()(DismemberCSData *task) const {
    NiPointer<BSSubIndexTriShape> &source = task->geometry;
    {
      BSSubIndexTriShape *geometry = source;
      SkinInstance *skin = geometry->skin;
      if (geometry->parent) {
          // Compute the cut bounds before connecting the selected skin bones.
          AlignedPoint3 cutPosition(task->cutPos);
          AlignedPoint3 cutNormal(task->cutNormal);
          if (*center == NiPoint3::ZERO) {
              NiMatrix3 inverse;
              if (!FUN_140244840(&target->rotation, &inverse)) {
                  Row(inverse.m_pEntry[0]) = _mm_setzero_ps();
                  Row(inverse.m_pEntry[1]) = _mm_setzero_ps();
                  Row(inverse.m_pEntry[2]) = _mm_setzero_ps();
              }
              DirectX::XMMATRIX rotation = RotationToXMMATRIX(inverse);
              __m128 minimum = DirectX::XMVector3Transform(task->boundMin, rotation);
              __m128 maximum = DirectX::XMVector3Transform(task->boundMax, rotation);
              __m128 midpoint = DirectX::XMVectorAdd(minimum, DirectX::XMVectorMultiply(DirectX::XMVectorSubtract(maximum, minimum), DAT_142c68f70));
              DirectX::XMStoreFloat3A(reinterpret_cast<DirectX::XMFLOAT3A *>(center), midpoint);
              DirectX::XMStoreFloat3A(reinterpret_cast<DirectX::XMFLOAT3A *>(extent), DirectX::XMVectorAbs(DirectX::XMVectorSubtract(minimum, maximum)));
              *center = Apply(geometry->local, *center);
              *center = Apply(task->worldTransform, *center);
          }
          for (unsigned bone = 0; bone < 256; bone++) {
              if (!(task->boneMask[bone >> 5] & (1u << (bone & 31))) || bone >= skin->boneCount)
                  continue;
              BoneReference reference;
              FUN_141bb3440(skin, bone, &reference);
              BoneNode *found = reference.root;
              if (reference.index >= 0 && found) {
                  bool created = false;
                  found = FUN_141ba1910(found, reference.index, &created);
              }
              NiPointer<BoneNode> node(found);
              skin->bones[bone] = node;
              skin->boneWorlds[bone] = node ? &node->world : 0;
              boneNames->SetAtIfNotPresent(node->name, 0);
          }
          // Build the skinned geometry used as the source for the detached pieces.
          NiPointer<BSSubIndexTriShape> mesh;
          if (task->vertexCount > 0 && task->hitBone != 255) {
              BSCloningProcess cloning(1.0f);
              cloning.FUN_1401c8ec0(1.0f);
              cloning.copyType = COPY_EXACT;
              void *buffers = FUN_141d0bee0(&DAT_1461e0900, task->vertexBuffer, task->vertexDesc, task->limbIndexBuffer);
              FUN_141d0df60(&DAT_1461e0900, task->vertexBuffer);
              FUN_141d0df60(&DAT_1461e0900, task->limbIndexBuffer);
              void *memory = MemoryManager::Instance().Allocate(0x190, 16, true);
              mesh = memory ? FUN_141cd4f20(memory, buffers, task->vertexDesc, task->vertexCount, task->limbIndexCount / 3, 1) : 0;
              AlignedPoint3 lower(task->boundMin);
              AlignedPoint3 upper(task->boundMax);
              NiPoint3 bounds[2];
              bounds[0] = lower;
              bounds[1] = upper;
              FUN_141bb1a90(&mesh->boundCenter, 2, bounds);
              FUN_141cd5140(mesh, 0, 255, mesh->GetSegmentData()->segmentCount, false);
              FUN_141b9cd00(mesh->GetSegmentData());
              FUN_141bb14c0(mesh, skin);
              BSShaderProperty *property = static_cast<BSShaderProperty *>(FUN_141b94be0(geometry->property, &cloning));
              if (property)
                  property->SetupGeometry(mesh);
              mesh->property = property;
              NameBuffer buffer;
              buffer.SPrintF("%s_%s", DAT_1458d53a0.QString(), static_cast<const char *>(geometry->GetName()));
              FUN_141b97820(mesh, BSFixedString(static_cast<const char *>(buffer)));
          }
          NiPointer<BSGeometrySegmentData> originalData(geometry->GetSegmentData());
          NiPointer<BSGeometrySegmentData> meshData(mesh ? mesh->GetSegmentData() : 0);
          if (task->originalIndexCount && !target->flag9E) {
              FUN_141cd52d0(source, task->originalIndexCount, task->originalIndexBuffer);
              FUN_141d0df60(&DAT_1461e0900, task->originalIndexBuffer);
          } else {
              for (unsigned i = 0; i < FUN_141b9d810(originalData, target->segment); ++i)
                  FUN_141b9d510(originalData, target->segment, i, false);
          }
          // Existing geometry can already carry a dismemberment attachment.
          void *existing = FUN_141c0f840(geometry);
          if (!target->flag9E && task->limbIndexCount > 0 && mesh && !existing) {
              BSCloningProcess cloning(1.0f);
              cloning.FUN_1401c8ec0(1.0f);
              cloning.copyType = COPY_EXACT;
              NiPointer<BSSubIndexTriShape> piece(static_cast<BSSubIndexTriShape *>(FUN_141b94be0(mesh, &cloning)));
              BSDismembermentLimbExtraData *extra = new BSDismembermentLimbExtraData(target->limb, BSDismembermentLimbExtraData::LIMB);
              FUN_141b97a60(piece, &BSDismembermentLimbExtraData::FUN_1402c0830());
              FUN_141b978c0(piece, extra);
              BSDismembermentExtraData *attached = FUN_1402b98a0(geometry);
              FUN_1402bde10(attached, target->limb, piece);
              BSShaderProperty *shader = piece->QShaderProperty();
              FUN_1427bc3e0(shader, 25, true);
              FUN_1427bc3e0(shader, 47, true);
              piece->SetSegmentData(meshData);
              FUN_141cd52d0(piece, task->limbIndexCount, task->limbIndexBuffer);
              FUN_141d0df60(&DAT_1461e0900, task->limbIndexBuffer);
              FUN_141cd5140(piece, 0, 255, task->limbIndexCount / 3, true);
              CutParameters cut;
              cut.origin = cutPosition;
              cut.center = NiPoint3(*center);
              cut.normal = cutNormal;
              cut.planeOrigin = NiPoint3(cutPlane->origin);
              cut.planeNormal = NiPoint3(cutPlane->normal);
              cut.radius = (extent->z + extent->y) * 0.5f;
              cut.nearLimit = target->nearLimit;
              cut.material = target->material;
              cut.farLimit = target->farLimit;
              cut.localTransform = task->localTransform;
              cut.worldTransform = task->worldTransform;
              cut.inverted = false;
              ClipPiece(piece, cut, target, false);
              geometry->parent->AttachChild(piece, true);
          }
          if (!target->flag9B && task->stumpIndexCount > 0 && !existing) {
              BSCloningProcess cloning(1.0f);
              cloning.FUN_1401c8ec0(1.0f);
              cloning.copyType = COPY_EXACT;
              NiPointer<BSSubIndexTriShape> remaining(static_cast<BSSubIndexTriShape *>(FUN_141b94be0(geometry, &cloning)));
              FUN_141b97a60(remaining, &DAT_1458e29e8);
              BSDismembermentExtraData *attached = FUN_1402b98a0(geometry);
              attached->limbObjects[target->limb].Add(remaining);
              remaining->SetSegmentData(originalData);
              FUN_141cd52d0(remaining, task->stumpIndexCount, task->stumpIndexBuffer);
              FUN_141d0df60(&DAT_1461e0900, task->stumpIndexBuffer);
              FUN_141cd5140(remaining, target->segment, 255, task->stumpIndexCount / 3, true);
              NameBuffer buffer;
              buffer.SPrintF("%s_%s", namePrefix, static_cast<const char *>(geometry->GetName()));
              FUN_141b97820(remaining, BSFixedString(static_cast<const char *>(buffer)));
              BSDismembermentLimbExtraData *extra = new BSDismembermentLimbExtraData(target->limb, BSDismembermentLimbExtraData::STUMP);
              FUN_141b97a60(remaining, &BSDismembermentLimbExtraData::FUN_1402c0830());
              FUN_141b978c0(remaining, extra);
              SeveredLimbData record;
              record.spGeometry = remaining;
              record.cutPosition = cutPosition;
              record.cutNormal = -cutNormal;
              record.localTransform = task->localTransform;
              record.worldTransform = task->worldTransform;
              record.meatCuff = false;
              output->FUN_1402bdbc0(record);
          }
          if (!target->flag9B && task->limbCapIndexCount > 0 && mesh && !existing) {
              BSCloningProcess cloning(1.0f);
              cloning.FUN_1401c8ec0(1.0f);
              cloning.copyType = COPY_EXACT;
              NiPointer<BSSubIndexTriShape> piece(static_cast<BSSubIndexTriShape *>(FUN_141b94be0(mesh, &cloning)));
              BSShaderProperty *shader = piece->QShaderProperty();
              FUN_1427bc3e0(shader, 25, true);
              FUN_1427bc3e0(shader, 47, true);
              BSDismembermentLimbExtraData *extra = new BSDismembermentLimbExtraData(target->limb, BSDismembermentLimbExtraData::LIMB_CAP);
              FUN_141b97a60(piece, &BSDismembermentLimbExtraData::FUN_1402c0830());
              FUN_141b978c0(piece, extra);
              BSDismembermentExtraData *attached = FUN_1402b98a0(geometry);
              FUN_1402bde10(attached, target->limb, piece);
              piece->SetSegmentData(meshData);
              FUN_141cd52d0(piece, task->limbCapIndexCount, task->limbCapIndexBuffer);
              FUN_141d0df60(&DAT_1461e0900, task->limbCapIndexBuffer);
              FUN_141cd5140(piece, 0, 255, task->limbCapIndexCount / 3, true);
              SeveredLimbData record;
              record.spGeometry = piece;
              record.cutPosition = cutPosition;
              record.cutNormal = -cutNormal;
              record.localTransform = task->localTransform;
              record.worldTransform = task->worldTransform;
              record.meatCuff = false;
              output->FUN_1402bdbc0(record);
          }
          if (!target->flag9E && task->stumpCapIndexCount > 0 && mesh && !existing) {
              BSCloningProcess cloning(1.0f);
              cloning.FUN_1401c8ec0(1.0f);
              cloning.copyType = COPY_EXACT;
              NiPointer<BSSubIndexTriShape> piece(static_cast<BSSubIndexTriShape *>(FUN_141b94be0(mesh, &cloning)));
              BSDismembermentExtraData *attached = FUN_1402b98a0(geometry);
              FUN_1402bde10(attached, target->limb, piece);
              piece->SetSegmentData(meshData);
              FUN_141cd52d0(piece, task->stumpCapIndexCount, task->stumpCapIndexBuffer);
              FUN_141d0df60(&DAT_1461e0900, task->stumpCapIndexBuffer);
              FUN_141cd5140(piece, 0, 255, task->stumpCapIndexCount / 3, true);
              BSShaderProperty *shader = piece->QShaderProperty();
              FUN_1427bc3e0(shader, 27, true);
              FUN_1427bc3e0(shader, 40, true);
              NiAlphaProperty *alpha = new NiAlphaProperty;
              alpha->SetAlphaBlending(true);
              alpha->SetSrcBlendMode(NiAlphaProperty::ALPHA_SRCALPHA);
              alpha->SetDestBlendMode(NiAlphaProperty::ALPHA_INVSRCALPHA);
              piece->AttachProperty(alpha);
              CutParameters cut;
              cut.origin = cutPosition;
              cut.center = NiPoint3(*center);
              cut.normal = cutNormal;
              cut.planeOrigin = NiPoint3(cutPlane->origin);
              cut.planeNormal = NiPoint3(cutPlane->normal);
              cut.radius = (extent->z + extent->y) * 0.5f;
              cut.nearLimit = target->nearLimit;
              cut.material = target->material;
              cut.localTransform = task->localTransform;
              cut.worldTransform = task->worldTransform;
              cut.inverted = false;
              ClipPiece(piece, cut, target, true);
              NameBuffer buffer;
              buffer.SPrintF("MeatCuff_%s", static_cast<const char *>(geometry->GetName()));
              FUN_141b97820(piece, BSFixedString(static_cast<const char *>(buffer)));
              BSDismembermentLimbExtraData *extra = new BSDismembermentLimbExtraData(target->limb, BSDismembermentLimbExtraData::STUMP_CAP);
              FUN_141b97a60(piece, &BSDismembermentLimbExtraData::FUN_1402c0830());
              FUN_141b978c0(piece, extra);
              geometry->parent->AttachChild(piece, true);
          }
          if (!target->flag9B && task->limbCuffIndexCount > 0 && mesh && !existing) {
              BSCloningProcess cloning(1.0f);
              cloning.FUN_1401c8ec0(1.0f);
              cloning.copyType = COPY_EXACT;
              NiPointer<BSSubIndexTriShape> reference(static_cast<BSSubIndexTriShape *>(FUN_141b94be0(mesh.operator->(), &cloning)));
              BSDismembermentExtraData *attached = FUN_1402b98a0(geometry);
              FUN_1402bde10(attached, target->limb, FUN_1402a0560(&reference));
              BSSubIndexTriShape *piece = reference.operator->();
              piece->SetSegmentData(FUN_1402bd440(&meshData));
              FUN_141cd52d0(piece, task->limbCuffIndexCount, task->limbCuffIndexBuffer);
              FUN_141d0df60(&DAT_1461e0900, task->limbCuffIndexBuffer);
              FUN_141cd5140(piece, 0, 255, task->limbCuffIndexCount / 3, true);
              BSShaderProperty *shader = piece->QShaderProperty();
              FUN_1427bc3e0(shader, 27, true);
              FUN_1427bc3e0(shader, 40, true);
              NiAlphaProperty *alpha = new NiAlphaProperty;
              alpha->SetAlphaBlending(true);
              alpha->SetSrcBlendMode(NiAlphaProperty::ALPHA_SRCALPHA);
              alpha->SetDestBlendMode(NiAlphaProperty::ALPHA_INVSRCALPHA);
              piece->AttachProperty(alpha);
              FUN_14029f670 buffer;
              buffer.SPrintF("MeatCuff_%s", static_cast<const char *>(geometry->GetName()));
              FUN_141b97820(piece, BSFixedString(static_cast<const char *>(buffer)));
              BSDismembermentLimbExtraData *extra = new BSDismembermentLimbExtraData(target->limb, BSDismembermentLimbExtraData::MEAT_CUFF);
              FUN_141b97a60(piece, &BSDismembermentLimbExtraData::FUN_1402c0830());
              FUN_141b978c0(piece, extra);
              {
              SeveredLimbData record;
              FUN_1402bd190(&record.spGeometry, &reference);
              record.cutPosition.FUN_1401863e0(cutPosition);
              record.cutNormal.FUN_1401863e0(cutNormal.FUN_140186690());
              record.localTransform = task->localTransform;
              record.worldTransform = task->worldTransform;
              record.meatCuff = true;
              output->FUN_1402bdbc0(record);
              }
              buffer.FUN_14029ff50();
          }
      }
    }
    FUN_1402bd1d0(&source, 0);
    FUN_1402ad440(task);
    FUN_1402bd880(task, 1);
    return 1;
}
