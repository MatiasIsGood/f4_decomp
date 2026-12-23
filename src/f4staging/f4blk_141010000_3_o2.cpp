// src/f4staging/f4blk_141010000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include <math.h>
#include "TESForm.h"

// @f4 0x1410135e0
namespace f4m_1410135e0 {
class CombatMantlePathController {
public:
    uint32_t GetTypeId() const;
};

extern uint32_t DAT_145ad74e8;
extern uint32_t DAT_145ad74ec;

uint32_t FUN_14108a550(const char* name);

// src: string "CombatMantlePathController" used to register the controller type.
uint32_t CombatMantlePathController::GetTypeId() const
{
    const uint32_t flags = DAT_145ad74ec;
    if ((flags & 1) == 0) {
        DAT_145ad74ec = flags | 1;
        const uint32_t typeId = FUN_14108a550("CombatMantlePathController");
        DAT_145ad74e8 = typeId;
        return typeId;
    }
    return DAT_145ad74e8;
}
}   // namespace f4m_1410135e0

// @f4 0x141013620
namespace f4m_141013620 {
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// stand-in: BSHandleRefObject (the refcount of a reference)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();          // 08

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long m_refCount;           // 08
};

// src: RTTI (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: RTTI (Actor)
class Actor : public TESObjectREFR
{
};

// src: symbol map (BSPointerHandle<Actor>)
struct ActorHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
bool FUN_140023740(ActorHandle& handle, Actor*& actor);

// src: reasoned name (counted actor pointer returned by a handle lookup)
struct ActorPointer
{
    Actor* m_pointer;
};

// src: reasoned name (resolves an actor handle to a counted pointer)
inline ActorPointer LookupActor(const ActorHandle& h)
{
    ActorHandle handle = h;
    ActorPointer actor;
    actor.m_pointer = 0;
    FUN_140023740(handle, actor.m_pointer);
    return actor;
}

// src: symbol map (BSPointerHandle<TESObjectREFR>)
struct ObjectRefHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool FUN_14000ab60(ObjectRefHandle& handle, TESObjectREFR*& ref);

// src: reasoned name (counted reference pointer returned by a handle lookup)
struct RefPointer
{
    TESObjectREFR* m_pointer;
};

// src: reasoned name (resolves a reference handle to a counted pointer)
inline RefPointer LookupRef(const ObjectRefHandle& h)
{
    ObjectRefHandle handle = h;
    RefPointer ref;
    ref.m_pointer = 0;
    FUN_14000ab60(handle, ref.m_pointer);
    return ref;
}

// src: PC_PDB_2019 (NiPoint3)
struct NiPoint3
{
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }

    float x, y, z;
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject
{
public:
    virtual ~CombatObject();
    virtual void vf01();
    virtual void vf02();
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    uint32_t uiRefCount;        // 08
};

class CombatObjectSaveLoadManager;
class BGSLoadGameBuffer;

// src: symbol map (CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>)
template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public T
{
public:
    virtual void SaveGame(SaveBuffer* apSaveGameBuffer) const;
    static void Save(SaveBuffer* apSaveGameBuffer, T* apObject);
};

typedef CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> CombatObjectSaved;

// src: symbol map (NiPointer<T>)
template <class T>
struct NiPointer
{
    T* m_pObject;
};

// src: symbol map (BSTArray<T, BSTArrayHeapAllocator>)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
};

class CombatCoverSearch : public CombatObjectSaved
{
};

class CombatPathingDebugData : public CombatObjectSaved
{
};

class CombatPathingSearchArea : public CombatObjectSaved
{
};

// src: PC_PDB_2019 (CombatCoverSearchDebugData)
class CombatCoverSearchDebugData : public CombatObjectSaved
{
public:
    // src: PC_PDB_2019 (CombatCoverSearchDebugData::EdgeData)
    struct EdgeData
    {
        // src: reasoned name (the edge end points, saved as one block of floats)
        struct Segment
        {
            float values[6];
        };

        enum RESULT
        {
        };

        Segment Edge;           // 00 src: reasoned name
        float fScore;           // 18 src: reasoned name
        uint32_t uiFlags;       // 1c src: reasoned name
        RESULT eResult;         // 20 src: reasoned name
    };

    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    NiPointer<CombatCoverSearch> spCoverSearch;             // 10
    NiPointer<CombatPathingDebugData> spPathingDebugData;   // 18
    NiPointer<CombatPathingSearchArea> spSearchArea;        // 20
    BSTArray<EdgeData> ResultArray;                         // 28
    NiPoint3 ThreatLocation;                                // 40
    NiPoint3 ThreatAimLocation;                             // 4c
};

// src: PC_PDB_2019 0x141013620
void CombatCoverSearchDebugData::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    CombatObjectSaved::SaveGame(apSaveGameBuffer);
    CombatObjectSaved::Save(apSaveGameBuffer, spCoverSearch.m_pObject);
    CombatObjectSaved::Save(apSaveGameBuffer, spPathingDebugData.m_pObject);
    CombatObjectSaved::Save(apSaveGameBuffer, spSearchArea.m_pObject);
    const BSTArray<EdgeData>* results = &ResultArray;
    const uint32_t count = results ? ResultArray.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(count);
    for (uint32_t i = 0; i < count; ++i) {
        const EdgeData& data = (*results)[i];
        apSaveGameBuffer->SaveDataEndian(&data.Edge, sizeof(data.Edge), sizeof(float), 0);
        apSaveGameBuffer->Write(data.fScore);
        apSaveGameBuffer->Write(data.uiFlags);
        apSaveGameBuffer->SaveDataEndian(&data.eResult, 4, 4, 0);
    }
    apSaveGameBuffer->Write(ThreatLocation);
    apSaveGameBuffer->Write(ThreatAimLocation);
}
}   // namespace f4m_141013620

// @f4 0x141013820
namespace f4m_141013820 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    bool pad0[0x10];
    Object3* m10; // +0x10
    Object4* m18; // +0x18
    Object5* m20; // +0x20
    void* m28; // +0x28
    uint8_t pad30[0x10u];
    unsigned char m40; // +0x40
    uint8_t pad41[0xb];
    unsigned char m4c; // +0x4c
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int32_t m8; // +0x8
};

struct Object6
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
    uint8_t pad19[0x3];
    unsigned char m1c; // +0x1c
    uint8_t pad1d[0x3];
    unsigned char m20; // +0x20
};


int FUN_140d06dc0(void*);
void* FUN_140d06e20(void*, void*, int, int);
void* FUN_141021d90(void*, uint32_t);
Object2* FUN_14108b190(void*);
void* FUN_14108b4c0(void*, void*);

void FUN_141013820(Object* apArg1, void* apArg2)
{
    FUN_14108b4c0(apArg1, apArg2);
    Object2* result2 = (Object2*)FUN_14108b190(apArg2);
    if ((void*)apArg1->m10 != (void*)result2)
    {
        Object3* value4 = apArg1->m10;
        if (result2 != 0)
        {
            void* value3 = apArg1->m10;
            _InterlockedIncrement((long*)&result2->m8);
            value4 = (Object3*)value3;
        }
        apArg1->m10 = (Object3*)result2;
        if (value4 != 0)
        {
            long count0 = _InterlockedDecrement((long*)&value4->m8);
            if (0 == count0)
            {
                value4->vf1();
            }
        }
    }
    Object2* result4;
    result4 = (Object2*)FUN_14108b190(apArg2);
    if ((void*)apArg1->m18 != (void*)result4)
    {
        Object4* value8 = apArg1->m18;
        if (result4 != 0)
        {
            void* value7 = (&apArg1->m18)[0];
            _InterlockedIncrement((long*)&result4->m8);
            value8 = (Object4*)value7;
        }
        apArg1->m18 = (Object4*)result4;
        if (value8 != 0)
        {
            if (_InterlockedDecrement((long*)&value8->m8) == 0)
            {
                value8->vf1();
            }
        }
    }
    Object2* result6 = (Object2*)FUN_14108b190(apArg2);
    if ((void*)apArg1->m20 != (void*)result6)
    {
        Object5* value12;
        value12 = apArg1->m20;
        if (result6)
        {
            void* value11;
            value11 = apArg1->m20;
            value12 = (Object5*)value11;
            _InterlockedIncrement((long*)&result6->m8);
        }
        apArg1->m20 = (Object5*)result6;
        if (value12 != 0)
        {
            if (_InterlockedDecrement((long*)&value12->m8) == 0)
            {
                value12->vf1();
            }
        }
    }
    int result8 = FUN_140d06dc0(apArg2);
    FUN_141021d90(&apArg1->m28, result8);
    if (result8 != 0)
    {
        __int64 cur = 0;
        unsigned __int64 cur2 = (unsigned int)result8;
        Object6* value18;
        do
        {
            value18 = (Object6*)((uint8_t*)apArg1->m28 + cur);
            FUN_140d06e20(apArg2, (int8_t*)apArg1->m28 + cur, 4 + 0x14, 4);
            FUN_140d06e20(apArg2, &value18->m18, 4, 4);
            FUN_140d06e20(apArg2, &value18->m1c, 4, 4);
            cur2 = cur2 - 1;
            FUN_140d06e20(apArg2, &value18->m20, 4, 4);
            cur = cur + 0x24;
        } while ((cur2) != 0);
    }
    FUN_140d06e20(apArg2, &apArg1->m40, 4 + 8, 4);
    FUN_140d06e20(apArg2, &apArg1->m4c, 8 + 4, 4);
}
}   // namespace f4m_141013820

// @f4 0x1410139d0
namespace f4m_1410139d0 {
struct BSNavmesh;
struct NiPoint3 {
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& o) { x = o.x; y = o.y; z = o.z; return *this; }
};

struct BSFastNavmeshEdgeHandle {
    BSNavmesh* navmesh;
    uint16_t edge;
    __declspec(align(8)) int triangle;
    BSFastNavmeshEdgeHandle& operator=(const BSFastNavmeshEdgeHandle& o) { navmesh = o.navmesh; edge = o.edge; triangle = o.triangle; return *this; }
};

struct CombatCoverEdge {
    BSFastNavmeshEdgeHandle handle;
    NiPoint3 points[4];
    float extra0;
    float extra1;
    uint16_t indexLeft;
    uint16_t indexRight;

    __forceinline CombatCoverEdge& operator=(const CombatCoverEdge& o)
    {
        handle = o.handle;
        points[0] = o.points[0];
        points[1] = o.points[1];
        points[2] = o.points[2];
        points[3] = o.points[3];
        extra0 = o.extra0;
        extra1 = o.extra1;
        indexLeft = o.indexLeft;
        indexRight = o.indexRight;
        return *this;
    }
};

CombatCoverEdge* FUN_1410085b0(CombatCoverEdge* self, const BSFastNavmeshEdgeHandle& h, uint16_t l, uint16_t r, const NiPoint3& p, const NiPoint3& q);
void FUN_1424faa00(const BSNavmesh* navmesh, uint16_t l, uint16_t r, NiPoint3& a, NiPoint3& b);
bool FUN_1424aebf0(const BSNavmesh* navmesh, uint16_t cover, uint16_t& edge, int& tri);

extern const float DAT_1437204f8;

struct CoverEdgeSearch {
    BSNavmesh** navmesh;
    CombatCoverEdge* edge;
    bool* found;
};

static inline float absDiff(float a, float b) { float d = a - b; return d < 0.0f ? -d : d; }

// src: PC_PDB_2019 0x1410139d0
bool FUN_1410139d0(CoverEdgeSearch* self, uint16_t ausCoverIndexLeft, uint16_t ausCoverIndexRight)
{
    NiPoint3 vertexArray[2];
    FUN_1424faa00(*self->navmesh, ausCoverIndexLeft, ausCoverIndexRight, vertexArray[0], vertexArray[1]);
    const float* v = (const float*)vertexArray;
    const CombatCoverEdge* e = self->edge;
    if (!(absDiff(v[0], e->points[0].x) >= DAT_1437204f8 || absDiff(v[1], e->points[0].y) >= DAT_1437204f8
          || absDiff(v[2], e->points[0].z) >= DAT_1437204f8 || absDiff(v[3], e->points[1].x) >= DAT_1437204f8
          || absDiff(v[4], e->points[1].y) >= DAT_1437204f8 || absDiff(v[5], e->points[1].z) >= DAT_1437204f8)) {
        BSFastNavmeshEdgeHandle handle;
        handle.navmesh = *self->navmesh;
        handle.edge = 0xffff;
        handle.triangle = 0xffff;
        if (FUN_1424aebf0(*self->navmesh, ausCoverIndexLeft, handle.edge, handle.triangle)) {
            CombatCoverEdge tmp;
            *self->edge = *FUN_1410085b0(&tmp, handle, ausCoverIndexLeft, ausCoverIndexRight, vertexArray[0], vertexArray[1]);
            *self->found = true;
        }
    }
    return !*self->found;
}
}   // namespace f4m_1410139d0

// @f4 0x141013bd0
namespace f4m_141013bd0 {
// src: reasoned names for reference counts and object layout
class BSIntrusiveRefCounted {
public:
    virtual void* Destroy(unsigned flags);

    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0)
            Destroy(1);
    }

    long refCount;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRef() {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    long refCount;
};

class TESBoundObject;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    bool ActivateRef(TESObjectREFR*, TESBoundObject*, int, bool, bool, bool);
};

class Actor : public TESObjectREFR {};

// src: PC_PDB_2019, smart pointer types used by the navigation and handle calls
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}

    void Release() const {
        if (ptr)
            ptr->DecRef();
    }

    T* operator->() const { return ptr; }

private:
    T* ptr;
};

template <class T>
class NiPointer {
public:
    NiPointer() : ptr(0) {}

    void Release() const {
        if (ptr)
            ptr->DecRef();
    }

    T* operator->() const { return ptr; }
    operator T*() const { return ptr; }

private:
    T* ptr;
};

template <int IndexBits, int AgeShift>
class BSUntypedPointerHandle {
public:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}

private:
    Handle handle;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>&, NiPointer<T>&);
};

// src: PC_PDB_2019, door accessors and open state
template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR> {
public:
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<TESObjectREFR>& handle) {
        Manager::GetSmartPointer(handle, *this);
    }
};

class PathingDoor : public BSIntrusiveRefCounted {
public:
    BSPointerHandle<TESObjectREFR> QDoor() const;
};

class BSPathingDoor : public PathingDoor {};

class BGSOpenCloseForm {
public:
    enum OPEN_STATE {
        kClosed = 3,
        kClosing = 4
    };

    static OPEN_STATE GetOpenState(const TESObjectREFR*);
};

// src: reasoned names for the scrap allocator and array operations
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}

    void Deallocate();

protected:
    void* heap;
    void* data;
    uint32_t capacity;
};

void FUN_141b10d00(BSTArrayBase*);
void FUN_141b10fc0(BSTArrayBase*);

template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}

    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++() {
        ++item;
        return *this;
    }

private:
    T* item;
};

namespace BSContainer {
enum ForEachResult {
    kStop,
    kContinue
};
}

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray() { FUN_141b10d00(this); }

    void ClearAndRelease() {
        if (data) {
            if (size) {
                T* item = static_cast<T*>(data);
                size_t remaining = size;
                do {
                    item->Release();
                    ++item;
                } while (--remaining);
            }
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }

    BSTArrayIterator<T> begin() {
        T* first = static_cast<T*>(data);
        if (!size)
            first = 0;
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end() {
        T* last;
        if (size == 0)
            last = 0;
        else
            last = static_cast<T*>(data) + size;
        return BSTArrayIterator<T>(last);
    }
};

// src: PC_PDB_2019, navigation types and accessors
class BSNavmeshInfo;

struct BSNavmeshTriHandle {
    const BSNavmeshInfo* navmeshInfo;
    uint16_t triangleIndex;
};

struct BSNavmeshTriangle {
    enum { kDoor = 8 };

    uint16_t vertices[3];
    uint16_t edges[3];
    uint32_t coverFlags;
    uint32_t traversalFlags;
    uint32_t flags;
};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
    static BSNavmeshTriangle* GetTriangle(const BSNavmeshTriHandle&);
    bool GetClosedDoorInfoForTriangle(uint16_t, BSScrapArray<BSTSmartPointer<BSPathingDoor> >&);
};

class BSNavmeshInfo {
public:
    bool GetNavMesh(BSTSmartPointer<BSNavmesh>&) const;
};

// src: reasoned names for the cover location fields
class CombatCoverLocation {
public:
    virtual ~CombatCoverLocation();

    long refCount;
    BSNavmeshTriHandle triangle;
};

// src: reasoned name for the operation applied to each cover door
struct OpenCoverDoor {
    typedef BSTArrayIterator<BSTSmartPointer<BSPathingDoor> > DoorIterator;

    OpenCoverDoor(Actor*& actor, uint8_t& result, const DoorIterator& door) : actor(actor), result(result), door(door) {}

    BSPathingDoor* GetDoor() const { return (*door).operator->(); }

    int TryActivate(TESObjectREFR* ref) const {
        const BGSOpenCloseForm::OPEN_STATE state = BGSOpenCloseForm::GetOpenState(ref);
        if (state == BGSOpenCloseForm::kClosed)
            return ref->ActivateRef(actor, 0, 1, false, false, false);
        return state != BGSOpenCloseForm::kClosing;
    }

    BSContainer::ForEachResult Activate(TESObjectREFR* ref) const {
        const uint8_t canEnter = static_cast<uint8_t>(TryActivate(ref));
        result = canEnter;
        return canEnter ? BSContainer::kContinue : BSContainer::kStop;
    }

    Actor*& actor;
    uint8_t& result;
    const DoorIterator& door;
};

// src: PC_PDB_2019 0x141013bd0
uint8_t StartEnteringCoverLocation(Actor* apActor, const CombatCoverLocation* apCoverLocation) {
    uint8_t bresult = 1;
    BSTSmartPointer<BSNavmesh> spnavmesh;
    const BSNavmeshTriangle* triangle = BSNavmesh::GetTriangle(apCoverLocation->triangle);
    if (triangle && (triangle->flags & BSNavmeshTriangle::kDoor) &&
        apCoverLocation->triangle.navmeshInfo->GetNavMesh(spnavmesh)) {
        BSScrapArray<BSTSmartPointer<BSPathingDoor> > doorArray;
        if (spnavmesh->GetClosedDoorInfoForTriangle(apCoverLocation->triangle.triangleIndex, doorArray)) {
            auto door = doorArray.begin();
            const auto end = doorArray.end();
            OpenCoverDoor openDoor(apActor, bresult, door);
            for (; door != end; ++door) {
                const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > doorRef(openDoor.GetDoor()->QDoor());
                TESObjectREFR* ref = doorRef;
                const BSContainer::ForEachResult action = openDoor.Activate(ref);
                if (ref)
                    ref->DecRef();
                if (action != BSContainer::kContinue)
                    break;
            }
        }
        doorArray.ClearAndRelease();
    }
    spnavmesh.Release();
    return bresult;
}
}   // namespace f4m_141013bd0

// @f4 0x141013f80
namespace f4m_141013f80 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void FUN_140006840(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_141013f80(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006840((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141013f80
