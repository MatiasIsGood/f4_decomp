// src/f4staging/f4blk_141020000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiRefObject.h"

// @f4 0x14102b110
namespace f4m_14102b110 {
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

class ActorValueInfo;

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& value) const;
    virtual float GetPermanentActorValue(const ActorValueInfo& value) const;
    virtual float GetBaseActorValue(const ActorValueInfo& value) const;
};

struct ReferenceInterfaces {
    virtual ~ReferenceInterfaces();
    // Accounts for the intervening base subobjects before ActorValueOwner.
    uint8_t interfaceData[0x20];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject,
                      public ReferenceInterfaces, public ActorValueOwner {};

class Actor : public TESObjectREFR {};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class ActorValue : public BSTSingletonImplicit<ActorValue> {
public:
    uint8_t precedingValues[0xd8];
    ActorValueInfo* health;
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
    explicit CombatHandlePtr(const BSPointerHandle<T>& memberHandle)
    {
        BSPointerHandle<T> handleCopy = memberHandle;
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handleCopy, smartPointer);
        object = smartPointer.get();
    }

    T* get() const { return object; }

private:
    __declspec(align(16)) NiPointer<T> smartPointer;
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
    float ComputeMemberHealthPercentage() const;

private:
    uint8_t precedingMembers[0x20];
    BSTArray<CombatMember> MemberArray;
};

// src: PC_PDB_2019 0x14102b110
float CombatGroup::ComputeMemberHealthPercentage() const
{
    float total = 0.0f;
    uint32_t count = 0;
    for (uint32_t index = 0; index < MemberArray.size; ++index) {
        CombatHandlePtr<Actor> spmember(MemberArray[index].handle);
        if (Actor* member = spmember.get()) {
            const ActorValueOwner& values = *member;
            const ActorValueInfo& baseHealthValue = *ActorValue::QInstance().health;
            const ActorValueInfo& currentHealthValue = *ActorValue::QInstance().health;
            const float currentHealth = values.GetActorValue(currentHealthValue);
            const float baseHealth = values.GetBaseActorValue(baseHealthValue);
            total += currentHealth / baseHealth;
            ++count;
        }
    }
    return total / static_cast<float>(count);
}
}   // namespace f4m_14102b110

// @f4 0x14102b400
namespace f4m_14102b400 {
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(data)[auiIndex]; }
};

class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }
};

class Actor
{
public:
    unsigned char pad00[0x20];
    BSHandleRefObject refObj;
    unsigned char pad30[0x2A0];
    unsigned int m_uFlags;

    bool IsGuard() const { return (m_uFlags & 0x40000000u) != 0; }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arRhs) : uiHandle(arRhs.uiHandle) {}
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPtr);
};

template <class T>
struct CombatHandlePair
{
    NiPointer<T> spObject;
    T* pObject;
};

template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePair<T> m_pair;

    static CombatHandlePair<T> Resolve(BSPointerHandle<T> ahObject)
    {
        CombatHandlePair<T> pair;
        pair.spObject.m_pObject = 0;
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahObject, pair.spObject);
        pair.pObject = pair.spObject.m_pObject;
        return pair;
    }

    CombatHandlePtr(const BSPointerHandle<T>& arHandle)
        : m_pair(Resolve(arHandle))
    {}

    ~CombatHandlePtr()
    {
        if (m_pair.spObject.m_pObject)
            m_pair.spObject.m_pObject->refObj.DecRefCount();
    }

    operator T*() const { return m_pair.spObject.m_pObject; }
    T* operator->() const { return m_pair.pObject; }
};

struct CombatTarget
{
    BSPointerHandle<Actor> hTarget;
    unsigned char pad04[0xCC];
};

class CombatGroup
{
public:
    unsigned int uiGroupID;
    unsigned int uiGroupNum;
    BSTArray<CombatTarget> TargetArray;

    Actor* IsInCombatWithGuard() const;
};

// src: PC_PDB_2019 0x14102b400
Actor* CombatGroup::IsInCombatWithGuard() const
{
    const unsigned int uiCount = TargetArray.size;
    for (unsigned int i = 0; i < uiCount; ++i)
    {
        CombatHandlePtr<Actor> sptarget(TargetArray[i].hTarget);
        if (sptarget && sptarget->IsGuard())
            return sptarget;
    }
    return 0;
}
}   // namespace f4m_14102b400
