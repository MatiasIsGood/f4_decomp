// src/f4staging/f4blk_141020000_a_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSPointerHandle.h"
#include <intrin.h>

// @f4 0x14102adb0
namespace f4m_14102adb0 {
extern "C" {
extern const float DAT_142c48d68;
extern const float DAT_142c4b1f4;
extern const bool DAT_142d5bac0[8][3];
}

typedef void (*ReleaseFunc)(void* object);

struct BSHandleRefObject {
    void** vtable;
    long refCount;
};

class Actor {
public:
    uint8_t pad00[0x20];
    BSHandleRefObject ref;
    uint8_t pad2c[0xa0];
    NiPoint3 position;

    const NiPoint3& GetLocation() const { return position; }
    void DecRefCount()
    {
        BSHandleRefObject* self = &ref;
        long newCount = _InterlockedDecrement(&self->refCount);
        if ((newCount & 0x3ff) == 0) {
            ReleaseFunc release = reinterpret_cast<ReleaseFunc>(self->vtable[1]);
            release(self);
        }
    }
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* p, int) : m_pObject(p) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* operator->() const { return m_pObject; }
    operator bool() const { return m_pObject != 0; }

    T* m_pObject;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& out);
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

static inline NiPointer<Actor> GetActor(ActorHandle handle)
{
    Actor* p = 0;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, reinterpret_cast<NiPointer<Actor>&>(p));
    return NiPointer<Actor>(p, 0);
}

struct CombatMember {
    ActorHandle handle;
    uint8_t unk04[0x14];
};

struct CombatGroup {
    uint32_t uiGroupID;
    uint32_t uiGroupNum;
    BSTArrayHeapAllocator TargetAllocator;
    BSTArrayBase TargetBase;
    BSTArrayHeapAllocator MemberAllocator;
    BSTArrayBase MemberBase;

    void ComputeMemberBoundingBox(NiPoint3* apCorners, bool abAlreadyInitialized) const;
};

struct ActorHolder {
    NiPointer<Actor> spActor;
    Actor* pActor;
};

// Inferred inline helper (name invented): the per-member body is a separate inline
// function in the original, shown by the lookup target being set up as an inlinee local.
static inline void ExpandBoundsForMember(const CombatMember& arMember, NiPoint3* apCorners)
{
    ActorHolder member;
    ActorHandle hmember = arMember.handle;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hmember, member.spActor);
    member.pActor = member.spActor.m_pObject;
    if (member.pActor) {
        NiPoint3 loc = member.pActor->GetLocation();
        const float* pLoc = &loc.x;
        unsigned int i = 0;
        do {
            for (int j = 0; j < 3; ++j) {
                if (DAT_142d5bac0[i][j]) {
                    if (pLoc[j] > (&apCorners[i].x)[j])
                        (&apCorners[i].x)[j] = pLoc[j];
                } else {
                    if (pLoc[j] < (&apCorners[i].x)[j])
                        (&apCorners[i].x)[j] = pLoc[j];
                }
            }
        } while (++i < 8);
    }
}

// src: PC_PDB_2019 0x14102adb0
void CombatGroup::ComputeMemberBoundingBox(NiPoint3* apCorners, bool abAlreadyInitialized) const
{
    if (!abAlreadyInitialized) {
        float lower = DAT_142c48d68;
        float upper = DAT_142c4b1f4;
        unsigned int i = 0;
        do {
            apCorners[i].x = DAT_142d5bac0[i][0] ? upper : lower;
            apCorners[i].y = DAT_142d5bac0[i][1] ? upper : lower;
            apCorners[i].z = DAT_142d5bac0[i][2] ? upper : lower;
        } while (++i < 8);
    }

    uint32_t count = MemberBase.size;
    for (uint32_t index = 0; index < count; ++index)
        ExpandBoundsForMember(static_cast<CombatMember*>(MemberAllocator.data)[index], apCorners);
}
}   // namespace f4m_14102adb0
