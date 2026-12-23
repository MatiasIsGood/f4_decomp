// src/f4staging/f4blk_1427d0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x1427d2190
namespace f4m_1427d2190 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern Object* DAT_146721a20;
extern Object2* DAT_146721a28;
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_146721a08;
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*);

void FUN_1427d2190()
{
    if (DAT_146721a20 != 0)
    {
        Object* value = DAT_146721a20;
        DAT_146721a20 = 0;
        long count0 = _InterlockedDecrement((long*)&value->m8);
        if (count0 == 0)
        {
            value->vf1();
        }
    }
    void* value7 = DAT_146721a08;
    if (DAT_146721a08 != 0)
    {
        void* value3 = DAT_146721a08;
        FUN_141b41e60(DAT_146721a08);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, value3, 0);
        value7 = value3;
    }
    DAT_146721a08 = 0;
    if (DAT_146721a28 != 0)
    {
        Object2* value8 = DAT_146721a28;
        DAT_146721a28 = 0;
        if (_InterlockedDecrement((long*)&value8->m8) == 0)
        {
            value8->vf1();
        }
    }
}
}   // namespace f4m_1427d2190

// @f4 0x1427d2240
namespace f4m_1427d2240 {
extern float DAT_1438c4eb8, DAT_1438c4ed0, DAT_1438c4ee8, DAT_1438c4f00;
extern float DAT_1438c4f18, DAT_1438c4f30, DAT_1438c4f48;
extern float DAT_1438c4f60, DAT_1438c4f78, DAT_1438c4f90;
extern float DAT_1438c4e58, DAT_1438c4e5c, DAT_1438c4e60;
extern float DAT_146721948[12], DAT_146721978[12], DAT_1467219a8[12], DAT_1467219d8[12];

// src: reasoned from mesh LOD display settings
void UpdateMeshLODFadeSettings()
{
    // Exterior levels use tree-specific distances for category four.
    DAT_146721948[0] = DAT_1438c4eb8 * DAT_1438c4f48;
    DAT_146721948[1] = DAT_1438c4eb8 * DAT_1438c4f48;
    DAT_146721948[2] = DAT_1438c4eb8 * DAT_1438c4f48;
    DAT_146721948[3] = DAT_1438c4eb8 * DAT_1438c4f48;
    DAT_146721948[4] = DAT_1438c4f18 * DAT_1438c4f48;
    DAT_146721948[5] = DAT_1438c4eb8 * DAT_1438c4f48;
    DAT_146721948[6] = DAT_1438c4eb8 * DAT_1438c4f48;
    DAT_146721948[7] = DAT_1438c4eb8 * DAT_1438c4f48;
    DAT_146721948[8] = DAT_1438c4eb8 * DAT_1438c4f48;
    DAT_146721948[9] = DAT_1438c4eb8 * DAT_1438c4f48;
    DAT_146721948[10] = DAT_1438c4eb8 * DAT_1438c4f48;
    DAT_146721978[0] = DAT_1438c4ed0 * DAT_1438c4f48;
    DAT_146721978[1] = DAT_1438c4ed0 * DAT_1438c4f48;
    DAT_146721978[2] = DAT_1438c4ed0 * DAT_1438c4f48;
    DAT_146721978[3] = DAT_1438c4ed0 * DAT_1438c4f48;
    DAT_146721978[4] = DAT_1438c4f30 * DAT_1438c4f48;
    DAT_146721978[5] = DAT_1438c4ed0 * DAT_1438c4f48;
    DAT_146721978[6] = DAT_1438c4ed0 * DAT_1438c4f48;
    DAT_146721978[7] = DAT_1438c4ed0 * DAT_1438c4f48;
    DAT_146721978[8] = DAT_1438c4ed0 * DAT_1438c4f48;
    DAT_146721978[9] = DAT_1438c4ed0 * DAT_1438c4f48;
    DAT_146721978[10] = DAT_1438c4ed0 * DAT_1438c4f48;

    // Interior level two inherits the exterior distance for category eight.
    DAT_1467219a8[0] = DAT_1438c4ee8 * DAT_1438c4f48;
    DAT_1467219a8[1] = DAT_1438c4ee8 * DAT_1438c4f48;
    DAT_1467219a8[2] = DAT_1438c4ee8 * DAT_1438c4f48;
    DAT_1467219a8[3] = DAT_1438c4ee8 * DAT_1438c4f48;
    DAT_1467219a8[4] = DAT_1438c4ee8 * DAT_1438c4f48;
    DAT_1467219a8[5] = DAT_1438c4ee8 * DAT_1438c4f48;
    DAT_1467219a8[6] = DAT_1438c4ee8 * DAT_1438c4f48;
    DAT_1467219a8[7] = DAT_1438c4ee8 * DAT_1438c4f48;
    DAT_1467219a8[8] = DAT_1438c4ee8 * DAT_1438c4f48;
    DAT_1467219a8[9] = DAT_1438c4ee8 * DAT_1438c4f48;
    DAT_1467219a8[10] = DAT_1438c4ee8 * DAT_1438c4f48;
    DAT_146721948[11] = -1.0f;
    DAT_1467219d8[0] = DAT_1438c4f00 * DAT_1438c4f48;
    DAT_1467219d8[1] = DAT_1438c4f00 * DAT_1438c4f48;
    DAT_1467219d8[2] = DAT_1438c4f00 * DAT_1438c4f48;
    DAT_1467219d8[3] = DAT_1438c4f00 * DAT_1438c4f48;
    DAT_1467219d8[4] = DAT_1438c4f00 * DAT_1438c4f48;
    DAT_1467219d8[5] = DAT_1438c4f00 * DAT_1438c4f48;
    DAT_1467219d8[6] = DAT_1438c4f00 * DAT_1438c4f48;
    DAT_1467219d8[7] = DAT_1438c4f00 * DAT_1438c4f48;
    DAT_1467219d8[8] = DAT_1438c4ed0 * DAT_1438c4f48;
    DAT_1467219d8[9] = DAT_1438c4f00 * DAT_1438c4f48;
    DAT_1467219d8[10] = DAT_1438c4f00 * DAT_1438c4f48;

    // A positive fade time is required.
    DAT_1438c4e58 = DAT_1438c4f90;
    if (!(DAT_1438c4e58 > 0.0f))
        DAT_1438c4e58 = 0.001f;
    DAT_1438c4e5c = DAT_1438c4f60;
    DAT_1438c4e60 = DAT_1438c4f78;
}
}   // namespace f4m_1427d2240

// @f4 0x1427d24d0
namespace f4m_1427d24d0 {
extern bool DAT_146721bc4;
extern float DAT_1467219a8[];
extern float DAT_146721948[];

// Slot index of the alternate table when the flag at 0x146721bc4 is set, otherwise of the main one.
float FUN_1427d24d0(int32_t index)
{
    if (DAT_146721bc4) {
        return DAT_1467219a8[index];
    }
    return DAT_146721948[index];
}
}   // namespace f4m_1427d24d0

// @f4 0x1427d2500
namespace f4m_1427d2500 {
extern bool DAT_146721bc4;
extern float DAT_1467219d8[];
extern float DAT_146721978[];

// Slot index of the alternate table when the flag at 0x146721bc4 is set, otherwise of the main one.
float FUN_1427d2500(int32_t index)
{
    if (DAT_146721bc4) {
        return DAT_1467219d8[index];
    }
    return DAT_146721978[index];
}
}   // namespace f4m_1427d2500

// @f4 0x1427d2570
namespace f4m_1427d2570 {
class BSFadeNode;
class NiNode;
class NiSwitchNode;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;
struct NiRTTI;
namespace BSStringPool { struct Entry; }

class BSFixedString { BSStringPool::Entry* entry; };
template <class T> class NiPointer { T* object; };
struct NiBound { NiPoint3 center; float radius; };
class NiPoint3A;
class NiMatrix3 {
public:
    static void TransformNormals(const NiMatrix3& matrix, unsigned int count, const NiPoint3A* source, NiPoint3A* destination);

    __m128 rows[3];
};
class NiTransform {
public:
    NiMatrix3 rotation;
    __m128 translationAndScale;
};

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* AsNode();
    virtual const NiNode* AsNode() const;
    virtual NiSwitchNode* AsSwitchNode();
    virtual BSFadeNode* AsFadeNode();
};

class NiObjectNET : public NiObject {
    BSFixedString name;
    NiPointer<NiTimeController> controllers;
    NiExtraDataContainer* extraData;
};

class NiAVObject : public NiObjectNET {
public:
    NiNode* GetParent() const { return parent; }
    bool IsFadeNode() const { return (flags >> 14) & 1; }
    BSFadeNode* GetFadeNode() { return IsFadeNode() ? AsFadeNode() : 0; }

private:
    NiNode* parent;
    NiTransform local, world;
    NiBound worldBound;
    NiTransform previousWorld;
    NiPointer<NiCollisionObject> collisionObject;
    uint64_t flags;
};

class NiNode : public NiAVObject {};
class BSFadeNode : public NiNode {
public:
    static BSFadeNode* FindParentFadeNode(NiAVObject* object);
};

// src: PC_PDB_2019 0x1427d2570
BSFadeNode* BSFadeNode::FindParentFadeNode(NiAVObject* object)
{
    BSFadeNode* fadeNode = 0;
    while (object) {
        fadeNode = object->GetFadeNode();
        object = fadeNode ? 0 : object->GetParent();
    }
    return fadeNode;
}
}   // namespace f4m_1427d2570

// @f4 0x1427d25f0
namespace f4m_1427d25f0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

class BSFadeNode
{
public:
    bool AtomicUpdateGeomArray(bool abBreak);
protected:
    void ComputeGeomArray();
public:
    bool IsFlagSet() const { return (uiFlags >> 29) & 1; }

    char pad000[0x108];
    uint64_t uiFlags;                   // 0x108
    char pad110[0x138 - 0x110];
    volatile long lGeomArrayLock;       // 0x138
};

// src: PC_PDB_2019 0x1427d25f0
bool BSFadeNode::AtomicUpdateGeomArray(bool abBreak)
{
    bool bResult = false;
    if (IsFlagSet())
    {
        if (_InterlockedCompareExchange(&lGeomArrayLock, 1, 0) == 0)
        {
            ComputeGeomArray();
            _InterlockedDecrement(&lGeomArrayLock);
            bResult = true;
        }
        else
        {
            uint32_t spins = 0;
            while (_InterlockedCompareExchange(&lGeomArrayLock, 0, 0) == 1)
            {
                if (spins < 10000)
                {
                    ++spins;
                    Sleep(0);
                }
                else
                    Sleep(1);
            }
        }
    }
    return bResult;
}
}   // namespace f4m_1427d25f0

// @f4 0x1427d26b0
namespace f4m_1427d26b0 {
struct Entry;

struct EntryOwner
{
    uint8_t ownerState[0x108];
    uint64_t flags : 32;
    uint64_t extendedFlags : 32;
    uint8_t entryState[0x58];
    Entry* entries;
    uint64_t capacity;
    uint32_t count;
};

void FUN_1427d2840(EntryOwner* owner, uint32_t count);
void FUN_1427d28d0(EntryOwner* owner);
void FUN_1427d2950(EntryOwner* owner);

bool FUN_1427d26b0(EntryOwner* owner, uint32_t count)
{
    if (count == owner->count && !(static_cast<uint8_t>(owner->flags >> 29) & 1))
        return false;

    if (count)
        FUN_1427d2840(owner, count);
    else
    {
        FUN_1427d28d0(owner);
        FUN_1427d2950(owner);
    }
    return true;
}
}   // namespace f4m_1427d26b0

// @f4 0x1427d2840
namespace f4m_1427d2840 {
struct Object2_1427d2840 {
    void* owner;        
    void* array;        
    uint32_t index;     
    uint8_t unk14;      
    uint8_t unk15;      
    uint8_t unk16;      
};

struct Element_1427d2840 {
    uint8_t unk00[0x18];
    uint32_t flags;     
};

struct Array_1427d2840 {
    Element_1427d2840* data;
    uint8_t unk08[8];
    uint32_t count;     
};

struct Object_1427d2840 {
    uint8_t unk00[0x108];
    uint64_t flags;     
    uint8_t unk110[0x58];
    Array_1427d2840 array;  
};

void FUN_1427d28d0(Object_1427d2840* object);
void FUN_1427d3340(Object2_1427d2840* iter, Object_1427d2840* object, uint32_t arg);
void FUN_1427d2950(Object_1427d2840* object);

void FUN_1427d2840(Object_1427d2840* object)
{
    FUN_1427d28d0(object);
    object->flags |= 0x4000;

    Object2_1427d2840 iter;
    iter.owner = object;
    iter.array = &object->array;
    iter.index = 0;
    iter.unk14 = 0;
    iter.unk15 = 0;
    iter.unk16 = 0;

    FUN_1427d3340(&iter, object, 0);

    if (iter.unk14 != 0)
    {
        Array_1427d2840* array = (Array_1427d2840*)iter.array;
        uint32_t index = array->count - 1;
        Element_1427d2840* element = (Element_1427d2840*)((uint8_t*)array->data + ((uint64_t)index << 5));
        element->flags |= 8;
    }

    object->flags &= 0xFFFFFFFFDFFFFFFF;
    FUN_1427d2950(object);
}
}   // namespace f4m_1427d2840

// @f4 0x1427d28d0
namespace f4m_1427d28d0 {
// src: PC_PDB_2019 0x1427d28d0 (declaration types; members are read and written at byte offsets)

void FUN_1427d28d0(uint8_t* self)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t t0;
    uint64_t t1;
    int32_t r2;
    t0 = *(uint64_t*)(self + 0x168);
    if ((t0 != (uint64_t)0)) {
        if ((*(uint32_t*)(self + 0x178) != 0)) {
            v0 = (t0 + (uint64_t)0x10);
            v1 = (uint64_t)*(uint32_t*)(self + 0x178);
            do {
                t1 = *(uint64_t*)((uint8_t*)(uint8_t*)v0);
                if ((t1 != (uint64_t)0)) {
                    r2 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t1 + 0x8));
                    if ((r2 == 0)) {
                        ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t1) + 0x8))(t1);
                    }
                }
                v0 = (v0 + (uint64_t)0x20);
                v1 = (v1 - (uint64_t)1);
            } while ((v1 != (uint64_t)0));
            v2 = v0;
        } else {
            v2 = t0;
        }
        *(uint16_t*)((uint8_t*)(self + 0x178) + 2) = (uint16_t)0x0; *(uint16_t*)(self + 0x178) = (uint16_t)0x0;
        return;
    } else {
        *(uint32_t*)(self + 0x178) = 0;
        return;
    }
}
}   // namespace f4m_1427d28d0

// @f4 0x1427d2950
namespace f4m_1427d2950 {
// src: PC_PDB_2019 (NiBound: center and radius; Merge 0x141bc67a0), Gamebryo accessors
class NiBound
{
public:
    float GetRadius() const { return m_fRadius; }
    const NiPoint3& GetCenter() const { return m_kCenter; }
    // The center is copied member by member, as NiPoint3's operator= (kept copy 0x1400079e0) does; NiPoint3.h keeps
    // the trivial copy, which gives a different address base here.
    void SetCenterAndRadius(const NiPoint3& arCenter, float afRadius)
    {
        m_kCenter.x = arCenter.x;
        m_kCenter.y = arCenter.y;
        m_kCenter.z = arCenter.z;
        m_fRadius = afRadius;
    }
    void Merge(const NiBound* apBound);

    NiPoint3 m_kCenter;   // 0x00
    float m_fRadius;      // 0x0c
};

// src: PC_PDB_2019 (NiAVObject; only the world bound is read here)
class NiAVObject
{
public:
    void* unk00[22];       // 0x00-0xaf, not read here
    const NiBound& GetWorldBound() const { return kWorldBound; }

    NiBound kWorldBound;   // 0xb0
};

class NiNode : public NiAVObject
{
public:
    void* unkC0[16];       // 0xc0-0x13f, not read here
};

class BSGeometry : public NiAVObject
{
};

// A position in an array.
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    T& operator*() const { return *pEntry; }
    T* operator->() const { return pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }
};

class BSFadeNode : public NiNode
{
public:
    // src: PC_PDB_2019 (BSFadeNode::FlattenedGeometryData, 0x20)
    struct FlattenedGeometryData
    {
        NiBound kBound;            // 0x00
        BSGeometry* pGeometry;     // 0x10
        void* unk18;               // 0x18
    };

    void MergeWorldBounds();

    void* kLightData[5];                               // 0x140 BSShaderPropertyLightData, not read here
    BSTArray<FlattenedGeometryData> kGeomArray;        // 0x168
};

// src: PC_PDB_2019 0x1427d2950
void BSFadeNode::MergeWorldBounds()
{
    kWorldBound.m_fRadius = 0.0f;
    if (kGeomArray.size)
    {
        bool bMerged = false;
        for (BSTArray<FlattenedGeometryData>::iterator it = kGeomArray.begin(), itEnd = kGeomArray.end(); it != itEnd; ++it)
        {
            NiBound* pBound = &it->kBound;
            const NiBound& rWorldBound = it->pGeometry->GetWorldBound();
            const float fRadius = rWorldBound.GetRadius();
            pBound->SetCenterAndRadius(rWorldBound.GetCenter(), fRadius);
            if (fRadius > 0.0f)
            {
                if (bMerged)
                    kWorldBound.Merge(pBound);
                else
                {
                    bMerged = true;
                    kWorldBound.SetCenterAndRadius(pBound->GetCenter(), fRadius);
                }
            }
        }
    }
}
}   // namespace f4m_1427d2950

// @f4 0x1427d2a50
namespace f4m_1427d2a50 {
void FUN_141b98840();
void FUN_141bba390(const char*, void (*)());

void RegisterBSFadeNode()
{
    FUN_141bba390("BSFadeNode", FUN_141b98840);
}
}   // namespace f4m_1427d2a50

// @f4 0x1427d2a70
namespace f4m_1427d2a70 {
void FUN_141bba3c0(const char*);

void UnregisterBSFadeNode()
{
    FUN_141bba3c0("BSFadeNode");
}
}   // namespace f4m_1427d2a70

// @f4 0x1427d2a90
namespace f4m_1427d2a90 {
bool FUN_1427d2a90(int a, int b) { return (a & b) != 0; }
}   // namespace f4m_1427d2a90

// @f4 0x1427d2aa0
namespace f4m_1427d2aa0 {
// Sets or clears the mask bits in flags.
uint32_t SetFlag(uint32_t flags, uint32_t mask, bool set)
{
    if (set) {
        return flags | mask;
    }
    return ~mask & flags;
}
}   // namespace f4m_1427d2aa0

// @f4 0x1427d2ac0
namespace f4m_1427d2ac0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1427d2ac0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1427d2ac0

// @f4 0x1427d2ad0
namespace f4m_1427d2ad0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458d0800;

void FUN_14010d0b0(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_1427d2ad0(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14010d0b0((char*)DAT_1458d0800 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1427d2ad0

// @f4 0x1427d2b60
namespace f4m_1427d2b60 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_1427d2b60(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1427d2b60

// @f4 0x1427d2b80
namespace f4m_1427d2b80 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_1427d2b80(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_1427d2b80

// @f4 0x1427d2c20
namespace f4m_1427d2c20 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void FUN_141b10fd0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* FUN_1427d2c20(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_1427d2c20

// @f4 0x1427d2c40
namespace f4m_1427d2c40 {
extern "C" {
void FUN_141b114f0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1427d2c40: construct the array allocator and base, then return it.
void* FUN_1427d2c40(void* array)
{
    FUN_141b114f0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1427d2c40

// @f4 0x1427d2c80
namespace f4m_1427d2c80 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The lights that touch one shader property.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSShaderPropertyLightData {
public:
    BSShaderPropertyLightData();

    int32_t lightCount;
    uint32_t shadowLightCount;
    uint32_t flags;
    BSTArray lights;
};

// src: modding community (Buffout 4 PDB)
BSShaderPropertyLightData::BSShaderPropertyLightData() : lightCount(-1), shadowLightCount(0), flags(0)
{
}
}   // namespace f4m_1427d2c80

// @f4 0x1427d2cc0
namespace f4m_1427d2cc0 {
// src: reasoned name
struct Node {
    char unknown000[0x108];
    uint64_t flags;
};

// src: reasoned name
struct Entry {
    char unknown000[0x18];
    uint32_t flags;
    char unknown01c[4];
};

// src: reasoned name
struct EntryList {
    Entry* data;
    char unknown008[8];
    uint32_t count;
};

struct Builder;
void FUN_1427d3340(Builder* builder, Node* node, void* a);

// Walks a node while it is marked busy, flagging the last entry when asked.  src: reasoned name
struct Builder {
    Node* node;
    EntryList* entries;
    uint32_t depth;
    bool markLast;
    bool unknown015;
    bool unknown016;

    Builder(Node* node, EntryList* entries);
};

Builder::Builder(Node* node, EntryList* entries)
    : node(node), entries(entries), depth(0), markLast(false), unknown015(false), unknown016(false)
{
    node->flags |= 0x4000;
    FUN_1427d3340(this, node, 0);
    if (markLast) {
        EntryList* list = this->entries;
        Entry* last = list->data + (list->count - 1);
        last->flags |= 8;
    }
    node->flags &= ~0x20000000ull;
}
}   // namespace f4m_1427d2cc0

// @f4 0x1427d2db0
namespace f4m_1427d2db0 {
// The base of the engine's reference-counted objects.  src: PC_PDB_2019 (class name)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

class BSFadeNode
{
public:
    // An element of the array; its fields are not identified yet.
    struct FlattenedGeometryData
    {
        uint64_t unk00;
        uint64_t unk08;
        NiPointer<NiRefObject> unk10;
        uint64_t unk18;
    };
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();

    void Clear(bool freeMemory)
    {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            if (freeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }
};

// Destroys every element, frees the block, and destroys the bases.
// src: PC_PDB_2019 0x1427d2db0
template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
    Clear(true);
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}

template BSTArray<BSFadeNode::FlattenedGeometryData, BSTArrayHeapAllocator>::~BSTArray();
}   // namespace f4m_1427d2db0

// @f4 0x1427d2e30
namespace f4m_1427d2e30 {
void FUN_141b10fc0(void* base);
void FUN_141b11790(void* allocator);
void FUN_141b11720(void* allocator);

// src: REASONED; Releases the array storage and bases.
void FUN_1427d2e30(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        FUN_141b11720(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    FUN_141b10fc0(bytes + 0x10);
    FUN_141b11790(array);
}
}   // namespace f4m_1427d2e30

// @f4 0x1427d2e90
namespace f4m_1427d2e90 {
struct Array_1427d2e90 {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};
struct Object_1427d2e90 {
    char pad00[0x10];
    Array_1427d2e90 array;  // 10
};
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Frees the array's block, then runs the base and allocator destructors.
inline void DestroyArray_1427d2e90(Array_1427d2e90* array)
{
    if (array->allocator.data) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Destroys the array at +0x10.
void FUN_1427d2e90(Object_1427d2e90* object)
{
    DestroyArray_1427d2e90(&object->array);
}
}   // namespace f4m_1427d2e90

// @f4 0x1427d2f20
namespace f4m_1427d2f20 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, unsigned char);
void FUN_141b0f450(void*, void*);
void FUN_1427d0a00(void*, int);

void* FUN_1427d2f20(void* apArg1, int apArg2)
{
    FUN_1427d0a00(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_1427d2f20

// @f4 0x1427d2f80
namespace f4m_1427d2f80 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	char pad00[0x10];
	NiRefObject* p10;
};


Object* FUN_1427d2f80(Object* apThis, unsigned int auiFlags)
{
	if (NiRefObject* p10 = apThis->p10)
	{
		if (_InterlockedDecrement(&p10->m_uiRefCount) == 0)
			p10->DeleteThis();
	}
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1427d2f80

// @f4 0x1427d2ff0
namespace f4m_1427d2ff0 {
struct Object;
struct Arg1;
struct Elem2_0;
struct Type3_10;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	Type3_10* p10;
	unsigned int u18;
};

struct Elem2_0
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	Type3_10* p10;
	unsigned int u18;
	char pad1c[0x4];
};

struct Type3_10
{
	char pad00[0x8];
	volatile long u8;
};



unsigned int FUN_1427d2ff0(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x20);
	unsigned int v1 = (unsigned int)r0;
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_0* v2 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)v1];
	if (v2)
	{
	v2->u0 = apArg1->u0;
	v2->u4 = apArg1->u4;
	v2->u8 = apArg1->u8;
	v2->uc = apArg1->uc;
	v2->uc = apArg1->uc;
	v2->p10 = apArg1->p10;
	Type3_10* v3 = (Type3_10*)apArg1->p10;
	if (v3)
	{
	_InterlockedIncrement(&v3->u8);
	}
	v2->p10 = v3;
	v2->u18 = apArg1->u18;
	}
	}
	return v1;
}
}   // namespace f4m_1427d2ff0
