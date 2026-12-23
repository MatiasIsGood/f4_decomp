// src/f4staging/f4blk_140d70000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"
#include "NiPoint3.h"

// @f4 0x140d744b0
namespace f4m_140d744b0 {
extern int32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

// A shared block whose reference count sits at 0x00.
struct Unknown140d744b0Data {
    int32_t refCount;
};

void FUN_1401bdc10(Unknown140d744b0Data* data);

// Holds a reference to an Unknown140d744b0Data.
struct Unknown140d744b0Ref {
    Unknown140d744b0Ref(const Unknown140d744b0Ref& other) : data(other.data)
    {
        if (other.data) {
            _InterlockedIncrement(reinterpret_cast<long*>(&other.data->refCount));
        }
    }
    ~Unknown140d744b0Ref()
    {
        Unknown140d744b0Data* held = data;
        if (held && !_InterlockedDecrement(reinterpret_cast<long*>(&held->refCount))) {
            FUN_1401bdc10(held);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown140d744b0Data* data;
};

class Unknown140d744b0;

// What the visit at 0x140dd6f10 hands to its callback.
struct Unknown140d744b0Context {
    Unknown140d744b0* owner;
    Unknown140d744b0Ref* first;
    Unknown140d744b0Ref* second;
};

struct Unknown140d744b0Visitor {
    Unknown140d744b0Context* context;
};

class Unknown140dd6f10;
void FUN_140dd6f10(Unknown140dd6f10* target, uint8_t kind, Unknown140d744b0Visitor* visitor);

// The owner; the class is not identified yet.
class Unknown140d744b0 {
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1a0();
    virtual void Unk1a8();
    virtual void Unk1b0();
    virtual void Unk1b8();
    virtual void Unk1c0();
    virtual void Unk1c8();
    virtual void Unk1d0();
    virtual void Unk1d8();
    virtual void Unk1e0();
    virtual void Unk1e8();
    virtual void Unk1f0();
    virtual void Unk1f8();
    virtual void Unk200();
    virtual void Unk208();
    virtual void Unk210();
    virtual void Unk218();
    virtual void Unk220();
    virtual void Unk228();
    virtual void Unk230();
    virtual void Unk238();
    virtual void Unk240();
    virtual void Unk248();
    virtual void Unk250();
    virtual void Unk258();
    virtual void Unk260();
    virtual void Unk268();
    virtual void Unk270();
    virtual void Unk278();
    virtual void Unk280();
    virtual void Unk288();
    virtual void Unk290();
    virtual void Unk298();
    virtual void Unk2a0();
    virtual void Unk2a8();
    virtual void Unk2b0();
    virtual void Unk2b8();
    virtual void Unk2c0();
    virtual void Unk2c8();
    virtual void Unk2d0();
    virtual void Unk2d8();
    virtual void Unk2e0();
    virtual void Unk2e8();
    virtual void Unk2f0();
    virtual void Unk2f8();
    virtual void Unk300();
    virtual void Unk308();
    virtual void Unk310();
    virtual void Unk318();
    virtual void Unk320();
    virtual void Unk328();
    virtual void Unk330();
    virtual void Unk338();
    virtual void Unk340();
    virtual void Unk348();
    virtual void Unk350();
    virtual void Unk358();
    virtual void Unk360();
    virtual void Unk368();
    virtual void Unk370();
    virtual void Unk378();
    virtual void Unk380();
    virtual void Unk388();
    virtual void Unk390();
    virtual void Unk398();
    virtual void Unk3a0();
    virtual void Unk3a8();
    virtual void Unk3b0();
    virtual void Unk3b8();
    virtual void Unk3c0();
    virtual void Unk3c8();
    virtual void Unk3d0();
    virtual void Unk3d8();
    virtual void Unk3e0();
    virtual void Unk3e8();
    virtual void Unk3f0();
    virtual void Unk3f8();
    virtual void Unk400();
    virtual void Unk408();
    virtual void Unk410();
    virtual void Unk418();
    virtual void Unk420();
    virtual void Unk428();
    virtual void Unk430();
    virtual void Unk438();
    virtual void Unk440();
    virtual void Unk448();
    virtual void Unk450();
    virtual void Unk458();
    virtual void Unk460();
    virtual void Unk468();
    virtual void Unk470();
    virtual void Unk478();
    virtual void Unk480();
    virtual void Unk488();
    virtual void Unk490();
    virtual void Unk498();
    virtual void Unk4a0();
    virtual void Unk4a8();
    virtual void Unk4b0();
    virtual void Unk4b8();
    virtual void Unk4c0();
    virtual void Unk4c8();
    virtual void Unk4d0();
    virtual void Unk4d8();
    virtual void Unk4e0();
    virtual void Unk4e8();
    virtual void Unk4f0();
    virtual void Unk4f8();
    virtual void Unk500();
    virtual const Unknown140d744b0Ref* Unk508(bool first);
    virtual void Unk510();
    virtual void Unk518();
    virtual void Unk520();
    virtual void Unk528();
    virtual void Unk530();
    virtual void Unk538();
    virtual void Unk540();
    virtual void Unk548();
    virtual void Unk550();
    virtual void Unk558();
    virtual void Unk560();
    virtual void Unk568();
    virtual void Unk570();
    virtual void Unk578();
    virtual void Unk580();
    virtual void Unk588();
    virtual void Unk590();
    virtual void Unk598();
    virtual void Unk5a0();
    virtual void Unk5a8();
    virtual void Unk5b0();
    virtual void Unk5b8();
    virtual void Unk5c0();
    virtual void Unk5c8();
    virtual void Unk5d0();
    virtual void Unk5d8();
    virtual void Unk5e0();
    virtual void Unk5e8();
    virtual void Unk5f0();
    virtual void Unk5f8();
    virtual void Unk600();
    virtual void Unk608();
    virtual void Unk610();
    virtual void Unk618();
    virtual void Unk620();
    virtual void Unk628();
    virtual void Unk630();
    virtual void Unk638();
    virtual void Unk640();
    virtual void Unk648(bool unk);

    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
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
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint32_t unk130;
    uint32_t unk134;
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
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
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
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    Unknown140dd6f10* unk300;

    void FUN_140d744b0();
};

// Notifies itself of states 1 and 4, then visits the object at 0x300 with both of its references.
void Unknown140d744b0::FUN_140d744b0()
{
    uint32_t state = (unk134 >> 1) & 7;
    if (state == 1 || state == 4) {
        Unk648(state == 1);
    }
    if (unk300) {
        Unknown140d744b0Ref first(*Unk508(true));
        Unknown140d744b0Ref second(*Unk508(false));
        Unknown140d744b0Context context;
        context.owner = this;
        context.first = &first;
        context.second = &second;
        Unknown140d744b0Visitor visitor;
        visitor.context = &context;
        FUN_140dd6f10(unk300, 0x2B, &visitor);
    }
}
}   // namespace f4m_140d744b0

// @f4 0x140d74b70
#pragma push_macro("SLOT")
#pragma push_macro("SLOTS_16")
#pragma push_macro("SLOTS_2")
#pragma push_macro("SLOTS_32")
#pragma push_macro("SLOTS_4")
#pragma push_macro("SLOTS_64")
#pragma push_macro("SLOTS_8")
namespace f4m_140d74b70 {
class TESObjectCELL;
class TESBoundObject;
class TESObjectREFR;
class NiAVObject;
class NiPoint3;

enum RESET_3D_FLAGS : unsigned {
    kResetModel = 0x01,
    kResetSkin = 0x80
};
enum IO_TASK_PRIORITY : int {};
enum ITEM_REMOVE_REASON : int { kRemoveForFarSkin = 0 };

class AIProcess {
public:
    bool QFarGeometry() const;
    void SetFarGeometry(bool farGeometry);
    void Set3DUpdateFlag(RESET_3D_FLAGS flags);
};

class TES {
public:
    IO_TASK_PRIORITY GetCellPriority(const TESObjectCELL* cell, NiPoint3* position);
};

class ModelLoader {
public:
    void QueueReference(TESObjectREFR* reference, IO_TASK_PRIORITY priority, bool reload);
};

extern TES* DAT_145aa4288;
extern ModelLoader* DAT_1458cee90;

class TESNPC {
public:
    uint8_t npcFields[0x2A0];
    TESBoundObject* farSkinObject;
};

extern "C" void FUN_141b10d00(BSTArrayBase* array);
extern "C" void FUN_141b10fc0(BSTArrayBase* array);

class BSTSmallArrayHeapAllocatorCore {
public:
    BSTSmallArrayHeapAllocatorCore() : capacity(0), usingInlineStorage(1) {}

    void Deallocate();

protected:
    unsigned capacity : 31;
    unsigned usingInlineStorage : 1;
    union {
        void* heap;
        uint8_t inlineStorage[16];
    };
};

class StackIDArray : private BSTSmallArrayHeapAllocatorCore, private BSTArrayBase {
public:
    StackIDArray() { FUN_141b10d00(this); }
    ~StackIDArray() {
        if (usingInlineStorage || heap) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
};

template <unsigned IndexBits = 21, unsigned AgeBits = 5>
class BSUntypedPointerHandle {
    uint32_t bits;
};

template <class T, class Handle = BSUntypedPointerHandle<>>
class BSPointerHandle {
    Handle handle;
};

// Virtual functions not involved in removal are named by their slot groups.
#define SLOT(n) virtual void Unmodeled##n();
#define SLOTS_2(n) SLOT(n##a) SLOT(n##b)
#define SLOTS_4(n) SLOTS_2(n##a) SLOTS_2(n##b)
#define SLOTS_8(n) SLOTS_4(n##a) SLOTS_4(n##b)
#define SLOTS_16(n) SLOTS_8(n##a) SLOTS_8(n##b)
#define SLOTS_32(n) SLOTS_16(n##a) SLOTS_16(n##b)
#define SLOTS_64(n) SLOTS_32(n##a) SLOTS_32(n##b)

class TESObjectREFR {
public:
    struct RemoveItemData {
        RemoveItemData(TESBoundObject* baseObject, int count, ITEM_REMOVE_REASON reason)
            : object(baseObject), count(count), reason(reason), destination(nullptr), dropLocation(nullptr), dropRotation(nullptr) {}

        StackIDArray stackIDs;
        TESBoundObject* object;
        int count;
        ITEM_REMOVE_REASON reason;
        TESObjectREFR* destination;
        const NiPoint3* dropLocation;
        const NiPoint3* dropRotation;
    };

    SLOTS_64(A)
    SLOTS_32(B)
    SLOTS_8(C)
    SLOTS_4(D)
    SLOT(E)
    virtual BSPointerHandle<TESObjectREFR> RemoveItem(RemoveItemData& data);
    SLOTS_16(F)
    SLOTS_8(G)
    SLOTS_4(H)
    SLOTS_2(I)
    virtual NiAVObject* Get3D() const;

protected:
    uint8_t formFields[0xB0];
    TESObjectCELL* parentCell;
    uint8_t referenceFields[0x20];
    TESNPC* baseObject;
    uint8_t actorBaseFields[0x218];
};

#undef SLOTS_64
#undef SLOTS_32
#undef SLOTS_16
#undef SLOTS_8
#undef SLOTS_4
#undef SLOTS_2
#undef SLOT

class Actor : public TESObjectREFR {
public:
    void RemoveFarSkinObject();

private:
    AIProcess* currentProcess;
};

// src: PC_PDB_2019 0x140d74b70
void Actor::RemoveFarSkinObject() {
    if (currentProcess && currentProcess->QFarGeometry()) {
        TESBoundObject* farSkin = baseObject->farSkinObject;
        if (farSkin) {
            RemoveItemData removal(farSkin, 1, kRemoveForFarSkin);
            RemoveItem(removal);
        }
        currentProcess->SetFarGeometry(false);
        if (farSkin && Get3D()) {
            ModelLoader* loader = DAT_1458cee90;
            IO_TASK_PRIORITY priority = DAT_145aa4288->GetCellPriority(parentCell, nullptr);
            loader->QueueReference(this, priority, true);
            currentProcess->Set3DUpdateFlag(static_cast<RESET_3D_FLAGS>(kResetModel | kResetSkin));
        }
    }
}
}   // namespace f4m_140d74b70
#pragma pop_macro("SLOT")
#pragma pop_macro("SLOTS_16")
#pragma pop_macro("SLOTS_2")
#pragma pop_macro("SLOTS_32")
#pragma pop_macro("SLOTS_4")
#pragma pop_macro("SLOTS_64")
#pragma pop_macro("SLOTS_8")

// @f4 0x140d74e00
namespace f4m_140d74e00 {
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    void DecRefCount()
    {
        long count = _InterlockedExchangeAdd(&m_uiRefCount, -1) - 1;
        if ((count & 0x3ff) == 0)
        {
            DeleteThis();
        }
    }

    volatile long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
        {
            m_pObject->IncRefCount();
        }
    }
    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
        {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject)
        {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
            {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld)
            {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class TESForm
{
public:
    virtual ~TESForm();

    void SetInGameFormFlags(unsigned short ausFlags, bool abSet);

    bool IsDisabled() const
    {
        return ((uiFormFlags >> 11) & 1) != 0;
    }

    bool IsFadeDisable() const
    {
        return ((usInGameFormFlags >> 3) & 1) != 0;
    }

    void* pSourceFiles;
    uint32_t uiFormFlags;
    uint32_t uiFormID;
    uint16_t usInGameFormFlags;
    uint8_t ucFormType;
    uint8_t ucPad1B;
    uint32_t uiPad1C;
};

class TESObjectREFR;

template <unsigned int TBits, unsigned int TAgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    uint32_t uiHandle;
};

template <class T, class THandle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public THandle
{
public:
    BSPointerHandle() : THandle() {}
};

extern "C" bool FUN_140481c40(TESObjectREFR* apRef);

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    void Enable(bool abResetInventory);
    BSPointerHandle<TESObjectREFR> GetEnableStateParent() const;
};

struct BSHandleTableEntry
{
    uint32_t uiFlags;
    uint32_t uiPad;
    BSHandleRefObject* pObject;
};

extern BSHandleTableEntry DAT_1438cd030[];

struct SmartPtr_14000ac90 : NiPointer<TESObjectREFR>
{
    SmartPtr_14000ac90() : NiPointer<TESObjectREFR>() {}
    using NiPointer<TESObjectREFR>::operator=;
};

inline bool ResolveHandle_14000ac90(const unsigned int* apHandle, SmartPtr_14000ac90& arOut)
{
    uint32_t handle = *apHandle;
    if (!handle)
    {
        arOut = 0;
        return false;
    }
    uint32_t index = handle & 0x1fffff;
    uint32_t age = handle & 0x3e00000;
    BSHandleTableEntry& entry = DAT_1438cd030[index];
    BSHandleRefObject* obj = entry.pObject;
    TESObjectREFR* ref = obj ? static_cast<TESObjectREFR*>(obj) : 0;
    arOut = ref;
    uint32_t entryFlags = entry.uiFlags;
    if ((entryFlags & 0x4000000) == 0 || (entryFlags & 0x3e00000) != age ||
        (static_cast<uint32_t>(arOut.m_pObject->m_uiRefCount) >> 11) != index)
    {
        arOut = 0;
    }
    return arOut.m_pObject != 0;
}

inline TESObjectREFR* ResolveRefHandle(const BSPointerHandle<TESObjectREFR>& arHandle)
{
    SmartPtr_14000ac90 sp;
    ResolveHandle_14000ac90(&arHandle.uiHandle, sp);
    TESObjectREFR* result = sp.m_pObject;
    sp.m_pObject = 0;
    return result;
}

class Actor : public TESObjectREFR
{
public:
    void TryResetFadeDisable();
};

// src: PC_PDB_2019 0x140d74e00
void Actor::TryResetFadeDisable()
{
    if (!IsFadeDisable())
    {
        return;
    }

    NiPointer<TESObjectREFR> spparent;
    spparent.m_pObject = ResolveRefHandle(GetEnableStateParent());

    bool bEnable = true;
    if (spparent)
    {
        bEnable = !spparent->IsDisabled();
        if (FUN_140481c40(this))
        {
            bEnable = !bEnable;
        }
    }

    if (bEnable)
    {
        Enable(true);
        SetInGameFormFlags(8, false);
    }
}
}   // namespace f4m_140d74e00

// @f4 0x140d74ed0
namespace f4m_140d74ed0 {
// src: PC_PDB_2019 (NiRefObject)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    unsigned int uiRefCount;
};

// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (TESForm)
class TESForm
{
public:
    virtual ~TESForm();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0A0();
    virtual void Unk0A8();
    virtual void Unk0B0();
    virtual void Unk0B8();
    virtual void Unk0C0();
    virtual void Unk0C8();
    virtual void Unk0D0();
    virtual void Unk0D8();
    virtual void Unk0E0();
    virtual void Unk0E8();
    virtual void Unk0F0();
    virtual void Unk0F8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void SetDelete(bool abDelete);
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1A0();
    virtual void Unk1A8();
    virtual void Unk1B0();
    virtual void Unk1B8();
    virtual void Unk1C0();
    virtual void Unk1C8();
    virtual void Unk1D0();
    virtual void Unk1D8();
    virtual void Unk1E0();
    virtual void Unk1E8();
    virtual void Unk1F0();
    virtual void Unk1F8();
    virtual void Unk200();
    virtual void Unk208();
    virtual void Unk210();
    virtual void Unk218();
    virtual void Unk220();
    virtual void Unk228();
    virtual void Unk230();
    virtual void Unk238();
    virtual void Unk240();
    virtual void Unk248();
    virtual void Unk250();
    virtual void Unk258();
    virtual void Unk260();
    virtual void Unk268();
    virtual void Unk270();
    virtual void Unk278();
    virtual void Unk280();
    virtual void Unk288();
    virtual void Unk290();
    virtual void Unk298();
    virtual void Unk2A0();
    virtual void Unk2A8();
    virtual void Unk2B0();
    virtual void Unk2B8();
    virtual void Unk2C0();
    virtual void Unk2C8();
    virtual void Unk2D0();
    virtual void Unk2D8();
    virtual void Unk2E0();
    virtual void Unk2E8();
    virtual void Unk2F0();
    virtual void Unk2F8();
    virtual void Unk300();
    virtual void Unk308();
    virtual void Unk310();
    virtual void Unk318();
    virtual void Unk320();
    virtual void Unk328();
    virtual void Unk330();
    virtual void Unk338();
    virtual void Unk340();
    virtual NiPoint3 GetStartingAngle();
    virtual NiPoint3 GetStartingLocation();
    virtual void Unk358();
    virtual void Unk360();
    virtual void Unk368();
    virtual void Unk370();
    virtual void Unk378();
    virtual void Unk380();
    virtual void Unk388();
    virtual void Unk390();
    virtual void Unk398();
    virtual void Unk3A0();
    virtual void Unk3A8();
    virtual void Unk3B0();
    virtual void Unk3B8();
    virtual void Unk3C0();
    virtual void Unk3C8();
    virtual void Unk3D0();
    virtual void Unk3D8();
    virtual void Unk3E0();
    virtual void Unk3E8();
    virtual void Unk3F0();
    virtual void Unk3F8();
    virtual void Unk400();
    virtual void Unk408();
    virtual void Unk410();
    virtual void Unk418();
    virtual void Unk420();
    virtual void Unk428();
    virtual void Unk430();
    virtual void Unk438();
    virtual void Unk440();
    virtual void Unk448();
    virtual void Unk450();
    virtual void Unk458();
    virtual void Unk460();
    virtual void Unk468();
    virtual void Unk470();
    virtual void Unk478();
    virtual void Unk480();
    virtual void Unk488();
    virtual void Unk490();
    virtual void Unk498();
    virtual void Unk4A0();
    virtual void Unk4A8();
    virtual void Unk4B0();
    virtual void Unk4B8();
    virtual void Unk4C0();
    virtual void Unk4C8();
    virtual void Unk4D0();
    virtual void Unk4D8();
    virtual void Unk4E0();
    virtual void Unk4E8();
    virtual void Unk4F0();
    virtual void Unk4F8();
    virtual void Unk500();
    virtual void Unk508();
    virtual void Unk510();
    virtual void Unk518();
    virtual void Unk520();
    virtual void Unk528();
    virtual void Unk530();
    virtual void Unk538();
    virtual void Unk540();
    virtual void Unk548();
    virtual void Unk550();
    virtual void Unk558();
    virtual void Unk560();
    virtual void Unk568();
    virtual void Unk570();
    virtual void Unk578();
    virtual void Unk580();
    virtual void ResetInventory(bool abLeveledOnly);
    virtual void Unk590();
    virtual void Unk598();
    virtual void Unk5A0();
    virtual void Unk5A8();
    virtual void Unk5B0();
    virtual void Unk5B8();
    virtual void Unk5C0();
    virtual void Unk5C8();
    virtual void Unk5D0();
    virtual void Unk5D8();
    virtual void Unk5E0();
    virtual void Unk5E8();
    virtual void Unk5F0();
    virtual void Unk5F8();
    virtual void Unk600();
    virtual void Unk608();
    virtual void Unk610();
    virtual void Unk618();
    virtual void Unk620();
    virtual void Unk628();
    virtual void Unk630();
    virtual void Unk638();
    virtual void Unk640();
    virtual void Unk648();
    virtual void Unk650();
    virtual void Unk658();
    virtual void Resurrect(bool abResetInventory, bool abAttach3D);

    void* SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apObject);
};

class TESObjectREFR;

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


// The memory manager's storage and its initialisation fence.
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// MemoryManager::UpdateInitState.
void FUN_141b0f450(char* apBuffer, unsigned int* apInitFence);

class TESWorldSpace;
class Actor;

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetAshPileRef();
    void RemoveSavedAnimation();
    void RemoveSavedHavokData();
};

// src: PC_PDB_2019 (TESObjectCELL)
class TESObjectCELL
{
public:
    bool IsInterior() const { return (sCellFlags & 1) != 0; }
    TESWorldSpace* GetWorldSpace() const { return IsInterior() ? 0 : pWorldSpace; }
    bool IsPointInCellExterior(const NiPoint3& arPoint);

    char pad000[0x40];
    unsigned short sCellFlags;
    char pad042[0x86];
    TESWorldSpace* pWorldSpace;
};

// src: PC_PDB_2019 (TESRace)
class TESRace
{
public:
    char pad000[0x1a0];
    unsigned int uiRaceFlags;
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    static void* operator new(size_t auiSize)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Allocate(auiSize, 0, false);
    }
    static void operator delete(void*) {}

    AIProcess();

    char pad000[0xe8];
};

// src: PC_PDB_2019 (PROCESS_TYPE)
enum PROCESS_TYPE
{
    PROCESS_TYPE_HIGH = 0,
    PROCESS_TYPE_MIDDLE_HIGH = 1,
    PROCESS_TYPE_MIDDLE_LOW = 2,
    PROCESS_TYPE_LOW = 3
};

// src: PC_PDB_2019 (ProcessLists)
class ProcessLists
{
public:
    void AddReference(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, PROCESS_TYPE aeType);
};

// src: PC_PDB_2019 (BGSSaveLoadGame)
class BGSSaveLoadGame
{
public:
    void ClearSubBuffersForForm(TESForm* apForm);
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    bool GetRefRespawns() const;
    bool GetEditorDead() const;
    void MarkAsDeleted();
    void SetLocationOnReference(const NiPoint3& arLocation);
    void SetAngleOnReference(const NiPoint3& arAngle);

    char pad030[0x88];
    TESObjectCELL* pParentCell;
    char pad0c0[0x40];
    ExtraDataList* spExtraList;
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
public:
    void HandleActorReset(bool abForce);
    void TryResetFadeDisable();
    bool RecalcLeveledActor(unsigned int auiLevel);
    void HandleCorpseClear();
    void ClearCachedActorValues(bool abClearAll);
    void HideDroppedItems();
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetHandle();

    char pad108[0x1d0];
    NiPoint3 EditorLocCoord;
    NiPoint3 EditorLocRot;
    TESForm* pEditorLocForm;
    char pad2f8[0x8];
    AIProcess* pCurrentProcess;
    char pad308[0x110];
    TESRace* pRace;
    char pad420[0x1c];
    unsigned int uiFlags;
    char pad440[0x38];
    unsigned int iLastSeenTime;
};

extern BGSSaveLoadGame* DAT_145a73360;
extern ProcessLists* DAT_1458cee98;
extern BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > DAT_1438cce04;

inline BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > Actor::GetHandle()
{
    if (!(uiRefCount & 0x3ff))
        return DAT_1438cce04;
    return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(this);
}

inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& aHandle)
{
    NiPointer<TESObjectREFR> spRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(aHandle, spRef);
    return spRef;
}

// src: PC_PDB_2019 0x140d74ed0
void Actor::HandleActorReset(bool abForce)
{
    TryResetFadeDisable();
    bool bReset = GetRefRespawns() || abForce;
    bool bRecalced = false;
    if (!iLastSeenTime || bReset)
        bRecalced = RecalcLeveledActor(0xffffffff);
    uiFlags |= 0x10000000;
    if (bReset || bRecalced)
    {

        DAT_145a73360->ClearSubBuffersForForm(this);
        spExtraList->RemoveSavedAnimation();
        spExtraList->RemoveSavedHavokData();
        if (!pCurrentProcess)
        {
            pCurrentProcess = new AIProcess;
            DAT_1458cee98->AddReference(GetHandle(), PROCESS_TYPE_LOW);
        }

        if (GetEditorDead())
        {
            SetDelete(false);
            ResetInventory(false);
        }
        else
        {
            Resurrect(!bRecalced, false);
            if (!bRecalced)
                ClearCachedActorValues(true);
            NiPointer<TESObjectREFR> spashpileref = LookupRefByHandle(spExtraList->GetAshPileRef());
            if (spashpileref)
                spashpileref->MarkAsDeleted();
        }

        HideDroppedItems();
        NiPoint3 startpos = GetStartingLocation();
        TESObjectCELL* pCell = pParentCell;
        if (pCell)
        {
            TESObjectCELL* pEditorCell = 0;
            if (pEditorLocForm && pEditorLocForm->cFormType == 0x3f)
                pEditorCell = !reinterpret_cast<TESObjectCELL*>(pEditorLocForm)->IsInterior() ? 0 : reinterpret_cast<TESObjectCELL*>(pEditorLocForm);
            if (pEditorCell == pCell
                || ((pEditorLocForm ? (pEditorLocForm->cFormType == 0x4a ? reinterpret_cast<TESWorldSpace*>(pEditorLocForm) : 0) : 0) == pCell->GetWorldSpace()
                    && pCell->IsPointInCellExterior(startpos)))
            {
                SetLocationOnReference(startpos);
                bool bUseEditorAngle = pRace ? static_cast<bool>((pRace->uiRaceFlags >> 9) & 1) : false;
                if (!bUseEditorAngle && !GetEditorDead())
                    SetAngleOnReference(GetStartingAngle());
                else
                    SetAngleOnReference(EditorLocRot);
            }
        }
    }
    else
    {
        HandleCorpseClear();
    }
}
}   // namespace f4m_140d74ed0
