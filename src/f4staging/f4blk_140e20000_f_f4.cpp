// src/f4staging/f4blk_140e20000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140e2fa20
namespace f4m_140e2fa20 {
class TESForm {
public:
    virtual ~TESForm();

private:
    uint8_t formData[0x18];
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    long refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    uint32_t GetRefCount() const { return refCount & 0x3ff; }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor;
class HandleManager;

template <class T>
class NiPointer {
public:
    NiPointer() : ptr(nullptr) {}
    NiPointer& operator=(NiPointer&& other)
    {
        if (this != &other) {
            if (ptr)
                ptr->DecRefCount();
            ptr = other.ptr;
            other.ptr = nullptr;
        }
        return *this;
    }
    ~NiPointer()
    {
        if (ptr)
            ptr->DecRefCount();
    }
    T* get() const { return ptr; }

private:
    T* ptr;
};

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
private:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& result);
    static BSPointerHandle<T> CreateHandle(T* object);

    static BSPointerHandle<T> GetHandle(T* object);
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
extern "C" const ObjectRefHandle DAT_1438cce04;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> ObjectRefHandleManager;

template <>
inline ObjectRefHandle ObjectRefHandleManager::GetHandle(TESObjectREFR* object)
{
    if (object && !object->GetRefCount())
        return DAT_1438cce04;
    return CreateHandle(object);
}

class PackageTarget {
public:
    int GetTargValue() const;
};

class TESPackage {
public:
    PackageTarget* GetPackageTarget() const { return packageTarget; }

private:
    uint8_t packageData[0x40];
    PackageTarget* packageTarget;
};

class AIProcess {
public:
    bool SetTargetForPackage(Actor* actor);

private:
    void ProcessFleeNonCombat_Low(Actor* actor);
    TESObjectREFR* GetLocationForPackage(Actor* actor, TESPackage* package, bool useCurrentLocation);

    uint8_t beforeCurrentPackage[0x20];
    TESPackage* currentPackage;
    uint8_t beforeFleeHandles[0xbc - 0x28];
    ObjectRefHandle fleeTarget;
    ObjectRefHandle fleeLocation;
};

extern "C" TESPackage* FUN_140e72bb0(AIProcess* process);

// src: offline symbol metadata
void AIProcess::ProcessFleeNonCombat_Low(Actor* actor)
{
    TESPackage* package = FUN_140e72bb0(this);
    if (!package)
        package = currentPackage;

    NiPointer<TESObjectREFR> target;
    {
        NiPointer<TESObjectREFR> resolved;
        ObjectRefHandleManager::GetSmartPointer(fleeTarget, resolved);
        if (!resolved.get()) {
            SetTargetForPackage(actor);
            ObjectRefHandleManager::GetSmartPointer(fleeTarget, resolved);
        }
        target = static_cast<NiPointer<TESObjectREFR>&&>(resolved);
    }

    if (currentPackage) {
        TESObjectREFR* location = GetLocationForPackage(actor, currentPackage, false);
        fleeLocation = ObjectRefHandleManager::GetHandle(location);
    }

    if (PackageTarget* packageTarget = package->GetPackageTarget())
        packageTarget->GetTargValue();
}
}   // namespace f4m_140e2fa20
