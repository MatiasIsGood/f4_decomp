// src/f4staging/f4blk_141ce0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "MemoryManager.h"
#include <string.h>

// @f4 0x141ce5000
namespace f4m_141ce5000 {
extern "C" {
bool __fastcall FUN_141b112d0(void* alloc, uint32_t newCap, uint32_t elemSize);
bool __fastcall FUN_141b11360(void* alloc, uint32_t newCap, uint32_t oldSize, uint32_t a4, uint32_t a5, uint32_t elemSize);
}

struct Elem_141ce5000 {
    uint64_t a;
    uint64_t b;
    Elem_141ce5000() : a(0), b(0) {}
};

struct Arr_141ce5000 {
    void* pHeap;
    Elem_141ce5000* pData;
    uint32_t uiCapacity;
    uint32_t pad14;
    uint32_t uiSize;

    __forceinline void ConstructRange(uint32_t start, uint32_t count) {
        Elem_141ce5000* p = pData + start;
        for (uint32_t i = 0; i < count; ++i) {
            new (p) Elem_141ce5000();
            ++p;
        }
    }

    bool SetSize(uint32_t auiNewSize);
};

// Resizes the BSTArray to auiNewSize elements, growing storage and default-initializing new entries.
// src: PC_PDB_2019 0x141ce5000
bool Arr_141ce5000::SetSize(uint32_t auiNewSize) {
    bool bResult = true;
    if (auiNewSize == 0) {
        if (pData) {
            uiSize = 0;
        }
    } else if (auiNewSize == uiSize) {
        bResult = true;
    } else {
        if (auiNewSize > uiCapacity) {
            if (uiCapacity == 0) {
                bResult = FUN_141b112d0(this, auiNewSize, sizeof(Elem_141ce5000));
            } else {
                bResult = FUN_141b11360(this, auiNewSize, uiSize, 0, 0, sizeof(Elem_141ce5000));
            }
            if (bResult) {
                ConstructRange(uiSize, auiNewSize - uiSize);
            }
        } else if (auiNewSize >= uiSize) {
            ConstructRange(uiSize, auiNewSize - uiSize);
        }
    }
    if (bResult) {
        uiSize = auiNewSize;
    }
    return bResult;
}
}   // namespace f4m_141ce5000

// @f4 0x141ce51e0
namespace f4m_141ce51e0 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x88];
	unsigned short u88;
};

struct Arg1
{
	char pad00[0x88];
	unsigned short u88;
};

void FUN_141c5d050();

void FUN_141ce51e0(Object* apThis, Arg1* apArg1)
{
	FUN_141c5d050();
	unsigned short v0 = apThis->u88;
	apArg1->u88 = (unsigned short)v0;
}
}   // namespace f4m_141ce51e0

// @f4 0x141ce5220
namespace f4m_141ce5220 {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class PairBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct PairStream {
    uint8_t unk000[0x398];
    PairBinaryStream* input;   // 398
    PairBinaryStream* output;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(PairStream& stream, T& value)
{
    PairBinaryStream* input = stream.input;
    input->bytesDone += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(PairStream& stream, const T& value)
{
    PairBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

void* FUN_141bba130(PairStream& stream);  // NiStream::ReadLinkID

// src: RTTI (.?AVBSPSysMultiTargetEmitterCtlr@@, a NiPSysEmitterCtlr); fields from this function
struct MultiTargetEmitterCtlrLoadView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* masterLink;       // 80 (a link ID until links are resolved)
    uint16_t maxEmitters;   // 88
};

void FUN_141c5d0f0(MultiTargetEmitterCtlrLoadView* controller, PairStream& stream);  // NiPSysEmitterCtlr::LoadBinary

// src: modding community (NiObject::LoadBinary, slot 27, overridden by BSPSysMultiTargetEmitterCtlr) and RTTI. Loads
// the base controller, the emitter count (at least 1) and the link to its master particle system.
void LoadBinary(MultiTargetEmitterCtlrLoadView* controller, PairStream& stream)
{
    FUN_141c5d0f0(controller, stream);
    PairLoadBinary(stream, controller->maxEmitters);
    if (controller->maxEmitters < 1) {
        controller->maxEmitters = 1;
    }
    controller->masterLink = FUN_141bba130(stream);
}
}   // namespace f4m_141ce5220

// @f4 0x141ce52a0
namespace f4m_141ce52a0 {
void FUN_141c5d120();

void FUN_141ce52a0(void)
{
    FUN_141c5d120();
    return;
}
}   // namespace f4m_141ce52a0

// @f4 0x141ce52b0
namespace f4m_141ce52b0 {
unsigned char FUN_141c5d300();

bool FUN_141ce52b0()
{
    unsigned char result = FUN_141c5d300();
    return result != 0;
}
}   // namespace f4m_141ce52b0

// @f4 0x141ce52d0
namespace f4m_141ce52d0 {
// FUN_141ce52d0: BSPSysMultiTargetEmitterCtlr virtual slot 30 (src: RTTI/owner).
// Types are minimal stand-ins with fields at their observed offsets.

void FUN_141c5d350(void* a1, void* a2);

struct TgtCtlrArg {
    char pad0[0x80];
    void* field_80;
    char field_88[8];
};

struct EmitterNode {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual __int64 v6(void* p, int n) = 0;
    __int64 field_8;
};

struct MultiTargetCtlr {
    virtual void w0() = 0;
    virtual void w1() = 0;
    virtual void w2() = 0;
    virtual void w3() = 0;
    virtual void w4() = 0;
    virtual void w5() = 0;
    virtual void w6() = 0;
    virtual void w7() = 0;
    virtual void w8() = 0;
    virtual void w9() = 0;
    virtual void w10() = 0;
    virtual void w11(void* a) = 0;
    char pad[0x398];
    EmitterNode* field_3a0;
};

void FUN_141ce52d0(TgtCtlrArg* a1, MultiTargetCtlr* a2)
{
    FUN_141c5d350(a1, a2);
    EmitterNode* node = a2->field_3a0;
    __int64 r = node->v6(&a1->field_88, 2);
    node->field_8 += r;
    a2->w11(a1->field_80);
}
}   // namespace f4m_141ce52d0

// @f4 0x141ce5340
namespace f4m_141ce5340 {
// FUN_141ce5340: BSPSysMultiTargetEmitterCtlr, virtual function slot 31 (equality test). Equal
// when the base controller parts are equal and the target list and target count match.

class NiPSysEmitterCtlr
{
public:
    virtual void Unk_00();

    bool FUN_141c5d390(NiPSysEmitterCtlr* a_other);

    unsigned char pad08[0x78];
};

class BSPSysMultiTargetEmitterCtlr : public NiPSysEmitterCtlr
{
public:
    bool FUN_141ce5340(BSPSysMultiTargetEmitterCtlr* a_other);

    void* targets;
    unsigned short targetCount;
};

bool BSPSysMultiTargetEmitterCtlr::FUN_141ce5340(BSPSysMultiTargetEmitterCtlr* a_other)
{
    if (FUN_141c5d390(a_other) && targets == a_other->targets && targetCount == a_other->targetCount) {
        return true;
    }
    return false;
}
}   // namespace f4m_141ce5340

// @f4 0x141ce5460
namespace f4m_141ce5460 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x78];
	unsigned __int64 u80;
	unsigned short u88;
};

extern void* DAT_142e32e58[];
void FUN_141c5d4c0();

Object* FUN_141ce5460(Object* apThis, void*, unsigned __int64 auiArg2, unsigned short auiArg3)
{
	FUN_141c5d4c0();
	apThis->u80 = auiArg2;
	apThis->pVtable = DAT_142e32e58;
	apThis->u88 = (unsigned short)((unsigned short)auiArg3);
	return apThis;
}
}   // namespace f4m_141ce5460

// @f4 0x141ce54b0
namespace f4m_141ce54b0 {
struct ControllerDispatch;
struct ParticleTarget
{
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long references;
};

struct EmitterTargetController
{
    const ControllerDispatch* dispatch;
    uint32_t referenceCount;
    uint32_t flags;
    float frequency;
    float phase;
    float startTime;
    float stopTime;
    uint64_t timing[3];
    void* controllerTarget;
    void* nextController;
    void* interpolator;
    const char* modifierName;
    void* parentSystem;
    ParticleTarget* emitterTarget;
    float emissionRate;
    float lastUpdate;
    void* targetList;
    void* activeTarget;
    void* currentEmitter;
};

extern const ControllerDispatch DAT_142e32e58;
void FUN_141c64950(EmitterTargetController* controller);

void FUN_141ce54b0(EmitterTargetController* controller)
{
    controller->dispatch = &DAT_142e32e58;
    controller->currentEmitter = 0;
    ParticleTarget* target = controller->emitterTarget;
    if (target && !_InterlockedDecrement(&target->references))
    {
        target->DeleteThis();
    }
    return FUN_141c64950(controller);
}
}   // namespace f4m_141ce54b0

// @f4 0x141ce5500
namespace f4m_141ce5500 {
class NiObject;
class NiCloningProcess;
class NiNode;
class BSGeometry;

namespace BSCRC32 {
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// The engine's hash map (BSTScatterTable): buckets of { key, value, next }, chains end at a sentinel.
// src: PC_PDB_2019 (class name).  Reasoned layout of the members used here.
template <class K, class V>
class BSTHashMap {
public:
    struct Entry {
        K key;
        V value;
        Entry* pNext;
    };

    bool GetAt(K akKey, V& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey), 0);
        Entry* pFound = nullptr;
        if (pEntries) {
            Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            const bool bHasChain = pEntry && pEntry->pNext;
            if (bHasChain) {
                do {
                    if (pEntry->key == akKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        const bool bFound = pFound != nullptr;
        if (bFound) {
            arValue = pFound->value;
        }
        return bFound;
    }

    uint64_t uiUnk00;
    unsigned int uiSize;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pSentinel;
    void* pAllocator;
    Entry* pEntries;
};

// src: PC_PDB_2019 (class and member names)
class NiCloningProcess {
public:
    BSTHashMap<NiObject*, NiObject*> m_kCloneMap;
};

// src: PC_PDB_2019 (class name).  Only the slots this function calls are named (RTTI casts).
class NiObject {
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual void VirtualFunction02();
    virtual void VirtualFunction03();
    virtual NiNode* IsNode();               // slot 4
    virtual void VirtualFunction05();
    virtual void VirtualFunction06();
    virtual void VirtualFunction07();
    virtual BSGeometry* IsGeometry();       // slot 8
    virtual void VirtualFunction09();
    virtual void VirtualFunction10();
    virtual void VirtualFunction11();
    virtual void VirtualFunction12();
    virtual void VirtualFunction13();
    virtual void VirtualFunction14();
    virtual void VirtualFunction15();
    virtual void VirtualFunction16();
    virtual void VirtualFunction17();
    virtual void VirtualFunction18();
    virtual void VirtualFunction19();
    virtual void VirtualFunction20();
    virtual void VirtualFunction21();
    virtual void VirtualFunction22();
    virtual void VirtualFunction23();
    virtual void VirtualFunction24();
    virtual void VirtualFunction25();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);   // slot 26
    virtual void VirtualFunction27();
    virtual void VirtualFunction28();
    virtual void VirtualFunction29();
    virtual void VirtualFunction30();
    virtual void VirtualFunction31();
    virtual void ProcessClone(NiCloningProcess& kCloning);   // slot 32
    virtual void VirtualFunction33();
    virtual void VirtualFunction34();
    virtual void VirtualFunction35();
    virtual void VirtualFunction36();
    virtual void VirtualFunction37();
    virtual void VirtualFunction38();
    virtual void VirtualFunction39();
    virtual void VirtualFunction40();
    virtual void VirtualFunction41();
    virtual void PostLinkObject(NiObject* apObject);   // slot 42 (reasoned name)

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0) {
            DeleteThis();
        }
    }

    volatile long m_uiRefCount;
};

// src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = nullptr) : m_pObject(pObject)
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
    NiPointer& operator=(const NiPointer& kPtr)
    {
        if (m_pObject != kPtr.m_pObject) {
            if (kPtr.m_pObject) {
                kPtr.m_pObject->IncRefCount();
            }
            T* pOld = m_pObject;
            m_pObject = kPtr.m_pObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

class BSMasterParticleSystem;

// src: PC_PDB_2019 (class name)
class NiPSysEmitterCtlr : public NiObject {
public:
    void ProcessClone(NiCloningProcess& kCloning);
};

// src: PC_PDB_2019 (class and member names)
class BSPSysMultiTargetEmitterCtlr : public NiPSysEmitterCtlr {
public:
    void ProcessClone(NiCloningProcess& kCloning);

    uint8_t unk10[0x80 - 0x10];
    BSMasterParticleSystem* pMasterParticleSystem;
    unsigned short usMaxFullEmitters;
};

// src: PC_PDB_2019 0x141ce5500
void BSPSysMultiTargetEmitterCtlr::ProcessClone(NiCloningProcess& kCloning)
{
    NiPSysEmitterCtlr::ProcessClone(kCloning);

    NiObject* pkClone = nullptr;
    kCloning.m_kCloneMap.GetAt(this, pkClone);
    BSPSysMultiTargetEmitterCtlr* pkDest = static_cast<BSPSysMultiTargetEmitterCtlr*>(pkClone);

    // The clone keeps the master system's clone; when the master was not cloned, pkClone still holds the controller.
    kCloning.m_kCloneMap.GetAt(reinterpret_cast<NiObject*>(pMasterParticleSystem), pkClone);
    pkDest->pMasterParticleSystem = reinterpret_cast<BSMasterParticleSystem*>(pkClone);
}
}   // namespace f4m_141ce5500

// @f4 0x141ce5800
namespace f4m_141ce5800 {
struct Object
{
	void** pVtable;
	char pad08[0x78];
	unsigned __int64 u80;
	unsigned short u88;
};
extern void* DAT_142e32e58[];
void FUN_141c5e270(Object* apThis);

Object* FUN_141ce5800(Object* apThis)
{
	FUN_141c5e270(apThis);
	apThis->pVtable = DAT_142e32e58;
	apThis->u80 = 0;
	apThis->u88 = 0;
	return apThis;
}
}   // namespace f4m_141ce5800

// @f4 0x141ce5af0
namespace f4m_141ce5af0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141ce53a0();

void FUN_141ce5af0(void)
{
    FUN_141ce53a0();
    return;
}
}   // namespace f4m_141ce5af0

// @f4 0x141ce5b00
namespace f4m_141ce5b00 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	void** pVtable;
	char pad08[0x58];
	NiRefObject* p60;
	char pad68[0x18];
	unsigned __int64 u80;
};
extern void* DAT_142e32e58[];
void FUN_141c64950(Object* apThis);

Object* FUN_141ce5b00(Object* apThis, unsigned int auiFlags)
{
	apThis->u80 = 0;
	apThis->pVtable = DAT_142e32e58;
	if (NiRefObject* p60 = apThis->p60)
	{
		if (_InterlockedDecrement(&p60->m_uiRefCount) == 0)
			p60->DeleteThis();
	}
	FUN_141c64950(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_141ce5b00

// @f4 0x141ce5ba0
namespace f4m_141ce5ba0 {
struct NiRTTI;
extern const NiRTTI DAT_14609a138;

class BSPSysMultiTargetEmitterCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSPSysMultiTargetEmitterCtlr::GetRTTI() const
{
    return &DAT_14609a138;
}
}   // namespace f4m_141ce5ba0

// @f4 0x141ce5bb0
namespace f4m_141ce5bb0 {
// movss xmm0, dword ptr [rcx + 0x6c]. // src: reasoned name

float FUN_141ce5bb0(void* self, void* a2)
{
    return *(float*)((char*)self + 0x6c);
}
}   // namespace f4m_141ce5bb0

// @f4 0x141ce5bc0
namespace f4m_141ce5bc0 {
// movss dword ptr [rcx + 0x6c], xmm1. // src: reasoned name

void FUN_141ce5bc0(void* self, float a1)
{
    *(float*)((char*)self + 0x6c) = a1;
}
}   // namespace f4m_141ce5bc0

// @f4 0x141ce5bd0
namespace f4m_141ce5bd0 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x40];
	unsigned __int64 u48;
	unsigned __int64 u50;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern char DAT_1461e0900[];
extern void* DAT_142e33078[];
void FUN_141d0e940(void*, unsigned __int64);
void FUN_141b0f450(void*, void*);
void FUN_141ba4af0(Object*);

void FUN_141ce5bd0(Object* apThis)
{
	unsigned __int64 v0 = apThis->u50;
	apThis->pVtable = DAT_142e33078;
	FUN_141d0e940(DAT_1461e0900, v0);
	unsigned __int64 v1 = apThis->u48;
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v1, false);
	FUN_141ba4af0(apThis);
}
}   // namespace f4m_141ce5bd0

// @f4 0x141ce5c50
namespace f4m_141ce5c50 {
void* FUN_141ce5c50(void* value)
{
    return value;
}
}   // namespace f4m_141ce5c50

// @f4 0x141ce5c90
namespace f4m_141ce5c90 {
extern "C" void FUN_141d0e5d0(void* self, void* rdx, void* r8, uint32_t r9d, uint32_t stackArg);
extern "C" void* DAT_1461e0900;

struct FUN_141ce5c90_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* unk48;
    void* unk50;
    uint8_t unk58;
};

extern "C" void FUN_141ce5c90(FUN_141ce5c90_Struct* self)
{
    if (self->unk58 != 0) {
        void* r8 = self->unk48;
        void* rdx = self->unk50;
        FUN_141d0e5d0(&DAT_1461e0900, rdx, r8, 4, 0x200);
        self->unk58 = 0;
    }
}
}   // namespace f4m_141ce5c90

// @f4 0x141ce5ce0
namespace f4m_141ce5ce0 {
typedef int (*Callback)(__int64, __int64);
extern unsigned char DAT_142e336ac[];
__int64 FUN_141b6f0e0(__int64, __int64);
void FUN_141c95d10(__int64, __int64, int);
void FUN_141c95d50(__int64);

int FUN_141ce5ce0(__int64 obj, __int64 obj2)
{
    struct Locals {
        __int64 first;
        __int64 second;
        __int64 third;
        __int64 fourth;
        __int64 fifth;
        __int64 sixth;
        __int64 seventh;
        __int64 eighth;
        __int64 ninth;
        __int64 tenth;
        __int64 eleventh;
        __int64 twelfth;
        __int64 item13;
        __int64 item14;
        __int64 item15;
        __int64 item16;
        __int64 item17;
        __int64 item18;
        __int64 item19;
        __int64 item20;
        __int64 item21;
        __int64 item22;
        __int64 item23;
        __int64 item24;
        __int64 item25;
        __int64 item26;
        __int64 item27;
        __int64 item28;
        __int64 item29;
        __int64 item30;
        __int64 item31;
        __int64 item32;
        __int64 item33;
        __int64 item34;
        __int64 item35;
        __int64 item36;
    } locals;
    unsigned int value;
    unsigned int value2;
    __int64 value3;
    unsigned int result;
    if (obj2 != 0) {
        if (*(unsigned char*)obj2 != 0) {
            value = 0;
            goto done;
        }
    }
    value = 1;
    done:
    FUN_141c95d10((__int64)&locals.third, (unsigned char)value == 0 ? obj2 : (__int64)DAT_142e336ac, value);
    value2 = ((Callback)*(__int64*)((char*)*(__int64*)obj + 0x150))(obj, FUN_141b6f0e0((__int64)&locals, (__int64)locals.item36));
    value3 = (__int64)&locals.third;
    result = value2;
    FUN_141c95d50(value3);
    return result;
}
}   // namespace f4m_141ce5ce0

// @f4 0x141ce5d70
namespace f4m_141ce5d70 {
struct BuiltPath {
    char text[0x108];
    void* interned;
};

struct ParsedPath {
    char storage[0x10];
};

extern "C" {
    void FUN_141c95d10(BuiltPath* out, const char* name);
    void FUN_141c95d50(BuiltPath* obj);
    void* FUN_141b6f0e0(ParsedPath* out, const void* path);
}

struct HostVTable {
    char unused[0x148];
    uint32_t (*load)(void* self, const ParsedPath* path, void* arg);
};

struct Host {
    HostVTable* vtable;
};

uint32_t FUN_141ce5d70(Host* self, const char* name, void* arg)
{
    BuiltPath path;
    ParsedPath parsed;

    uint32_t useDefault = (name == nullptr) || (name[0] == '\0');
    const char* chosen = (useDefault & 0xffu) == 0 ? name : "nonname";

    FUN_141c95d10(&path, chosen);

    HostVTable* vt = self->vtable;
    void* parsedPtr = FUN_141b6f0e0(&parsed, path.interned);
    uint32_t result = vt->load(self, static_cast<const ParsedPath*>(parsedPtr), arg);

    FUN_141c95d50(&path);
    return result;
}
}   // namespace f4m_141ce5d70

// @f4 0x141ce5e10
namespace f4m_141ce5e10 {
namespace BSResource {
    struct ID {
        unsigned file;
        unsigned extension;
        unsigned directory;
        unsigned entry;
        ID(const char*);
    };
}

extern const char DAT_142e336b8[];  // "nonname"

struct PathBuffer_141ce5e10
{
    char pad00[0x108];
    const char* path;                   // 0x108
};

void FUN_141c95d10(PathBuffer_141ce5e10* self, const char* name);
void FUN_141c95d50(PathBuffer_141ce5e10* self);

class Loader_141ce5e10
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual int Load(const BSResource::ID& id);

    int FUN_141ce5e10(const char* name);
};

int Loader_141ce5e10::FUN_141ce5e10(const char* name)
{
    int empty = !name || !name[0];
    const char* s = DAT_142e336b8;
    if (!(uint8_t)empty) s = name;
    PathBuffer_141ce5e10 buffer;
    FUN_141c95d10(&buffer, s);
    int result = Load(BSResource::ID(buffer.path));
    FUN_141c95d50(&buffer);
    return result;
}
}   // namespace f4m_141ce5e10

// @f4 0x141ce5ea0
namespace f4m_141ce5ea0 {
struct Object;
struct Object2;

struct Object
{
    void* m0;
    uint8_t pad8[0x8];
    unsigned char m10;
    uint8_t pad11[0x7];
    int m18;
    uint8_t pad1c[0x14];
    void* m30;
    void* m38;
    unsigned short m40;
    unsigned char m42;
    uint8_t pad43[0x5];
    void* m48;
    void* m50;
    unsigned char m58;
};

struct Object2
{
    int m0;
    int m4;
    int m8;
    int mc;
};

extern int DAT_1438cce00;
extern unsigned char DAT_142e152c8[];
extern unsigned char DAT_142e33078[];
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1461e0900[];
void FUN_1400431d0(char* a, uint64_t b, const char* c, ...);
void* FUN_141b0efd0(void*, int, int, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41ca0(void*);
void* FUN_141b41d40(void*, void*);
void FUN_141b41e60(void*);
void FUN_141b41ed0(void*, void*);
void FUN_141b94ee0(void*);
void FUN_141ba5720(void*);
void* FUN_141d0e040(void*, int, int, int, unsigned char, void*, unsigned char, unsigned char);

Object* FUN_141ce5ea0(Object* apArg1, Object2* apArg2)
{
    unsigned char tmp[272];
    __int64 tmp2;
    FUN_141b94ee0(apArg1);
    apArg1->m0 = DAT_142e152c8;
    FUN_141b41ca0(&apArg1->m10);
    apArg1->m18 = 0x400;
    (&apArg1->m30)[0] = 0;
    apArg1->m42 |= 3;
    apArg1->m38 = 0;
    apArg1->m40 = 0;
    FUN_141ba5720(apArg1);
    apArg1->m58 = 1;
    apArg1->m0 = DAT_142e33078;
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result5 = FUN_141b0efd0(DAT_1438cc980, 0x800, 0, 0);
    apArg1->m48 = result5;
    memset(result5, 0, 0x800);
    void* result7 = FUN_141d0e040(DAT_1461e0900, 0 + 4, 0x200, 0, 0, apArg1->m48, 0, 0);
    apArg1->m50 = result7;
    FUN_1400431d0((char *)(tmp), 0x104, "TextureArray: %u %u %u %u", apArg2->m0, apArg2->m4, apArg2->m8, apArg2->mc);
    void* result9 = FUN_141b41d40(&tmp2, tmp);
    FUN_141b41ed0(&apArg1->m10, result9);
    FUN_141b41e60(&tmp2);
    return apArg1;
}
}   // namespace f4m_141ce5ea0
