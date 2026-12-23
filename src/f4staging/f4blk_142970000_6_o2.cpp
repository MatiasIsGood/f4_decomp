// src/f4staging/f4blk_142970000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x142976030
namespace f4m_142976030 {
struct BSFixedString_142976030 {
    const char* data;
};

extern "C" const char* __fastcall FUN_141b41fe0(const BSFixedString_142976030* s);

struct NiString_142976030 {
    const char* m_kHandle;

    __forceinline int Compare(const char* s2) const {
        if (!s2) {
            if (!m_kHandle) return 0;
            return *m_kHandle;
        }
        if (!m_kHandle) {
            return -static_cast<int>(*s2);
        }
        return strcmp(m_kHandle, s2);
    }
};

// Compares an NiString and a BSFixedString using nullable C-string ordering.
// src: PC_PDB_2019 0x142976030
bool CompareNiFixed_142976030(const NiString_142976030& a, const BSFixedString_142976030& b) {
    return a.Compare(FUN_141b41fe0(&b)) <= 0;
}
}   // namespace f4m_142976030

// @f4 0x142976120
namespace f4m_142976120 {
struct BSFixedString_142976120 {
    const char* data;
};

extern "C" const char* __fastcall FUN_141b41fe0(const BSFixedString_142976120* s);

struct NiString_142976120 {
    const char* m_kHandle;

    __forceinline int Compare(const char* s2) const {
        if (!s2) {
            if (!m_kHandle) return 0;
            return *m_kHandle;
        }
        if (!m_kHandle) {
            return -static_cast<int>(*s2);
        }
        return strcmp(m_kHandle, s2);
    }
};

// Compares an NiString and a BSFixedString using nullable C-string ordering.
// src: PC_PDB_2019 0x142976120
bool CompareFixedNi_142976120(const BSFixedString_142976120& a, const NiString_142976120& b) {
    return b.Compare(FUN_141b41fe0(&a)) >= 0;
}
}   // namespace f4m_142976120

// @f4 0x142976270
namespace f4m_142976270 {
// src: REASONED

// The fixed string is not in the shared headers; only the accessor this comparison calls is declared.
struct BSFixedString_142976270
{
    const char* data;  // 0x00
};

const char* FUN_141b41fe0(const BSFixedString_142976270* fixedString);

struct Name_142976270
{
    bool FUN_142976270(const BSFixedString_142976270& other) const;

    const char* text;  // 0x00
};

// Whether this name sorts at or after the other; either string may be null and sorts as empty.
bool Name_142976270::FUN_142976270(const BSFixedString_142976270& other) const
{
    const char* b = FUN_141b41fe0(&other);

    int result;
    if (b == 0)
    {
        if (text == 0)
            result = 0;
        else
            result = (int)(signed char)*text;
    }
    else if (text == 0)
    {
        result = -(int)(signed char)*b;
    }
    else
    {
        result = strcmp(text, b);
    }

    return result >= 0;
}
}   // namespace f4m_142976270

// @f4 0x142976360
namespace f4m_142976360 {
struct BSFixedString_142976360 {
    const char* data;
};

extern "C" const char* __fastcall FUN_141b41fe0(const BSFixedString_142976360* s);

struct NiString_142976360 {
    const char* m_kHandle;

    __forceinline int Compare(const char* s2) const {
        if (!s2) {
            if (!m_kHandle) return 0;
            return *m_kHandle;
        }
        if (!m_kHandle) {
            return -static_cast<int>(*s2);
        }
        return strcmp(m_kHandle, s2);
    }
};

// Compares an NiString and a BSFixedString using nullable C-string ordering.
// src: PC_PDB_2019 0x142976360
bool CompareFixedNi_142976360(const BSFixedString_142976360& a, const NiString_142976360& b) {
    return b.Compare(FUN_141b41fe0(&a)) <= 0;
}
}   // namespace f4m_142976360

// @f4 0x142976490
namespace f4m_142976490 {
struct BSFixedString_142976490 {
    const char* data;
};

extern "C" const char* __fastcall FUN_141b41fe0(const BSFixedString_142976490* s);

struct NiString_142976490 {
    const char* m_kHandle;

    __forceinline int Compare(const char* s2) const {
        if (!s2) {
            if (!m_kHandle) return 0;
            return *m_kHandle;
        }
        if (!m_kHandle) {
            return -static_cast<int>(*s2);
        }
        return strcmp(m_kHandle, s2);
    }
};

// Compares an NiString and a BSFixedString using nullable C-string ordering.
// src: PC_PDB_2019 0x142976490
bool CompareFixedNi_142976490(const BSFixedString_142976490& a, const NiString_142976490& b) {
    return b.Compare(FUN_141b41fe0(&a)) == 0;
}
}   // namespace f4m_142976490

// @f4 0x1429765f0
namespace f4m_1429765f0 {
uint64_t FUN_141bb0890();
uint64_t FUN_141bb15e0(uint64_t, uint64_t);
class DispatchInterface1429765f0_47 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1429765f0_2b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern uint64_t DAT_145c08f08;

uint32_t FUN_1429765f0(uint64_t arg1, uint64_t arg2)
{
    FUN_141bb0890();
    const uint64_t value211 = *reinterpret_cast<const uint64_t*>(arg2 + 0x148);
    if (!(value211 == 0)) {
        const uint64_t value331 = DAT_145c08f08;
        const uint64_t value401 = *reinterpret_cast<const uint64_t*>(value331);
        reinterpret_cast<DispatchInterface1429765f0_2b*>(value331)->Invoke(value211);
    }
    const uint64_t value491 = *reinterpret_cast<const uint64_t*>(arg1 + 0x148);
    if (!(value491 == 0)) {
        const uint64_t value611 = DAT_145c08f08;
        const uint64_t value681 = *reinterpret_cast<const uint64_t*>(value611);
        reinterpret_cast<DispatchInterface1429765f0_47*>(value611)->Invoke(value491);
    }
    const uint64_t value771 = *reinterpret_cast<const uint64_t*>(arg1 + 0x148);
    FUN_141bb15e0(arg2, value771);
    const uint16_t value921 = *reinterpret_cast<const uint16_t*>(arg1 + 0x160);
    *reinterpret_cast<uint16_t*>(arg2 + 0x160) = static_cast<uint16_t>(static_cast<uint32_t>(value921));
    const uint16_t value1061 = *reinterpret_cast<const uint16_t*>(arg1 + 0x162);
    *reinterpret_cast<uint16_t*>(arg2 + 0x162) = static_cast<uint16_t>(static_cast<uint32_t>(value1061));
    return static_cast<uint32_t>(value1061);
}
}   // namespace f4m_1429765f0

// @f4 0x142976680
namespace f4m_142976680 {
class BSGeometry
{
public:
    virtual ~BSGeometry();

protected:
    BSGeometry(void* apRendererData, unsigned __int64 auiVertexDesc);

public:
    char geometryState[0x150];
    unsigned char ucType;
};

class BSLines : public BSGeometry
{
public:
    BSLines(void* apRendererData, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiLineCount);
    virtual ~BSLines();

    unsigned short usLineCount;
    unsigned short usVertexCount;
};

// src: PC_PDB_2019 0x142976680
BSLines::BSLines(void* apRendererData, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiLineCount)
    : BSGeometry(apRendererData, auiVertexDesc),
      usLineCount((unsigned short)auiLineCount),
      usVertexCount((unsigned short)auiVertexCount)
{
    ucType = 12;
}
}   // namespace f4m_142976680

// @f4 0x1429766d0
namespace f4m_1429766d0 {
// src: RTTI and the vftable ??_7BSLines@@6B@ in the executable identify this as
// the default constructor of BSLines, built on the engine's shared base helper.
class BSLines;

extern "C" void* FUN_141bb0bc0(const void* obj);

struct BaseHelper {
    BaseHelper(void* self);
};

// The leading bytes hold the vftable pointer; declared member offsets therefore
// run eight bytes behind their positions in the complete object.
class BSLines : public BaseHelper {
public:
    BSLines();
    virtual void Unk00();

    char pad0[0x150];
    uint8_t state;          // 0x158
    char pad1[7];
    uint32_t count;         // 0x160
};

inline BaseHelper::BaseHelper(void* self)
{
    FUN_141bb0bc0(self);
}

BSLines::BSLines() : BaseHelper(this)
{
    state = 0xc;
    memset(&count, 0, sizeof(count));
}
}   // namespace f4m_1429766d0

// @f4 0x142976710
namespace f4m_142976710 {
extern "C" void* DAT_1430a30f8;
extern "C" void* DAT_145c08f08;
extern "C" void FUN_141bb15e0(void* self, void* ptr);
extern "C" void FUN_141bb0ca0(void* self);

extern "C" void FUN_142976710(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* ptr = *reinterpret_cast<void**>(p + 0x148);
    *reinterpret_cast<void**>(p) = &DAT_1430a30f8;
    if (ptr != nullptr) {
        void* mgr = DAT_145c08f08;
        void** vtable = *reinterpret_cast<void***>(mgr);
        typedef void (*FreeFunc)(void*, void*);
        FreeFunc func = reinterpret_cast<FreeFunc>(vtable[0x17]);
        func(mgr, ptr);
        FUN_141bb15e0(self, nullptr);
    }
    FUN_141bb0ca0(self);
}
}   // namespace f4m_142976710

// @f4 0x142976760
namespace f4m_142976760 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x140];
    void* m148; // +0x148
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
    virtual void* vf23(void*);
};

extern Object2* DAT_145c08f08;
extern int DAT_1438cce00;
extern unsigned char DAT_1430a30f8[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, Object*, unsigned char);
void* FUN_141b0f450(void*, void*);
void* FUN_141bb0ca0(Object*);
void* FUN_141bb15e0(Object*, int);

Object* FUN_142976760(Object* apArg1, int apArg2)
{
    void* value = apArg1->m148;
    apArg1->m0 = DAT_1430a30f8;
    if (value != 0)
    {
        DAT_145c08f08->vf23(value);
        FUN_141bb15e0(apArg1, 0);
    }
    FUN_141bb0ca0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_142976760

// @f4 0x1429767f0
namespace f4m_1429767f0 {
struct NiRTTI;
extern const NiRTTI DAT_1467362a8;

class BSLines {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSLines::GetRTTI() const
{
    return &DAT_1467362a8;
}
}   // namespace f4m_1429767f0

// @f4 0x142976800
namespace f4m_142976800 {
class BSLines;

BSLines* FUN_142976800(BSLines* self)
{
    return self;
}
}   // namespace f4m_142976800

// @f4 0x142976910
namespace f4m_142976910 {
class BSDynamicLines;
class BSGeometry;
class NiCloningProcess;
void * NiMalloc(unsigned __int64);
void NiFree(void *);
class BSDynamicLines {
public:
    void CopyMembers(BSDynamicLines * pkDest, NiCloningProcess & kCloning);
};
class BSGeometry {
public:
    void CopyMembers(BSGeometry *, NiCloningProcess &);
};

extern int64_t * DAT_145c08f08;

uint8_t FUN_141bb15e0(uint8_t *, uint64_t);

// src: PC_PDB_2019 0x142976910
void BSDynamicLines::CopyMembers(BSDynamicLines * pkDest, NiCloningProcess & kCloning)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)pkDest;
    uint8_t * a2 = (uint8_t *)&kCloning;
    uint32_t v1;
    uint8_t *v2;

    ((BSGeometry *)((uint8_t *)self))->CopyMembers((BSGeometry *)((uint8_t *)a1), *(NiCloningProcess *)(a2));
    if (*(int64_t *)(a1 + 0x148) != 0) {
        (*(void (**)(int64_t *, int64_t))(*DAT_145c08f08 + 0x58))(DAT_145c08f08,*(int64_t *)(a1 + 0x148));
    }
    if (*(int64_t *)(self + 0x148) != 0) {
        (*(void (**)(int64_t *, int64_t))(*DAT_145c08f08 + 0x50))(DAT_145c08f08,*(int64_t *)(self + 0x148));
    }
    FUN_141bb15e0(a1,*(uint64_t *)(self + 0x148));
    *(uint16_t *)(a1 + 0x160) = *(uint16_t *)(self + 0x160);
    *(uint16_t *)(a1 + 0x162) = *(uint16_t *)(self + 0x162);
    v1 = *(uint32_t *)(self + 0x170);
    if (v1 != *(uint32_t *)(a1 + 0x170)) {
        NiFree((void *)(*(uint8_t **)(a1 + 0x180)));
        v2 = ((uint8_t *)(NiMalloc((uint64_t)v1)));
        *(uint8_t **)(a1 + 0x180) = v2;
    }
    *(uint32_t *)(a1 + 0x170) = v1;

    memcpy_s(*(uint8_t **)(a1 + 0x180),(uint64_t)*(uint32_t *)(self + 0x170),*(uint8_t **)(self + 0x180), (uint64_t)*(uint32_t *)(self + 0x170));
    return;
}
}   // namespace f4m_142976910

// @f4 0x1429769f0
namespace f4m_1429769f0 {
class NiStream;

class NiBinaryStream
{
public:
    void* vtable;
    uint64_t position; // src: PDB 1.10.155 -- m_uiAbsoluteCurrentPos at +8
};

class NiStream
{
public:
    uint8_t pad0[0x398];
    NiBinaryStream* inputStream; // src: PDB 1.10.155 -- m_pkIstr
};

class BSGeometry
{
public:
    virtual void LoadBinary(NiStream& kStream);
    uint64_t GetVertexDesc() const;
    void SetRendererData(void* data);
};

class BSDynamicLines : public BSGeometry
{
public:
    virtual void LoadBinary(NiStream& kStream); // src: PC_PDB_2019 0x1429769f0
    uint8_t pad8[0x158];
    uint16_t usVertexCount; // src: PDB 1.10.155
    uint16_t usLineCount; // src: PDB 1.10.155
    uint8_t pad164[0xc];
    union
    {
        volatile uint32_t uiDynamicDataSize; // src: PDB 1.10.155
        uint32_t uiDynamicDataSizeCurrent;
    };
    uint8_t pad174[0xc];
    void* pDynamicData; // src: PDB 1.10.155
};

struct IRendererResourceManager
{
    void** vtable;
};

extern unsigned __int64 DAT_145c08f08;

void* NiMalloc(uint64_t size); // src: PDB 1.10.155 -- _NiMalloc
void NiFree(void* ptr); // src: PDB 1.10.155 -- _NiAlignedFree
void FUN_141bb15e0(BSDynamicLines* obj, void* data); // BSGeometry::SetRendererData

typedef void* (__fastcall* CreateLineShapeFn)(IRendererResourceManager*, NiStream&, uint64_t, uint32_t, uint32_t);
typedef uint64_t (__fastcall* ReadFn)(NiBinaryStream*, void*, uint64_t);

// src: PC_PDB_2019 0x1429769f0
void BSDynamicLines::LoadBinary(NiStream& kStream)
{
    BSGeometry::LoadBinary(kStream);

    NiBinaryStream* stream = kStream.inputStream;
    uint64_t read = ((ReadFn)((void**)stream->vtable)[5])(stream, (void*)&uiDynamicDataSize, 4);
    stream->position += read;

    uint32_t size = uiDynamicDataSize;
    if (size != uiDynamicDataSizeCurrent)
    {
        NiFree(pDynamicData);
        pDynamicData = NiMalloc(size);
    }

    void* data = pDynamicData;
    uiDynamicDataSize = size;

    stream = kStream.inputStream;
    read = ((ReadFn)((void**)stream->vtable)[5])(stream, data, size);
    stream->position += read;

    IRendererResourceManager* manager = (IRendererResourceManager*)DAT_145c08f08;
    void** vtable = manager->vtable;
    uint32_t vertexCount = usVertexCount * 2;
    uint32_t lineCount = usLineCount;
    uint64_t desc = BSGeometry::GetVertexDesc();
    void* result = ((CreateLineShapeFn)vtable[20])((IRendererResourceManager*)DAT_145c08f08, kStream, desc, lineCount, vertexCount);
    FUN_141bb15e0(this, result);
}
}   // namespace f4m_1429769f0

// @f4 0x142976af0
namespace f4m_142976af0 {
void FUN_141bb09f0();

void FUN_142976af0(void)
{
    FUN_141bb09f0();
    return;
}
}   // namespace f4m_142976af0

// @f4 0x142976b00
namespace f4m_142976b00 {
void FUN_141bb0aa0();

void FUN_142976b00(void)
{
    FUN_141bb0aa0();
    return;
}
}   // namespace f4m_142976b00

// @f4 0x142976b10
namespace f4m_142976b10 {
// Binary stream (NiBinaryStream layout): raw writes go through slot 6, the running position follows the vtable.
struct BinaryStream
{
    virtual ~BinaryStream();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual uint64_t WriteRaw(const void* buffer, uint32_t size);

    uint64_t position;  // 0x08

    // Writes size bytes and advances the position.
    void Write(const void* buffer, uint32_t size) { position += WriteRaw(buffer, size); }
};

// Scene-graph stream (NiStream layout); only the binary stream is used here.
struct ObjectStream
{
    uint8_t unk000[0x3a0];
    BinaryStream* binaryStream;  // 0x3a0
};

// Dynamic line geometry (BSDynamicLines, RTTI).
struct BSDynamicLines
{
    uint8_t unk000[0x170];
    uint32_t lineCount;  // 0x170

    void FUN_142976b10(ObjectStream* stream);
};

void FUN_141bb0b20(BSDynamicLines* object, ObjectStream* stream);

// Saves the base geometry, then the line count.
void BSDynamicLines::FUN_142976b10(ObjectStream* stream)
{
    FUN_141bb0b20(this, stream);
    stream->binaryStream->Write(&lineCount, 4);
}
}   // namespace f4m_142976b10

// @f4 0x142976b60
namespace f4m_142976b60 {
class BSDynamicLines;

bool FUN_142976b60(const BSDynamicLines*)
{
    return false;
}
}   // namespace f4m_142976b60

// @f4 0x142976c50
namespace f4m_142976c50 {
// src: PC_PDB_2019 0x142976c50
// BSDynamicLines::BSDynamicLines (Gamebryo/CoreLibs/NiMain/BSDynamicLines.cpp): line geometry whose vertex data is
// rewritten each frame from a CPU-side buffer guarded by a spin lock.

void* NiMalloc(size_t stSize) throw();

// Spin lock that is zeroed by its constructor.
struct ConstructedSpinLock : BSSpinLock
{
    ConstructedSpinLock() { owningThread = 0; lockCount = 0; }
};

class BSGeometry;
void FUN_141bb1600(BSGeometry* apGeometry, uint64_t auiVertexDesc) throw();   // BSGeometry::SetVertexDesc

class BSGeometry
{
public:
    virtual ~BSGeometry();

    char pad008[0x158 - 0x8];       // NiAVObject data, not used here
    uint8_t ucType;                 // 158 geometry type
    char pad159[0x160 - 0x159];
};

class BSLines : public BSGeometry
{
public:
    BSLines();

    uint16_t usLineCount;           // 160
    uint16_t usVertexCount;         // 162
    char pad164[0x170 - 0x164];
};

class BSDynamicLines : public BSLines
{
public:
    BSDynamicLines(unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiLineCount, unsigned int auiDynamicBufferSize);

    unsigned int uiDynamicDataSize;                     // 170
    ConstructedSpinLock DynamicDataAccessSpinLock;      // 174
    void* pDynamicData;                                 // 180
};

BSDynamicLines::BSDynamicLines(unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiLineCount, unsigned int auiDynamicBufferSize)
{
    ucType = 13;
    FUN_141bb1600(this, auiVertexDesc);
    usVertexCount = static_cast<uint16_t>(auiVertexCount);
    usLineCount = static_cast<uint16_t>(auiLineCount);
    uiDynamicDataSize = auiDynamicBufferSize;
    pDynamicData = NiMalloc(auiDynamicBufferSize);
}
}   // namespace f4m_142976c50

// @f4 0x142976d00
namespace f4m_142976d00 {
// Stand-in for the BSLines base; only the fields this constructor touches are modelled.
struct BSLines {
    BSLines();
    virtual void bslines_vtable_key();

    char pad0[0x158 - sizeof(void*)];
    unsigned char lineType;
    char pad1[0x160 - 0x159];
    uint32_t field160;
    char pad2[0x170 - 0x164];
};

struct BSDynamicLines : BSLines {
    BSDynamicLines();
    virtual void bsdynamiclines_vtable_key();

    uint32_t uiDynamicDataSize;
    BSSpinLock DynamicDataAccessSpinLock;
    void* pDynamicData;
};

// src: PC_PDB_2019 0x142976d00
BSDynamicLines::BSDynamicLines()
{
    uiDynamicDataSize = 0;
    DynamicDataAccessSpinLock.owningThread = 0;
    DynamicDataAccessSpinLock.lockCount = 0;
    DynamicDataAccessSpinLock;
    pDynamicData = nullptr;
    lineType = 13;
}
}   // namespace f4m_142976d00

// @f4 0x142976d50
namespace f4m_142976d50 {
extern "C" void* DAT_1430a3338;
extern "C" void* DAT_145c08f08;
extern "C" void FUN_141b3d920(void* p);
extern "C" void FUN_141bb15e0(void* self, void* p);
extern "C" void FUN_142976710(void* self);

struct BSDynamicLines_142976d50 {
    void* vtable;
    uint8_t unk08[0x140];
    void* ptr148;
    uint8_t unk150[0x30];
    void* ptr180;
};

extern "C" void FUN_142976d50(BSDynamicLines_142976d50* self)
{
    self->vtable = &DAT_1430a3338;
    if (self->ptr180 != nullptr) {
        FUN_141b3d920(self->ptr180);
    }
    if (self->ptr148 != nullptr) {
        void* obj = DAT_145c08f08;
        void** vtbl = *reinterpret_cast<void***>(obj);
        typedef void (*Fn)(void*, void*);
        Fn fn = reinterpret_cast<Fn>(vtbl[0x19]);
        fn(obj, self->ptr148);
        FUN_141bb15e0(self, nullptr);
    }
    FUN_142976710(self);
}
}   // namespace f4m_142976d50

// @f4 0x142976db0
namespace f4m_142976db0 {
struct Object_142976db0 {
    char pad00[0x174];
    char lock[0xc];   // 174
    void* value;      // 180
};
void FUN_1400244d0(void* lock, uint32_t value);

// Runs FUN_1400244d0 on the member at +0x174 and returns the pointer at +0x180.
void* FUN_142976db0(Object_142976db0* object)
{
    FUN_1400244d0(object->lock, 0);
    return object->value;
}
}   // namespace f4m_142976db0

// @f4 0x142976de0
namespace f4m_142976de0 {
// The object whose spin lock is released.  src: reasoned name
struct LockOwner
{
    char pad0[0x174];
    BSSpinLock m_lock;  // +0x174
};

// Releases the lock, taking the owning-thread field with the last count.
// src: reasoned name
void FUN_142976de0(LockOwner* self)
{
    BSSpinLock* lock = &self->m_lock;
    uint32_t oldCount = lock->lockCount;
    uint32_t newCount = oldCount - 1;
    if (newCount == 0) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, oldCount);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}
}   // namespace f4m_142976de0

// @f4 0x142976e10
namespace f4m_142976e10 {
struct BSDynamicLines;

struct BSDynamicLines
{
    void SetDynamicDataSize(uint32_t);

    uint8_t unknown000[0x170];
    uint32_t uiDynamicDataSize;
    uint8_t unknown174[0xc];
    void* unknown180;
};

void* FUN_141b3d6c0(uint64_t);  // _NiMalloc (src: PDB 1.10.155)
void FUN_141b3d920(void*);  // NiFree (src: f4decomp symbol map)

// src: PDB 1.10.155 (function name, parameter names, class names, member names)
void BSDynamicLines::SetDynamicDataSize(uint32_t dynamicDataSize)
{
    void* object;

    if (dynamicDataSize != this->uiDynamicDataSize)
    {
        FUN_141b3d920(this->unknown180);
        object = FUN_141b3d6c0((uint64_t)dynamicDataSize);
        this->uiDynamicDataSize = dynamicDataSize;
        this->unknown180 = object;
        return;
    }
    this->uiDynamicDataSize = dynamicDataSize;
}
}   // namespace f4m_142976e10

// @f4 0x142976e70
namespace f4m_142976e70 {
namespace DirectX
{
    namespace PackedVector
    {
        typedef uint16_t HALF;

        HALF* XMConvertFloatToHalfStream(HALF* pOutputStream, size_t OutputStride, const float* pInputStream,
                                         size_t InputStride, size_t FloatCount);
    }
}

// src: PC_PDB_2019 (NiBound)
class NiBound
{
public:
    void ComputeFromData(int aiQuantity, const NiPoint3* apData);

    NiPoint3 kCenter;   // +00
    float fRadius;      // +0C
};

// src: PC_PDB_2019 (BSDynamicLines, fields of BSGeometry / BSTriShape it uses)
class BSDynamicLines
{
public:
    void UpdateDynamicPositions(NiPoint3* apPositions, bool abComputeBound);

    unsigned int GetDynamicVertexSize() const { return (unsigned int)(vertexDesc >> 2) & 0x3c; }

    char unk000[0x120];
    NiBound kModelBound;            // +120
    char unk130[0x20];
    uint64_t vertexDesc;            // +150
    char unk158[0xa];
    uint16_t usVertexCount;         // +162
    char unk164[0x1c];
    void* pDynamicData;             // +180
};

// src: PC_PDB_2019 0x142976e70
void BSDynamicLines::UpdateDynamicPositions(NiPoint3* apPositions, bool abComputeBound)
{
    using namespace DirectX::PackedVector;

    HALF* pData = (HALF*)pDynamicData;
    unsigned int uiStride = GetDynamicVertexSize();
    XMConvertFloatToHalfStream(pData, uiStride, &apPositions->x, sizeof(NiPoint3), usVertexCount);
    XMConvertFloatToHalfStream(pData + 1, uiStride, &apPositions->y, sizeof(NiPoint3), usVertexCount);
    XMConvertFloatToHalfStream(pData + 2, uiStride, &apPositions->z, sizeof(NiPoint3), usVertexCount);
    if (abComputeBound)
        kModelBound.ComputeFromData(usVertexCount, apPositions);
}
}   // namespace f4m_142976e70

// @f4 0x142976f50
namespace f4m_142976f50 {
struct NiColorA {
    float r;
    float g;
    float b;
    float a;
};

struct BSDynamicLines {
    uint8_t pad0[0x150];
    uint64_t uiVertexDesc;
    uint8_t pad158[0xa];
    uint16_t usVertexCount;
    uint8_t pad164[0x1c];
    void* pDynamicData;

    void FUN_142976f50(NiColorA* apColors) const;
};

void FUN_141d27dc0(uint8_t*, uint32_t, float*, uint32_t, uint32_t, float, float, uint16_t*);

void BSDynamicLines::FUN_142976f50(NiColorA* apColors) const
{
    uint32_t stride = (uint32_t)(uiVertexDesc >> 2) & 0x3c;
    uint32_t offset = (uint32_t)(uiVertexDesc >> 0x16) & 0x3c;
    uint8_t* data = (uint8_t*)pDynamicData;
    FUN_141d27dc0(data + offset, stride, &apColors->r, 0x10, usVertexCount, 0.0f, 1.0f, 0);
    FUN_141d27dc0(data + offset + 1, stride, &apColors->g, 0x10, usVertexCount, 0.0f, 1.0f, 0);
    FUN_141d27dc0(data + offset + 2, stride, &apColors->b, 0x10, usVertexCount, 0.0f, 1.0f, 0);
    FUN_141d27dc0(data + offset + 3, stride, &apColors->a, 0x10, usVertexCount, 0.0f, 1.0f, 0);
}
}   // namespace f4m_142976f50
