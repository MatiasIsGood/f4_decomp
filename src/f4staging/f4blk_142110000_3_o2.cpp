// src/f4staging/f4blk_142110000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include "Setting.h"
#include <stdlib.h>

// @f4 0x142113000
namespace f4m_142113000 {
extern float DAT_142c5fdb0;

struct Object2_142113000 {
    uint32_t unk00;          
    uint32_t unk04;          
    uint64_t unk08;          
    uint64_t unk10;          
    uint64_t unk18;          
    uint64_t unk20;          
    uint64_t unk28;          
    uint64_t unk30;          
    void* unk38;             
    float unk40;             
    uint32_t unk44;          
    uint32_t unk48;          
    uint32_t unk4c;          
    uint32_t unk50;          
    uint32_t unk54;          
    uint32_t unk58;          
};

struct Object_142113000 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0(Object2_142113000& config, uint8_t flag, void* arg4, void* arg5) = 0;
};

void FUN_142113000(Object_142113000* __restrict self, uint8_t flag, void* ptr, void* arg4, void* arg5)
{
    Object2_142113000 config;
    config.unk00 = 0;
    config.unk28 = 0;
    config.unk30 = 0;
    config.unk08 = 0x10;
    config.unk10 = 0x2000;
    config.unk18 = 0x2000;
    config.unk20 = (uint64_t)-1;
    config.unk40 = DAT_142c5fdb0;
    config.unk38 = ptr;
    config.unk44 = 0xffffffff;
    config.unk48 = 0xffffffff;
    config.unk4c = 0xffffffff;
    config.unk50 = 0xffffffff;
    config.unk54 = 0xffffffff;
    config.unk58 = 0xffffffff;
    self->unkc0(config, flag, arg4, arg5);
}
}   // namespace f4m_142113000

// @f4 0x142113090
namespace f4m_142113090 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_142113090(void* apArg1, void* apArg2)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, apArg2, 0);
}
}   // namespace f4m_142113090

// @f4 0x1421130e0
namespace f4m_1421130e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
};

void FUN_141b42c00(void*);

void FUN_1421130e0(Object* apArg1)
{
    apArg1->m10 = 0;
    FUN_141b42c00(&apArg1->m8);
    FUN_141b42c00(apArg1);
}
}   // namespace f4m_1421130e0

// @f4 0x142113110
namespace f4m_142113110 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x100];
    void* m100; // +0x100
    Object2* m108; // +0x108
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};


void FUN_142113110(Object* apArg1)
{
    apArg1->m108->vf2();
    apArg1->m100 = 0;
}
}   // namespace f4m_142113110

// @f4 0x142113140
namespace f4m_142113140 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
};


void FUN_142113140(Object* apArg1)
{
    apArg1->m18->vf5();
}
}   // namespace f4m_142113140

// @f4 0x142113150
namespace f4m_142113150 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_142113150();
};

int BGSActionData::FUN_142113150() {
    return 0;
}
}   // namespace f4m_142113150

// @f4 0x142113160
namespace f4m_142113160 {
extern __declspec(thread) uint32_t DAT_146a8d570[8];

class BSStreamParserData;

template <typename T>
class BSStreamParser
{
    T pReadBufferA[256];
    T* pReadPosition;
    BSStreamParserData* pData;
    uint64_t StreamSizeInBytes;

    unsigned int GetDelimiterBit(unsigned int auiCharValue);
};

// src: PC_PDB_2019 0x142113160
template <>
unsigned int BSStreamParser<char>::GetDelimiterBit(unsigned int auiCharValue)
{
    return DAT_146a8d570[(auiCharValue >> 5) & 7] & (1u << (auiCharValue & 31));
}
}   // namespace f4m_142113160

// @f4 0x1421131a0
namespace f4m_1421131a0 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void* vf3(int);
};

struct Object2
{
    void* m0; // +0x0
};


void* FUN_1421131a0(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->vf3(0x14);
    return apArg2;
}
}   // namespace f4m_1421131a0

// @f4 0x1421131c0
namespace f4m_1421131c0 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void* vf3(int);
};

struct Object2
{
    void* m0; // +0x0
};


void* FUN_1421131c0(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->vf3(0x17);
    return apArg2;
}
}   // namespace f4m_1421131c0

// @f4 0x1421131e0
namespace f4m_1421131e0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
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
};


void FUN_1421131e0(Object* apArg1)
{
    apArg1->m18->vf11();
}
}   // namespace f4m_1421131e0

// @f4 0x1421131f0
namespace f4m_1421131f0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
};


void FUN_1421131f0(Object* apArg1)
{
    apArg1->m18->vf3();
}
}   // namespace f4m_1421131f0

// @f4 0x142113200
namespace f4m_142113200 {
// src: PC_PDB_2019 0x142113200
// `anonymous namespace'::BSScaleformSysMemMapper::GetPageSize() const
unsigned __int64 FUN_142113200()
{
    return 0x10000;
}
}   // namespace f4m_142113200

// @f4 0x142113210
namespace f4m_142113210 {
// src: PC_PDB_2019 0x142113210 (function name, the parameters arToken and apDelimiters)
// src: PDB 1.10.155 (class, member, method and template names, layouts and template arguments of the stand-in types;
// the parameter name auiCharValue)

// The parsers' thread-local delimiter bit table (the PDB's uiMatchTableG, src: PDB 1.10.155): one bit per character
// value, at offset 0x1570 of the thread's TLS block. The shared map does not name it, so it is bound by its address.
extern __declspec(thread) unsigned int DAT_146a8d570[2048];

class BSStreamParserData;

// src: PDB 1.10.155 (class template)
template <class T, int MAXLEN>
class DynamicMemoryManagementPol
{
};

// src: PDB 1.10.155 (class template, its base, members, Set, QLength and operator+=)
template <class T, int MAXLEN, template <class, int> class MemoryPolicy>
class BSStringT : private MemoryPolicy<T, MAXLEN>
{
public:
    bool Set(const T* apString, unsigned __int64 auiMaxLen);
    unsigned __int64 QLength() const;
    BSStringT& operator+=(const T* apString);

    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

// src: PDB 1.10.155 (class template, its constants, members and methods)
template <class T>
class BSStreamParser
{
public:
    static const T NullValueC;
    // the table's size in words for this character type (one bit per character value; our own expression)
    static const unsigned int uiDelimiterTableSizeC = (1 << (sizeof(T) * 8)) / 32;

    bool GetToken(BSStringT<T, -1, DynamicMemoryManagementPol>& arToken, const T* apDelimiters);

private:
    static const unsigned int uiMatchIndexMaskC;

    bool BufferStream();

    unsigned int GetDelimiterBit(unsigned int auiCharValue)
    {
        return DAT_146a8d570[(auiCharValue >> 5) & uiMatchIndexMaskC] & (1 << (auiCharValue & 31));
    }
    void ClearDelimiterBit(unsigned int auiCharValue)
    {
        DAT_146a8d570[(auiCharValue >> 5) & uiMatchIndexMaskC] &= ~(1 << (auiCharValue & 31));
    }
    void SetDelimiterBit(unsigned int auiCharValue)
    {
        DAT_146a8d570[(auiCharValue >> 5) & uiMatchIndexMaskC] |= 1 << (auiCharValue & 31);
    }

public:
    T pReadBufferA[256];
    T* pReadPosition;
    BSStreamParserData* pData;
    unsigned __int64 StreamSizeInBytes;
};

template <class T>
const T BSStreamParser<T>::NullValueC = 0;

template <class T>
const unsigned int BSStreamParser<T>::uiMatchIndexMaskC = BSStreamParser<T>::uiDelimiterTableSizeC - 1;

template <class T>
bool BSStreamParser<T>::GetToken(BSStringT<T, -1, DynamicMemoryManagementPol>& arToken, const T* apDelimiters)
{
    bool bFound = false;
    T cChar;

    if (pReadPosition)
    {
        // mark the delimiters in the thread's table
        const T* pMark = apDelimiters;
        if (apDelimiters)
        {
            while ((cChar = *pMark) != NullValueC)
            {
                SetDelimiterBit(cChar);
                ++pMark;
            }
        }

        while (*pReadPosition != NullValueC || BufferStream())
        {
            // skip the delimiters before a token (not inside a token carried over from the last buffer)
            while ((cChar = *pReadPosition) != NullValueC && !bFound && GetDelimiterBit(cChar))
                ++pReadPosition;

            if (cChar != NullValueC)
            {
                T* pStart = pReadPosition;
                while ((cChar = *pReadPosition) != NullValueC && !GetDelimiterBit(cChar))
                    ++pReadPosition;

                if (cChar != NullValueC)
                {
                    // the token ends at a delimiter in this buffer
                    *pReadPosition = NullValueC;
                    ++pReadPosition;
                    if (!bFound)
                        arToken.Set(pStart, 0);
                    else
                        arToken += pStart;
                    bFound = true;
                    break;
                }

                // the buffer ends inside the token: keep what was read and buffer the rest
                if (!bFound)
                    arToken.Set(pStart, 0);
                else
                    arToken += pStart;
                bFound = arToken.QLength() != 0;
            }
        }

        // clear the marks again
        if (apDelimiters)
        {
            pMark = apDelimiters;
            while ((cChar = *pMark) != NullValueC)
            {
                ClearDelimiterBit(cChar);
                ++pMark;
            }
        }
    }
    return bFound;
}

// the narrow parser's instance
template bool BSStreamParser<char>::GetToken(BSStringT<char, -1, DynamicMemoryManagementPol>& arToken,
                                             const char* apDelimiters);
}   // namespace f4m_142113210

// @f4 0x142113470
namespace f4m_142113470 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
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
};


void FUN_142113470(Object* apArg1)
{
    apArg1->m18->vf12();
}
}   // namespace f4m_142113470

// @f4 0x1421134c0
namespace f4m_1421134c0 {
extern unsigned char DAT_146577f20[];
extern void* DAT_146577f10;
void* FUN_1421120c0(void*);

void FUN_1421134c0()
{
    if (DAT_146577f10 == 0)
    {
        DAT_146577f10 = FUN_1421120c0(DAT_146577f20);
    }
}
}   // namespace f4m_1421134c0

// @f4 0x1421134f0
namespace f4m_1421134f0 {
extern unsigned char DAT_146577f20[];
extern void* DAT_146577f10;
void* FUN_1421120c0(void*);

void FUN_1421134f0()
{
    if (DAT_146577f10 == 0)
    {
        DAT_146577f10 = FUN_1421120c0(DAT_146577f20);
    }
}
}   // namespace f4m_1421134f0

// @f4 0x142113520
namespace f4m_142113520 {
// `anonymous_namespace'::BSScaleformAllocatorPaged: the singleton object (destroyed through its virtual destructor).
class Anonymous_namespace_BSScaleformAllocatorPaged {
public:
    virtual ~Anonymous_namespace_BSScaleformAllocatorPaged();
};

extern Anonymous_namespace_BSScaleformAllocatorPaged* g_146577f10;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<`anonymous_namespace'::BSScaleformAllocatorPaged,BSTSingletonSDMOpStaticBuffer>
struct Anonymous_namespace_BSScaleformAllocatorPagedSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_BSScaleformAllocatorPagedSDM::KillSDM()
{
    if (g_146577f10) {
        g_146577f10->~Anonymous_namespace_BSScaleformAllocatorPaged();
        g_146577f10 = nullptr;
    }
}
}   // namespace f4m_142113520

// @f4 0x142113550
namespace f4m_142113550 {
// `anonymous_namespace'::BSScaleformAllocatorPaged: the singleton object (destroyed through its virtual destructor).
class Anonymous_namespace_BSScaleformAllocatorPaged {
public:
    virtual ~Anonymous_namespace_BSScaleformAllocatorPaged();
};

extern Anonymous_namespace_BSScaleformAllocatorPaged* g_146577f10;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<`anonymous_namespace'::BSScaleformAllocatorPaged,BSTSingletonSDMOpStaticBuffer<`anonymous_namespace'::BSScaleformAllocatorPaged>>>
struct Anonymous_namespace_BSScaleformAllocatorPagedSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_BSScaleformAllocatorPagedSDMBase::KillSDM()
{
    if (g_146577f10) {
        g_146577f10->~Anonymous_namespace_BSScaleformAllocatorPaged();
        g_146577f10 = nullptr;
    }
}
}   // namespace f4m_142113550

// @f4 0x142113580
namespace f4m_142113580 {
// Does nothing (an empty override or callback).
void FUN_142113580()
{
}
}   // namespace f4m_142113580

// @f4 0x142113590
namespace f4m_142113590 {
extern void* DAT_142c17410;

void* FUN_142113590(void* unused, void* address, SIZE_T size)
{
    void* result = ((void* (*)(void*, SIZE_T, DWORD, DWORD))DAT_142c17410)(address, size, 0x1000, 4);
    return (result != 0) ? address : 0;
}
}   // namespace f4m_142113590

// @f4 0x1421135d0
namespace f4m_1421135d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_1421135d0()
{
}
}   // namespace f4m_1421135d0

// @f4 0x142113670
namespace f4m_142113670 {
struct Impl
{
    virtual void vf0() = 0;
    virtual void vf1() = 0;
    virtual void vf2() = 0;
    virtual void vf3() = 0;
    virtual void vf4() = 0;
    virtual void vf5() = 0;
    virtual bool ReallocInPlace(void*, unsigned __int64, unsigned __int64, unsigned __int64) = 0;
};

struct Owner
{
    void* m_vtable;
    __int64 m_f1;
    __int64 m_f2;
    Impl* m_impl;
};

// src: PC_PDB_2019 0x142113670
bool FUN_142113670(Owner* self, void* p, unsigned __int64 a, unsigned __int64 b, unsigned __int64 c)
{
    return self->m_impl->ReallocInPlace(p, a, b, c);
}
}   // namespace f4m_142113670

// @f4 0x142113680
namespace f4m_142113680 {
template <typename T>
class BSTEventSink;

template <typename T, typename Alloc>
class BSTArray {
public:
    Alloc alloc;
    BSTArrayBase base;

    uint32_t Find(const T& item) const {
        uint32_t count = base.size;
        uint32_t found = 0xFFFFFFFFu;
        for (uint32_t i = 0; i < count; ++i) {
            if (found != 0xFFFFFFFFu) {
                break;
            }
            if (((const T*)alloc.data)[i] == item) {
                found = i;
            }
        }
        return found;
    }

    uint32_t Add(const T& item) {
        BSTArrayAllocatorFunctor<Alloc> functor(&alloc);
        uint32_t idx = base.AddUninitialized(functor, alloc.capacity, sizeof(T));
        if (idx != 0xFFFFFFFFu) {
            T* slot = (T*)alloc.data + idx;
            if (slot) {
                *slot = item;
            }
        }
        return idx;
    }

    void Remove(uint32_t idx, uint32_t count) {
        uint32_t avail = base.size - idx - 1;
        uint32_t moveCount = (avail < count) ? avail : count;
        base.MoveItems(alloc.data, idx, base.size - moveCount, moveCount, sizeof(T));
        base.size -= 1;
    }
};

struct SFRendererInitializedEvent;

template <typename T>
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> sinks;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> pendingAdd;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> pendingRemove;
    uint8_t notifying;

    void RegisterSink(BSTEventSink<T>* sink);
};

template <>
void BSTEventSource<SFRendererInitializedEvent>::RegisterSink(BSTEventSink<SFRendererInitializedEvent>* sink) {
    if (!sink) {
        return;
    }
    lock.Lock();
    if (notifying > 0) {
        if (pendingAdd.Find(sink) == 0xFFFFFFFFu) {
            pendingAdd.Add(sink);
        }
    } else {
        if (sinks.Find(sink) == 0xFFFFFFFFu) {
            sinks.Add(sink);
        }
    }
    uint32_t remIdx = pendingRemove.Find(sink);
    if (remIdx != 0xFFFFFFFFu) {
        pendingRemove.Remove(remIdx, 1);
    }
    lock.Unlock();
}
}   // namespace f4m_142113680

// @f4 0x142113830
namespace f4m_142113830 {
bool FUN_142113830(void* unused, void* address)
{
    VirtualFree(address, 0, MEM_RELEASE);
    return true;
}
}   // namespace f4m_142113830

// @f4 0x142113850
namespace f4m_142113850 {
void* FUN_142113850(void* object, uint64_t size)
{
    return VirtualAlloc(nullptr, size, MEM_RESERVE, PAGE_READWRITE);
}
}   // namespace f4m_142113850

// @f4 0x142113870
namespace f4m_142113870 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int, void*);
};


void FUN_142113870(Object* apArg1, void* apArg2)
{
    apArg1->vf2(0x27, apArg2);
}
}   // namespace f4m_142113870

// @f4 0x142113880
namespace f4m_142113880 {
// src: PC_PDB_2019 0x142113880

namespace Scaleform
{
namespace Render
{
class Color
{
public:
    struct Rgb32
    {
        unsigned char Red;
        unsigned char Green;
        unsigned char Blue;
        unsigned char Alpha;
    };

    void SetColorRGB(const Color& c);

    union
    {
        Rgb32 Channels;
        unsigned long Raw;
    };
};

void Color::SetColorRGB(const Color& c)
{
    Raw = (Raw & 0xFF000000) | (c.Raw & 0x00FFFFFF);
}
}
}
}   // namespace f4m_142113880

// @f4 0x142113890
namespace f4m_142113890 {
extern __declspec(thread) unsigned DAT_146a8d570[8];

template <class Char>
class BSStreamParser {
    void SetDelimiterBit(unsigned character);
};

// src: PC_PDB_2019 0x142113890
template <>
void BSStreamParser<char>::SetDelimiterBit(unsigned character)
{
    DAT_146a8d570[(character >> 5) & 7] |= 1u << (character & 31);
}
}   // namespace f4m_142113890

// @f4 0x1421138d0
namespace f4m_1421138d0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int, void*);
};


void FUN_1421138d0(Object* apArg1, void* apArg2)
{
    apArg1->vf2(0x14, apArg2);
}
}   // namespace f4m_1421138d0

// @f4 0x1421138e0
namespace f4m_1421138e0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int, void*);
};


void FUN_1421138e0(Object* apArg1, void* apArg2)
{
    apArg1->vf2(0x17, apArg2);
}
}   // namespace f4m_1421138e0

// @f4 0x1421138f0
namespace f4m_1421138f0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int, void*);
};


void FUN_1421138f0(Object* apArg1, void* apArg2)
{
    apArg1->vf2(0xe, apArg2);
}
}   // namespace f4m_1421138f0

// @f4 0x142113900
namespace f4m_142113900 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int, void*);
};


void FUN_142113900(Object* apArg1, void* apArg2)
{
    apArg1->vf2(1, apArg2);
}
}   // namespace f4m_142113900

// @f4 0x142113910
namespace f4m_142113910 {
// Empty stub: returns immediately without touching any state.
void FUN_142113910() {
}
}   // namespace f4m_142113910

// @f4 0x142113920
namespace f4m_142113920 {
bool FUN_142113920(void* object, void* address, SIZE_T size)
{
    return VirtualFree(address, size, MEM_DECOMMIT) == 1;
}
}   // namespace f4m_142113920

// @f4 0x142113950
namespace f4m_142113950 {
void FUN_1400244d0(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

void FUN_14204f220(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void FUN_142113950(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    FUN_1400244d0(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(sink);
        if (found != 0xFFFFFFFF)
            FUN_14204f220(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_142113950

// @f4 0x142113b00
namespace f4m_142113b00 {
extern SettingT<INISettingCollection> fDefaultGamepadCursorSpeed_G;

class InputEvent;
class BSInputEventReceiver {
public:
    virtual void PerformInputProcessing(const InputEvent* apEvent) = 0;
    uint32_t m_receiverId;
    BSInputEventReceiver() : m_receiverId(0xffffffff) {}
};

class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
    virtual bool ShouldHandleEvent(const InputEvent* apEvent);
    virtual void OnKinectEvent(const InputEvent* apEvent);
    virtual void OnDeviceConnectEvent(const InputEvent* apEvent);
    virtual void OnThumbstickEvent(const InputEvent* apEvent);
    virtual void OnCursorMoveEvent(const InputEvent* apEvent);
    virtual void OnMouseMoveEvent(const InputEvent* apEvent);
    virtual void OnCharacterEvent(const InputEvent* apEvent);
    virtual void OnButtonEvent(const InputEvent* apEvent);

    bool m_inputEventHandlingEnabled;
    BSInputEventUser() : m_inputEventHandlingEnabled(true) {}
};

class BSInputEventSingleUser : public BSInputEventReceiver, public BSInputEventUser {
public:
    virtual void PerformInputProcessing(const InputEvent* apEvent);
};

class MenuCursor;
extern "C" MenuCursor* DAT_145a67210;

struct BSTSingletonSDMOpStaticBuffer {};

template <class T, class Op>
struct BSTSingletonSDM {
    uint8_t pad;
    BSTSingletonSDM() {
        DAT_145a67210 = static_cast<T*>(this);
    }
};

class MenuCursor :
    public BSTSingletonSDM<MenuCursor, BSTSingletonSDMOpStaticBuffer>,
    public BSInputEventSingleUser
{
public:
    int iCursorPosX;
    int iCursorPosY;
    int iMinCursorX;
    int iMinCursorY;
    int iMaxCursorX;
    int iMaxCursorY;
    float fLeftConstraintPct;
    float fRightConstraintPct;
    float fTopConstraintPct;
    float fBottomConstraintPct;
    float fGamepadCursorSpeed;
    unsigned int uiRegisteredCursors;
    bool bForceOSCursorPos;
    bool _AllowGamepadCursorOverride;

    MenuCursor();
    virtual ~MenuCursor();
};

// src: PC_PDB_2019 0x142113b00
MenuCursor::MenuCursor()
    : iCursorPosX(0),
      iCursorPosY(0),
      iMinCursorX(0),
      iMinCursorY(0),
      iMaxCursorX(0),
      iMaxCursorY(0),
      fLeftConstraintPct(0.0f),
      fRightConstraintPct(0.0f),
      fTopConstraintPct(0.0f),
      fBottomConstraintPct(0.0f),
      fGamepadCursorSpeed(fDefaultGamepadCursorSpeed_G.uValue.f),
      _AllowGamepadCursorOverride(false)
{
}
}   // namespace f4m_142113b00

// @f4 0x142113b70
namespace f4m_142113b70 {
struct MenuCursor;

struct MenuCursor
{
    void CenterCursor();

    uint8_t unknown000[0x2c];
    int iMinCursorX;
    int iMinCursorY;
    int iMaxCursorX;
    int iMaxCursorY;
    float fLeftConstraintPct;
    float fRightConstraintPct;
    float fTopConstraintPct;
    float fBottomConstraintPct;
};

void FUN_1421140d0(MenuCursor*, int, int);  // MenuCursor::SetCursorPos (src: PDB 1.10.155)

// src: PDB 1.10.155 (function name, class names, member names)
void MenuCursor::CenterCursor()
{
    float amount;
    float scale;

    amount = (float)(this->iMaxCursorY - this->iMinCursorY);
    scale = (float)(this->iMaxCursorX - this->iMinCursorX);
    FUN_1421140d0(this, ((int)((float)this->iMaxCursorX - scale * this->fRightConstraintPct) + (int)(scale * this->fLeftConstraintPct + (float)this->iMinCursorX)) / 2, ((int)((float)this->iMaxCursorY - amount * this->fBottomConstraintPct) + (int)(amount * this->fTopConstraintPct + (float)this->iMinCursorY)) / 2);
}
}   // namespace f4m_142113b70

// @f4 0x142113c20
namespace f4m_142113c20 {
struct Object_142113c20
{
    void FUN_142113c20(uint32_t a, uint32_t b, uint32_t c, uint32_t d);
    void FUN_142113b70(); // applies the settings

    uint8_t  unk00[0x2C];
    uint32_t unk2C; // 0x2C
    uint32_t unk30; // 0x30
    uint32_t unk34; // 0x34
    uint32_t unk38; // 0x38
};

// Stores the four settings and applies them.
void Object_142113c20::FUN_142113c20(uint32_t a, uint32_t b, uint32_t c, uint32_t d)
{
    unk2C = a;
    unk30 = b;
    unk38 = d;
    unk34 = c;
    FUN_142113b70();
}
}   // namespace f4m_142113c20

// @f4 0x142113c40
namespace f4m_142113c40 {
class BSFixedString;  // src: PDB 1.10.155

namespace Scaleform {
namespace GFx {
class Event {
public:
    enum EventType { MouseMove = 1 };  // src: PDB 1.10.155
};
class MouseEvent : public Event {};
}  // namespace GFx
}  // namespace Scaleform

class BSGFxEventBuffer {  // src: PDB 1.10.155
public:
    Scaleform::GFx::MouseEvent* GetMouseEvent(Scaleform::GFx::Event::EventType eventType, unsigned int arg2, int cursorX, int cursorY, float arg5, unsigned int arg6);
};

extern "C" BSGFxEventBuffer* DAT_145aa46f8;  // BSGFxEventBuffer::pinstanceS

namespace InterfaceStrings {  // src: PDB 1.10.155
const BSFixedString& QTopMenu();  // src: PC_PDB_2019 0x14204c750
}  // namespace InterfaceStrings

class BSUIScaleformData {  // src: PDB 1.10.155
public:
    static void SendUIScaleformEvent(const BSFixedString& eventName, Scaleform::GFx::Event* event);  // src: PC_PDB_2019 0x14204fd90
};

class MenuCursor {  // src: PDB 1.10.155
public:
    void RefreshCursorPos();  // src: PC_PDB_2019 0x142113c40

private:
    char _pad0[0x24];
    int iCursorPosX;                 // 0x24
    int iCursorPosY;                 // 0x28
    int iMinCursorX;                 // 0x2c
    int iMinCursorY;                 // 0x30
    int iMaxCursorX;                 // 0x34
    int iMaxCursorY;                 // 0x38
    float fLeftConstraintPct;        // 0x3c
    float fRightConstraintPct;       // 0x40
    float fTopConstraintPct;         // 0x44
    float fBottomConstraintPct;      // 0x48
    float fGamepadCursorSpeed;       // 0x4c
    unsigned int uiRegisteredCursors;  // 0x50
    bool bForceOSCursorPos;          // 0x54
    bool _AllowGamepadCursorOverride;  // 0x55
};

void MenuCursor::RefreshCursorPos()
{
    if (uiRegisteredCursors > 0) {
        Scaleform::GFx::MouseEvent* mouseEvent = DAT_145aa46f8->GetMouseEvent(
            Scaleform::GFx::Event::MouseMove, 0, iCursorPosX, iCursorPosY, 0.0f, 0);
        BSUIScaleformData::SendUIScaleformEvent(InterfaceStrings::QTopMenu(), mouseEvent);
    }
}
}   // namespace f4m_142113c40

// @f4 0x142113cb0
namespace f4m_142113cb0 {
// An object with a byte flag at +0x54.  src: reasoned name
struct Object {
    char unknown000[0x54];
    uint8_t flag;

    void FUN_142113cb0();
};

void FUN_1421140d0(Object* object);

// Runs the shared step, then sets the flag to 1.
void Object::FUN_142113cb0()
{
    FUN_1421140d0(this);
    flag = 1;
}
}   // namespace f4m_142113cb0

// @f4 0x142113cd0
namespace f4m_142113cd0 {
extern "C" void FUN_1421140d0(void* self, int32_t x, int32_t y);

struct FUN_142113cd0_Struct {
    uint8_t unk00[0x2c];
    int32_t unk2c;
    int32_t unk30;
    int32_t unk34;
    int32_t unk38;
    uint8_t unk3c[0x18];
    uint8_t unk54;
};

extern "C" void FUN_142113cd0(FUN_142113cd0_Struct* self)
{
    int32_t y = (self->unk38 + self->unk30) / 2;
    int32_t x = (self->unk34 + self->unk2c) / 2;
    FUN_1421140d0(self, x, y);
    self->unk54 = 1;
}
}   // namespace f4m_142113cd0

// @f4 0x142113d10
namespace f4m_142113d10 {
struct Object;
struct Arg1;
struct Arg2;
struct Arg3;
struct Arg4;

struct Object
{
	char pad00[0x3c];
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
};

struct Arg1
{
	unsigned int u0;
};

struct Arg2
{
	unsigned int u0;
};

struct Arg3
{
	unsigned int u0;
};

struct Arg4
{
	unsigned int u0;
};



Arg4* FUN_142113d10(Object* apThis, Arg1* apArg1, Arg2* apArg2, Arg3* apArg3, Arg4* apArg4)
{
	apArg1->u0 = apThis->u3c;
	apArg2->u0 = apThis->u40;
	apArg3->u0 = apThis->u44;
	apArg4->u0 = apThis->u48;
	return apArg4;
}
}   // namespace f4m_142113d10

// @f4 0x142113d40
namespace f4m_142113d40 {
uint64_t FUN_1421140d0(float, uint32_t, uint32_t);

uint64_t FUN_142113d40(uint64_t arg1, float arg2, float arg3, float arg4, float arg5)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x28);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x24);
    *reinterpret_cast<float*>(arg1 + 0x3c) = arg2;
    *reinterpret_cast<float*>(arg1 + 0x40) = arg3;
    *reinterpret_cast<float*>(arg1 + 0x44) = arg4;
    *reinterpret_cast<float*>(arg1 + 0x48) = arg5;
    return FUN_1421140d0(arg5, value2, value1);
}
}   // namespace f4m_142113d40

// @f4 0x142113d70
namespace f4m_142113d70 {
struct MenuCursor;

struct MenuCursor
{
    void SetCursorConstraintsRaw(uint32_t, uint32_t, uint32_t, uint32_t);

    uint8_t unknown000[0x24];
    int iCursorPosX;
    int iCursorPosY;
    int iMinCursorX;
    int iMinCursorY;
    int iMaxCursorX;
    int iMaxCursorY;
    float fLeftConstraintPct;
    float fRightConstraintPct;
    float fTopConstraintPct;
    float fBottomConstraintPct;
};

void FUN_1421140d0(MenuCursor*, int, int);  // MenuCursor::SetCursorPos (src: PDB 1.10.155)

// src: PDB 1.10.155 (function name, parameter names, class names, member names)
void MenuCursor::SetCursorConstraintsRaw(uint32_t tLX, uint32_t tLY, uint32_t width, uint32_t height)
{
    float amount;

    amount = 1.0f / (float)(this->iMaxCursorX - this->iMinCursorX);
    this->fLeftConstraintPct = (float)(tLX - this->iMinCursorX) * amount;
    this->fRightConstraintPct = (float)(this->iMaxCursorX - tLX - width) * amount;
    amount = 1.0f / (float)(this->iMaxCursorY - this->iMinCursorY);
    this->fTopConstraintPct = (float)(tLY - this->iMinCursorY) * amount;
    this->fBottomConstraintPct = (float)(this->iMaxCursorY - tLY - height) * amount;
    FUN_1421140d0(this, this->iCursorPosX, this->iCursorPosY);
}
}   // namespace f4m_142113d70

// @f4 0x142113e30
namespace f4m_142113e30 {
#pragma pack(push, 1)
struct Object
{
	char pad00[0x3c];
	unsigned __int64 u3c;
	unsigned __int64 u44;
};
#pragma pack(pop)

void FUN_142113e30(Object* apThis)
{
	apThis->u3c = 0;
	apThis->u44 = 0;
}
}   // namespace f4m_142113e30

// @f4 0x142113e50
namespace f4m_142113e50 {
struct FixedString142113e50 {
    const char* data;
};

// The function-local static BSFixedString "Cursor" and its guard bits.
extern FixedString142113e50 DAT_145a69010;
extern uint32_t DAT_145a69018;
// BSFixedString constructor from a C string.
void FUN_141b41d40(FixedString142113e50* string, const char* text);
// At-exit destructor of the static string.
void DAT_142bd12e0();
int FUN_142936bcc(void (*function)());

// An input event; slot 2 returns its user-event name.
struct InputEvent142113e50 {
    virtual void Slot0();
    virtual void Slot1();
    virtual const FixedString142113e50* GetUserEvent();
    char pad08[8];
    uint32_t eventType;  // 10
};

struct MenuCursor142113e50 {
    bool FUN_142113e50(InputEvent142113e50* event);
};

// src: RTTI - MenuCursor, virtual function slot 1: handle mouse-move events (type 2) and the "Cursor" user event.
bool MenuCursor142113e50::FUN_142113e50(InputEvent142113e50* event)
{
    if (event->eventType != 2)
    {
        if ((DAT_145a69018 & 1) == 0)
        {
            DAT_145a69018 |= 1;
            FUN_141b41d40(&DAT_145a69010, "Cursor");
            FUN_142936bcc(DAT_142bd12e0);
        }
        if (event->GetUserEvent()->data != DAT_145a69010.data)
        {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_142113e50

// @f4 0x142113ec0
namespace f4m_142113ec0 {
class MenuCursor;
class BSInputDeviceManager;

extern BSInputDeviceManager* DAT_145a5f668;  // the input device manager
extern int DAT_143867468;                    // the dead zone, in pixels, for cursor moves

bool FUN_141b2bf70(BSInputDeviceManager* manager);         // whether the manager's test passes (cursor moves are filtered)
void FUN_1421140d0(MenuCursor* cursor, int x, int y);      // moves the cursor to the position

// src: reasoned layout from this function: the mouse-move event (its position at +0x38)
struct CursorMouseMoveEvent {
    uint8_t unk00[0x38];
    int x;  // 38
    int y;  // 3C
};

// src: RTTI (.?AVMenuCursor@@: its BSInputEventUser part is at +0x10); fields from this function
struct MenuCursorInputView {
    void* vtable;          // MenuCursor + 10
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    int x;                 // 14 (MenuCursor + 24)
    int y;                 // 18 (MenuCursor + 28)
    uint8_t unk1C[0x45 - 0x1c];
    bool filterSmallMoves; // 45 (MenuCursor + 55)
};

// src: modding community (BSInputEventUser::OnMouseMoveEvent, slot 5) and RTTI (MenuCursor). Moves the cursor to
// the event's position unless the move is filtered and stays within the dead zone on both axes.
void OnMouseMoveEvent(MenuCursorInputView* input, CursorMouseMoveEvent* event)
{
    if (FUN_141b2bf70(DAT_145a5f668)) {
        if (!input->filterSmallMoves) {
            return;
        }
        if (abs(event->x - input->x) <= DAT_143867468 && abs(event->y - input->y) <= DAT_143867468) {
            return;
        }
    }
    FUN_1421140d0(reinterpret_cast<MenuCursor*>(reinterpret_cast<char*>(input) - 0x10), event->x, event->y);
}
}   // namespace f4m_142113ec0

// @f4 0x142113f30
namespace f4m_142113f30 {
extern float DAT_143867480;     // mouse dead zone
extern float DAT_145b5b6d0;     // mouse scale

struct MouseEvent_142113f30
{
    char pad00[0x38];
    float deltaX;               // 0x38
    float deltaY;               // 0x3C
};

class MenuCursor;

// src: RTTI
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser() {}
    void FUN_142113f30(const MouseEvent_142113f30* event);

    uint64_t pad08;
    char pad10[4];
    int32_t x;                      // 0x14 (MenuCursor 0x24)
    int32_t y;                      // 0x18 (MenuCursor 0x28)
};

// src: RTTI
class MenuCursor
{
public:
    virtual ~MenuCursor() {}

    char pad08[8];
    BSInputEventUser inputUser;     // 0x10 (x/y live at 0x24/0x28)
    char pad30[0x4c - 0x30];
    float sensitivity;              // 0x4C

protected:
    void SetCursorPos(int x, int y);
    friend class BSInputEventUser;
};

void BSInputEventUser::FUN_142113f30(const MouseEvent_142113f30* event)
{
    MenuCursor* cursor = (MenuCursor*)((char*)this - 0x10);
    float dx = event->deltaX;
    float dy = -event->deltaY;
    if (!((dx < 0.0f ? -dx : dx) >= DAT_143867480))
        dx = 0.0f;
    if (!((dy < 0.0f ? -dy : dy) >= DAT_143867480))
        dy = 0.0f;
    float newX = DAT_145b5b6d0 * dx * cursor->sensitivity + (float)x;
    float newY = DAT_145b5b6d0 * dy * cursor->sensitivity + (float)y;
    cursor->SetCursorPos((int)newX, (int)newY);
}
}   // namespace f4m_142113f30

// @f4 0x142113fc0
namespace f4m_142113fc0 {
extern "C" void* DAT_145aa46f8;
extern "C" void* FUN_14211ce70(void* a, int b, int c, int d, int e, float f, int g);
extern "C" void* FUN_14204c750();
extern "C" void FUN_14204fd90(void* a, void* b);

struct Cls_142113fc0 {
    uint8_t unk00[0x24];
    int unk24;
    int unk28;
    uint8_t unk2c[0x24];
    int unk50;
};

extern "C" void FUN_142113fc0(Cls_142113fc0* self)
{
    if (++self->unk50 == 0) {
        return;
    }
    int eax = self->unk28;
    int r9d = self->unk24;
    void* rcx = DAT_145aa46f8;
    void* rbx = FUN_14211ce70(rcx, 1, 0, r9d, eax, 0.0f, 0);
    void* rax = FUN_14204c750();
    FUN_14204fd90(rax, rbx);
}
}   // namespace f4m_142113fc0
