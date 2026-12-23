// src/f4staging/f4blk_140200000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1402050f0
namespace f4m_1402050f0 {
class NiAVObject;
class ActorValueInfo;
class HandleManager;

template <uint32_t Bits1 = 21, uint32_t Bits2 = 5>
class BSUntypedPointerHandle {
public:
    uint32_t m_handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    Handle m_handle;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() {
        _InterlockedIncrement(&m_uiRefCount);
    }

    void DecRefCount() {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    volatile long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject) {
        if (m_pObject != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            T* prev = m_pObject;
            m_pObject = apObject;
            if (prev) {
                prev->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};

class ActorValueOwner {
public:
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual void VFunc6();
    virtual void VFunc7();
    virtual void VFunc8();
    virtual void SetBaseActorValue(const ActorValueInfo& arInfo, float afValue);
};

class TESForm {
public:
    virtual void VFunc0();

    uint64_t m_field08;
    uint64_t m_field10;
    uint16_t m_field18;
    uint8_t cFormType;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    uint64_t m_sink30;
    uint64_t m_sink38;
    uint64_t m_sink40;
    uint64_t m_animHolder48;
    uint64_t m_keywordForm50;
    ActorValueOwner m_avOwner;

    NiAVObject* Get3D() {
        typedef NiAVObject* (*Get3DProc)(TESObjectREFR*);
        void** vtable = *reinterpret_cast<void***>(this);
        return reinterpret_cast<Get3DProc>(vtable[0x460 / 8])(this);
    }
};

class Actor : public TESObjectREFR {
public:
    bool IsImmobile() const;
};

struct HandleEntry {
    uint32_t m_flags;
    uint32_t m_pad;
    BSHandleRefObject* m_object;
};

extern HandleEntry DAT_1438cd030[];

template <class T, class Manager = HandleManager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arOut) {
        uint32_t raw = arHandle.m_handle.m_handle;
        if (raw == 0) {
            arOut = 0;
            return arOut.m_pObject != 0;
        }
        uint32_t index = raw & 0x1fffff;
        uint32_t age = raw & 0x3e00000;
        HandleEntry& entry = DAT_1438cd030[index];
        T* obj = entry.m_object ? static_cast<T*>(entry.m_object) : 0;
        arOut = obj;
        uint32_t flags = entry.m_flags;
        if ((flags & (1u << 26)) == 0 || (flags & 0x3e00000) != age ||
            (static_cast<uint32_t>(arOut.m_pObject->m_uiRefCount) >> 11) != index) {
            arHandle.m_handle.m_handle = 0;
            arOut = 0;
        }
        return arOut.m_pObject != 0;
    }
};

class ActorValue {
public:
    uint64_t m_entries[123];
    const ActorValueInfo* pWORKSHOP_CURRENT_TRIANGLES;
    const ActorValueInfo* pWORKSHOP_CURRENT_DRAWS;
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

struct GeomVisitor {
    float* m_drawCount;
    uint32_t* m_triangleCount;
};

extern "C" void FUN_14022b0f0(NiAVObject* apObject, GeomVisitor* apVisitor);

extern uint32_t DAT_1458df61c;
extern uint32_t DAT_1458df620;
extern BSPointerHandle<TESObjectREFR> DAT_1458dfdbc;

namespace Workshop {

bool IsMannequin(const TESObjectREFR* apObject);

namespace Budget {

// src: PC_PDB_2019 0x1402050f0
void AddObject(TESObjectREFR& arObject) {
    Actor* actor = (arObject.cFormType == 0x41) ? static_cast<Actor*>(&arObject) : 0;
    if (!actor || (actor->IsImmobile() && !IsMannequin(&arObject))) {
        uint32_t triangles = 0;
        NiAVObject* p3D = arObject.Get3D();

        float drawCount = 0.0f;
        GeomVisitor visitor;
        visitor.m_drawCount = &drawCount;
        visitor.m_triangleCount = &triangles;
        FUN_14022b0f0(p3D, &visitor);

        float rounded = static_cast<float>(static_cast<int32_t>(drawCount));
        if (!(rounded - drawCount >= 0.0f)) {
            rounded += 1.0f;
        }
        float clamped = 0.0f;
        if (rounded >= clamped) {
            clamped = rounded;
        }
        DAT_1458df61c += static_cast<uint32_t>(static_cast<int64_t>(clamped));
        DAT_1458df620 += triangles;

        NiPointer<TESObjectREFR> spworkshop;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(DAT_1458dfdbc, spworkshop);
        if (spworkshop) {
            const ActorValueInfo* triAV = BSTSingletonImplicit<ActorValue>::QInstance().pWORKSHOP_CURRENT_TRIANGLES;
            spworkshop->m_avOwner.SetBaseActorValue(*triAV, static_cast<float>(DAT_1458df620));
            const ActorValueInfo* drawAV = BSTSingletonImplicit<ActorValue>::QInstance().pWORKSHOP_CURRENT_DRAWS;
            spworkshop->m_avOwner.SetBaseActorValue(*drawAV, static_cast<float>(DAT_1458df61c));
        }
    }
}

} // namespace Budget
} // namespace Workshop
}   // namespace f4m_1402050f0
