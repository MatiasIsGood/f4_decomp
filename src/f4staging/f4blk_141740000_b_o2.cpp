// src/f4staging/f4blk_141740000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>
#include "BSTArray.h"

// @f4 0x14174b030
namespace f4m_14174b030 {
struct hkPackfileSectionHeader
{
    char pad[0x14];
    int localFixupsOffset;      // 0x14
    int globalFixupsOffset;     // 0x18
    int virtualFixupsOffset;    // 0x1c
};

// src: PC_PDB_2019 0x14174b030
void _applyLocalFixups(const hkPackfileSectionHeader& inSection, int* outSection, int outCurOffset, char* packfileData, char* outBuffer)
{
    char* base = outBuffer + outCurOffset;
    const int* fixups = (const int*)(packfileData + inSection.localFixupsOffset + inSection.globalFixupsOffset);
    for (int i = 0; i < (inSection.virtualFixupsOffset - inSection.globalFixupsOffset) / 4; i += 2)
    {
        int src = fixups[0];
        if (src != -1)
        {
            *(char**)(base + src) = base + fixups[1];
        }
        fixups += 2;
    }
}
}   // namespace f4m_14174b030

// @f4 0x14174b0a0
namespace f4m_14174b0a0 {
struct hkPackfileSectionHeader
{
    char m_sectionTag[19];
    char m_nullByte;
    int m_absoluteDataStart;
    int m_localFixupsOffset;
    int m_globalFixupsOffset;
    int m_virtualFixupsOffset;
    int m_exportsOffset;
    int m_importsOffset;
    int m_endOffset;

    int getGlobalSize() const { return m_virtualFixupsOffset - m_globalFixupsOffset; }
};

// src: PC_PDB_2019 0x14174b0a0
void _applyGlobalFixups(
    hkPackfileSectionHeader& inSection,
    hkPackfileSectionHeader& outSection,
    char* packfileData,
    char* outBuffer,
    hkPackfileSectionHeader*** outSectionAddresses)
{
    int startOffset = inSection.m_absoluteDataStart + inSection.m_globalFixupsOffset;
    char* dataSection = outBuffer + outSection.m_absoluteDataStart;
    const int* globalFixups = (const int*)(packfileData + startOffset);
    for (int i = 0; i < inSection.getGlobalSize() / (int)sizeof(int); i += 3)
    {
        int srcOff = globalFixups[i];
        if (srcOff == -1)
            continue;
        int dstSec = globalFixups[i + 1];
        hkPackfileSectionHeader* section = (*outSectionAddresses)[dstSec];
        char* value;
        if (section->m_localFixupsOffset != 0)
            value = outBuffer + (section->m_absoluteDataStart + globalFixups[i + 2]);
        else
            value = nullptr;
        *(char**)(dataSection + srcOff) = value;
    }
}
}   // namespace f4m_14174b0a0

// @f4 0x14174b150
namespace f4m_14174b150 {
struct hkPackfileSectionHeader {
    char m_sectionTag[19], m_nullByte;
    int m_absoluteDataStart, m_localFixupsOffset, m_globalFixupsOffset;
    int m_virtualFixupsOffset, m_exportsOffset, m_importsOffset, m_endOffset;
    int m_pad[4];
    int numVirtualFixupWords() const { return (m_exportsOffset-m_virtualFixupsOffset)/int(sizeof(int)); }
};
struct hkTypeInfo {
    const char *m_typeName;
};
struct PackfileObjectEntry {
    const hkTypeInfo *type;
    int offset;
};
struct NativePackfileHeader {
    int magic, contentsOffset;
    char sectionsAndClassName[32];
    const hkTypeInfo *contentsType;
};
extern const hkVariant *FUN_141500280(const hkClass *, const char *);
class hkTypeInfoRegistry : public hkReferencedObject {
public:
    virtual void registerTypeInfo();
    virtual const hkTypeInfo *finishLoadedObject(void *,const char *) const;
};
class hkClassNameRegistry : public hkReferencedObject {
public:
    virtual void getName();
    virtual const hkClass *getClassByName(const char *) const;
};
// src: PC_PDB_2019 0x14174b150
void _applyVirtualFixups(const hkPackfileSectionHeader &inSection,
                         const hkPackfileSectionHeader &outSection,
                         const char *packfileData, char *outBuffer,
                         const hkArray<const hkPackfileSectionHeader *> &outSectionAddresses,
                         hkArray<PackfileObjectEntry> *map,
                         const hkTypeInfoRegistry *finishRegistry,
                         const hkClassNameRegistry *classNameRegistry,
                         hkArray<hkVariant> &postFinishObjects) {
    char *data=outBuffer+outSection.m_absoluteDataStart;
    const int *fixups=reinterpret_cast<const int *>(packfileData+ (inSection.m_absoluteDataStart+inSection.m_virtualFixupsOffset));
    NativePackfileHeader *header=reinterpret_cast<NativePackfileHeader *>(outBuffer);
    void *contents=outBuffer+header->contentsOffset;
    for (int i=0; i<inSection.numVirtualFixupWords(); i+=3) {
        int offset=fixups[i];
        if (offset == -1) continue;
        const hkPackfileSectionHeader *section=outSectionAddresses[fixups[i+1]];
        const char *typeName=section->m_localFixupsOffset ? outBuffer+(section->m_absoluteDataStart+fixups[i+2]) : 0;
        void *object=data+offset;
        const hkTypeInfo *type=finishRegistry->finishLoadedObject(object,typeName);
        if (type) {
            if (map) {
                PackfileObjectEntry e={type,outSection.m_absoluteDataStart+offset};
                map->pushBack(e);
                if (object==contents) header->contentsType=type;
            } else {
                int *out=reinterpret_cast<int *>(outBuffer+(outSection.m_absoluteDataStart+outSection.m_virtualFixupsOffset));
                hkUlong address=reinterpret_cast<hkUlong>(type);
                out[i+1]=static_cast<int>(address>>32);
                out[i+2]=static_cast<int>(address);
            }
            if (classNameRegistry) {
                const hkClass *klass=classNameRegistry->getClassByName(type->m_typeName);
                if (klass && FUN_141500280(klass,"hk.PostFinish")) {
                    hkVariant v={object,klass};
                    postFinishObjects.pushBack(v);
                }
            }
        }
    }
}
}   // namespace f4m_14174b150

// @f4 0x14174b3f0
namespace f4m_14174b3f0 {
struct Container_14174b3f0 {
    uint64_t unk00;    
    uint64_t unk08;    
    uint32_t unk10;    
    int32_t count;     
};

struct Item_14174b3f0 {
    uint64_t unk00;    
    uint64_t unk08;    
    uint32_t unk10;    
    int32_t offset;    
    uint64_t unk18;    
    uint64_t unk20;    
    uint64_t unk28;    
    uint64_t unk30;    
    uint64_t unk38;    
};

Item_14174b3f0* FUN_1417f4bf0(Container_14174b3f0* container, Container_14174b3f0* other, void* unused);
void FUN_1418e1ff0(Item_14174b3f0* item, void* target, void* arg);
void FUN_1418e20d0(Item_14174b3f0* item, void* target, void* arg);

void FUN_14174b3f0(Container_14174b3f0* container, void* arg2, void* arg3)
{
    int i = 0;
    Item_14174b3f0* item;
    if (i < container->count)
        item = FUN_1417f4bf0(container, container, 0);
    else
        item = (Item_14174b3f0*)i;

    for (; i < container->count; ++i) {
        uint8_t* target = (uint8_t*)container + item->offset;
        FUN_1418e1ff0(item, target, arg2);
        FUN_1418e20d0(item, target, arg3);
        ++item;
    }
}
}   // namespace f4m_14174b3f0

// @f4 0x14174b570
namespace f4m_14174b570 {
// src: PC_PDB_2019 0x14159bb20 (twin 0x14174b570)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct StackAlloc_14174b570 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
};

extern "C" void* FUN_141506f20(StackAlloc_14174b570* self, int size);

void* FUN_14174b570(int n, const char*) {
    StackAlloc_14174b570* s = reinterpret_cast<StackAlloc_14174b570*>(TlsGetValue(DAT_145b02960));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return FUN_141506f20(s, sz);
}
}   // namespace f4m_14174b570

// @f4 0x14174b5c0
namespace f4m_14174b5c0 {
// src: PC_PDB_2019 0x14159bc10 (twin 0x14174b5c0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct StackAlloc_14174b5c0 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void FUN_141507190(StackAlloc_14174b5c0* self, void* ptr, int size);

void FUN_14174b5c0(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    StackAlloc_14174b5c0* s = reinterpret_cast<StackAlloc_14174b5c0*>(TlsGetValue(DAT_145b02960));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    FUN_141507190(s, ptr, aligned);
}
}   // namespace f4m_14174b5c0

// @f4 0x14174b7e0
namespace f4m_14174b7e0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    void* m20; // +0x20
    void* m28; // +0x28
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};

extern unsigned char DAT_142dc3438[];
void FUN_14174c590(Object2*, void*, void*, void*);

Object* FUN_14174b7e0(Object* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142dc3438;
    Object2* sub = (Object2*)&apArg1->m10;
    sub->mc = 0x80000000;
    sub->m0 = 0;
    sub->m8 = 0;
    apArg1->m20 = apArg3;
    apArg1->m28 = apArg4;
    FUN_14174c590(sub, apArg2, apArg3, apArg4);
    return apArg1;
}
}   // namespace f4m_14174b7e0

// @f4 0x14174b850
namespace f4m_14174b850 {
// src: PC_PDB_2019 0x140060630 (twin 0x14174b850)

struct hkMemoryAllocator_14174b850 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_14174b850 {
    uint64_t f;
};

template <typename T>
struct hkArray_14174b850 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14174b850*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14174b850<Elem_14174b850>;
}   // namespace f4m_14174b850

// @f4 0x14174b8b0
namespace f4m_14174b8b0 {
// src: PC_PDB_2019 0x140060630 (twin 0x14174b8b0)

struct hkMemoryAllocator_14174b8b0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_14174b8b0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_14174b8b0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14174b8b0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14174b8b0<Elem_14174b8b0>;
}   // namespace f4m_14174b8b0

// @f4 0x14174b910
namespace f4m_14174b910 {
// src: PC_PDB_2019 0x140060630 (twin 0x14174b910)

struct hkMemoryAllocator_14174b910 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_14174b910 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_14174b910 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14174b910*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14174b910<Elem_14174b910>;
}   // namespace f4m_14174b910

// @f4 0x14174b970
namespace f4m_14174b970 {
// src: PC_PDB_2019 0x140060630 (twin 0x14174b970)

struct hkMemoryAllocator_14174b970 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_14174b970 {
    uint64_t f[8];
};

template <typename T>
struct hkArray_14174b970 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14174b970*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14174b970<Elem_14174b970>;
}   // namespace f4m_14174b970

// @f4 0x14174bad0
namespace f4m_14174bad0 {
extern unsigned char DAT_14382a4d0[];

class hkMemoryAllocator
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void bufFree(void* p, int numBytes);
};

struct TrackedObjectsArray_Element
{
    uint8_t data[16];
};

struct hkPackfileSectionHeader
{
    uint8_t data[64];
};

template <typename T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate()
    {
        int capacityAndFlags = m_capacityAndFlags;
        m_size = 0;
        if (capacityAndFlags >= 0)
        {
            reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4d0)->bufFree(m_data, (capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

namespace LOCALNAMESPACE
{

struct hkTypeInfo;

struct InplaceDataHeader
{
    int m_copy_loaded_flag;
    int m_contentsOffset;
    hkArray<TrackedObjectsArray_Element> m_trackedObjects;
    hkArray<hkPackfileSectionHeader> m_sections;
    hkTypeInfo* m_contentsType;

    ~InplaceDataHeader();
};

// src: PC_PDB_2019 0x14174bad0
InplaceDataHeader::~InplaceDataHeader()
{
    m_sections.clearAndDeallocate();
    m_trackedObjects.clearAndDeallocate();
}

}
}   // namespace f4m_14174bad0

// @f4 0x14174bb60
namespace f4m_14174bb60 {
class hkBaseObject
{
public:
    virtual ~hkBaseObject() throw() {}
};

class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator DAT_14382a4d0;

namespace hkNativePackfileUtils
{
    void unload(void* buffer, int bufferSize);
}

class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_memSizeAndFlags;
    uint16_t m_referenceCount;
};

class hkResource : public hkReferencedObject
{
public:
    virtual ~hkResource() throw() {}
};

template <typename T>
class hkArray
{
public:
    ~hkArray() throw()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
        {
            hkMemoryAllocator& allocator = DAT_14382a4d0;
            allocator.Free(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace LOCALNAMESPACE
{
// src: PC_PDB_2019 0x14174bb60
class hkNativeResource : public hkResource
{
public:
    virtual ~hkNativeResource() throw();

    hkArray<char> m_data;           // 0x10
    void* m_contents;               // 0x20
    const char* m_contentsTypeName; // 0x28
};

hkNativeResource::~hkNativeResource() throw()
{
    if (m_contents)
    {
        hkNativePackfileUtils::unload(m_data.m_data, m_data.m_size);
        m_contents = 0;
        m_contentsTypeName = 0;
    }
}
}
}   // namespace f4m_14174bb60

// @f4 0x14174bc10
namespace f4m_14174bc10 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_14174bc10(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_14174bc10

// @f4 0x14174bc40
namespace f4m_14174bc40 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_14174bc40(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_14174bc40

// @f4 0x14174bce0
namespace f4m_14174bce0 {
void FUN_140003110(void*);
void FUN_14174bad0(void*, int);

void* FUN_14174bce0(void* apArg1, int apArg2)
{
    FUN_14174bad0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14174bce0

// @f4 0x14174bd10
namespace f4m_14174bd10 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_14174bb60(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_14174bd10(hkObj* self, uint32_t flags) {
    FUN_14174bb60(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_14174bd10

// @f4 0x14174bd70
namespace f4m_14174bd70 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_14174bd70(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_14174bd70

// @f4 0x14174bdd0
namespace f4m_14174bdd0 {
// addr: 0x14174bdd0
// src: reasoned name

class Allocator_14174bdd0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_14174bdd0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void FUN_14174bdd0(ValueBuffer_14174bdd0* buffer, Allocator_14174bdd0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_14174bdd0

// @f4 0x14174be30
namespace f4m_14174be30 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x14174be30)

struct hkMemoryAllocator_14174be30 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_14174be30 {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase_14174be30 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_14174be30& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_14174be30<Elem_14174be30>;
}   // namespace f4m_14174be30

// @f4 0x14174be90
namespace f4m_14174be90 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x14174be90)

struct hkMemoryAllocator_14174be90 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_14174be90 {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase_14174be90 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_14174be90& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_14174be90<Elem_14174be90>;
}   // namespace f4m_14174be90

// @f4 0x14174bef0
namespace f4m_14174bef0 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x14174bef0)

struct hkMemoryAllocator_14174bef0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_14174bef0 {
    uint64_t f[8];
};

template <typename T>
struct hkArrayBase_14174bef0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_14174bef0& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_14174bef0<Elem_14174bef0>;
}   // namespace f4m_14174bef0

// @f4 0x14174bf50
namespace f4m_14174bf50 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hkPackfileSectionHeader;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x14174bf50
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkPackfileSectionHeader*>::_pushBack(hkMemoryAllocator& alloc, hkPackfileSectionHeader* const& t);
}   // namespace f4m_14174bf50

// @f4 0x14174bfa0
namespace f4m_14174bfa0 {
struct UShortArray_141748180;

struct TwoQwordEntry_14174bfa0
{
    uint64_t unk00;
    uint64_t unk08;
};

struct TwoQwordEntryArray_14174bfa0
{
    TwoQwordEntry_14174bfa0* data;
    int32_t size;
    uint32_t capacityBits;
};
void FUN_1414d7200(void*,UShortArray_141748180*,uint32_t);

void FUN_14174bfa0(TwoQwordEntryArray_14174bfa0* array, void* lock, const TwoQwordEntry_14174bfa0* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        FUN_1414d7200(lock, (UShortArray_141748180*)array, 0x10);

    TwoQwordEntry_14174bfa0* slot = array->data + array->size;
    if (slot != 0)
        *slot = *entry;

    array->size++;
}
}   // namespace f4m_14174bfa0
