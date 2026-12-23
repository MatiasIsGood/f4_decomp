// src/f4staging/f4blk_1406b0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include <stdint.h>
#include "BSTArray.h"
#include <stddef.h>

// @f4 0x1406bf000
namespace f4m_1406bf000 {
// src: reasoned name

extern unsigned char DAT_1458cd138[];
void* FUN_141b41ed0(void*, void*);

void* FUN_1406bf000(char* rcx)
{
    return FUN_141b41ed0(DAT_1458cd138, rcx);
}
}   // namespace f4m_1406bf000

// @f4 0x1406bf010
namespace f4m_1406bf010 {
// src: reasoned name

extern unsigned char DAT_1458cd140[];
void* FUN_141b41ed0(void*, void*);

void* FUN_1406bf010(char* rcx)
{
    return FUN_141b41ed0(DAT_1458cd140, rcx);
}
}   // namespace f4m_1406bf010

// @f4 0x1406bf020
namespace f4m_1406bf020 {
// src: reasoned name

extern unsigned char DAT_1458cd158[];
void* FUN_141b41ed0(void*, void*);

void* FUN_1406bf020(char* rcx)
{
    return FUN_141b41ed0(DAT_1458cd158, rcx);
}
}   // namespace f4m_1406bf020

// @f4 0x1406bf030
namespace f4m_1406bf030 {
// src: reasoned name

extern unsigned char DAT_1458cd160[];
void* FUN_141b41ed0(void*, void*);

void* FUN_1406bf030(char* rcx)
{
    return FUN_141b41ed0(DAT_1458cd160, rcx);
}
}   // namespace f4m_1406bf030

// @f4 0x1406bf040
namespace f4m_1406bf040 {
// src: reasoned name

extern unsigned char DAT_1458cd148[];
void* FUN_141b41ed0(void*, void*);

void* FUN_1406bf040(char* rcx)
{
    return FUN_141b41ed0(DAT_1458cd148, rcx);
}
}   // namespace f4m_1406bf040

// @f4 0x1406bf050
namespace f4m_1406bf050 {
// src: reasoned name

extern unsigned char DAT_1458cd150[];
void* FUN_141b41ed0(void*, void*);

void* FUN_1406bf050(char* rcx)
{
    return FUN_141b41ed0(DAT_1458cd150, rcx);
}
}   // namespace f4m_1406bf050

// @f4 0x1406bf060
namespace f4m_1406bf060 {
// src: reasoned name

extern unsigned char DAT_145a03208[];
void* FUN_141b41ed0(void*, void*);

void* FUN_1406bf060(char* rcx)
{
    return FUN_141b41ed0(DAT_145a03208, rcx);
}
}   // namespace f4m_1406bf060

// @f4 0x1406bf070
namespace f4m_1406bf070 {
// src: reasoned name

extern unsigned char DAT_145a03218[];
void* FUN_141b41ed0(void*, void*);

void* FUN_1406bf070(char* rcx)
{
    return FUN_141b41ed0(DAT_145a03218, rcx);
}
}   // namespace f4m_1406bf070

// @f4 0x1406bf080
namespace f4m_1406bf080 {
// src: reasoned name

extern unsigned char DAT_145a03228[];
void* FUN_141b41ed0(void*, void*);

void* FUN_1406bf080(char* rcx)
{
    return FUN_141b41ed0(DAT_145a03228, rcx);
}
}   // namespace f4m_1406bf080

// @f4 0x1406bf090
namespace f4m_1406bf090 {
// src: reasoned name

extern unsigned char DAT_145a03238[];
void* FUN_141b41ed0(void*, void*);

void* FUN_1406bf090(char* rcx)
{
    return FUN_141b41ed0(DAT_145a03238, rcx);
}
}   // namespace f4m_1406bf090

// @f4 0x1406bf0a0
namespace f4m_1406bf0a0 {
// src: reasoned name

extern unsigned char DAT_145a03248[];
void* FUN_141b41ed0(void*, void*);

void* FUN_1406bf0a0(char* rcx)
{
    return FUN_141b41ed0(DAT_145a03248, rcx);
}
}   // namespace f4m_1406bf0a0

// @f4 0x1406bf0b0
namespace f4m_1406bf0b0 {
struct ArrayObject
{
    int32_t unk0;   
    int32_t count;  
};

void FUN_1406bf0b0(ArrayObject* obj, void** data)
{
    if (!data)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)data + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}
}   // namespace f4m_1406bf0b0

// @f4 0x1406bf0d0
namespace f4m_1406bf0d0 {
// FUN_1406bf0d0: clears the pointer at +0x10 of each of the table's entries in the given block.
// src: reasoned (name unknown)

struct Entry_1406bf0d0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void*    value;  // 10
};
struct Table_1406bf0d0 {
    uint32_t unk00;  // 00
    uint32_t count;  // 04

    void FUN_1406bf0d0(Entry_1406bf0d0* a_entries);
};

void Table_1406bf0d0::FUN_1406bf0d0(Entry_1406bf0d0* a_entries)
{
    if (a_entries) {
        for (uint32_t n = count; n; --n, ++a_entries) {
            a_entries->value = 0;
        }
    }
}
}   // namespace f4m_1406bf0d0

// @f4 0x1406bf0f0
namespace f4m_1406bf0f0 {
// FUN_1406bf0f0: clears the pointer at +0x10 of each of the table's entries in the given block.
// src: reasoned (name unknown)

struct Entry_1406bf0f0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void*    value;  // 10
};
struct Table_1406bf0f0 {
    uint32_t unk00;  // 00
    uint32_t count;  // 04

    void FUN_1406bf0f0(Entry_1406bf0f0* a_entries);
};

void Table_1406bf0f0::FUN_1406bf0f0(Entry_1406bf0f0* a_entries)
{
    if (a_entries) {
        for (uint32_t n = count; n; --n, ++a_entries) {
            a_entries->value = 0;
        }
    }
}
}   // namespace f4m_1406bf0f0

// @f4 0x1406bf110
namespace f4m_1406bf110 {
// Does nothing (an empty override or callback).
void FUN_1406bf110()
{
}
}   // namespace f4m_1406bf110

// @f4 0x1406bf120
namespace f4m_1406bf120 {
// Does nothing (an empty override or callback).
void FUN_1406bf120()
{
}
}   // namespace f4m_1406bf120

// @f4 0x1406bf130
namespace f4m_1406bf130 {
// src: PC_PDB_2019 0x1406bf130
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<IProcedureTreeExecState>,64,BSTSingletonImplicit> >::QInstance


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class IProcedureTreeExecState;
class BSFixedString { const char* m_data; };

// src: PC_PDB_2019 (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, const Creator*>)
template <class Key, class Creator>
struct FactoryMapEntry
{
    Key key;                            // 00
    const Creator* value;               // 08
    FactoryMapEntry* next;              // 10
};

// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char DAT_1437367a0;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&DAT_1437367a0), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[(N<=8?8:N<=16?16:N<=32?32:N<=64?64:N<=128?128:N<=256?256:N<=512?512:1024)];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeExecState>, 256, BSTSingletonImplicit> FactoryInstance;

extern unsigned int DAT_145a033c0;
extern uint32_t DAT_145a04bf8;
extern FactoryInstance DAT_145a033d0;
void FUN_142bb8da0();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = DAT_145a033c0;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&DAT_145a033c0, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = DAT_145a033c0;
            } while (uiBarrier == 1);
        }
    }

    if (!(DAT_145a04bf8 & 1))
    {
        DAT_145a04bf8 |= 1;
        new (&DAT_145a033d0) FactoryInstance;
        atexit(FUN_142bb8da0);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        DAT_145a033c0 = 2;
    }
    return DAT_145a033d0;
}
}   // namespace f4m_1406bf130

// @f4 0x1406bf210
namespace f4m_1406bf210 {
// src: PC_PDB_2019 0x1406bf210
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<IProcedureTreeItem>,64,BSTSingletonImplicit> >::QInstance


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class IProcedureTreeItem;
class BSFixedString { const char* m_data; };

// src: PC_PDB_2019 (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, const Creator*>)
template <class Key, class Creator>
struct FactoryMapEntry
{
    Key key;                            // 00
    const Creator* value;               // 08
    FactoryMapEntry* next;              // 10
};

// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char DAT_1437367a4;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&DAT_1437367a4), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[(N<=8?8:N<=16?16:N<=32?32:N<=64?64:N<=128?128:N<=256?256:N<=512?512:1024)];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeItem>, 32, BSTSingletonImplicit> FactoryInstance;

extern unsigned int DAT_145a04bfc;
extern uint32_t DAT_145a04f28;
extern FactoryInstance DAT_145a04c00;
void FUN_142bb8db0();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = DAT_145a04bfc;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&DAT_145a04bfc, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = DAT_145a04bfc;
            } while (uiBarrier == 1);
        }
    }

    if (!(DAT_145a04f28 & 1))
    {
        DAT_145a04f28 |= 1;
        new (&DAT_145a04c00) FactoryInstance;
        atexit(FUN_142bb8db0);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        DAT_145a04bfc = 2;
    }
    return DAT_145a04c00;
}
}   // namespace f4m_1406bf210

// @f4 0x1406bf330
namespace f4m_1406bf330 {
// An indexable table: the current index and the element array.
// src: reasoned name
struct Lookup
{
    unsigned char pad00[0x10];
    uint32_t index;    // 0x10
    unsigned char pad14[4];
    uint32_t* items;   // 0x18
};

// Returns the element at the table's current index.
extern "C" uint32_t FUN_1406bf330(Lookup* self)
{
    return self->items[self->index];
}
}   // namespace f4m_1406bf330

// @f4 0x1406bf340
namespace f4m_1406bf340 {
// Reads the dword the object keeps at offset 0x10; no other part of the type is visible here.
uint32_t FUN_1406bf340(uint32_t* object)
{
    return object[4];
}
}   // namespace f4m_1406bf340

// @f4 0x1406bf350
namespace f4m_1406bf350 {
// An object whose word at 0x10 this getter reads; the words below it are not used here.
struct ValueHolder
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t value;   // 0x10
};

// Reads the object's value word.
uint32_t FUN_1406bf350(const ValueHolder* object)
{
    return object->value;
}
}   // namespace f4m_1406bf350

// @f4 0x1406bf360
namespace f4m_1406bf360 {
extern void* DAT_1437367a0;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437367a0.
void* FUN_1406bf360()
{
    return &DAT_1437367a0;
}
}   // namespace f4m_1406bf360

// @f4 0x1406bf370
namespace f4m_1406bf370 {
extern void* DAT_1437367a4;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437367a4.
void* FUN_1406bf370()
{
    return &DAT_1437367a4;
}
}   // namespace f4m_1406bf370

// @f4 0x1406bf380
namespace f4m_1406bf380 {
class BSFixedString;
extern BSFixedString DAT_145a030c8;

class BGSProcedureDialogueExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureDialogueExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& FUN_1406bf380() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureDialogueExecState, IProcedureTreeExecState>::FUN_1406bf380() const
{
    return DAT_145a030c8;
}
}   // namespace f4m_1406bf380

// @f4 0x1406bf390
namespace f4m_1406bf390 {
class BSFixedString;
extern BSFixedString DAT_1458cd120;

class BGSProcedureDoneExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureDoneExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& FUN_1406bf390() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureDoneExecState, IProcedureTreeExecState>::FUN_1406bf390() const
{
    return DAT_1458cd120;
}
}   // namespace f4m_1406bf390

// @f4 0x1406bf3a0
namespace f4m_1406bf3a0 {
class BSFixedString;
extern BSFixedString DAT_145a030e8;

class BGSProcedureEatExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureEatExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& FUN_1406bf3a0() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureEatExecState, IProcedureTreeExecState>::FUN_1406bf3a0() const
{
    return DAT_145a030e8;
}
}   // namespace f4m_1406bf3a0

// @f4 0x1406bf3b0
namespace f4m_1406bf3b0 {
class BSFixedString;
extern BSFixedString DAT_145a03108;

class BGSProcedureFindExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureFindExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& FUN_1406bf3b0() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureFindExecState, IProcedureTreeExecState>::FUN_1406bf3b0() const
{
    return DAT_145a03108;
}
}   // namespace f4m_1406bf3b0

// @f4 0x1406bf3c0
namespace f4m_1406bf3c0 {
class BSFixedString;
extern BSFixedString DAT_145a03170;

class BGSProcedureHoldPositionExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureHoldPositionExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& FUN_1406bf3c0() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureHoldPositionExecState, IProcedureTreeExecState>::FUN_1406bf3c0() const
{
    return DAT_145a03170;
}
}   // namespace f4m_1406bf3c0

// @f4 0x1406bf3d0
namespace f4m_1406bf3d0 {
class BSFixedString;
extern BSFixedString DAT_145a03190;

class BGSProcedureKeepAnEyeOnExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureKeepAnEyeOnExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& FUN_1406bf3d0() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureKeepAnEyeOnExecState, IProcedureTreeExecState>::FUN_1406bf3d0() const
{
    return DAT_145a03190;
}
}   // namespace f4m_1406bf3d0

// @f4 0x1406bf3e0
namespace f4m_1406bf3e0 {
class BSFixedString;
extern BSFixedString DAT_145a031e0;

class BGSProcedureSayExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureSayExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& FUN_1406bf3e0() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureSayExecState, IProcedureTreeExecState>::FUN_1406bf3e0() const
{
    return DAT_145a031e0;
}
}   // namespace f4m_1406bf3e0

// @f4 0x1406bf3f0
namespace f4m_1406bf3f0 {
class BSFixedString;
extern BSFixedString DAT_1458cd168;

class BGSProcedureTreeRandom;
class BGSProcedureTreeBranch;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureTreeRandom, BGSProcedureTreeBranch> {
public:
    virtual const BSFixedString& FUN_1406bf3f0() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureTreeRandom, BGSProcedureTreeBranch>::FUN_1406bf3f0() const
{
    return DAT_1458cd168;
}
}   // namespace f4m_1406bf3f0

// @f4 0x1406bf400
namespace f4m_1406bf400 {
class BSFixedString;
extern BSFixedString DAT_1458cd170;

class BGSProcedureTreeRandomExecState;
class BGSProcedureTreeOneChildExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureTreeRandomExecState, BGSProcedureTreeOneChildExecState> {
public:
    virtual const BSFixedString& FUN_1406bf400() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureTreeRandomExecState, BGSProcedureTreeOneChildExecState>::FUN_1406bf400() const
{
    return DAT_1458cd170;
}
}   // namespace f4m_1406bf400

// @f4 0x1406bf410
namespace f4m_1406bf410 {
class BSFixedString;
extern BSFixedString DAT_1458cd138;

class BGSProcedureTreeSequence;
class BGSProcedureTreeBranch;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureTreeSequence, BGSProcedureTreeBranch> {
public:
    virtual const BSFixedString& FUN_1406bf410() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureTreeSequence, BGSProcedureTreeBranch>::FUN_1406bf410() const
{
    return DAT_1458cd138;
}
}   // namespace f4m_1406bf410

// @f4 0x1406bf420
namespace f4m_1406bf420 {
class BSFixedString;
extern BSFixedString DAT_1458cd140;

class BGSProcedureTreeSequenceExecState;
class BGSProcedureTreeOneChildExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureTreeSequenceExecState, BGSProcedureTreeOneChildExecState> {
public:
    virtual const BSFixedString& FUN_1406bf420() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureTreeSequenceExecState, BGSProcedureTreeOneChildExecState>::FUN_1406bf420() const
{
    return DAT_1458cd140;
}
}   // namespace f4m_1406bf420

// @f4 0x1406bf430
namespace f4m_1406bf430 {
class BSFixedString;
extern BSFixedString DAT_1458cd158;

class BGSProcedureTreeSimultaneous;
class BGSProcedureTreeBranch;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureTreeSimultaneous, BGSProcedureTreeBranch> {
public:
    virtual const BSFixedString& FUN_1406bf430() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureTreeSimultaneous, BGSProcedureTreeBranch>::FUN_1406bf430() const
{
    return DAT_1458cd158;
}
}   // namespace f4m_1406bf430

// @f4 0x1406bf440
namespace f4m_1406bf440 {
class BSFixedString;
extern BSFixedString DAT_1458cd160;

class BGSProcedureTreeSimultaneousExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureTreeSimultaneousExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& FUN_1406bf440() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureTreeSimultaneousExecState, IProcedureTreeExecState>::FUN_1406bf440() const
{
    return DAT_1458cd160;
}
}   // namespace f4m_1406bf440

// @f4 0x1406bf450
namespace f4m_1406bf450 {
class BSFixedString;
extern BSFixedString DAT_1458cd148;

class BGSProcedureTreeStacked;
class BGSProcedureTreeBranch;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureTreeStacked, BGSProcedureTreeBranch> {
public:
    virtual const BSFixedString& FUN_1406bf450() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureTreeStacked, BGSProcedureTreeBranch>::FUN_1406bf450() const
{
    return DAT_1458cd148;
}
}   // namespace f4m_1406bf450

// @f4 0x1406bf460
namespace f4m_1406bf460 {
class BSFixedString;
extern BSFixedString DAT_1458cd150;

class BGSProcedureTreeStackedExecState;
class BGSProcedureTreeOneChildExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureTreeStackedExecState, BGSProcedureTreeOneChildExecState> {
public:
    virtual const BSFixedString& FUN_1406bf460() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureTreeStackedExecState, BGSProcedureTreeOneChildExecState>::FUN_1406bf460() const
{
    return DAT_1458cd150;
}
}   // namespace f4m_1406bf460

// @f4 0x1406bf470
namespace f4m_1406bf470 {
class BSFixedString;
extern BSFixedString DAT_145a03238;

class BGSProcedureWaitExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureWaitExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& FUN_1406bf470() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureWaitExecState, IProcedureTreeExecState>::FUN_1406bf470() const
{
    return DAT_145a03238;
}
}   // namespace f4m_1406bf470

// @f4 0x1406bf480
namespace f4m_1406bf480 {
extern void* DAT_1438ccff0;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1438ccff0.
void* FUN_1406bf480()
{
    return &DAT_1438ccff0;
}
}   // namespace f4m_1406bf480

// @f4 0x1406bf490
namespace f4m_1406bf490 {
extern void* DAT_1438cd008;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1438cd008.
void* FUN_1406bf490()
{
    return &DAT_1438cd008;
}
}   // namespace f4m_1406bf490

// @f4 0x1406bf4a0
namespace f4m_1406bf4a0 {
extern void* DAT_1458cd030;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1458cd030.
void* FUN_1406bf4a0()
{
    return &DAT_1458cd030;
}
}   // namespace f4m_1406bf4a0

// @f4 0x1406bf4b0
namespace f4m_1406bf4b0 {
extern void* DAT_1458cd050;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1458cd050.
void* FUN_1406bf4b0()
{
    return &DAT_1458cd050;
}
}   // namespace f4m_1406bf4b0

// @f4 0x1406bf4c0
namespace f4m_1406bf4c0 {
extern void* DAT_145a030a8;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a030a8.
void* FUN_1406bf4c0()
{
    return &DAT_145a030a8;
}
}   // namespace f4m_1406bf4c0

// @f4 0x1406bf4d0
namespace f4m_1406bf4d0 {
extern void* DAT_145a030b8;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a030b8.
void* FUN_1406bf4d0()
{
    return &DAT_145a030b8;
}
}   // namespace f4m_1406bf4d0

// @f4 0x1406bf4e0
namespace f4m_1406bf4e0 {
extern void* DAT_145a030d8;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a030d8.
void* FUN_1406bf4e0()
{
    return &DAT_145a030d8;
}
}   // namespace f4m_1406bf4e0

// @f4 0x1406bf4f0
namespace f4m_1406bf4f0 {
extern void* DAT_145a030c8;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a030c8.
void* FUN_1406bf4f0()
{
    return &DAT_145a030c8;
}
}   // namespace f4m_1406bf4f0

// @f4 0x1406bf500
namespace f4m_1406bf500 {
extern void* DAT_1458cd120;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1458cd120.
void* FUN_1406bf500()
{
    return &DAT_1458cd120;
}
}   // namespace f4m_1406bf500

// @f4 0x1406bf510
namespace f4m_1406bf510 {
extern void* DAT_145a030e8;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a030e8.
void* FUN_1406bf510()
{
    return &DAT_145a030e8;
}
}   // namespace f4m_1406bf510

// @f4 0x1406bf520
namespace f4m_1406bf520 {
extern void* DAT_145a030f8;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a030f8.
void* FUN_1406bf520()
{
    return &DAT_145a030f8;
}
}   // namespace f4m_1406bf520

// @f4 0x1406bf530
namespace f4m_1406bf530 {
extern void* DAT_145a03108;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a03108.
void* FUN_1406bf530()
{
    return &DAT_145a03108;
}
}   // namespace f4m_1406bf530

// @f4 0x1406bf540
namespace f4m_1406bf540 {
extern void* DAT_145a03118;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a03118.
void* FUN_1406bf540()
{
    return &DAT_145a03118;
}
}   // namespace f4m_1406bf540

// @f4 0x1406bf550
namespace f4m_1406bf550 {
extern void* DAT_145a03128;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a03128.
void* FUN_1406bf550()
{
    return &DAT_145a03128;
}
}   // namespace f4m_1406bf550

// @f4 0x1406bf560
namespace f4m_1406bf560 {
extern void* DAT_145a03140;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a03140.
void* FUN_1406bf560()
{
    return &DAT_145a03140;
}
}   // namespace f4m_1406bf560

// @f4 0x1406bf570
namespace f4m_1406bf570 {
extern void* DAT_145a03160;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a03160.
void* FUN_1406bf570()
{
    return &DAT_145a03160;
}
}   // namespace f4m_1406bf570

// @f4 0x1406bf580
namespace f4m_1406bf580 {
extern void* DAT_1458cd180;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1458cd180.
void* FUN_1406bf580()
{
    return &DAT_1458cd180;
}
}   // namespace f4m_1406bf580

// @f4 0x1406bf590
namespace f4m_1406bf590 {
extern void* DAT_145a03170;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a03170.
void* FUN_1406bf590()
{
    return &DAT_145a03170;
}
}   // namespace f4m_1406bf590

// @f4 0x1406bf5a0
namespace f4m_1406bf5a0 {
extern void* DAT_145a03180;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a03180.
void* FUN_1406bf5a0()
{
    return &DAT_145a03180;
}
}   // namespace f4m_1406bf5a0

// @f4 0x1406bf5b0
namespace f4m_1406bf5b0 {
extern void* DAT_145a03190;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a03190.
void* FUN_1406bf5b0()
{
    return &DAT_145a03190;
}
}   // namespace f4m_1406bf5b0

// @f4 0x1406bf5c0
namespace f4m_1406bf5c0 {
extern void* DAT_145a031a8;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a031a8.
void* FUN_1406bf5c0()
{
    return &DAT_145a031a8;
}
}   // namespace f4m_1406bf5c0

// @f4 0x1406bf5d0
namespace f4m_1406bf5d0 {
// src: reasoned name

extern unsigned char DAT_145a031b8[];

void* FUN_1406bf5d0()
{
    return DAT_145a031b8;
}
}   // namespace f4m_1406bf5d0

// @f4 0x1406bf5e0
namespace f4m_1406bf5e0 {
// src: reasoned name

extern unsigned char DAT_145a031c8[];

void* FUN_1406bf5e0()
{
    return DAT_145a031c8;
}
}   // namespace f4m_1406bf5e0

// @f4 0x1406bf5f0
namespace f4m_1406bf5f0 {
// src: reasoned name

extern unsigned char DAT_1458cea68[];

void* FUN_1406bf5f0()
{
    return DAT_1458cea68;
}
}   // namespace f4m_1406bf5f0

// @f4 0x1406bf600
namespace f4m_1406bf600 {
// src: reasoned name

extern unsigned char DAT_1458ceae8[];

void* FUN_1406bf600()
{
    return DAT_1458ceae8;
}
}   // namespace f4m_1406bf600

// @f4 0x1406bf610
namespace f4m_1406bf610 {
// src: reasoned name

extern unsigned char DAT_1459da1c8[];

void* FUN_1406bf610()
{
    return DAT_1459da1c8;
}
}   // namespace f4m_1406bf610

// @f4 0x1406bf620
namespace f4m_1406bf620 {
// src: reasoned name

extern unsigned char DAT_145a031e0[];

void* FUN_1406bf620()
{
    return DAT_145a031e0;
}
}   // namespace f4m_1406bf620

// @f4 0x1406bf630
namespace f4m_1406bf630 {
// src: reasoned name

extern unsigned char DAT_145a031f8[];

void* FUN_1406bf630()
{
    return DAT_145a031f8;
}
}   // namespace f4m_1406bf630

// @f4 0x1406bf640
namespace f4m_1406bf640 {
// src: reasoned name

extern unsigned char DAT_1458ceb98[];

void* FUN_1406bf640()
{
    return DAT_1458ceb98;
}
}   // namespace f4m_1406bf640

// @f4 0x1406bf650
namespace f4m_1406bf650 {
// src: reasoned name

extern unsigned char DAT_1458ceba8[];

void* FUN_1406bf650()
{
    return DAT_1458ceba8;
}
}   // namespace f4m_1406bf650

// @f4 0x1406bf660
namespace f4m_1406bf660 {
// src: reasoned name

extern unsigned char DAT_1458cd130[];

void* FUN_1406bf660()
{
    return DAT_1458cd130;
}
}   // namespace f4m_1406bf660

// @f4 0x1406bf670
namespace f4m_1406bf670 {
// src: reasoned name

extern unsigned char DAT_1458cd168[];

void* FUN_1406bf670()
{
    return DAT_1458cd168;
}
}   // namespace f4m_1406bf670

// @f4 0x1406bf680
namespace f4m_1406bf680 {
// src: reasoned name

extern unsigned char DAT_1458cd170[];

void* FUN_1406bf680()
{
    return DAT_1458cd170;
}
}   // namespace f4m_1406bf680

// @f4 0x1406bf690
namespace f4m_1406bf690 {
// src: reasoned name

extern unsigned char DAT_1458cd138[];

void* FUN_1406bf690()
{
    return DAT_1458cd138;
}
}   // namespace f4m_1406bf690

// @f4 0x1406bf6a0
namespace f4m_1406bf6a0 {
// src: reasoned name

extern unsigned char DAT_1458cd140[];

void* FUN_1406bf6a0()
{
    return DAT_1458cd140;
}
}   // namespace f4m_1406bf6a0

// @f4 0x1406bf6b0
namespace f4m_1406bf6b0 {
// src: reasoned name

extern unsigned char DAT_1458cd158[];

void* FUN_1406bf6b0()
{
    return DAT_1458cd158;
}
}   // namespace f4m_1406bf6b0

// @f4 0x1406bf6c0
namespace f4m_1406bf6c0 {
// src: reasoned name

extern unsigned char DAT_1458cd160[];

void* FUN_1406bf6c0()
{
    return DAT_1458cd160;
}
}   // namespace f4m_1406bf6c0

// @f4 0x1406bf6d0
namespace f4m_1406bf6d0 {
// src: reasoned name

extern unsigned char DAT_1458cd148[];

void* FUN_1406bf6d0()
{
    return DAT_1458cd148;
}
}   // namespace f4m_1406bf6d0

// @f4 0x1406bf6e0
namespace f4m_1406bf6e0 {
// src: reasoned name

extern unsigned char DAT_1458cd150[];

void* FUN_1406bf6e0()
{
    return DAT_1458cd150;
}
}   // namespace f4m_1406bf6e0

// @f4 0x1406bf6f0
namespace f4m_1406bf6f0 {
// src: reasoned name

extern unsigned char DAT_145a03208[];

void* FUN_1406bf6f0()
{
    return DAT_145a03208;
}
}   // namespace f4m_1406bf6f0

// @f4 0x1406bf700
namespace f4m_1406bf700 {
// src: reasoned name

extern unsigned char DAT_145a03218[];

void* FUN_1406bf700()
{
    return DAT_145a03218;
}
}   // namespace f4m_1406bf700

// @f4 0x1406bf710
namespace f4m_1406bf710 {
// src: reasoned name

extern unsigned char DAT_145a03228[];

void* FUN_1406bf710()
{
    return DAT_145a03228;
}
}   // namespace f4m_1406bf710

// @f4 0x1406bf720
namespace f4m_1406bf720 {
// src: reasoned name

extern unsigned char DAT_145a03238[];

void* FUN_1406bf720()
{
    return DAT_145a03238;
}
}   // namespace f4m_1406bf720

// @f4 0x1406bf730
namespace f4m_1406bf730 {
// src: reasoned name

extern unsigned char DAT_145a03248[];

void* FUN_1406bf730()
{
    return DAT_145a03248;
}
}   // namespace f4m_1406bf730

// @f4 0x1406bf740
namespace f4m_1406bf740 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1406bf740(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1406bf740

// @f4 0x1406bf750
namespace f4m_1406bf750 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1406bf750(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1406bf750

// @f4 0x1406bf760
namespace f4m_1406bf760 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1406bf760(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1406bf760

// @f4 0x1406bf770
namespace f4m_1406bf770 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1406bf770(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1406bf770

// @f4 0x1406bf780
namespace f4m_1406bf780 {
// src: RTTI .?AVBGSProcedureDoneExecState@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureDoneExecState {
public:
    virtual void FUN_1406bd200();  // vtable slot 1
    virtual void FUN_1406bf780();  // vtable slot 2
};

// Does nothing in this class.
void BGSProcedureDoneExecState::FUN_1406bf780()
{
}
}   // namespace f4m_1406bf780

// @f4 0x1406bf790
namespace f4m_1406bf790 {
typedef uint64_t (*StoredCallback1)(uint64_t);
typedef void (*StoredCallback2)(uint64_t, uint64_t);
uint64_t FUN_1406bf130();
uint64_t FUN_1406beae0(uint64_t, uint64_t);

void FUN_1406bf790(int64_t argument1)



{

  int64_t *value1;

  uint64_t value2;

  uint64_t value3;

  int64_t *value4;

  

  value1 = *(int64_t **)(argument1 + 8);

  if (value1 != (int64_t *)0x0) {

    value2 = (*reinterpret_cast<const StoredCallback1*>((*value1 + 0x28)))((uint64_t)(value1));

    value3 = FUN_1406bf130();

    value4 = (int64_t *)FUN_1406beae0((uint64_t)(value3),(uint64_t)(value2));

    if (value4 != (int64_t *)0x0) {

      (*reinterpret_cast<const StoredCallback2*>((*value4 + 0x10)))((uint64_t)(value4), (uint64_t)(value1));

    }

    *(uint64_t *)(argument1 + 8) = 0;

    return;

  }

  *(uint64_t *)(argument1 + 8) = 0;

  return;

}
}   // namespace f4m_1406bf790

// @f4 0x1406bf810
namespace f4m_1406bf810 {
class BSFixedString {
public:
    const char* data;
};

class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
    virtual void CopyFrom(const IProcedureTreeExecState* other);
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void Clear();
    virtual const BSFixedString& GetName() const;
};

struct IBSTCreator_IProcedureTreeExecState {
    virtual ~IBSTCreator_IProcedureTreeExecState();
    virtual IProcedureTreeExecState* Create() const;
    virtual void Destroy(const IProcedureTreeExecState* object) const;
};

struct FactoryManager;

extern FactoryManager& FUN_1406bf130();
extern IBSTCreator_IProcedureTreeExecState* FUN_1406beae0(FactoryManager* manager, const BSFixedString& key);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(T* ptr) : ptr(ptr) {}
        T& operator*() const { return *ptr; }
        iterator& operator++() { ++ptr; return *this; }
        bool operator!=(const iterator& rhs) const { return ptr != rhs.ptr; }
        T* ptr;
    };

    iterator begin() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->data) + this->size); }
    void Release() {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
    }
};

class BGSProcedureTreeSimultaneousExecState : public IProcedureTreeExecState {
public:
    struct ChildInfo {
        uint64_t unk00;
        IProcedureTreeExecState* execState;
    };

    // src: PC_PDB_2019 0x1406bf810
    virtual void RecycleChildren();

    BSTArray<ChildInfo, BSTArrayHeapAllocator> ChildInfoA;
};

// src: PC_PDB_2019 0x1406bf810
void BGSProcedureTreeSimultaneousExecState::RecycleChildren()
{
    for (ChildInfo& child : ChildInfoA) {
        IProcedureTreeExecState* state = child.execState;
        if (state) {
            const BSFixedString& name = state->GetName();
            IBSTCreator_IProcedureTreeExecState* creator = FUN_1406beae0(&FUN_1406bf130(), name);
            if (creator) {
                creator->Destroy(state);
            }
        }
        child.execState = 0;
    }
    ChildInfoA.Release();
}
}   // namespace f4m_1406bf810

// @f4 0x1406bf8e0
namespace f4m_1406bf8e0 {
struct Arg;

// An object with a member at +0x08.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[8];
    Member member;

    bool FUN_1406bf8e0(Arg* first, Arg* second);
};

void FUN_1406bffb0(Member* member, Arg* first, Arg** second);

// Hands both arguments to the member; always succeeds.
bool Holder::FUN_1406bf8e0(Arg* first, Arg* second)
{
    FUN_1406bffb0(&member, first, &second);
    return true;
}
}   // namespace f4m_1406bf8e0

// @f4 0x1406bf900
namespace f4m_1406bf900 {
struct Arg;

// An object with a member at +0x08.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[8];
    Member member;

    bool FUN_1406bf900(Arg* first, Arg* second);
};

void FUN_1406c0040(Member* member, Arg* first, Arg** second);

// Hands both arguments to the member; always succeeds.
bool Holder::FUN_1406bf900(Arg* first, Arg* second)
{
    FUN_1406c0040(&member, first, &second);
    return true;
}
}   // namespace f4m_1406bf900

// @f4 0x1406bf920
namespace f4m_1406bf920 {
struct Arg;

// An object with a member at +0x08.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[8];
    Member member;

    bool FUN_1406bf920(Arg* first, Arg* second);
};

void FUN_1406c00d0(Member* member, Arg* first, Arg** second);

// Hands both arguments to the member; always succeeds.
bool Holder::FUN_1406bf920(Arg* first, Arg* second)
{
    FUN_1406c00d0(&member, first, &second);
    return true;
}
}   // namespace f4m_1406bf920

// @f4 0x1406bf980
namespace f4m_1406bf980 {
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
extern void FUN_1406bfbc0(void* table, void* entries, uint32_t hash, void* entry);

void FUN_1406bf980(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t oldCap = *reinterpret_cast<uint32_t*>(base + 0x4);
    uint8_t* oldEntries = *reinterpret_cast<uint8_t**>(base + 0x198);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x10;
    uint8_t* newEntries = base + 0x18;
    *reinterpret_cast<uint32_t*>(base + 0x4) = newCap;
    *reinterpret_cast<uint32_t*>(base + 0x8) = newCap;
    *reinterpret_cast<uint8_t**>(base + 0x198) = newEntries;
    *reinterpret_cast<uint32_t*>(base + 0xc) = newCap;
    if (newEntries != nullptr && newCap != 0) {
        uint8_t* p = newEntries + 0x10;
        uint32_t n = newCap;
        do {
            *reinterpret_cast<void**>(p) = nullptr;
            p += 0x18;
            --n;
        } while (n != 0);
    }
    if (oldEntries != nullptr && oldCap != 0) {
        uint32_t n = oldCap;
        do {
            --n;
            if (*reinterpret_cast<void**>(oldEntries + 0x10) != nullptr) {
                uint32_t hash;
                FUN_141b10830(&hash, *reinterpret_cast<uint64_t*>(oldEntries), 0);
                FUN_1406bfbc0(self, *reinterpret_cast<void**>(base + 0x198), hash, oldEntries);
            }
            oldEntries += 0x18;
        } while (n != 0);
    }
}
}   // namespace f4m_1406bf980

// @f4 0x1406bfa30
namespace f4m_1406bfa30 {
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
extern void FUN_1406bfd10(void* table, void* entries, uint32_t hash, void* entry);

void FUN_1406bfa30(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t oldCap = *reinterpret_cast<uint32_t*>(base + 0x4);
    uint8_t* oldEntries = *reinterpret_cast<uint8_t**>(base + 0x1818);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x100;
    uint8_t* newEntries = base + 0x18;
    *reinterpret_cast<uint32_t*>(base + 0x4) = newCap;
    *reinterpret_cast<uint32_t*>(base + 0x8) = newCap;
    *reinterpret_cast<uint8_t**>(base + 0x1818) = newEntries;
    *reinterpret_cast<uint32_t*>(base + 0xc) = newCap;
    if (newEntries != nullptr && newCap != 0) {
        uint8_t* p = newEntries + 0x10;
        uint32_t n = newCap;
        do {
            *reinterpret_cast<void**>(p) = nullptr;
            p += 0x18;
            --n;
        } while (n != 0);
    }
    if (oldEntries != nullptr && oldCap != 0) {
        uint32_t n = oldCap;
        do {
            --n;
            if (*reinterpret_cast<void**>(oldEntries + 0x10) != nullptr) {
                uint32_t hash;
                FUN_141b10830(&hash, *reinterpret_cast<uint64_t*>(oldEntries), 0);
                FUN_1406bfd10(self, *reinterpret_cast<void**>(base + 0x1818), hash, oldEntries);
            }
            oldEntries += 0x18;
        } while (n != 0);
    }
}
}   // namespace f4m_1406bfa30

// @f4 0x1406bfae0
namespace f4m_1406bfae0 {
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
extern void FUN_1406bfe60(void* table, void* entries, uint32_t hash, void* entry);

void FUN_1406bfae0(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t oldCap = *reinterpret_cast<uint32_t*>(base + 0x4);
    uint8_t* oldEntries = *reinterpret_cast<uint8_t**>(base + 0x318);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x20;
    uint8_t* newEntries = base + 0x18;
    *reinterpret_cast<uint32_t*>(base + 0x4) = newCap;
    *reinterpret_cast<uint32_t*>(base + 0x8) = newCap;
    *reinterpret_cast<uint8_t**>(base + 0x318) = newEntries;
    *reinterpret_cast<uint32_t*>(base + 0xc) = newCap;
    if (newEntries != nullptr && newCap != 0) {
        uint8_t* p = newEntries + 0x10;
        uint32_t n = newCap;
        do {
            *reinterpret_cast<void**>(p) = nullptr;
            p += 0x18;
            --n;
        } while (n != 0);
    }
    if (oldEntries != nullptr && oldCap != 0) {
        uint32_t n = oldCap;
        do {
            --n;
            if (*reinterpret_cast<void**>(oldEntries + 0x10) != nullptr) {
                uint32_t hash;
                FUN_141b10830(&hash, *reinterpret_cast<uint64_t*>(oldEntries), 0);
                FUN_1406bfe60(self, *reinterpret_cast<void**>(base + 0x318), hash, oldEntries);
            }
            oldEntries += 0x18;
        } while (n != 0);
    }
}
}   // namespace f4m_1406bfae0

// @f4 0x1406bfbc0
namespace f4m_1406bfbc0 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* FUN_1406bec20(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_1406bfbc0(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_1406bec20(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_1406bfbc0

// @f4 0x1406bfd10
namespace f4m_1406bfd10 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* FUN_1406bec80(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_1406bfd10(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_1406bec80(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_1406bfd10

// @f4 0x1406bfe60
namespace f4m_1406bfe60 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* FUN_1406bece0(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_1406bfe60(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_1406bece0(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_1406bfe60

// @f4 0x1406bffb0
namespace f4m_1406bffb0 {
extern "C" {
void __fastcall FUN_141b10830(uint32_t* outHash, uint64_t val, uint32_t seed);
bool __fastcall FUN_1406b5a30(void* self, void* entries, uint32_t hash, const void* key, const void* val, void* functor);
void __fastcall FUN_1406bf980(void* self);
}

struct ScatterBaseNode {
    uint8_t pad00[0x198];
    void* entries;

    // src: PC_PDB_2019 0x1406bffb0
    bool FUN_1406bffb0(const uint64_t* key, const void* val);
};

bool ScatterBaseNode::FUN_1406bffb0(const uint64_t* key, const void* val) {
    uint32_t hash;
    uint8_t functor;
    FUN_141b10830(&hash, *key, 0);
    uint32_t h = hash;
    bool ok = FUN_1406b5a30(this, entries, h, key, val, &functor);
    while (!ok) {
        FUN_1406bf980(this);
        ok = FUN_1406b5a30(this, entries, h, key, val, &functor);
    }
    return ok;
}
}   // namespace f4m_1406bffb0
