// src/f4staging/f4blk_141c00000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <new>
#include <string.h>

// @f4 0x141c0f1c0
namespace f4m_141c0f1c0 {
class NiControllerSequence;
struct SequenceVTable_141c0f1c0 {
    void* reserved[40];
    bool (*Deactivate)(NiControllerSequence*, float, bool);
};
class NiControllerSequence {
public:
    SequenceVTable_141c0f1c0* vtable;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

struct StringMapEntry
{
    BSFixedString Key;           // +0x00
    NiControllerSequence* Value; // +0x08
    StringMapEntry* pNext;       // +0x10
};

struct StringMap
{
    unsigned int uiPad0;        // +0x00
    unsigned int uiSize;        // +0x04
    unsigned int uiPad8;        // +0x08
    unsigned int uiCapacity;    // +0x0c
    unsigned int uiFree;        // +0x10
    unsigned int uiLastFree;    // +0x14
    StringMapEntry* pSentinel;  // +0x18
    void* pAllocPad;            // +0x20
    StringMapEntry* pEntries;   // +0x28

    bool GetAt(const BSFixedString& kKey, NiControllerSequence*& kValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return GetAtImpl(uiHash, kKey, kValue);
    }

    bool GetAtImpl(unsigned int uiHash, const BSFixedString& kKey,
                   NiControllerSequence*& kValue) const
    {
        StringMapEntry* pFound = nullptr;
        if (pEntries != nullptr)
        {
            StringMapEntry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry != nullptr && pEntry->pNext != nullptr)
            {
                do
                {
                    if (pEntry->Key.pData == kKey.pData)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry != nullptr && pEntry != pSentinel);
            }
        }
        const bool bFound = pFound != nullptr;
        if (bFound)
            kValue = pFound->Value;
        return bFound;
    }

    bool GetAtAligned(const BSFixedString& kKey, NiControllerSequence*& kValue) const
    {
        __declspec(align(16)) unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return GetAtImpl(uiHash, kKey, kValue);
    }
};

class NiControllerManager // src: PC_PDB_2019 0x141c0f1c0
{
public:
    char m_base[0x70];
    StringMap m_kStringMap; // +0x70

    bool StopSum(const BSFixedString& kSourceSequenceName,
                const BSFixedString& kDestSequenceName, float fEaseOutTime);
};

// src: PC_PDB_2019 0x141c0f1c0
bool NiControllerManager::StopSum(const BSFixedString& kSourceSequenceName, const BSFixedString& kDestSequenceName, float fEaseOutTime)
{
    NiControllerSequence* pkSourceSequence;
    if (!m_kStringMap.GetAt(kSourceSequenceName, pkSourceSequence))
        return false;

    NiControllerSequence* pkDestSequence;
    if (!m_kStringMap.GetAtAligned(kDestSequenceName, pkDestSequence))
        return false;

    pkSourceSequence->vtable->Deactivate(pkSourceSequence, fEaseOutTime, false);
    pkDestSequence->vtable->Deactivate(pkDestSequence, fEaseOutTime, false);
    return true;
}
}   // namespace f4m_141c0f1c0

// @f4 0x141c0f320
namespace f4m_141c0f320 {
class Arg1;
class Arg2;

class Arg1
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40(float, unsigned int);
};

class Arg2
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40(float, unsigned int);
};



unsigned char FUN_141c0f320(void*, Arg1* apArg1, Arg2* apArg2, float afArg3)
{
	apArg1->V40(afArg3, 0);
	apArg2->V40(afArg3, 0);
	return 1;
}
}   // namespace f4m_141c0f320

// @f4 0x141c0f600
namespace f4m_141c0f600 {
extern "C" void FUN_141b94e70(void* self);
extern "C" void FUN_141c15000(void* item, void* arg);

struct Cls_141c0f600 {
    uint8_t unk00[0x38];
    void* f38;
    uint8_t unk40[0x10];
    void** f50;
    uint8_t unk58[0x2];
    uint16_t f5a;
};

extern "C" void FUN_141c0f600(Cls_141c0f600* self)
{
    FUN_141b94e70(self);
    void* rsi = self->f38;
    uint32_t i = 0;
    if (i < self->f5a) {
        do {
            void* item = self->f50[i];
            if (item != nullptr) {
                FUN_141c15000(item, rsi);
            }
            i = i + 1;
        } while (i < self->f5a);
    }
}
}   // namespace f4m_141c0f600

// @f4 0x141c0f660
namespace f4m_141c0f660 {
struct Cls_141c0f660 {
    uint8_t unk00[0x50];
    void** unk50;
    uint8_t unk58[2];
    uint16_t unk5a;
};

struct RefCounted_141c0f660 {
    volatile long refCount;
};

struct Inner_141c0f660 {
    uint8_t unk00[0x18];
    uint32_t unk18;
    uint8_t unk1c[4];
    uint8_t* unk20;
    uint8_t unk28[0x40];
    uint32_t unk68;
};

extern "C" void* FUN_141c0f660(Cls_141c0f660* self, void* target, uint8_t flag)
{
    uint32_t i = 0;
    if (i < self->unk5a) {
        do {
            void** arr = self->unk50;
            void* rbx = arr[i];
            if (rbx != nullptr) {
                RefCounted_141c0f660* rc = reinterpret_cast<RefCounted_141c0f660*>(reinterpret_cast<uint8_t*>(rbx) + 8);
                _InterlockedIncrement(&rc->refCount);
                bool skip = false;
                if (flag != 0) {
                    Inner_141c0f660* inner = reinterpret_cast<Inner_141c0f660*>(rbx);
                    if (inner->unk68 == 0) {
                        skip = true;
                    }
                }
                if (!skip) {
                    Inner_141c0f660* inner = reinterpret_cast<Inner_141c0f660*>(rbx);
                    uint32_t count = inner->unk18;
                    uint32_t ecx = 0;
                    if (count != 0) {
                        uint8_t* rax = inner->unk20;
                        do {
                            void* rdx = *reinterpret_cast<void**>(rax);
                            if (rdx != nullptr) {
                                if (rdx == target) {
                                    long old = _InterlockedDecrement(&rc->refCount);
                                    if (old == 0) {
                                        void** vtbl = *reinterpret_cast<void***>(rbx);
                                        reinterpret_cast<void(*)(void*)>(vtbl[1])(rbx);
                                    }
                                    return rbx;
                                }
                            }
                            ++ecx;
                            rax += 0x20;
                        } while (ecx < count);
                    }
                }
                long old = _InterlockedDecrement(&rc->refCount);
                if (old == 0) {
                    void** vtbl = *reinterpret_cast<void***>(rbx);
                    reinterpret_cast<void(*)(void*)>(vtbl[1])(rbx);
                }
            }
            ++i;
        } while (i < self->unk5a);
    }
    return nullptr;
}
}   // namespace f4m_141c0f660

// @f4 0x141c0f730
namespace f4m_141c0f730 {
struct Cls_141c0f730 {
    uint8_t unk00[0x60];
    void** items;
    uint8_t unk68[0x4];
    uint32_t count;
};

struct Elem_141c0f730 {
    void* vtable;
    uint8_t unk08[0x60];
    uint32_t field68;
};

extern "C" bool FUN_141c0f730(Cls_141c0f730* self, float arg)
{
    uint32_t i = 0;
    if (self->count > 0) {
        do {
            Elem_141c0f730* elem = static_cast<Elem_141c0f730*>(self->items[i]);
            if (elem->field68 == 4) {
                void** vt = static_cast<void**>(elem->vtable);
                typedef void (*Fn)(Elem_141c0f730*, float, int);
                Fn fn = reinterpret_cast<Fn>(vt[0x140 / 8]);
                fn(elem, arg, 0);
            }
            ++i;
        } while (i < self->count);
    }
    return false;
}
}   // namespace f4m_141c0f730

// @f4 0x141c0f790
namespace f4m_141c0f790 {
struct NiControllerSequence;
struct NiPointer;

struct NiControllerSequence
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
    virtual void vf40(float, int);
    volatile long m_uiRefCount;
    uint8_t padc[0x5c];
    int m68;
};

struct NiPointer
{
    NiControllerSequence* m_pObject;
    NiPointer()
    {
        m_pObject = 0;
    }
    operator bool() const
    {
        return m_pObject != 0;
    }
    NiControllerSequence* operator->() const
    {
        return m_pObject;
    }
};

struct NiControllerManager
{
    uint8_t pad0[0xb0];
    NiControllerSequence** m_pBase;
    uint8_t padb8[0x4];
    uint32_t m_uiUsed;
};

void FUN_141c0d690(void*, NiControllerSequence*, NiPointer*);

void FUN_141c0f790(NiControllerManager* manager)
{
    uint32_t i = 0;
    if (i < manager->m_uiUsed)
    {
        do
        {
            NiControllerSequence* sequence = manager->m_pBase[i];
            if (sequence->m68 != 0)
            {
                sequence->vf40(0.0f, 0);
            }
            NiPointer removed;
            FUN_141c0d690(manager, sequence, &removed);
            if (removed)
            {
                long count0 = _InterlockedDecrement(&removed.m_pObject->m_uiRefCount);
                if (count0 == 0)
                {
                    NiControllerSequence* obj = removed.m_pObject;
                    void** vt = *(void***)obj;
                    ((void (__stdcall *)(NiControllerSequence*))vt[1])(obj);
                }
            }
            ++i;
        } while (i < manager->m_uiUsed);
    }
    manager->m_uiUsed = 0;
}
}   // namespace f4m_141c0f790

// @f4 0x141c0f840
namespace f4m_141c0f840 {
class NiControllerManager;

struct NiTimeController {
    virtual void VFunc00();
    virtual void VFunc08();
    virtual void VFunc10();
    virtual void VFunc18();
    virtual void VFunc20();
    virtual void VFunc28();
    virtual void VFunc30();
    virtual void VFunc38();
    virtual void VFunc40();
    virtual void VFunc48();
    virtual void VFunc50();
    virtual void VFunc58();
    virtual void VFunc60();
    virtual void VFunc68();
    virtual void VFunc70();
    virtual void VFunc78();
    virtual void VFunc80();
    virtual void VFunc88();
    virtual void VFunc90();
    virtual void VFunc98();
    virtual void VFuncA0();
    virtual void VFuncA8();
    virtual void VFuncB0();
    virtual void VFuncB8();
    virtual void VFuncC0();
    virtual void VFuncC8();
    virtual void VFuncD0();
    virtual void VFuncD8();
    virtual void VFuncE0();
    virtual void VFuncE8();
    virtual void VFuncF0();
    virtual void VFuncF8();
    virtual void VFunc100();
    virtual void VFunc108();
    virtual void VFunc110();
    virtual void VFunc118();
    virtual void VFunc120();
    virtual void VFunc128();
    virtual void VFunc130();
    virtual NiControllerManager* IsNiControllerManager();

    uint8_t baseData[0x38];
    NiTimeController* next;
};

struct NiObjectNET {
    uint8_t baseData[0x18];
    NiTimeController* controllers;
};

class NiControllerManager {
public:
    static NiControllerManager* GetNiControllerManager(const NiObjectNET* apObject);
};

// src: PC_PDB_2019 0x141c0f840
NiControllerManager* NiControllerManager::GetNiControllerManager(const NiObjectNET* apObject)
{
    NiControllerManager* result = 0;
    if (apObject) {
        NiTimeController* controller = apObject->controllers;
        while (controller) {
            result = controller->IsNiControllerManager();
            if (result) {
                break;
            }
            controller = controller->next;
        }
    }
    return result;
}
}   // namespace f4m_141c0f840

// @f4 0x141c0f8a0
namespace f4m_141c0f8a0 {
// NiControllerManager's own vtable and the vtable of its sequence array.
extern const unsigned char DAT_142e1c3e8[];
extern const unsigned char DAT_142e1c3d0[];

// Shared empty-scatter-table sentinel entry. // src: PDB 1.10.155
extern unsigned char DAT_14384a2f8[];

extern unsigned char DAT_1438cc980[]; // MemoryManager allocation buffer
extern unsigned DAT_1438cce00;        // MemoryManager init fence

void FUN_141b0f450(void* buffer, unsigned* fence);                                 // MemoryManager::UpdateInitState // src: PDB 1.10.155
void* FUN_141b0efd0(void* buffer, size_t size, unsigned int align, bool zeroed);   // MemoryManager::Allocate // src: PDB 1.10.155
void FUN_141ba68d0(void* self);                                                    // NiTimeController::NiTimeController // src: PDB 1.10.155

struct BSAnimNoteListener; // src: PDB 1.10.155
BSAnimNoteListener* FUN_141c26e00(BSAnimNoteListener* self); // BSAnimNoteListener::BSAnimNoteListener // src: PDB 1.10.155

// Object array of sequence pointers; it carries its own vtable. // src: PDB 1.10.155 NiTObjectArray<NiPointer<NiControllerSequence>>
struct NiSequenceArray
{
    const unsigned char* vftable; // 0x00
    void* m_pBase;                // 0x08
    uint16_t m_usMaxSize;         // 0x10
    uint16_t m_usSize;            // 0x12
    uint16_t m_usESize;           // 0x14
    uint16_t m_usGrowBy;          // 0x16

    // Default state of the array. // src: PDB 1.10.155 NiTArray
    void Construct()
    {
        m_usMaxSize = 0;
        m_usSize = 0;
        m_usESize = 0;
        m_usGrowBy = 0xAu;
        m_pBase = nullptr;
        vftable = DAT_142e1c3d0;
    }
};

// Plain set of sequence pointers. // src: PDB 1.10.155 NiTPrimitiveSet<NiControllerSequence *>
struct NiSequenceSet
{
    void* m_pBase;        // 0x00
    uint32_t m_uiAlloced; // 0x08
    uint32_t m_uiUsed;    // 0x0c

    void Construct()
    {
        m_pBase = nullptr;
        m_uiAlloced = 0;
        m_uiUsed = 0;
    }
};

// Scatter table keyed by sequence name; the empty policy bases leave the two
// gaps the compiler gives them. // src: PDB 1.10.155 BSTScatterTable<BSFixedString, NiControllerSequence *>
struct NiSequenceNameMap
{
    unsigned char gapTraits[8];    // empty BSTHashMapTraits base
    unsigned char gapPolicy[4];    // empty traits and hash-policy bases
    uint32_t uiSize;               // 0x0c
    uint32_t uiFree;               // 0x10
    uint32_t uiLastFree;           // 0x14
    void* pTerminator;             // 0x18
    unsigned char gapAllocator[8]; // empty heap-allocator base
    void* pTable;                  // 0x28

    void Construct()
    {
        uiSize = 0;
        uiFree = 0;
        uiLastFree = 0;
        pTable = nullptr;
        pTerminator = DAT_14384a2f8;
    }
};

// The animation controller manager. // src: PDB 1.10.155 NiControllerManager : NiTimeController
struct NiControllerManager
{
    const unsigned char* vftable;      // 0x00
    unsigned char gapBase[0x40];       // NiTimeController part, laid out by its constructor
    NiSequenceArray m_kSequenceArray;  // 0x48
    NiSequenceSet m_kActiveSequences;  // 0x60
    NiSequenceNameMap m_kStringMap;    // 0x70
    BSAnimNoteListener* pListener;     // 0xa0
    bool m_bCumulative;                // 0xa8
    unsigned char gapCumulative[7];    // 0xa9
    NiSequenceSet m_kTempBlendSeqs;    // 0xb0
    void* m_spObjectPalette;           // 0xc0
};

// NiControllerManager::NiControllerManager // src: PDB 1.10.155
NiControllerManager* __fastcall FUN_141c0f8a0(NiControllerManager* thisObj)
{
    FUN_141ba68d0(thisObj);
    thisObj->vftable = DAT_142e1c3e8;

    thisObj->m_kSequenceArray.Construct();
    thisObj->m_kActiveSequences.Construct();
    thisObj->m_kStringMap.Construct();

    thisObj->m_bCumulative = false;
    thisObj->m_kTempBlendSeqs.Construct();
    thisObj->m_spObjectPalette = nullptr;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    BSAnimNoteListener* listener = (BSAnimNoteListener*)FUN_141b0efd0(DAT_1438cc980, 0x18, 0, false);
    if (listener != nullptr)
        thisObj->pListener = FUN_141c26e00(listener);
    else
        thisObj->pListener = nullptr;

    return thisObj;
}
}   // namespace f4m_141c0f8a0

// @f4 0x141c0f990
namespace f4m_141c0f990 {
struct Node;

struct Child
{
    virtual void unknown000();
    virtual void unknown008();
    virtual Node* unknown010();
};

struct Object
{
    uint8_t unknown000[0x38];
    Child* unknown038;
};

struct Node
{
    uint8_t unknown000[0x08];
    Node* unknown008;
};

extern Node DAT_145c08f38;

bool FUN_141c0f990(Object* object)
{
    Child* child = object->unknown038;
    if (child == nullptr)
        return false;
    Node* node = child->unknown010();
    if (node == nullptr)
        return false;
    do
    {
        if (node == &DAT_145c08f38)
            return true;
        node = node->unknown008;
    } while (node != nullptr);
    return false;
}
}   // namespace f4m_141c0f990

// @f4 0x141c0f9e0
namespace f4m_141c0f9e0 {
struct vc0 {
    virtual void s0();
    virtual void s1(__int64);
};
struct IntHolder {
    volatile int value;
};

extern unsigned char DAT_142b57d10[];
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
extern unsigned char DAT_1458d4170[];
extern unsigned char DAT_1458d4178[];
extern "C" int atexit(void (*)(void));
__int64 FUN_141b0efd0(__int64, int, int, int);
void FUN_141b0f450(__int64, __int64);
__int64 FUN_141b41d40(__int64, const char*);
void FUN_141b41e60(__int64);
void FUN_141b41ed0(__int64, __int64);
void FUN_141c0d3e0(__int64, __int64, __int64, int);
void FUN_141c11260(__int64, int);
__int64 FUN_141c12d00(__int64, __int64, int, int);
void FUN_141c155e0(__int64);
void FUN_141c15ba0(__int64, __int64, int, __int64, unsigned char);

__int64 FUN_141c0f9e0(__int64 a0, __int64 a1, __int64 a2)
{
    unsigned int v1009;
    unsigned int v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1013;
    __int64 v1014;
    IntHolder v_lh0;
    __int64 v1015;
    unsigned int v1016;
    __int64 v1017;
    __int64 v1018;
    unsigned char v1019;
    __int64 v1020;
    __int64 v1021;
    __int64 v1035;
    unsigned int v1036;
    unsigned int v1037;
    unsigned int v1038;
    __int64 v1043;
    unsigned int v1052;
    __int64 v1053;
    __int64 v1054;
    __int64 v1055;
    __int64 v1060;
    unsigned int v1069;
    unsigned int v1070;
    __int64 v1071;
    __int64 v1072;
    __int64 v1077;
    __int64 v1086;
    __int64 v1100;
    unsigned int v1101;
    unsigned int v1102;
    __int64 v1103;
    __int64 v1117;
    __int64 v1118;
    __int64 v1120;
    unsigned int v1121;
    __int64 v1122;
    __int64 v1123;
    __int64 v1137;
    __int64 v1138;
    unsigned int v1152;
    unsigned int v1153;
    __int64 v1154;
    __int64 v1155;
    __int64 v1169;
    __int64 v1183;
    unsigned int v1184;
    __int64 v1185;
    __int64 v1186;
    __int64 v1200;
    __int64 v1214;
    __int64 v1215;
    __int64 v1216;
    __int64 v1230;
    unsigned int v1231;
    __int64 v1232;
    __int64 v1233;
    __int64 v1247;
    __int64 v_lh1;
    unsigned char t21;
    __int64 t25;
    int t27;
    __int64 t32;
    __int64 t35;
    int t37;
    __int64 t39;
    int t41;
    __int64 t46;
    int t48;
    unsigned char t51;
    v1009 = (unsigned int)(*(int*)((char*)((__int64)(a0)) + 188));
    v1010 = (unsigned int)(*(int*)((char*)((__int64)(a1)) + 24));
    v1011 = (unsigned int)((unsigned int)0);
    v1012 = (__int64)((__int64)(a2));
    v1013 = (__int64)((__int64)(a1));
    v1014 = (__int64)((__int64)(a0));
    v_lh0.value = (int)((unsigned int)(v1011));
    v1015 = (unsigned int)((unsigned int)(v1011));
    v1016 = (unsigned int)((unsigned int)(v1011));
    if (v1009 != (unsigned int)0) {
        v1017 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 176));
        L141c0fa20:;
        v1018 = (__int64)(*(__int64*)((char*)(v1017)));
        if ((int)*(int*)((char*)(v1018) + 104) != (int)((unsigned int)(v1015))) {
            v1016 = (unsigned int)(v1016 + (unsigned int)1);
            v1017 = (__int64)(v1017 + (__int64)8);
            if (v1016 < v1009) goto L141c0fa20;
            goto L141c0fa39;
        }
        v1015 = (__int64)(v1018);
    }
    L141c0fa39:;
    v1019 = (unsigned char)((unsigned char)0);
    if (v1015 == (__int64)0) {
        if ((int)(*(int*)DAT_1438cce00) != (int)2) {
            v1020 = (__int64)((__int64)DAT_1438cce00);
            v1021 = (__int64)((__int64)DAT_1438cc980);
            FUN_141b0f450((__int64)(v1021), (__int64)(v1020));
        }
        v1035 = (__int64)((__int64)DAT_1438cc980);
        v1036 = (unsigned int)((unsigned int)0);
        v1037 = (unsigned int)((unsigned int)0);
        v1038 = (unsigned int)((int)184);
        v1043 = (__int64)FUN_141b0efd0((__int64)(v1035), (int)((int)(v1038)), (int)((int)(v1037)), (int)((int)(v1036)));
        v1052 = (unsigned int)((int)1);
        v1053 = (__int64)(v1043);
        if (v1043 != (__int64)0) {
            v1054 = (__int64)(const char*)"__TempBlendSequence__";
            v1055 = (__int64)((__int64)&v_lh1);
            v1011 = (unsigned int)(v1052);
            v1060 = (__int64)FUN_141b41d40((__int64)(v1055), (const char*)v1054);
            v1069 = (unsigned int)(v1052 + (unsigned int)11);
            v1070 = (unsigned int)(v1010);
            v1071 = (__int64)(v1060);
            v1072 = (__int64)(v1053);
            v1077 = (__int64)FUN_141c12d00((__int64)(v1072), (__int64)(v1071), (int)((int)(v1070)), (int)((int)(v1069)));
            v1015 = (__int64)(v1077);
        } else {
            v1015 = (__int64)(v1011);
        }
        t21 = (unsigned char)((unsigned char)(v1052) & (unsigned char)(v1011));
        if (t21 != (unsigned char)0) {
            v1086 = (__int64)((__int64)&v_lh1);
            FUN_141b41e60((__int64)(v1086));
        }
        if (v1015 != (__int64)0) {
            t25 = (__int64)((__int64)&*(int*)((char*)(v1015) + 8));
            t27 = (int)_InterlockedIncrement((long*)(t25));
        }
        v1100 = (__int64)(v1014 + (__int64)176);
        v1101 = (unsigned int)(*(int*)((char*)(v1100) + 8));
        if ((int)*(int*)((char*)(v1100) + 12) == (int)(v1101)) {
            if (v1101 != (unsigned int)0) {
                v1052 = (unsigned int)(v1101 + v1101);
            }
            v1102 = (unsigned int)(v1052);
            v1103 = (__int64)(v1100);
            FUN_141c11260((__int64)(v1103), (int)((int)(v1102)));
        }
        v1117 = (unsigned int)(*(int*)((char*)(v1100) + 12));
        v1118 = (__int64)(*(__int64*)((char*)(v1100)));
        t32 = (__int64)(v1117 << (int)3);
        v1120 = (__int64)(v1118 + t32);
        v1121 = (unsigned int)((unsigned int)(v1117) + (unsigned int)1);
        *(int*)((char*)(v1100) + 12) = (int)(v1121);
        v1122 = (__int64)(*(__int64*)((char*)(v1120)));
        if (v1122 != v1015) {
            if (v1015 != (__int64)0) {
                t35 = (__int64)((__int64)&*(int*)((char*)(v1015) + 8));
                t37 = (int)_InterlockedIncrement((long*)(t35));
            }
            *(__int64*)((char*)(v1120)) = (__int64)(v1015);
            if (v1122 != (__int64)0) {
                t39 = (__int64)((__int64)&*(int*)((char*)(v1122) + 8));
                t41 = (int)_InterlockedDecrement((long*)(t39));
                if (t41 == (int)0) {
                    v1123 = (__int64)(*(__int64*)((char*)(v1122)));
                    ((vc0*)(v1122))->s1((__int64)(v1120));
                }
            }
        }
        if (v1015 != (__int64)0) {
            t46 = (__int64)((__int64)&*(int*)((char*)(v1015) + 8));
            t48 = (int)_InterlockedDecrement((long*)(t46));
            if (t48 == (int)0) {
                v1137 = (__int64)(*(__int64*)((char*)(v1015)));
                v1138 = (__int64)(v1015);
                ((void (*)(__int64))(*(__int64*)((char*)(v1137) + 8)))((__int64)(v1138));
            }
        }
        v1152 = (unsigned int)((int)(*(int*)DAT_1458d4178));
        t51 = (unsigned char)((unsigned char)(v1152) & (unsigned char)1);
        if (t51 == (unsigned char)0) {
            v1153 = (unsigned int)(v1152 | (unsigned int)1);
            v1154 = (__int64)(const char*)DAT_142c4bb83;
            v1155 = (__int64)((__int64)DAT_1458d4170);
            *(int*)DAT_1458d4178 = (int)(v1153);
            FUN_141b41d40((__int64)(v1155), (const char*)v1154);
            v1169 = (__int64)((__int64)DAT_142b57d10);
            atexit((void (*)(void))v1169);
        }
        v1183 = (__int64)((__int64)DAT_1458d4170);
        v1184 = (unsigned int)((unsigned int)0);
        v1185 = (__int64)(v1015);
        v1186 = (__int64)(v1014);
        FUN_141c0d3e0((__int64)(v1186), (__int64)(v1185), (__int64)(v1183), (int)((int)(v1184)));
    } else {
        v1200 = (__int64)(v1015);
        FUN_141c155e0((__int64)(v1200));
        if ((__int64)*(__int64*)((char*)(v1015) + 96) == v1011) {
            *(__int64*)((char*)(v1015) + 96) = (__int64)(v1014);
        }
        v1214 = (__int64)(*(__int64*)((char*)(v1014) + 56));
        v1215 = (__int64)(v1015 + (__int64)136);
        v1216 = (__int64)(v1214 + (__int64)16);
        FUN_141b41ed0((__int64)(v1215), (__int64)(v1216));
        v1019 = (unsigned char)((unsigned char)1);
    }
    v1230 = (__int64)(v1012);
    v1231 = (unsigned int)(v1010);
    v1232 = (__int64)(v1015);
    v1233 = (__int64)(v1013);
    FUN_141c15ba0((__int64)(v1233), (__int64)(v1232), (int)((int)(v1231)), (__int64)(v1230), (unsigned char)(v1019));
    v1247 = (__int64)(v1015);
    return (__int64)(v1247);
}
}   // namespace f4m_141c0f9e0

// @f4 0x141c0fbf0
namespace f4m_141c0fbf0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c0c860();

void FUN_141c0fbf0(void)
{
    FUN_141c0c860();
    return;
}
}   // namespace f4m_141c0fbf0

// @f4 0x141c0fc00
namespace f4m_141c0fc00 {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b41e60(Slot* slot);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void FUN_141c0fc00(Container* container, void (*callback)(Slot*, void**), bool release)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    callback(slot, &slot->field_08);
                    slot->field_10 = 0;
                    FUN_141b41e60(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (release) {
            void* memory = container->data;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace f4m_141c0fc00

// @f4 0x141c0fcc0
namespace f4m_141c0fcc0 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_141c0fcc0
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_141c0fcc0* m_next;     // 10

	ScatterEntry_141c0fcc0(const BSFixedString& a_key, void* const& a_value, ScatterEntry_141c0fcc0* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void FUN_141b10830(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void FUN_141c10e40(ScatterEntry_141c0fcc0* a_entry, ScatterEntry_141c0fcc0* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_141c0fcc0
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_141c0fcc0* m_eolPtr;   // 10

	ScatterEntry_141c0fcc0* FUN_141c11100(ScatterEntry_141c0fcc0* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_141c0fcc0* Find(ScatterEntry_141c0fcc0* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_141c0fcc0* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool FUN_141c0fcc0(ScatterEntry_141c0fcc0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_141c0fcc0::FUN_141c0fcc0(ScatterEntry_141c0fcc0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_141c0fcc0* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_141c0fcc0(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_141c0fcc0* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_141c0fcc0* freeEntry = FUN_141c11100(a_entries);
				if (freeEntry) {
					unsigned int hash;
					FUN_141b10830(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_141c0fcc0* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						FUN_141c10e40(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_141c0fcc0* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_141c0fcc0), entry, sizeof(ScatterEntry_141c0fcc0));
						prev->m_next = freeEntry;
						FUN_141c10e40(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_141c0fcc0

// @f4 0x141c0fe30
namespace f4m_141c0fe30 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_141c11300(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_141c0fcc0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_141c0fe30(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141c0fcc0(table, table->entries, keyHash, key, value, extra)) {
        FUN_141c11300(table);
    }
}
}   // namespace f4m_141c0fe30

// @f4 0x141c0ff60
namespace f4m_141c0ff60 {
void FUN_141b41d70(void*, void*, void*);

void* FUN_141c0ff60(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b41d70(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_141c0ff60

// @f4 0x141c0ff90
namespace f4m_141c0ff90 {
extern "C" {
void FUN_141b41d70(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* FUN_141c0ff90(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::FUN_141c0ff90(uint64_t a, const void* s, const uint64_t& v) {
    FUN_141b41d70(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_141c0ff90
