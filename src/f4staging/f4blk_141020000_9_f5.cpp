// src/f4staging/f4blk_141020000_9_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x141029d90
namespace f4m_141029d90 {
class HandleManager;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : private Handle {};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&refCountAndHandle) & 0x3ff) == 0)
            DeleteThis();
    }

private:
    long refCountAndHandle;
};

class TESForm {
protected:
    virtual ~TESForm();

private:
    uint8_t formData[0x18];
};

class BGSWorldLocation {
public:
    float GetDistanceSquared(const BGSWorldLocation& location) const;

private:
    NiPoint3 Point;
    TESForm* pSpace;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    BGSWorldLocation GetWorldLocation() const;
};

class Actor : public TESObjectREFR {
public:
    bool IsInActiveCombat() const;
};

template <class T>
class NiPointer {
public:
    NiPointer() : object(nullptr) {}

    ~NiPointer()
    {
        if (object)
            object->DecRefHandle();
    }

    T* get() const { return object; }

private:
    T* object;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

template <class T>
class CombatHandlePtr {
public:
    explicit CombatHandlePtr(BSPointerHandle<T> handle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, smartPointer);
        object = smartPointer.get();
    }

    T* get() const { return object; }

private:
    NiPointer<T> smartPointer;
    T* object;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : private Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const
    {
        return static_cast<const T*>(this->data)[index];
    }
};

class CombatMember {
public:
    BSPointerHandle<Actor> handle;
    uint8_t memberData[0x14];
};

class CombatGroup {
public:
    Actor* FindMemberNearLocation(const BGSWorldLocation& arWorldLoc, float afRadius,
                                  Actor* apIgnoreMember) const;

private:
    uint8_t precedingMembers[0x20];
    BSTArray<CombatMember> MemberArray;
};

// src: PC_PDB_2019 0x141029d90
Actor* CombatGroup::FindMemberNearLocation(const BGSWorldLocation& arWorldLoc, float afRadius,
                                          Actor* apIgnoreMember) const
{
    const float radiusSquared = afRadius * afRadius;
    const uint32_t memberCount = MemberArray.size;
    for (uint32_t index = 0; index < memberCount; ++index) {
        CombatHandlePtr<Actor> spmember(MemberArray[index].handle);
        Actor* member = spmember.get();
        if (member && member != apIgnoreMember && member->IsInActiveCombat()) {
            const BGSWorldLocation memberWorldLoc = member->GetWorldLocation();
            if (arWorldLoc.GetDistanceSquared(memberWorldLoc) < radiusSquared)
                return member;
        }
    }
    return nullptr;
}
}   // namespace f4m_141029d90
