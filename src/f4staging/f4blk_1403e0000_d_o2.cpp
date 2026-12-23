// src/f4staging/f4blk_1403e0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1403ed9e0
namespace f4m_1403ed9e0 {
struct Request_1403ed9e0;

struct Object_1403ed9e0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual bool unk1b8(Request_1403ed9e0* request, uint32_t first, uint32_t second);
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual void unk2b8();
    virtual void unk2c0();
    virtual void unk2c8();
    virtual void unk2d0();
    virtual void unk2d8();
    virtual void unk2e0();
    virtual void unk2e8();
    virtual void unk2f0();
    virtual void unk2f8();
    virtual void unk300();
    virtual void unk308();
    virtual void unk310();
    virtual void unk318();
    virtual void unk320();
    virtual void unk328();
    virtual void unk330();
    virtual void unk338();
    virtual void unk340();
    virtual void unk348();
    virtual void unk350();
    virtual void unk358();
    virtual void unk360();
    virtual void unk368();
    virtual void unk370();
    virtual void unk378();
    virtual void unk380();
    virtual void unk388();
    virtual void unk390();
    virtual void unk398();
    virtual void unk3a0();
    virtual void unk3a8();
    virtual void unk3b0();
    virtual void unk3b8();
    virtual void unk3c0();
    virtual void unk3c8();
    virtual void unk3d0();
    virtual void unk3d8();
    virtual void unk3e0();
    virtual void unk3e8();
    virtual void unk3f0();
    virtual void unk3f8();
    virtual void unk400();
    virtual void unk408();
    virtual void unk410();
    virtual void unk418();
    virtual void unk420();
    virtual void unk428();
    virtual void unk430();
    virtual void unk438();
    virtual void unk440();
    virtual void unk448();
    virtual void unk450();
    virtual void unk458();
    virtual void unk460();
    virtual void unk468();
    virtual void unk470();
    virtual void unk478();
    virtual void unk480();
    virtual void unk488();
    virtual void unk490();
    virtual void unk498();
    virtual void unk4a0();
    virtual void unk4a8();
    virtual void unk4b0();
    virtual void unk4b8();
    virtual void unk4c0();
    virtual void unk4c8();
    virtual void unk4d0();
    virtual void unk4d8();
    virtual void unk4e0();
    virtual void unk4e8();
    virtual void unk4f0();
    virtual void unk4f8();
    virtual void unk500();
    virtual void unk508();
    virtual void unk510();
    virtual void unk518();
    virtual void unk520();
    virtual void unk528();
    virtual void unk530();
    virtual void unk538();
    virtual void unk540();
    virtual void unk548();
    virtual void unk550();
    virtual void unk558();
    virtual void unk560();
    virtual void unk568();
    virtual void unk570();
    virtual void unk578();
    virtual void unk580();
    virtual void unk588();
    virtual void unk590();
    virtual void unk598();
    virtual void unk5a0();
    virtual void unk5a8();
    virtual void unk5b0();
    virtual void unk5b8();
    virtual void unk5c0();
    virtual void unk5c8();
    virtual void unk5d0();
    virtual void unk5d8();
    virtual void unk5e0();
    virtual void unk5e8();
    virtual Object_1403ed9e0* unk5f0();

    uint8_t unk08Data[8];                    
    uint32_t state;                          
};

struct Request_1403ed9e0
{
    uint32_t tag;                            
    uint8_t unk04[4];                        
    uint32_t unk08;                          
    uint32_t kind;                           
};

extern uint32_t DAT_1436d6810;

bool FUN_1401547e0(Object_1403ed9e0* target, uint32_t value);

bool FUN_1403ed9e0(Object_1403ed9e0* object, Request_1403ed9e0* request, uint8_t flag3, uint8_t flag4)
{
    bool result = false;
    if (request != 0 && request->tag == DAT_1436d6810)
    {
        Object_1403ed9e0* target = object->unk5f0();
        switch (request->kind)
        {
        case 6:
            if (!flag3)
            {
                result = false;
                break;
            }
        case 8:
        case 9:
            if (FUN_1401547e0(target, request->unk08))
            {
                if (!flag4 || request->kind == 6)
                    result = true;
                else if (((uint8_t)(object->state >> 10) & 1) != 0)
                {
                    if (request->kind == 8)
                        result = true;
                }
                else if (request->kind == 9)
                {
                    result = true;
                }
            }
            break;
        default:
            if (flag3)
                result = target->unk1b8(request, flag3, flag4);
            break;
        }
    }
    return result;
}
}   // namespace f4m_1403ed9e0

// @f4 0x1403edab0
namespace f4m_1403edab0 {
struct Thing {
    void* field00;
    void* field08;
    uint32_t field10;
    uint32_t value;
};

struct Owner {
    void** vtable;
    void* field08;
    uint32_t flags;
};

struct Request {
    void* field00;
    uint32_t key;
    uint32_t kind;
};

struct Result {
    uint32_t code;
    uint32_t zero;
    uint32_t key;
    uint32_t state;
    uint32_t extra;
};

extern uint32_t DAT_1436d6810;
extern bool FUN_1403af4a0(Thing* t);
extern uint32_t FUN_1403ae7b0(Thing* t);

void FUN_1403edab0(Owner* self, Result* out, Request* in)
{
    if (!out)
        return;
    out->code = 0;
    if (!in)
        return;
    Thing* t = ((Thing*(*)(Owner*))self->vtable[0x5f0 / 8])(self);
    uint32_t value = t->value;
    bool found = false;
    switch (in->kind) {
    case 1:
        if (FUN_1403af4a0(t))
            found = true;
    case 3:
    case 5:
        if (in->key == FUN_1403ae7b0(t) || found) {
            uint32_t code = DAT_1436d6810;
            out->state = 6;
            out->extra = 0;
            out->code = code;
            out->key = value;
            out->zero = 0;
        }
        break;
    case 6:
        if (in->key == value) {
            out->code = DAT_1436d6810;
            uint32_t bit = (uint8_t)~(uint8_t)(self->flags >> 10);
            out->extra = 0;
            out->state = (bit & 1) | 8;
            out->key = value;
            out->zero = 0;
        }
        break;    }
}
}   // namespace f4m_1403edab0

// @f4 0x1403edba0
namespace f4m_1403edba0 {
// FUN_1403edba0: 365 bytes.
// Real name (PC_PDB_2019): TESObjectREFR::AddLockChange
// Declaration: void TESObjectREFR::AddLockChange()
// Decorated: ?AddLockChange@TESObjectREFR@@QEAAXXZ
// Locals: spdoor
// Original source file: Shared/TESForms/World/TESObjectREFR.cpp
// Tag it: // src: PC_PDB_2019 0x1403edba0   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x1403edba0` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`


// src: PC_PDB_2019 0x1403edba0 (name, declaration, local spdoor, TESObjectREFR layout)

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&iRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    unsigned int QRefCount() const { return const_cast<const long&>(iRefCount) & 0x3ff; }

    volatile long iRefCount;  // 08
};

template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    uint32_t iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() throw() {}
    BSPointerHandle(const BSPointerHandle& arHandle) throw() : handle(arHandle.handle) {}

    Handle handle;
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

template <class T>
class NiPointer
{
public:
    NiPointer() throw() : pObject(0) {}
    ~NiPointer() throw()
    {
        if (pObject)
            pObject->handleRef.DecRefCount();
    }

    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject) throw();
    static BSPointerHandle<T> CreateHandle(T* apObject) throw();
};

extern ObjectRefHandle DAT_1438cce04;  // the invalid (null) reference handle

struct REFR_LOCK;

class DoorTeleportData
{
public:
    char _pad0[8];
    ObjectRefHandle linkedDoor;  // 08
};

class TESObjectREFR
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void AddChange(uint32_t auiChangeFlags) throw();  // 13

    REFR_LOCK* GetMyLock() const throw();
    DoorTeleportData* GetTeleport() const throw();
    void AddLockChange() throw();

    ObjectRefHandle GetHandle()
    {
        if (handleRef.QRefCount() == 0)
            return DAT_1438cce04;
        return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(this);
    }

    char _pad8[0x18];
    BSHandleRefObject handleRef;  // 20
};

namespace TESObjectREFR_Events
{
    void SendLockChanged(const NiPointer<TESObjectREFR>& arspRef) throw();
}

void TESObjectREFR::AddLockChange() throw()
{
    if (GetMyLock())
    {
        AddChange(0x1000);
        ObjectRefHandle hRef = GetHandle();
        NiPointer<TESObjectREFR> spRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spRef);
        TESObjectREFR_Events::SendLockChanged(spRef);
    }
    else
    {
        DoorTeleportData* pTeleport = GetTeleport();
        if (pTeleport)
        {
            ObjectRefHandle hDoor = pTeleport->linkedDoor;
            NiPointer<TESObjectREFR> spdoor;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hDoor, spdoor);
            if (spdoor && spdoor->GetMyLock())
            {
                spdoor->AddChange(0x1000);
                ObjectRefHandle hRef = spdoor->GetHandle();
                NiPointer<TESObjectREFR> spRef;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spRef);
                TESObjectREFR_Events::SendLockChanged(spRef);
            }
        }
    }
}
}   // namespace f4m_1403edba0

// @f4 0x1403edd20
namespace f4m_1403edd20 {
struct Settings_1403edd20 {
    uint8_t unk000[0x360];
    uint32_t flags;
};

struct Owner_1403edd20 {
    uint8_t unk000[0x100];
    void* child;
};

extern Settings_1403edd20* DAT_145a73360;

void* FUN_14008b890(void* child);
void* FUN_140088c80(void* child, void* arg);

void* FUN_1403edd20(Owner_1403edd20* owner, void* arg)
{
    uint32_t flags = DAT_145a73360->flags;
    uint8_t bit = (uint8_t)(flags >> 1) & 1;
    if (bit) {
        void* result = FUN_14008b890(owner->child);
        if (result != 0)
            return result;
    }
    return FUN_140088c80(owner->child, arg);
}
}   // namespace f4m_1403edd20

// @f4 0x1403edee0
namespace f4m_1403edee0 {
void FUN_1403edee0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xf0);
    if (!(value1 == 0)) {
        if (!(static_cast<uint8_t>(arg2) == 0)) {
            *reinterpret_cast<uint16_t*>(value1 + 0x20) = (*reinterpret_cast<const uint16_t*>(value1 + 0x20) | static_cast<uint16_t>(0x800));
            return;
        }
        *reinterpret_cast<uint16_t*>(value1 + 0x20) = (*reinterpret_cast<const uint16_t*>(value1 + 0x20) & static_cast<uint16_t>(0xf7ff));
        return;
    }
    return;
}
}   // namespace f4m_1403edee0

// @f4 0x1403edf10
namespace f4m_1403edf10 {
struct FUN_1403edf10_Data
{
    uint8_t  unk00[0x20];
    uint16_t unkLow : 11; // 0x20
    uint16_t bit11 : 1;
    uint16_t unkHigh : 4;
    bool IsBit11() const { return bit11 ? true : false; }
};

// Reasoned: bit 11 of the data at 0xf0 (false without data).
struct FUN_1403edf10_Owner
{
    bool FUN_1403edf10() const;

    uint8_t             unk00[0xf0];
    FUN_1403edf10_Data* data; // 0xf0
};

bool FUN_1403edf10_Owner::FUN_1403edf10() const
{
    if (data)
        return data->IsBit11();
    return false;
}
}   // namespace f4m_1403edf10
