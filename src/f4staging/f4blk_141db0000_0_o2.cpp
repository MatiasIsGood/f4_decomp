// src/f4staging/f4blk_141db0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "hkPlanarPrelude.h"
#include <string.h>
#include <stdint.h>

// @f4 0x141db0200
namespace f4m_141db0200 {
extern unsigned char DAT_146544230[];

void* FUN_141b97a10(void*, void*);
void FUN_141b97a60(void*, void*);

int FUN_141db0200(void*, void* object)
{
    if (FUN_141b97a10(object, DAT_146544230) != 0) {
        FUN_141b97a60(object, DAT_146544230);
    }
    return 0;
}
}   // namespace f4m_141db0200

// @f4 0x141db0240
namespace f4m_141db0240 {
extern unsigned char DAT_146544230[];

void* FUN_141b97a10(void*, void*);
void FUN_141b97a60(void*, void*);

int FUN_141db0240(void* object)
{
    if (FUN_141b97a10(object, DAT_146544230) != 0) {
        FUN_141b97a60(object, DAT_146544230);
    }
    return 0;
}
}   // namespace f4m_141db0240

// @f4 0x141db02a0
namespace f4m_141db02a0 {
extern char DAT_146544208;  // the property key

void* FUN_141b97a10(void* object, void* key);
void FUN_141da6c30(void* property, int mode);

// Looks the property DAT_146544208 up on the object (FUN_141b97a10); when found, flags the holder's byte and runs
// FUN_141da6c30 on it. Returns 0.
int FUN_141db02a0(uint8_t** holder, void* object)
{
    void* property = FUN_141b97a10(object, &DAT_146544208);
    if (property) {
        **holder = 1;
        FUN_141da6c30(property, 0);
    }
    return 0;
}
}   // namespace f4m_141db02a0

// @f4 0x141db0300
namespace f4m_141db0300 {
struct Arg1;
struct Object;
struct Type2_0;

struct Arg1
{
	char pad00[0x10];
	unsigned __int64 u10;
};

struct Object
{
	Type2_0* p0;
	unsigned __int64 u8;
};

struct Type2_0
{
	Arg1* p0;
};

unsigned int FUN_1414b0240(void*);
extern "C" __declspec(dllimport) int __cdecl strncmp(const char*, const char*, size_t);

unsigned int FUN_141db0300(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 v0 = apArg1->u10 & 0xfffffffffffffffe;
	unsigned int r0 = FUN_1414b0240(&apArg1->u10);
	unsigned int r1 = (unsigned int)strncmp((const char*)apThis->u8, (const char*)v0, (int)((unsigned int)r0));
	Type2_0* v2;
	v2 = (Type2_0*)r1;
	if (!(unsigned int)r1)
	{
	Type2_0* v1 = (Type2_0*)apThis->p0;
	apThis->p0->p0 = apArg1;
	v2 = (Type2_0*)v1;
	}
	return !apThis->p0->p0;
}
}   // namespace f4m_141db0300

// @f4 0x141db0390
namespace f4m_141db0390 {
struct Object;
struct Type1_8;
struct Arg1;
struct Type3_0;

struct Object
{
	Type3_0* p0;
	Type1_8* p8;
};

struct Type1_8
{
	char pad00[0x10];
	unsigned __int64 u10;
};

struct Arg1
{
	unsigned __int64 u0;
};

struct Type3_0
{
	Arg1* p0;
};

unsigned int FUN_1414b0240(void*);
extern "C" __declspec(dllimport) int __cdecl strncmp(const char*, const char*, size_t);

unsigned int FUN_141db0390(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 v0 = apThis->p8->u10 & 0xfffffffffffffffe;
	unsigned int r0 = FUN_1414b0240(&apThis->p8->u10);
	unsigned int r1 = (unsigned int)strncmp((const char*)apArg1->u0, (const char*)v0, (int)((unsigned int)r0));
	Type3_0* v2;
	v2 = (Type3_0*)r1;
	if (!(unsigned int)r1)
	{
	Type3_0* v1 = (Type3_0*)apThis->p0;
	apThis->p0->p0 = apArg1;
	v2 = (Type3_0*)v1;
	}
	return !apThis->p0->p0;
}
}   // namespace f4m_141db0390

// @f4 0x141db0590
namespace f4m_141db0590 {
struct hkBitFieldWords
{
    uint32_t* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkBitFieldStorage
{
    hkBitFieldWords m_words;
    int m_numBits;
};

// Applies op to each word of ret and the matching word of a, storing the result in ret.
void FUN_141db0590(hkBitFieldStorage& ret, const hkBitFieldStorage& a, uint32_t (*op)(uint32_t, uint32_t))
{
    int64_t numWords = a.m_words.m_size;
    uint32_t* dst = ret.m_words.m_data;
    const uint32_t* src = a.m_words.m_data;
    while (numWords--)
        dst[numWords] = op(dst[numWords], src[numWords]);
}
}   // namespace f4m_141db0590

// @f4 0x141db05f0
namespace f4m_141db05f0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object4* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x38];
    int m38; // +0x38
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


Object2* FUN_140df2780(void*, void*);

int FUN_141db05f0(Object3* aP0, Object* apArg1)
{
    Object2* result = (Object2*)(FUN_140df2780(aP0, apArg1));
    if (0 != result)
    {
        result->m0 = apArg1->m0;
    }
    int value5 = aP0->m38 - 1;
    if (apArg1->m0 != 0)
    {
        int value2 = aP0->m38 - 1;
        Object4* value3 = apArg1->m0;
        long count0 = _InterlockedDecrement((long*)&apArg1->m0->m8);
        if (count0 == 0)
        {
            value3->vf1();
            value5 = value2;
        }
    }
    return value5;
}
}   // namespace f4m_141db05f0

// @f4 0x141db0640
namespace f4m_141db0640 {
class NiPoint3
{
public:
    float x, y, z;
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(NiPoint3 p) : NiPoint3(p.x, p.y, p.z) {}
};
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template<class A> unsigned int Add(A aP0);
};
// src: PC_PDB_2019 0x141db0640
template<> template<>
unsigned int BSTArray<NiPoint3A, BSTArrayHeapAllocator>::Add<NiPoint3>(NiPoint3 aP0)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    const unsigned int index = AddUninitialized(allocator, capacity, sizeof(NiPoint3A));
    if (index != ~0u)
    {
        NiPoint3 point(aP0);
        new (static_cast<NiPoint3A*>(data) + index) NiPoint3A(point);
    }
    return index;
}
}   // namespace f4m_141db0640

// @f4 0x141db06b0
namespace f4m_141db06b0 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
};

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    NiPoint3A(const NiPoint3& point) : NiPoint3(point) {}
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
    template <class P>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

// src: PC_PDB_2019 0x141db06b0
template <> template <>
void BSTArray<NiPoint3A, BSTArrayHeapAllocator>::ConstructItems<NiPoint3>(unsigned aiStartIndex, unsigned aiCount, NiPoint3 aP0)
{
    NiPoint3A* next = static_cast<NiPoint3A*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) NiPoint3A(aP0);
}
}   // namespace f4m_141db06b0

// @f4 0x141db07a0
namespace f4m_141db07a0 {
namespace BSContainer
{
    enum ForEachResult
    {
        ForEachResult_Stop = 0,
        ForEachResult_Continue = 1
    };
}

struct Mesh
{
    const char* m_name;
    uint8_t m_pad[0x20];
};

struct Page
{
    Mesh m_meshes[0x20];
    Page* m_next;
};

struct NameHolder
{
    uint8_t m_pad[0x10];
    const char* m_string;
};

struct Functor
{
    Mesh** m_ppResult;
    NameHolder* m_holder;
};

class Arena
{
public:
    uint8_t m_base[8];
    Page* pHead;
    void* ppTail;
    void* pCurr;
    void* pAvail;
    void* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;

    BSContainer::ForEachResult ForEach(const Functor& aFunctor) const;
};

int FUN_1414b0240(const void*);

extern "C" __declspec(dllimport) int __cdecl strncmp(const char*, const char*, uint64_t);

BSContainer::ForEachResult Arena::ForEach(const Functor& aFunctor) const
{
    BSContainer::ForEachResult result = BSContainer::ForEachResult_Continue;
    Page* page = pHead;
    uint32_t count = Size;
    Mesh* curr = (Mesh*)pCurrHeadPos;
    char* end = (char*)page + 0x500;
    while (count != 0)
    {
        --count;
        if (result != BSContainer::ForEachResult_Continue)
            break;
        NameHolder* holder = aFunctor.m_holder;
        const char* raw = holder->m_string;
        const char* str = (const char*)((uintptr_t)raw & ~(uintptr_t)1);
        int len = FUN_1414b0240((const void*)((char*)holder + 0x10));
        if (strncmp(curr->m_name, str, len) == 0)
            *aFunctor.m_ppResult = curr;
        result = (*aFunctor.m_ppResult == 0) ? BSContainer::ForEachResult_Continue
                                            : BSContainer::ForEachResult_Stop;
        curr = (Mesh*)((char*)curr + 0x28);
        if ((char*)curr >= end)
        {
            page = page->m_next;
            if (page != 0)
            {
                curr = (Mesh*)page;
                end = (char*)page + 0x500;
            }
        }
    }
    return result;
}
}   // namespace f4m_141db07a0

// @f4 0x141db0870
namespace f4m_141db0870 {
void FUN_141db0890(void* self, void** value);

void FUN_141db0870(void* self, void* value)
{
    void* saved = value;
    FUN_141db0890((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_141db0870

// @f4 0x141db0890
namespace f4m_141db0890 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

// A set stores only the key.
struct BSTSetKeyValuePolicy
{
};
template <class Key, class Value>
struct BSTScatterTableEntry<Key, Value, BSTSetKeyValuePolicy>
{
    Key kKey;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

public:
    // Visit every value until the functor stops.
    template <class F>
    __forceinline void ForEachImpl(const F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

template <class Key, template <class> class HashPolicy, template <class> class Allocator>
struct BSTSetTraits
{
    typedef Key key_type;
    typedef BSTScatterTableTraits<Key, Key, BSTSetKeyValuePolicy, HashPolicy<Key>, Allocator<BSTScatterTableEntry<Key, Key, BSTSetKeyValuePolicy> >, 8> table_traits;
};

// The scatter table sits at +8 (two empty bases before it).
template <class Traits>
class BSTSetBase : public BSTScatterTableDefaultHashPolicy<typename Traits::key_type>, public BSTSetKeyValuePolicy,
                   public BSTScatterTableBase<typename Traits::table_traits>
{
public:
    typedef BSTScatterTableBase<typename Traits::table_traits> table_type;

    // Adapts a key-only functor for ForEachImpl.
    template <class F>
    struct SetForEachConstShimFunctor
    {
        BSContainer::ForEachResult operator()(const typename Traits::key_type& arKey) const { return (*pFunctor)(arKey); }
        const F* pFunctor;
    };

    template <class F>
    __forceinline void ForEach(const F& arFunctor) const
    {
        SetForEachConstShimFunctor<F> kShim = {&arFunctor};
        this->ForEachImpl(kShim);
    }
};


// src: Havok SDK (hkaSkeleton: the name follows hkReferencedObject)
class hkaSkeleton : public hkReferencedObject
{
public:
    hkStringPtr m_name;
};

// The lambda passed to ForEach (captures the result by reference and the name): find the skeleton with that name.
struct FindSkeletonFunctor
{
    BSContainer::ForEachResult operator()(const hkRefPtr<hkaSkeleton>& arSkeleton) const
    {
        hkaSkeleton* pSkeleton = arSkeleton;
        if (!strncmp(pName, pSkeleton->m_name.cString(), pSkeleton->m_name.getLength()))
            rpFound = pSkeleton;
        return rpFound ? BSContainer::kStop : BSContainer::kContinue;
    }
    hkaSkeleton*& rpFound;
    const char* pName;
};

typedef BSTSetBase<BSTSetTraits<hkRefPtr<hkaSkeleton>, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator> > SkeletonSet;

// BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<...>::SetForEachConstShimFunctor<lambda> >; a lambda type cannot be
// named in a matching symbol, so the instantiation is written out here.
// src: PC_PDB_2019 0x141db0890
void FUN_141db0890(const SkeletonSet::table_type* apTable, const SkeletonSet::SetForEachConstShimFunctor<FindSkeletonFunctor>& aFunctor)
{
    apTable->ForEachImpl(aFunctor);
}
}   // namespace f4m_141db0890

// @f4 0x141db0980
namespace f4m_141db0980 {
struct Node_141db0980;

class Object_141db0980 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Node_141db0980* unk20();
};

struct Node_141db0980 {
    uint8_t unk00[0x128];
    Object_141db0980** children;    
    uint16_t capacity;              
    uint16_t count;                 
};

extern uint8_t DAT_146544208;

void* FUN_141b97a10(Object_141db0980* object, void* type);
void FUN_141da6c30(void* target, int arg);

int FUN_141db0980(Object_141db0980* object, uint8_t** flag)
{
    int result = 0;
    if (object) {
        void* found = FUN_141b97a10(object, &DAT_146544208);
        if (found) {
            **flag = 1;
            FUN_141da6c30(found, 0);
        }
        if (Node_141db0980* node = object->unk20()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_141db0980* child = node->children[i];
                result = FUN_141db0980(child, flag);
            }
        }
    }
    return result;
}
}   // namespace f4m_141db0980

// @f4 0x141db0a40
namespace f4m_141db0a40 {
struct Node_141db0a40;
struct Leaf_141db0a40;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_141db0a40 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_141db0a40* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_141db0a40* AsLeaf();
};

struct Node_141db0a40 {
    uint8_t unk00[0x128];
    Object_141db0a40** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int FUN_141daf520(void* visitor, Leaf_141db0a40* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int FUN_141db0a40(Object_141db0a40* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_141db0a40* leaf = object->AsLeaf()) {
            result = FUN_141daf520(visitor, leaf);
        } else if (Node_141db0a40* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_141db0a40* child = node->children[i];
                result = FUN_141db0a40(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_141db0a40

// @f4 0x141db0b00
namespace f4m_141db0b00 {
struct RttiKey;
extern uint8_t DAT_146544230;
void* FUN_141b97a10(void* object, const void* key);
void  FUN_141b97a60(void* object, const void* key);

struct Node;
struct Container {
    char      pad[0x128];
    Node**    children;  // 0x128
    char      pad2[0x132 - 0x130];
    uint16_t  childCount;  // 0x132
    Node* GetChild(uint32_t index) const { return children[index]; }
};

struct Node {
    virtual void Vfunc0();
    virtual void Vfunc1();
    virtual void Vfunc2();
    virtual void Vfunc3();
    virtual Container* GetContainer();
    virtual void Vfunc5();
    virtual void Vfunc6();
    virtual void Vfunc7();
    virtual void* GetSpecial();
};

uint32_t FUN_141db0b00(Node* node, void* arg)
{
    uint32_t result = 0;
    if (node) {
        void* special = node->GetSpecial();
        if (special) {
            if (FUN_141b97a10(special, &DAT_146544230)) {
                FUN_141b97a60(special, &DAT_146544230);
            }
        } else {
            Container* container = node->GetContainer();
            if (container) {
                uint32_t count = container->childCount;
                for (uint32_t i = 0; i < count && result != 1; i++) {
                    result = FUN_141db0b00(container->GetChild(i), arg);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141db0b00

// @f4 0x141db0be0
namespace f4m_141db0be0 {
struct Node_141db0be0;
struct Leaf_141db0be0;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_141db0be0 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_141db0be0* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_141db0be0* AsLeaf();
};

struct Node_141db0be0 {
    uint8_t unk00[0x128];
    Object_141db0be0** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int FUN_141db0420(void* visitor, Leaf_141db0be0* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int FUN_141db0be0(Object_141db0be0* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_141db0be0* leaf = object->AsLeaf()) {
            result = FUN_141db0420(visitor, leaf);
        } else if (Node_141db0be0* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_141db0be0* child = node->children[i];
                result = FUN_141db0be0(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_141db0be0

// @f4 0x141db0ca0
namespace f4m_141db0ca0 {
// FUN_141db0ca0: walks a scene graph depth first. Each node is handed to FUN_141dafe70 with the visitor; its result 0
// goes on, 1 stops the whole walk and 2 skips the node's children. Objects that are not nodes are passed over.
// NiObject's slots follow CommonLibF4 NiObject.h (overloads declared in reverse); NiNode and its child array are
// private stand-ins with CommonLibF4's field names (NiNode.h, NiTArray.h); the visitor is opaque.

class NiRTTI;
class NiNode;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiAVObject : public NiObject
{
};

struct NiTObjectArray
{
    uint8_t unknown000[0x8];
    NiAVObject** _data;
    uint8_t unknown010[0x2];
    uint16_t _freeIdx;
};

class NiNode : public NiAVObject
{
public:
    uint8_t unknown008[0x118];
    NiTObjectArray children;
};

class Visitor;

uint32_t FUN_141dafe70(Visitor* visitor, NiNode* node);

uint32_t FUN_141db0ca0(NiAVObject* object, Visitor* visitor)
{
    uint32_t result = 0;
    if (object)
    {
        NiNode* node = object->IsNode();
        if (node)
        {
            result = FUN_141dafe70(visitor, node);
            if (result == 2)
            {
                result = 0;
            }
            else
            {
                uint32_t count = node->children._freeIdx;
                for (uint32_t i = 0; i < count && result != 1; ++i)
                {
                    NiAVObject* child = node->children._data[i];
                    if (child)
                        result = FUN_141db0ca0(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141db0ca0
