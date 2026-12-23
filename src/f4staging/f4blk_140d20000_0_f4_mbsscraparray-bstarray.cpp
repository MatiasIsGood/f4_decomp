// src/f4staging/f4blk_140d20000_0_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <float.h>
#include <intrin.h>
#include <new>
#include "BSScrapArray.h"
#include "NiPoint3.h"

// @f4 0x140d20b90
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140d20b90 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
    uint32_t QHandleIndex() const { return static_cast<uint32_t>(refCount) >> 11; }

    long refCount;
};

template <class T>
class NiPointer;

class Actor;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
    BSPointerHandle& operator=(const BSPointerHandle& other)
    {
        this->handle = other.handle;
        return *this;
    }
    BSPointerHandle& operator=(T* object);
    bool operator!=(const BSPointerHandle& other) const { return this->handle != other.handle; }
    operator bool() const;
};

extern uint32_t DAT_1438cce04;   // the null handle

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* object);
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& smartPointer);
};

template <class T, class Handle>
inline BSPointerHandle<T, Handle>& BSPointerHandle<T, Handle>::operator=(T* object)
{
    BSPointerHandle created = BSPointerHandleManagerInterface<T, HandleManager>::CreateHandle(object);
    this->handle = created.handle;
    return *this;
}

template <class T, class Handle>
inline BSPointerHandle<T, Handle>::operator bool() const
{
    return this->handle != DAT_1438cce04;
}

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(BSPointerHandle<T> handle) : m_pObject(0)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, *this);
    }
    NiPointer& operator=(T* object)
    {
        if (m_pObject != object) {
            if (object)
                object->IncRefCount();
            T* previous = m_pObject;
            m_pObject = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    BSTArray(uint32_t count) { InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), count, sizeof(T)); }
    ~BSTArray()
    {
        T* items = static_cast<T*>(this->QBuffer());
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            size = 0;
        }
    }
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
    uint32_t QSize() const { return size; }
    uint32_t Add(const T& item)
    {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (index != 0xffffffff)
            new (&(*this)[index]) T(item);
        return index;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    BSScrapArray() {}
    BSScrapArray(uint32_t count) : BSTArray<T, BSScrapArrayAllocator>(count) {}
};

class TESForm {
public:
    virtual ~TESForm();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    float GetDistanceSqFromPoint(const NiPoint3& point) const;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    NiPoint3 location;
    uint32_t unkDC;
};

class Actor : public TESObjectREFR {
public:
    float GetHeight() const;
};

class Explosion : public TESObjectREFR {
public:
    Actor* GetOwnerActor() const;

    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint32_t unk538;
    float radius;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5A0;
    uint64_t unk5A8;
    uint64_t unk5B0;
    uint64_t unk5B8;
    uint64_t unk5C0;
    uint64_t unk5C8;
    uint64_t unk5D0;
    uint64_t unk5D8;
    uint64_t unk5E0;
    uint64_t unk5E8;
    uint64_t unk5F0;
    uint64_t unk5F8;
};

class ProcessLists {
public:
    class GetActorsFilter {
    public:
        virtual ~GetActorsFilter() {}
        virtual bool IsValid(Actor* actor) = 0;
    };

    void GetActorsWithinRangeOfPointFilter(const NiPoint3& point, float range, BSScrapArray<NiPointer<Actor> >& actors,
        GetActorsFilter& filter) const;
};

extern ProcessLists* DAT_1458cee98;

// The table of live handles.
struct HandleEntry {
    uint32_t bits;
    BSHandleRefObject* object;
};

extern HandleEntry DAT_1438cd030[];

// @f4-second-body 0x140023870
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& smartPointer)
{
    uint32_t bits = handle.handle;
    if (bits) {
        uint32_t index = bits & 0x1fffff;
        uint32_t age = bits & 0x3e00000;
        HandleEntry& entry = DAT_1438cd030[index];
        smartPointer = static_cast<T*>(entry.object);
        uint32_t entryBits = entry.bits;
        if (!(entryBits & 0x4000000) || (entryBits & 0x3e00000) != age || smartPointer->QHandleIndex() != index)
            smartPointer = 0;
    } else {
        smartPointer = 0;
    }
    return smartPointer != 0;
}

namespace {
class ActorTargetCheck : public ProcessLists::GetActorsFilter {
public:
    ActorTargetCheck(const NiPoint3& point, Actor* ownerActor, const BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator>& targets)
        : origin(&point), owner(ownerActor), pastTargets(&targets)
    {
    }
    virtual bool IsValid(Actor* actor);

    const NiPoint3* origin;
    Actor* owner;
    const BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator>* pastTargets;
};
}

class ChainExplosion : public Explosion {
protected:
    bool FindNextTarget();
    void SetCurrentTarget(Actor* actor);

public:
    uint64_t unk600;
    NiPoint3 NextProjectileOrigin;
    BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator> hPastTargetsA;
    BSPointerHandle<Actor> hCurrentTarget;
};

// src: PC_PDB_2019 0x140d20b90
bool ChainExplosion::FindNextTarget()
{
    bool found = false;
    NiPoint3 origin;
    origin.x = location.x;
    origin.y = location.y;
    origin.z = location.z;

    NiPointer<Actor> sptarget(hCurrentTarget);
    if (sptarget) {
        origin.x = sptarget->location.x;
        origin.y = sptarget->location.y;
        origin.z = sptarget->location.z;
        origin.z += sptarget->GetHeight() * 0.5f;
    }

    hCurrentTarget = 0;
    if (hCurrentTarget)
        hPastTargetsA.Add(hCurrentTarget);

    Actor* owner = GetOwnerActor();
    BSScrapArray<NiPointer<Actor> > actorA(4);
    ActorTargetCheck filter(origin, owner, hPastTargetsA);
    DAT_1458cee98->GetActorsWithinRangeOfPointFilter(origin, radius, actorA, filter);

    if (actorA.QSize()) {
        uint32_t closest = 0;
        float closestDistance = FLT_MAX;
        for (uint32_t i = 0; i < actorA.QSize(); ++i) {
            float distance = actorA[i]->GetDistanceSqFromPoint(origin);
            if (distance >= closestDistance)
                continue;
            closest = i;
            closestDistance = distance;
        }
        SetCurrentTarget(actorA[closest]);
        found = true;
    }
    return found;
}
}   // namespace f4m_140d20b90
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
