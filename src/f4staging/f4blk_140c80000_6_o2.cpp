// src/f4staging/f4blk_140c80000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "BSHandleRefObject.h"
#include "Actor.h"
#include <new>
#include "NiPoint3.h"

// @f4 0x140c86750
namespace f4m_140c86750 {
struct SummonCreatureEffect;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct SummonCreatureEffect
{
    uint8_t pad0[0x58];
    void* m58; // +0x58
    uint8_t pad60[0x50];
    int mb0; // +0xb0
    uint8_t padb4[0x4];
    Object2* mb8; // +0xb8
    uint8_t padc0[0x2];
    unsigned char mc2; // +0xc2
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void* vf50(void*);
};

struct Object3
{
    uint8_t pad0[0x300];
    void* m300; // +0x300
};

struct Object4
{
    uint8_t pad0[0x28];
    int m28; // +0x28
};

struct Object5
{
    uint8_t pad0[0x300];
    void* m300; // +0x300
};

struct Object6
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object7
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int DAT_1438cce04;
extern void* DAT_1458cee98;
int FUN_1400229c0(void*, Object4*);
void* FUN_140023870(void*, void*);
void* FUN_140c4fa00(void*, void*);
Object4* FUN_140c6cc60(void*);
void* FUN_140e14eb0(void*, Object4*, void*);
void* FUN_140e77ba0(void*, void*, void*, void*);
void* FUN_140f0d920(void*, void*);

void FUN_140c86750(SummonCreatureEffect* apThis, void* apLoadGameBuffer)
{
    Object3* tmp;
    int tmp2;
    int tmp3;
    Object6* value18;
    void* result;
    Object4* result2;
    int value5;
    void* result3;
    void* result4;
    void* result5;
    void* value9;
    int result6;
    void* result7;
    void* value14;
    void* result8;
    Object7* sub;
    long result9;
    void* result10;
    result = FUN_140c4fa00(apThis, apLoadGameBuffer);
    Object4* value4;
    if (apThis->m58 != 0)
    {
        result2 = (Object4*)FUN_140c6cc60(apThis->m58);
        value4 = result2;
    }
    else
    {
        value4 = 0;
    }
    tmp2 = apThis->mb0;
    value5 = apThis->mb0;
    tmp = 0;
    result3 = FUN_140023870(&tmp2, &tmp);
    void* value17;
    if (apThis->mb8 != 0)
    {
        result4 = apThis->mb8->vf50(apLoadGameBuffer);
        result5 = FUN_140f0d920(DAT_1458cee98, apThis->mb8);
        if (value4 != 0)
        {
            apThis->mc2 = 0;
        }
        if (tmp == 0)
        {
            return;
        }
        if (tmp->m300 == 0)
        {
            value18 = (Object6*)tmp;
            goto L_ed;
        }
        Object5* value12;
        if (value4 != 0 && (value4->m28 & 0x3ff) == 0)
        {
            tmp3 = DAT_1438cce04;
            value12 = (Object5*)tmp;
        }
        else
        {
            value9 = tmp;
            result6 = FUN_1400229c0(&tmp3, value4);
            value12 = (Object5*)value9;
        }
        result7 = FUN_140e77ba0(value12->m300, &tmp3, value12, apThis);
        value17 = value12;
    }
    else
    {
        if (tmp == 0)
        {
            return;
        }
        value14 = tmp;
        result8 = FUN_140e14eb0(tmp, value4, apThis);
        value17 = value14;
    }
    value18 = (Object6*)value17;
    L_ed: ;
    sub = (Object7*)&value18->m20;
    result9 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
    if (((result9 - 1) & 0x3ff) == 0)
    {
        result10 = sub->vf1();
    }
}
}   // namespace f4m_140c86750

// @f4 0x140c86870
namespace f4m_140c86870 {
// Handles an animation event: summons when the event is the one held in a global string.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: CommonLibF4 BSFixedString.h (RTTI names it as a template argument); compared by its data pointer
class BSFixedString
{
public:
    bool operator==(const BSFixedString& other) const { return data == other.data; }

    const char* data;
};

extern BSFixedString DAT_145a6af38;   // the event that summons

// src: RTTI (SummonCreatureEffect)
class SummonCreatureEffect
{
public:
    virtual ~SummonCreatureEffect();
    void FUN_140c86870(const BSFixedString& event);
    void FUN_140c85af0();   // summons
};

void SummonCreatureEffect::FUN_140c86870(const BSFixedString& event)
{
    if (event == DAT_145a6af38)
        FUN_140c85af0();
}
}   // namespace f4m_140c86870

// @f4 0x140c86890
namespace f4m_140c86890 {
void* FUN_140c86890(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_140c86890

// @f4 0x140c868a0
namespace f4m_140c868a0 {
void FUN_140011500(void* object);

// Passes the object held in the slot to FUN_140011500 and reports success.
int FUN_140c868a0(void** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140c868a0

// @f4 0x140c868d0
namespace f4m_140c868d0 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140c868d0(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140c868d0

// @f4 0x140c868f0
namespace f4m_140c868f0 {
struct PlacementController;
struct WorldReference;

struct ControllerDispatch
{
    void* inheritedMethods[12];
    WorldReference* (*getReference)(PlacementController*);
};

struct PlacementController
{
    const ControllerDispatch* dispatch;
};

struct ReferenceEffect
{
    const void* dispatch;
    uint8_t effectState[0x28];
    PlacementController* controller;
    uint32_t handle;
    uint32_t allocationId;
    uint16_t flags;
};

struct AnimationGraphHolder
{
    const void* dispatch;
    void* graphManager;
    void* graphState;
};

ReferenceEffect* FUN_140c7ba50(ReferenceEffect* effect, PlacementController* controller);
AnimationGraphHolder* FUN_1408216e0(AnimationGraphHolder* holder);

extern const char DAT_142d32c28;
extern const char DAT_142d32e58;
extern const char DAT_142d32f38;

struct PlacementPoint
{
    float x;
    float y;
    float z;
};

struct SummonPlacementEffect
{
    ReferenceEffect effect;
    AnimationGraphHolder animation;
    const void* listenerDispatch;
    WorldReference* reference;
    PlacementPoint position;
    void* preview;
    void* placementNode;
    void* pendingRequest;
    bool isPlaced;

    __forceinline SummonPlacementEffect(const PlacementPoint& point, PlacementController* controller)
    {
        FUN_140c7ba50(&effect, controller);
        FUN_1408216e0(&animation);
        effect.dispatch = &DAT_142d32c28;
        animation.dispatch = &DAT_142d32e58;
        listenerDispatch = &DAT_142d32f38;
        position.x = point.x;
        position.y = point.y;
        position.z = point.z;
        preview = 0;
        placementNode = 0;
        pendingRequest = 0;
        isPlaced = false;
        reference = controller->dispatch->getReference(controller);
    }

    SummonPlacementEffect* FUN_140c868f0(const PlacementPoint& point, PlacementController* controller);
};

SummonPlacementEffect* SummonPlacementEffect::FUN_140c868f0(const PlacementPoint& point,
                                                          PlacementController* controller)
{
    this->SummonPlacementEffect::SummonPlacementEffect(point, controller);
    return this;
}
}   // namespace f4m_140c868f0

// @f4 0x140c869a0
namespace f4m_140c869a0 {
struct SummonPlacementEffect;
struct Object2;
struct Object3;
struct Object4;

struct SummonPlacementEffect
{
    void* m0; // +0x0
    uint8_t pad8[0x40];
    unsigned char m48; // +0x48
    uint8_t pad49[0x17];
    void* m60; // +0x60
    uint8_t pad68[0x18];
    Object3* m80; // +0x80
    uint8_t pad88[0x8];
    Object4* m90; // +0x90
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
    uint8_t padc[0x1c];
    void* m28; // +0x28
};

struct Object4
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};


extern unsigned char DAT_142c879f0[];
extern unsigned char DAT_142d32c28[];
extern unsigned char DAT_142d32e58[];
extern unsigned char DAT_142d32f38[];
extern void* DAT_145ac64f0;
extern void* DAT_145fff088;
void* FUN_14081ddc0(Object2*);
void* FUN_140821720(void*);
void FUN_140c7bb40(void*);
void* FUN_140d58ae0(void*, void*);
void* FUN_141ca35a0(void*, void*, int);

void FUN_140c869a0(SummonPlacementEffect* apThis)
{
    apThis->m0 = DAT_142d32c28;
    Object2* sub = (Object2*)&apThis->m48;
    sub->m0 = DAT_142d32e58;
    sub->m18 = DAT_142d32f38;
    FUN_14081ddc0(sub);
    if (apThis->m80 != 0)
    {
        if (apThis->m80->m28 != 0)
        {
            FUN_140d58ae0(DAT_145ac64f0, apThis->m80);
        }
        if (apThis->m80 != 0)
        {
            Object3* value4 = apThis->m80;
            apThis->m80 = 0;
            long count0 = _InterlockedDecrement((long*)&value4->m8);
            if (count0 == 0)
            {
                value4->vf1();
            }
        }
    }
    if (apThis->m90 != 0)
    {
        FUN_141ca35a0(DAT_145fff088, apThis->m90, 0);
    }
    if (apThis->m90 != 0)
    {
        Object4* value7 = apThis->m90;
        apThis->m90 = 0;
        if (_InterlockedDecrement((long*)&value7->m30) == 0)
        {
            value7->vf0(1);
        }
    }
    if (apThis->m90 != 0)
    {
        Object4* value9 = apThis->m90;
        if (_InterlockedDecrement((long*)&apThis->m90->m30) == 0)
        {
            value9->vf0(1);
        }
    }
    if (apThis->m80 != 0)
    {
        Object3* value11 = apThis->m80;
        if (_InterlockedDecrement((long*)&apThis->m80->m8) == 0)
        {
            value11->vf1();
        }
    }
    apThis->m60 = DAT_142c879f0;
    FUN_140821720(&apThis->m48);
    FUN_140c7bb40(apThis);
}
}   // namespace f4m_140c869a0

// @f4 0x140c86ad0
namespace f4m_140c86ad0 {
uint64_t FUN_1402e57f0(uint64_t, uint64_t);
uint64_t FUN_140c87140(uint64_t);
class DispatchInterface140c86ad0_15 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual float Invoke() = 0;
};
class DispatchInterface140c86ad0_24 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual uint64_t Invoke() = 0;
};

uint8_t FUN_140c86ad0(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    if (!(value1 == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1);
        const float callResult1 = reinterpret_cast<DispatchInterface140c86ad0_15*>(value1)->Invoke();
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
        *reinterpret_cast<float*>(arg1 + 0x20) = callResult1;
        const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value4);
        const uint64_t callResult2 = reinterpret_cast<DispatchInterface140c86ad0_24*>(value4)->Invoke();
        *reinterpret_cast<uint8_t*>(arg1 + 0x40) = static_cast<uint8_t>(static_cast<uint8_t>(callResult2) == 0);
        const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg1 + 0x68);
        if (!(value9 == 0)) {
            FUN_1402e57f0(arg1 + 0x90, value9);
            FUN_140c87140(arg1);
            return 1;
        }
        return 0;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x68);
    if (!(value2 == 0)) {
        const uint64_t callResult1 = FUN_1402e57f0(arg1 + 0x90, value2);
        const uint64_t callResult2 = FUN_140c87140(arg1);
        return 1;
    }
    return 0;
}
}   // namespace f4m_140c86ad0

// @f4 0x140c86b40
namespace f4m_140c86b40 {
// addr: 0x140c86b40
// src: Fallout 4 PC_PDB_2019 0x140c86b40 (SummonPlacementEffect::Update)

struct BSHandleRefObject_140c86b40 {
    virtual void V00();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct TESObjectREFR_140c86b40 {
    char pad00[0x20];
    BSHandleRefObject_140c86b40 handleRef;
};

struct BSAnimationUpdateData_140c86b40 {
    float fTime;
    char pad04[4];
    uint32_t uiData0;
    uint32_t uiData1;
    uint32_t uiData2;
    uint32_t uiData3;
    bool bFlag0;
    bool bFlag1;
    bool bFlag2;
    bool bFlag3;
    bool bFlag4;
    bool bFlag5;
};

struct SummonPlacementEffect_140c86b40 {
    void* vtbl;
    char pad08[8];
    float fLifetime;
    char pad14[0xc];
    float fAge;
    char pad24[0xc];
    void* pTargetCell;
    uint32_t hTarget;
    char pad3c[0xc];
    char animHolder[0x18];
};

// SummonPlacementEffect::CheckArtReady
bool FUN_140c87140(SummonPlacementEffect_140c86b40* self) throw();
// BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer
bool FUN_14000ab60(const uint32_t& handle, TESObjectREFR_140c86b40*& out) throw();
// IAnimationGraphManagerHolder::UpdateAnimationGraphManager
bool FUN_14081cf50(void* holder, const BSAnimationUpdateData_140c86b40& arUpdateData) throw();

// SummonPlacementEffect::Update
bool FUN_140c86b40(SummonPlacementEffect_140c86b40* self, float afTimeDelta) {
    bool result = true;
    if (FUN_140c87140(self)) {
        self->fAge += afTimeDelta;
        TESObjectREFR_140c86b40* sptarget = 0;
        FUN_14000ab60(self->hTarget, sptarget);
        BSAnimationUpdateData_140c86b40 updateData;
        updateData.fTime = afTimeDelta;
        updateData.uiData0 = 0;
        updateData.uiData1 = 0;
        updateData.uiData2 = 0;
        updateData.uiData3 = 0;
        updateData.bFlag0 = false;
        updateData.bFlag1 = false;
        updateData.bFlag2 = false;
        updateData.bFlag3 = true;
        updateData.bFlag4 = true;
        updateData.bFlag5 = true;
        FUN_14081cf50(self->animHolder, updateData);
        if (!self->pTargetCell || !(self->fLifetime + 2.0f >= self->fAge)) {
            result = false;
        }
        if (sptarget) {
            BSHandleRefObject_140c86b40* ref = &sptarget->handleRef;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
    }
    return result;
}
}   // namespace f4m_140c86b40

// @f4 0x140c86c20
namespace f4m_140c86c20 {
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: PC_PDB_2019
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// src: PC_PDB_2019
class NiControllerManager;
class BGSSaveGameBuffer;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    static void SaveControllerManager(NiControllerManager* apManager, BGSSaveGameBuffer* apSaveGameBuffer, float afTime);
};

class HandleManager;

// src: PC_PDB_2019 (NiPointer<T>; released explicitly here)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: symbol map (BSPointerHandleManagerInterface<T, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPointer);
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: reasoned name (a looked-up pointer that holds one handle reference)
template <class T>
struct HandlePointer
{
    T* m_pointer;
};

// src: reasoned name (resolves a handle to a counted pointer)
template <class T>
inline HandlePointer<T> LookupHandle(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle)
{
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > handle = arHandle;
    NiPointer<T> sppointer;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, sppointer);
    HandlePointer<T> result;
    result.m_pointer = sppointer.m_pObject;
    return result;
}

// src: PC_PDB_2019
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* apForm, uint32_t auiFlags);
    uint8_t GetVersion() const;
    uint32_t StartVariableSizedValue();
    void SaveVariableSizedValue(uint32_t auiSize, uint32_t auiPosition);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiFlags);

    template <class T>
    __forceinline void Write(const T& aValue, uint32_t auiCount = 1)
    {
        for (uint32_t i = 0; i < auiCount; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&aValue, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(aValue);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T aValue)
    {
        const uint32_t uiSize = m_size + sizeof(T);
        if (uiSize > m_capacity)
            ExpandBuffer(uiSize);
        *(T*)(m_buffer + m_size) = aValue;
        m_size = uiSize;
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

class NiAVObject;
class NiObjectNET;
class BGSArtObject;

// src: PC_PDB_2019
class NiControllerManager
{
public:
    static NiControllerManager* GetNiControllerManager(const NiObjectNET* apObject);
};

// src: PC_PDB_2019 (NiPointer<NiAVObject>)
struct NiAVObjectPointer
{
    NiAVObject* m_pObject;
};

// src: PC_PDB_2019
class NiPoint3
{
public:
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}
    NiPoint3& operator=(const NiPoint3& arPoint) { x = arPoint.x; y = arPoint.y; z = arPoint.z; return *this; }

    float x, y, z;
};

// src: PC_PDB_2019
class BGSSaveLoadGame
{
public:
    // src: reasoned name (flag bit 2 of the save/load manager)
    bool GetSaveAnimationGraphs() const { return (m_flags >> 2) & 1; }

    uint8_t pad000[0x360];
    uint32_t m_flags;       // 360
};

extern BGSSaveLoadGame* DAT_145a73360;  // the save/load manager

// src: PC_PDB_2019
class IAnimationStreamWrite
{
public:
    virtual ~IAnimationStreamWrite() {}
};

// src: PC_PDB_2019
class AnimationStreamSaveGame : public IAnimationStreamWrite
{
public:
    AnimationStreamSaveGame(BGSSaveGameBuffer* apSaveGameBuffer) : pSaveGameBuffer(apSaveGameBuffer) {}
    virtual ~AnimationStreamSaveGame();

    BGSSaveGameBuffer* pSaveGameBuffer;     // 08
};

// src: PC_PDB_2019
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();

    bool SaveAnimationGraphManager(IAnimationStreamWrite& arStream, bool abSaveAll) const;
};

// src: PC_PDB_2019
class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder
{
public:
    uint8_t pad08[0x18 - 0x08];
};

// src: PC_PDB_2019 (BSTEventSink<BSAnimationGraphEvent>)
class AnimationGraphEventSink
{
public:
    virtual ~AnimationGraphEventSink();
};

// src: PC_PDB_2019 (vtable slots from the code)
class BSTempEffect
{
public:
    virtual ~BSTempEffect();
    virtual void vt01();
    virtual void vt02();
    virtual void vt03();
    virtual void vt04();
    virtual void vt05();
    virtual void vt06();
    virtual void vt07();
    virtual void vt08();
    virtual void vt09();
    virtual void vt10();
    virtual void vt11();
    virtual void vt12();
    virtual void vt13();
    virtual void vt14();
    virtual void vt15();
    virtual void vt16();
    virtual void vt17();
    virtual void vt18();
    virtual void vt19();
    virtual void vt20();
    virtual void vt21();
    virtual void vt22();
    virtual void vt23();
    virtual void vt24();
    virtual void vt25();
    virtual void vt26();
    virtual void vt27();
    virtual void vt28();
    virtual void vt29();
    virtual void vt30();
    virtual void vt31();
    virtual void vt32();
    virtual void vt33();
    virtual void vt34();
    virtual void vt35();
    virtual void vt36();
    virtual void vt37();
    virtual void vt38();
    virtual void vt39();
    virtual void vt40();
    virtual void vt41();
    virtual void vt42();
    virtual void vt43();
    virtual void vt44();
    virtual void vt45();
    virtual void vt46();
    virtual void vt47();
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);    // slot 48

    uint8_t pad08[0x30 - 0x08];
};

// src: PC_PDB_2019
class ReferenceEffect : public BSTempEffect
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);

    uint8_t pad30[0x48 - 0x30];
};

// src: PC_PDB_2019
class SummonPlacementEffect : public ReferenceEffect, public SimpleAnimationGraphManagerHolder, public AnimationGraphEventSink
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);

    BGSArtObject* pArtObject;                   // 68
    NiPoint3 FixedLocation;                     // 70
    NiAVObjectPointer spArtObject3D;            // 80
    void* LoadedDataSubBuffer;                  // 88 BGSLoadGameSubBuffer
    void* spCloneTask;                          // 90 NiPointer<BGSArtObjectCloneTask>
    bool bAnimationComplete;                    // 98
};

// src: PC_PDB_2019 0x140c86c20
void SummonPlacementEffect::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    ReferenceEffect::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveFormID((const TESForm*)pArtObject, 0);
    apSaveGameBuffer->Write(bAnimationComplete);
    apSaveGameBuffer->Write(FixedLocation);
    {
        __declspec(align(8)) char saveStreamStorage[sizeof(AnimationStreamSaveGame)];
        AnimationStreamSaveGame* saveStream = new (saveStreamStorage) AnimationStreamSaveGame(apSaveGameBuffer);
        const uint8_t ucversion = apSaveGameBuffer->GetVersion();
        apSaveGameBuffer->Write(ucversion);
        const uint32_t uistart = apSaveGameBuffer->StartVariableSizedValue();
        const uint32_t uiposition = apSaveGameBuffer->m_size;
        SaveAnimationGraphManager(*saveStream, DAT_145a73360->GetSaveAnimationGraphs());
        apSaveGameBuffer->SaveVariableSizedValue(apSaveGameBuffer->m_size - uiposition, uistart);
        saveStream->AnimationStreamSaveGame::~AnimationStreamSaveGame();
    }
}
}   // namespace f4m_140c86c20

// @f4 0x140c86d80
namespace f4m_140c86d80 {
class BGSLoadGameBuffer {
public:
    virtual ~BGSLoadGameBuffer() throw();
    bool LoadFormID(uint32_t& formID) throw();
    void LoadDataEndian(void* data, uint32_t size, uint32_t endianSize) throw();

    uint8_t Buffer[24];
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

class BGSLoadGameSubBuffer {
public:
    void LoadGame(BGSLoadGameBuffer* buf) throw();
    void* pData;
};

class TESForm {
public:
    virtual ~TESForm() throw();
    static TESForm* GetFormByNumericID(uint32_t formID) throw();
};

class BGSArtObject : public TESForm {
public:
    virtual ~BGSArtObject() throw();
};

template <class T>
class NiPointer {
public:
    T* ptr;
};

class NiNode {};
class NiAVObject {};
class BGSArtObjectCloneTask {};

class TESModel {
public:
    virtual void v0() throw() {}
    virtual void v1() throw() {}
    virtual void v2() throw() {}
    virtual void v3() throw() {}
    virtual void v4() throw() {}
    virtual void v5() throw() {}
    virtual void v6() throw() {}
    virtual const char* GetModel() const throw();
};

class BaseObject {
public:
    uint8_t pad00[0x88];
    TESModel model;
};

class TargetRef {
public:
    virtual void v0() throw() {}
    virtual void v1() throw() {}
    virtual void v2() throw() {}
    virtual void v3() throw() {}
    virtual void v4() throw() {}
    virtual void v5() throw() {}
    virtual void v6() throw() {}
    virtual void v7() throw() {}
    virtual void v8() throw() {}
    virtual void v9() throw() {}
    virtual void v10() throw() {}
    virtual void v11() throw() {}
    virtual BaseObject* GetBaseObject() throw();
};

namespace BSResource {
enum ErrorCode {
    kNone = 0
};
struct EntryBase {};
struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* entry) throw();
};
template <class T, class CArgs>
class Entry : public EntryBase {};

template <class Traits, class DB>
struct EntryDBTraits {
    struct CArgs {};
};

template <class Traits>
class EntryDB;

template <class EntryT, class DB>
class RHandleType;

template <class EntryT>
class EntryQueue {
public:
    void Push(EntryT* entry) throw();
    uint8_t pad00[24];
};
}

namespace BSModelDB {
struct DBTraits {
    struct ArgsType {
        uint64_t unk00;
        uint8_t bit0 : 1;
        uint8_t bit1 : 1;
        uint8_t bit2 : 1;
        uint8_t bit3 : 1;
        uint8_t bit4 : 1;
        uint8_t bit5 : 1;
    };
};

typedef BSResource::EntryDB<DBTraits> DBType;
typedef BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<DBTraits, DBType>::CArgs> EntryType;
typedef BSResource::RHandleType<EntryType, DBType> HandleType;

BSResource::ErrorCode Request(const char* name, HandleType& handle, const DBTraits::ArgsType& args, uint32_t priority) throw();
}

namespace BSResource {
template <class Traits>
class EntryDB {
public:
    void ReleaseEntry(BSModelDB::EntryType* entry) throw() {
        if (EntryDBBaseUtil::ReleaseEntryAction(entry)) {
            uint64_t s = static_cast<uint32_t>(queueIndex + 0x1ffu);
            queues[static_cast<size_t>(s) & 0x1ffu].Push(entry);
        }
    }

    uint8_t pad00[0x88700];
    EntryQueue<BSModelDB::EntryType> queues[512];
    volatile uint32_t queueIndex;
};
}

extern "C" BSModelDB::DBType* DAT_1458cd0a0;

namespace BSResource {
template <class EntryT, class DB>
class RHandleType {
public:
    RHandleType() : entry(0) {}
    ~RHandleType() throw() {
        if (entry != 0) {
            DAT_1458cd0a0->ReleaseEntry(entry);
        }
    }
    EntryT* entry;
};
}

class ReferenceEffect {
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer) throw();
    uint8_t pad08[0x28];
    TargetRef* target;
    uint8_t pad38[0x10];
};

class SimpleAnimationGraphManagerHolder {
public:
    uint8_t pad00[0x18];
};

class BSAnimationGraphEvent;
template <class T>
class BSTEventSink {
public:
    uint8_t pad00[8];
};

class SummonPlacementEffect : public ReferenceEffect, public SimpleAnimationGraphManagerHolder, public BSTEventSink<BSAnimationGraphEvent> {
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer) throw();

    BGSArtObject* pArtObject;
    NiPoint3 FixedLocation;
    NiPointer<NiAVObject> spArtObject3D;
    BGSLoadGameSubBuffer LoadedDataSubBuffer;
    NiPointer<BGSArtObjectCloneTask> spCloneTask;
    bool bAnimationComplete;
};

// src: PC_PDB_2019 0x140c86d80
void SummonPlacementEffect::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer) throw() {
    ReferenceEffect::LoadGame(apLoadGameBuffer);
    uint32_t formID = 0;
    apLoadGameBuffer->LoadFormID(formID);
    pArtObject = dynamic_cast<BGSArtObject*>(TESForm::GetFormByNumericID(formID));
    apLoadGameBuffer->LoadDataEndian(&bAnimationComplete, 1, 1);
    apLoadGameBuffer->LoadDataEndian(&FixedLocation, 12, 4);
    LoadedDataSubBuffer.LoadGame(apLoadGameBuffer);

    if (target != 0) {
        BaseObject* base = target->GetBaseObject();
        if (base != 0) {
            if (base->model.GetModel() != 0) {
                BSModelDB::HandleType handle;
                BSModelDB::DBTraits::ArgsType args;
                args.unk00 = 0;
                args.bit0 = 1;
                args.bit1 = 0;
                args.bit2 = 1;
                args.bit3 = 1;
                args.bit4 = 0;
                args.bit5 = 1;
                BSModelDB::Request(base->model.GetModel(), handle, args, 1);
            }
        }
    }
}
}   // namespace f4m_140c86d80

// @f4 0x140c86ee0
namespace f4m_140c86ee0 {
struct SummonPlacementEffect;
struct Object2;
struct Object3;

struct SummonPlacementEffect
{
    uint8_t pad0[0x48];
    unsigned char m48;
    uint8_t pad49[0x27];
    int m70;
    int m74;
    int m78;
    uint8_t pad7c[0x4];
    Object3* m80;
    unsigned char m88;
    uint8_t pad89[0x7];
    void* m90;
};

struct Object2
{
    void* m0;
};

struct Object3
{
    uint8_t pad0[0x60];
    int m60;
    int m64;
    int m68;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

struct LocalBuffer
{
    unsigned char data[0x50];
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c56c68[];
extern unsigned char DAT_142c897f8[];
extern unsigned char DAT_1438cc980[];
extern float DAT_142c4b1f0;

void FUN_140c7c490(void*, void*, void*, void*);
void* FUN_140d06340(void*);
void* FUN_140d069a0(void*);
void* FUN_140d069d0(void*);
void* FUN_140d077f0(Object2*, void*, int);
unsigned char FUN_14081d120(void*, void*);
void* FUN_1403f2f60(void*, void*, float);
void* FUN_140f8f910(void*);
void* FUN_141c0f840(void*);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_140c86ee0(SummonPlacementEffect* apThis, void* apLoadGameBuffer, void* apArg1, void* apArg2)
{
    LocalBuffer lfb;
    StackObj20 loadStream;

    FUN_140c7c490(apThis, apLoadGameBuffer, apArg1, apArg2);
    if (((Object2*)((uint8_t*)apThis + 0x88))->m0 != 0)
    {
        Object2* sub = (Object2*)((uint8_t*)apThis + 0x88);
        FUN_140d069a0(&lfb);
        FUN_140d06340((uint8_t*)&lfb + 0x28);
        ((void**)&lfb)[0] = DAT_142c56c68;
        FUN_140d077f0(sub, &lfb, 0);

        loadStream.m0 = DAT_142c897f8;
        loadStream.m8 = &lfb;
        if (!FUN_14081d120((uint8_t*)apThis + 0x48, &loadStream))
        {
            Object3* artObject3D = apThis->m80;
            if (artObject3D != 0)
            {
                artObject3D->m60 = apThis->m70;
                artObject3D->m64 = apThis->m74;
                artObject3D->m68 = apThis->m78;
                void* controllerManager = FUN_141c0f840(apThis->m80);
                if (controllerManager != 0)
                {
                    FUN_1403f2f60(controllerManager, &lfb, DAT_142c4b1f0);
                }
            }
        }
        FUN_140f8f910(&loadStream);
        FUN_140d069d0(&lfb);
    }

    Object2* sub = (Object2*)((uint8_t*)apThis + 0x88);
    void* buffer = sub->m0;
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, buffer, 0);
    sub->m0 = 0;
}
}   // namespace f4m_140c86ee0
