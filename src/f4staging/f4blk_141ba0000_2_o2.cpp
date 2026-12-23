// src/f4staging/f4blk_141ba0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "NiTransform.h"
#include "NiPointer_NiTexture.h"
#include "BSScrapArray.h"
#include "BSTArray.h"

// @f4 0x141ba2030
namespace f4m_141ba2030 {
extern int DAT_143827bd4;

// Stand-in for the NiNode base (no header in include/ yet). Only the virtual table pointer and the
// base size are modelled.
class NiNode {
public:
    NiNode(unsigned int flags);
    virtual ~NiNode();
    unsigned char unk08[0x138];
};

// Non-polymorphic second base laid out right after NiNode; its constructor runs before the
// derived vtable pointer is written.
struct BSFlattenedBoneTreeData {
    BSFlattenedBoneTreeData() : unk140(0), unk148(0) {}
    uint64_t unk140;
    uint64_t unk148;
};

// src: RTTI (class name); layout from the constructor's stores.
class BSFlattenedBoneTree : public NiNode, public BSFlattenedBoneTreeData {
public:
    BSFlattenedBoneTree(unsigned int flags) : NiNode(flags) {
        unk15c = 0;
        unk160 = 0;
        unk164 = 0;
        unk168 = &DAT_143827bd4;
        unk178 = 0;
    }
    virtual const void* GetRTTI() const;

    unsigned char unk150[0x0c];
    uint32_t unk15c;
    uint32_t unk160;
    uint32_t unk164;
    void* unk168;
    unsigned char unk170[0x08];
    uint64_t unk178;
};


BSFlattenedBoneTree* FUN_141ba2030(BSFlattenedBoneTree* self, unsigned int flags) {
    self->BSFlattenedBoneTree::BSFlattenedBoneTree(flags);
    return self;
}
}   // namespace f4m_141ba2030

// @f4 0x141ba2090
namespace f4m_141ba2090 {
class __declspec(align(16)) NiPoint4 {
public:
  NiPoint4 &operator=(const NiPoint4 &src) {
    Set(src.x, src.y, src.z, src.w);
    return *this;
  }
  void Set(float fX, float fY, float fZ, float fW) {
    x = fX;
    y = fY;
    z = fZ;
    w = fW;
  }
  float x, y, z, w;
};
class NiMatrix3 {
public:
  NiPoint4 m_pEntry[3];
};
class NiTransform {
public:
  NiTransform operator*(const NiTransform &arxform) const;
  NiMatrix3 m_Rotate;
  NiPoint3 m_Translate;
  float m_fScale;
};
class NiAVObject {
public:
  virtual ~NiAVObject();
  char pad8[0x68];
  NiTransform m_kWorld;
};
template <class T> class NiPointer {
public:
  T *m_pObject;
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
};
class NiNode : public NiAVObject {};
class BSFlattenedBoneTree : public NiNode {
public:
  struct FlattenedBone {
    NiTransform Local, World;
    short iParent, iFirstChild;
    unsigned short uiChildCount;
    short iNextSibling;
    NiPointer<NiNode> spGBNode;
    BSFixedString Name;
    bool bDeferredAttach;
  };
  char padNode[0x140 - 0xb0];
  int iBoneCount;
  int iExpandedBoneCount;
  FlattenedBone *pBoneA;

protected:
  void UpdateBoneArray();
};

// src: PC_PDB_2019 0x141ba2090
void BSFlattenedBoneTree::UpdateBoneArray() {
  unsigned int uiCount = iBoneCount;
  for (unsigned int i = 0; i < uiCount; ++i) {
    FlattenedBone &rBone = pBoneA[i];
    if (!rBone.spGBNode) {
      const NiTransform &rParent =
          rBone.iParent >= 0 ? pBoneA[rBone.iParent].World : m_kWorld;
      rBone.World = rParent * rBone.Local;
    } else {
      rBone.World = rBone.spGBNode->m_kWorld;
    }
  }
}
}   // namespace f4m_141ba2090

// @f4 0x141ba2270
namespace f4m_141ba2270 {
class Target_141ba2270 {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0a();
    virtual void Unk_0b();
    virtual void Unk_0c();
    virtual void Unk_0d();
    virtual void Unk_0e();
    virtual void Unk_0f();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1a();
    virtual void Unk_1b();
    virtual void Unk_1c();
    virtual void Unk_1d();
    virtual void Unk_1e();
    virtual void Unk_1f();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2a();
    virtual void Unk_2b();
    virtual void Unk_2c();
    virtual void Unk_2d();
    virtual void Unk_2e();
    virtual void Unk_2f();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Apply(void* data, bool flag);
};

struct Entry_141ba2270 {
    uint64_t unk000, unk008, unk010, unk018;
    uint64_t unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058;
    uint64_t unk060, unk068, unk070, unk078;
    int16_t id80;
    uint16_t unk82;
    uint32_t unk84;
    void* data88;
    uint64_t unk90;
    uint8_t pending98;
    uint8_t unk99;
    uint16_t unk9a;
    uint32_t unk9c;
};

struct Owner_141ba2270 {
    uint64_t unk000, unk008, unk010, unk018;
    uint64_t unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058;
    uint64_t unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098;
    uint64_t unk0a0, unk0a8, unk0b0, unk0b8;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8;
    uint64_t unk0e0, unk0e8, unk0f0, unk0f8;
    uint64_t unk100;
    uint64_t flags108;
    uint64_t unk110, unk118, unk120, unk128;
    uint64_t unk130, unk138;
    int32_t entryCount;
    uint32_t unk144;
    Entry_141ba2270* entries;
};

Target_141ba2270* FUN_141ba1910(Owner_141ba2270* owner, int id, uint8_t* flag);

void FUN_141ba2270(Owner_141ba2270* owner)
{
    if ((uint8_t)(owner->flags108 >> 50) & 1) {
        uint8_t flag = 0;
        for (int i = 0; i < owner->entryCount; i++) {
            Entry_141ba2270* entry = &owner->entries[i];
            if (entry->pending98) {
                Target_141ba2270* target = FUN_141ba1910(owner, entry->id80, &flag);
                if (target && entry->data88)
                    target->Apply(entry->data88, true);
                entry->pending98 = 0;
            }
        }
        owner->flags108 &= ~(1ULL << 50);
    }
}
}   // namespace f4m_141ba2270

// @f4 0x141ba2340
namespace f4m_141ba2340 {
extern "C" void FUN_141b41e60(void* self);

struct FUN_141ba2340_Struct {
    uint64_t unk00[17];
    void* unk88;
    uint64_t unk90[2];
};

extern "C" void FUN_141ba2340(FUN_141ba2340_Struct* self)
{
    FUN_141b41e60(reinterpret_cast<uint8_t*>(self) + 0x90);
    void* ref = self->unk88;
    if (ref != nullptr) {
        long* count = reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8);
        if (_InterlockedDecrement(count) == 0) {
            void** vtable = *reinterpret_cast<void***>(ref);
            reinterpret_cast<void(*)(void*)>(vtable[1])(ref);
        }
    }
}
}   // namespace f4m_141ba2340

// @f4 0x141ba2650
namespace f4m_141ba2650 {
extern unsigned char DAT_145c08f18[];

namespace BSVisit
{
    enum BSVisitControl
    {
        Continue = 0,
        Stop = 1,
        SkipChildren = 2
    };
}

struct NiAVObject
{
    void** vtable;
    long refCount;
};

struct BSFlattenedBoneRef
{
    NiAVObject* spBaseObj;
    int32_t iBone;
};

struct GetBoneByTransformLambda
{
    uint64_t* pBoneTransform;
    BSFlattenedBoneRef* pResult;
};

typedef void* (*GetTypeFunction)(NiAVObject*);
typedef void (*ReleaseFunction)(NiAVObject*);

static void ReleaseReference(NiAVObject* pObject)
{
    long n = _InterlockedDecrement(&pObject->refCount);
    if (n == 0)
    {
        ((ReleaseFunction*)pObject->vtable)[1](pObject);
    }
}

BSVisit::BSVisitControl FUN_141ba2650(
    GetBoneByTransformLambda* apThis,
    NiAVObject* apObject)
{
    if (apObject != 0)
    {
        if ((uint8_t*)apObject + 0x70 == (uint8_t*)*apThis->pBoneTransform)
        {
            BSFlattenedBoneRef* pResult = apThis->pResult;
            NiAVObject* pOldObject = pResult->spBaseObj;
            if (pOldObject != apObject)
            {
                _InterlockedIncrement(&apObject->refCount);
                pResult->spBaseObj = apObject;
                if (pOldObject != 0)
                {
                    ReleaseReference(pOldObject);
                }
            }
            return BSVisit::Stop;
        }

        void* type = ((GetTypeFunction*)apObject->vtable)[2](apObject);
        if (type == (void*)DAT_145c08f18)
        {
            int32_t boneCount = *(int32_t*)(((uint8_t*)((uint8_t*)apObject)) + 0x140);
            auto t1 = apThis->pBoneTransform;
            uint64_t value = *t1;

            if (value >= ((uint64_t)(*(uint64_t*)(((uint8_t*)((uint8_t*)apObject)) + 0x148))) &&
                value < ((uint64_t)(*(uint64_t*)(((uint8_t*)((uint8_t*)apObject)) + 0x148))) + (int64_t)boneCount * 0xa0)
            {
                uint64_t index = (value - ((uint64_t)(*(uint64_t*)(((uint8_t*)((uint8_t*)apObject)) + 0x148)))) / 0xa0;
                if (value == ((uint64_t)(*(uint64_t*)(((uint8_t*)((uint8_t*)apObject)) + 0x148))) + index * 0xa0 + 0x40)
                {
                    int32_t iBone = (int32_t)index;
                    if (0 <= iBone)
                    {
                        if (((uint64_t)(*(uint64_t*)(((uint8_t*)((uint8_t*)apObject)) + 0x148))) + 0x40 + (int64_t)iBone * 0xa0 == value)
                        {
                            NiAVObject* pBoneObject =
                                *(NiAVObject**)(((uint64_t)(*(uint64_t*)(((uint8_t*)((uint8_t*)apObject)) + 0x148))) + (int64_t)iBone * 0xa0 + 0x88);
                            if (0 != pBoneObject)
                            {
                                BSFlattenedBoneRef* pResult = apThis->pResult;
                                NiAVObject* pOldObject = pResult->spBaseObj;
                                if (pOldObject != pBoneObject)
                                {
                                    _InterlockedIncrement(&pBoneObject->refCount);
                                    pResult->spBaseObj = pBoneObject;
                                    if (pOldObject != 0)
                                    {
                                        ReleaseReference(pOldObject);
                                    }
                                }
                            }
                            else
                            {
                                BSFlattenedBoneRef* pResult = apThis->pResult;
                                NiAVObject* pOldObject = pResult->spBaseObj;
                                if (pOldObject != apObject)
                                {
                                    _InterlockedIncrement(&apObject->refCount);
                                    pResult->spBaseObj = apObject;
                                    if (pOldObject != 0)
                                    {
                                        ReleaseReference(pOldObject);
                                    }
                                }
                                apThis->pResult->iBone = iBone;
                            }
                        }
                        return BSVisit::Stop;
                    }
                }
                return BSVisit::Continue;
            }
        }
    }
    return BSVisit::Continue;
}
}   // namespace f4m_141ba2650

// @f4 0x141ba2810
namespace f4m_141ba2810 {
class NiRTTI;
extern const NiRTTI DAT_145c08f18;

class NiAVObject : public NiRefObject {
  public:
    virtual const NiRTTI *GetRTTI() const;
    BSFixedString m_kName;
};

template <> class NiPointer<NiAVObject> {
  public:
    NiAVObject *m_pObject;
    void operator=(NiAVObject *object) {
        NiAVObject *previous = m_pObject;
        if (previous != object) {
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (previous)
                previous->DecRefCount();
        }
    }
};

class NiNode : public NiAVObject {};
template <> class NiPointer<NiNode> {
  public:
    NiNode *m_pObject;
};

class BSFlattenedBoneTree : public NiNode {
  public:
    struct FlattenedBone {
        NiTransform Local, World;
        short iParent, iFirstChild;
        unsigned short uiChildCount;
        short iNextSibling;
        NiPointer<NiNode> spGBNode;
        BSFixedString Name;
        bool bDeferredAttach;
    };
    char nodeState[0x128];
    int iBoneCount, iExpandedBoneCount;
    FlattenedBone *pBoneA;
    int GetBoneIndex(const BSFixedString &) const;
};

struct BoneHandle {
    NiPointer<NiAVObject> object;
    int boneIndex;
};

struct FindBoneVisitor {
    const BSFixedString &name;
    BoneHandle &result;
    BSFlattenedBoneTree *&tree;
    int operator()(NiAVObject *apObject) const;
};

// The callback receives the requested name, the output handle and the current tree through captures.
// src: PC_PDB_2019 0x141ba2810
int FindBoneVisitor::operator()(NiAVObject *apObject) const {
    int found = 0;
    if (apObject) {
        if (apObject->m_kName.pData == name.pData) {
            result.object = apObject;
            result.boneIndex = -1;
            found = 1;
        } else if (apObject->GetRTTI() == &DAT_145c08f18) {
            tree = static_cast<BSFlattenedBoneTree *>(apObject);
            int index = tree->GetBoneIndex(name);
            if (index >= 0) {
                const BSFlattenedBoneTree::FlattenedBone &bone = tree->pBoneA[index];
                if (bone.spGBNode.m_pObject) {
                    result.object = bone.spGBNode.m_pObject;
                    result.boneIndex = -1;
                } else {
                    result.object = tree;
                    result.boneIndex = index;
                }
                found = 1;
            }
        }
    }
    return found;
}
}   // namespace f4m_141ba2810

// @f4 0x141ba2960
namespace f4m_141ba2960 {
class BSFixedString
{
public:
    const char* data;
};

struct ScatterTableEntry141ba29f0;
struct ScatterTable141ba29f0;

bool ScatterTable_Remove_141ba29f0(ScatterTable141ba29f0* table, ScatterTableEntry141ba29f0* entries,
                                   unsigned int hash, const BSFixedString* key, unsigned int** extract);
void FUN_141b10830(uint32_t* hash, const char* name, uint32_t seed);
void FUN_141ba4720(void* node);
void FUN_141ba2380(void* obj);

struct Item_141ba2960
{
    uint8_t pad00[0x88];
    void* node;                     // 0x88
    BSFixedString name;             // 0x90
};

struct ScatterTable141ba29f0
{
    uint32_t pad00;
    uint32_t capacity;                      // 0x04
    uint32_t free;                          // 0x08
    uint32_t pad0c;
    void* sentinel;                         // 0x10
    void* pad18;
    ScatterTableEntry141ba29f0* entries;    // 0x20

    bool Remove(const BSFixedString& key, unsigned int* out)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key.data, 0);
        unsigned int* extract = out;
        return ScatterTable_Remove_141ba29f0(this, entries, hash, &key, &extract);
    }
};

struct Manager_141ba2960
{
    uint8_t pad00[0x158];
    ScatterTable141ba29f0 table;            // 0x158
};

struct Owner_141ba2960
{
    Manager_141ba2960* manager;

    void FUN_141ba2960(Item_141ba2960* item, void* unused);
};

void Owner_141ba2960::FUN_141ba2960(Item_141ba2960* item, void* unused)
{
    if (item->node)
        FUN_141ba4720(item->node);
    unsigned int index = 0xffffffff;
    manager->table.Remove(item->name, &index);
    FUN_141ba2380(item);
}
}   // namespace f4m_141ba2960

// @f4 0x141ba29f0
namespace f4m_141ba29f0 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (dtor name)
class BSFixedString {
public:
    BSFixedString(const char* string);
    ~BSFixedString();
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

struct ScatterTableEntry141ba29f0
{
    BSFixedString key;
    uint32_t value;
    ScatterTableEntry141ba29f0* next;
};

struct ScatterTable141ba29f0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry141ba29f0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks and destroys the entry)
bool ScatterTable_Remove_141ba29f0(ScatterTable141ba29f0* table, ScatterTableEntry141ba29f0* entries, uint32_t hash, const BSFixedString* key, uint32_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry141ba29f0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry141ba29f0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry141ba29f0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                        entry->key.~BSFixedString();
                    } else {
                        entry->next = 0;
                        entry->key.~BSFixedString();
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_141ba29f0

// @f4 0x141ba2af0
namespace f4m_141ba2af0 {
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,int,BSTDefaultScatterTable<BSFixedString,int> > >::CopyTo<...>
// src: PC_PDB_2019 0x141ba2af0
class BSFixedString
{
public:
    ~BSFixedString();
    void* pData;
};

struct Entry_141ba2af0
{
    BSFixedString key;
    int value;
    Entry_141ba2af0* pNext;
};

void FUN_1414ac950(const BSFixedString& arKey, const int& arValue); // BSTScatterTableKernel<...>::NoOpFunctor

struct HashMap_141ba2af0;
struct CopyKV_141ba2af0
{
    HashMap_141ba2af0& rTarget;
};

struct ScatterTable_141ba2af0
{
    unsigned int uiPad08;
    unsigned int uiCapacity;   // +0x0c
    unsigned int uiFree;       // +0x10
    unsigned int uiGood;       // +0x14
    void* pSentinel;           // +0x18
    void* pAllocator;          // +0x20
    Entry_141ba2af0* pEntries; // +0x28

    void FUN_141ba2ba0(const CopyKV_141ba2af0& arFunctor) const; // ForEachImpl<CopyKV>
    __forceinline void Clear()
    {
        Entry_141ba2af0* pEntry = pEntries;
        if (pEntry)
        {
            unsigned int uiCount = uiCapacity;
            while (uiCount)
            {
                --uiCount;
                if (pEntry->pNext)
                {
                    FUN_1414ac950(pEntry->key, pEntry->value);
                    pEntry->pNext = 0;
                    pEntry->key.~BSFixedString();
                }
                ++pEntry;
            }
        }
        else
        {
            uiCapacity = 0;
        }
        uiFree = uiCapacity;
        uiGood = uiCapacity;
    }
};

struct HashMap_141ba2af0
{
    void* pTraits;
    ScatterTable_141ba2af0 kTable;

    void FUN_141ba2af0(HashMap_141ba2af0& arRhs) const;
};

void HashMap_141ba2af0::FUN_141ba2af0(HashMap_141ba2af0& arRhs) const
{
    if (this != &arRhs)
    {
        arRhs.kTable.Clear();
        CopyKV_141ba2af0 functor = { arRhs };
        kTable.FUN_141ba2ba0(functor);
    }
}
}   // namespace f4m_141ba2af0

// @f4 0x141ba2ba0
namespace f4m_141ba2ba0 {
struct HashKey {
    uint32_t value;
};

struct HashEntry {
    uint64_t key;
    uint64_t value;
    uint64_t link;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    HashEntry* entries;
};

struct VisitState {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    void* field_20;
};

struct VisitOwner {
    uint64_t field_00;
    VisitState state;
};

void FUN_141b10830(HashKey* hash, uint64_t key, uint32_t flags);
bool FUN_14170a7b0(VisitState* state, void* context, uint32_t hash, HashEntry* entry, uint64_t* value, void* out);
void FUN_14170e690(VisitState* state);

static inline bool IsEmpty(const HashEntry* current, const HashEntry* end) {
    return current < end && current->link == 0;
}

static inline void VisitEntry(VisitState* state, HashEntry* current, uint64_t* value) {
    HashKey hash;
    FUN_141b10830(&hash, current->key, 0);
    uint32_t hashValue = hash.value;
    uint8_t discarded;
    if (!FUN_14170a7b0(state, state->field_20, hashValue, current, value, &discarded)) {
        do {
            FUN_14170e690(state);
        } while (!FUN_14170a7b0(state, state->field_20, hashValue, current, value, &discarded));
    }
}

// Walks the occupied entries of a table, visiting each one.
void FUN_141ba2ba0(HashTable* table, VisitOwner** ownerRef) {
    HashEntry* last = 0;
    HashEntry* current = 0;
    HashEntry* end = 0;
    if (table->entries != 0) {
        current = table->entries;
        end = table->entries + table->capacity;
        while (IsEmpty(current, end)) {
            ++current;
        }
    }
    if (table->entries != 0) {
        last = table->entries + table->capacity;
    }
    while (current != last) {
        VisitEntry(&(*ownerRef)->state, current, &current->value);
        do {
            ++current;
        } while (current < end && current->link == 0);
    }
}
}   // namespace f4m_141ba2ba0

// @f4 0x141ba2cc0
namespace f4m_141ba2cc0 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int FUN_141ba2810(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int FUN_141ba2cc0(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = FUN_141ba2810(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = FUN_141ba2cc0(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141ba2cc0

// @f4 0x141ba2d90
namespace f4m_141ba2d90 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int FUN_141ba2650(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int FUN_141ba2d90(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = FUN_141ba2650(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = FUN_141ba2d90(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141ba2d90

// @f4 0x141ba2e60
namespace f4m_141ba2e60 {
// FUN_141ba2e60: initialises an empty scrap-heap array and reserves room for a_count
// 24-byte elements.

void FUN_141b10d00(BSTArrayBase* a_base);
void FUN_141b10d50(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count,
                   uint32_t a_itemSize);

struct ScrapEntryArray
{
    ScrapEntryArray* FUN_141ba2e60(uint32_t a_count);

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

ScrapEntryArray* ScrapEntryArray::FUN_141ba2e60(uint32_t a_count)
{
    allocator.heap = 0;
    allocator.data = 0;
    allocator.capacity = 0;
    FUN_141b10d00(&base);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, a_count, 0x18);
    return this;
}
}   // namespace f4m_141ba2e60

// @f4 0x141ba2ed0
namespace f4m_141ba2ed0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<`anonymous_namespace'::ChildBoneAccum, BSScrapArrayAllocator>
class Anonymous_namespace_ChildBoneAccumScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    Anonymous_namespace_ChildBoneAccumScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
Anonymous_namespace_ChildBoneAccumScrapBSTArray* Anonymous_namespace_ChildBoneAccumScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 24  /* sizeof(`anonymous_namespace'::ChildBoneAccum) */);
    return this;
}
}   // namespace f4m_141ba2ed0

// @f4 0x141ba2f80
namespace f4m_141ba2f80 {
void FUN_141b41ca0(void*);

void* FUN_141ba2f80(void* apArg1)
{
    uint8_t* pThis = (uint8_t*)apArg1;
    pThis += 0x3c;
    *(float*)pThis = 1.0f;
    pThis -= 0x3c;
    *(uintptr_t*)(pThis + 0x88) = 0;
    *(float*)(pThis + 0x7c) = 1.0f;
    pThis += 0x90;
    FUN_141b41ca0(pThis);
    return apArg1;
}
}   // namespace f4m_141ba2f80

// @f4 0x141ba2fc0
namespace f4m_141ba2fc0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_141ba2fc0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_141ba2fc0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_141ba2fc0

// @f4 0x141ba2ff0
namespace f4m_141ba2ff0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_141ba2ff0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_141ba2ff0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_141ba2ff0
