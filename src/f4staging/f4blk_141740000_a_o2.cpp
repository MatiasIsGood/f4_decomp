// src/f4staging/f4blk_141740000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14174a010
namespace f4m_14174a010 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1417499f0(void* self);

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

hkObj* target_14174a010(hkObj* self, uint32_t flags) {
    FUN_1417499f0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x38 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_14174a010

// @f4 0x14174a070
namespace f4m_14174a070 {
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

hkObj* target_14174a070(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_14174a070

// @f4 0x14174a0d0
namespace f4m_14174a0d0 {
// src: PC_PDB_2019 0x14174a0d0  virtual hkSeekableStreamReader* hkSeekableStreamReader::isSeekTellSupported()
struct FUN_14174a0d0
{
    FUN_14174a0d0();
};

FUN_14174a0d0::FUN_14174a0d0()
{
}
}   // namespace f4m_14174a0d0

// @f4 0x14174a0e0
namespace f4m_14174a0e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    uint8_t pad0[0x58];
    Object2* m58;
};

struct Object2
{
    virtual void vf0();
    virtual Object5* vf1(int);
};

struct Object3
{
    uint8_t pad0[0x28];
    Object4* m28;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    void* m0;
    unsigned int m8;
    uint8_t padc[0x4];
    unsigned char m10;
    uint8_t pad11[0xf];
    void* m20;
    void* m28;
};

struct Object6
{
    void* m0;
    int m8;
    unsigned int mc;
};

struct Object7
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, int);
};

struct StackObj30
{
    Object3* m0;
    int m8;
    unsigned int mc;
};

extern int DAT_145b02960;
extern unsigned char DAT_142dc3438[];
extern unsigned char DAT_14382a4d0[];
void* FUN_1414d7140(void*, void*, void*, int, int);
int FUN_14174a220(void*, int);
void* FUN_14174a2c0(void*, int, void*, int, void*);
void* FUN_14174c590(Object6*, void*);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int);

Object5* FUN_14174a0e0(void* apArg1, int apArg2, void* apArg3)
{
    StackObj30 tmp;
    int tmp2;
    tmp.mc = 0x80000000;
    tmp.m0 = 0;
    tmp.m8 = 0;
    int result = FUN_14174a220(apArg1, apArg2);
    int cap = (int)(tmp.mc & 0x3fffffff);
    if (cap < result)
    {
        int doubled = cap + cap;
        int reserveSize = result < doubled ? doubled : result;
        FUN_1414d7140(&tmp2, &DAT_14382a4d0, &tmp, reserveSize, 1);
    }
    tmp.m8 = result;
    void* result3 = FUN_14174a2c0(apArg1, apArg2, tmp.m0, result, apArg3);
    Object* result4 = (Object*)TlsGetValue(DAT_145b02960);
    Object5* result5 = (Object5*)result4->m58->vf1(0x30);
    Object5* value11;
    if (result5 != 0)
    {
        void* value6 = tmp.m0->m28->m0;
        result5->m0 = DAT_142dc3438;
        result5->m8 = 0xffff0001;
        Object6* sub = (Object6*)&result5->m10;
        sub->m0 = 0;
        sub->m8 = 0;
        sub->mc = 0x80000000;
        result5->m20 = result3;
        result5->m28 = value6;
        FUN_14174c590(sub, &tmp);
        value11 = result5;
    }
    else
    {
        value11 = 0;
    }
    tmp.m8 = 0;
    if ((int)tmp.mc >= 0)
    {
        ((Object7*)DAT_14382a4d0)->vf4(tmp.m0, (int)(tmp.mc & 0x3fffffff));
    }
    return value11;
}
}   // namespace f4m_14174a0e0

// @f4 0x14174a220
namespace f4m_14174a220 {
typedef int64_t code_t(...);


uint64_t FUN_1417f4bf0(uint64_t a1,int64_t a2,int a3) throw();
int32_t FUN_14174a220(int64_t a1)
{
  uint64_t l1;
  uint32_t u2;
  int32_t i4;
  uint32_t u3;
  
  u2 = 0;
  u3 = 0;
  i4 = 0;
  if (0 < *(int *)(0x14 + a1)) {
    do {
      l1 = FUN_1417f4bf0(a1,a1,i4);
      u3 = u3 + (*(int *)(l1 + 36) - *(int *)(l1 + 0x20)) / 0xc;
      u2 = u2 + ((*(int *)(l1 + 0x2c) + *(int *)(l1 + 24)) - *(int32_t *)(0x24 + l1));
      i4 = i4 + 1;
    } while (i4 < *(int *)(20 + a1));
  }
  return ((uint64_t)u3 + (uint64_t)*(unsigned int *)(a1 + 20) * 4 + 3) * 0x10 + (uint64_t)u2
  ;
}
}   // namespace f4m_14174a220

// @f4 0x14174aaa0
namespace f4m_14174aaa0 {
struct Header_14174aaa0 {
    uint32_t magic0;      
    uint32_t magic1;      
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    int32_t  count;       
    uint32_t unk18;
    uint32_t unk1c;
    int32_t  index;       
    uint32_t offset;      
};

void* FUN_1417f4bf0(void* header, void* arg, uint32_t zero);

void* FUN_14174aaa0(Header_14174aaa0* header, int size)
{
    if (header == 0)
        goto fail;
    if (size < 0x40)
        goto fail;
    if (header->magic0 != 0x57e0e057)
        goto fail;
    if (header->magic1 != 0x10c0c010)
        goto fail;

    {
        int count = header->count;
        if (count <= 0)
            goto fail;

        int total = (count + 1) << 6;
        if (size < total)
            goto fail;

        {
            uint8_t* base = (uint8_t*)FUN_1417f4bf0(header, header, 0);

            int64_t index = header->index;
            int64_t entryOffset = index << 6;
            int end = *(int*)(base + entryOffset + 0x14) + header->offset;
            if (end > size)
                goto fail;

            return (uint8_t*)header + end;
        }
    }

fail:
    return 0;
}
}   // namespace f4m_14174aaa0

// @f4 0x14174ab20
namespace f4m_14174ab20 {
extern void FUN_1418e1ff0(uint64_t, uint64_t, uint64_t);
extern void FUN_1418e20d0(uint64_t, uint64_t, uint64_t);

void FUN_14174ab20(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  int64_t value1;
  int value2;
  int64_t value3;
  int64_t value4;

  value2 = 0;
  if (0 < *(int *)(argument1 + 0x20)) {
    value4 = 0;
    do {
      value3 = *(int64_t *)(argument1 + 0x18) + value4;
      value1 = *(int *)(value3 + 0x14) + argument1;
      FUN_1418e1ff0((uint64_t)(value3), (uint64_t)(value1), (uint64_t)(argument2));
      FUN_1418e20d0((uint64_t)(value3), (uint64_t)(value1), (uint64_t)(argument3));
      value2 = value2 + 1;
      value4 = value4 + 0x40;
    } while (value2 < *(int *)(argument1 + 0x20));
  }
  return;
}
}   // namespace f4m_14174ab20

// @f4 0x14174abb0
namespace f4m_14174abb0 {
class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void bufFree(void* p, int nbytes) throw();
};

extern hkMemoryAllocator DAT_14382a4d0;

class hkTypeInfo
{
public:
    void cleanupLoadedObject(void* obj) const;
};

template <typename T>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    T* begin() { return m_data; }
    T* end() { return m_data + m_size; }

    void clearAndDeallocate()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
        {
            hkMemoryAllocator& allocator = DAT_14382a4d0;
            allocator.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

struct ExportedClass
{
    const hkTypeInfo* typeInfo;
    int offset;
    int pad;
};

struct ImportEntry
{
    char pad[0x40];
};

struct PackfileData
{
    int m_status;                           // 0x00
    int pad04;
    hkArray<ExportedClass> m_classes;       // 0x08
    hkArray<ImportEntry> m_imports;         // 0x18
};

namespace hkNativePackfileUtils
{
    void unload(void* buffer, int bufferSize);
}

// src: PC_PDB_2019 0x14174abb0
void hkNativePackfileUtils::unload(void* buffer, int bufferSize)
{
    PackfileData* data = (PackfileData*)buffer;
    data->m_status = 0;
    hkArray<ExportedClass>& classes = data->m_classes;
    for (ExportedClass* it = classes.begin(); it < classes.end(); ++it)
    {
        it->typeInfo->cleanupLoadedObject((char*)buffer + it->offset);
    }
    data->m_imports.clearAndDeallocate();
    data->m_classes.clearAndDeallocate();
}
}   // namespace f4m_14174abb0

// @f4 0x14174ac90
namespace f4m_14174ac90 {
typedef int hkInt32;
typedef unsigned int hkUint32;
typedef unsigned __int64 hkUint64;
typedef __int64 hkInt64;

inline void* hkAddByteOffset(void* base, __int64 offset) { return static_cast<char*>(base) + offset; }

class hkTypeInfo {
public:
    void cleanupLoadedObject(void* ptr) const;
};

class hkPackfileSectionHeader {
public:
    int getVirtualFixupsSize() const { return m_exportsOffset - m_virtualFixupsOffset; }

    char m_sectionTag[19];
    char m_nullByte;
    hkInt32 m_absoluteDataStart;
    hkInt32 m_localFixupsOffset;
    hkInt32 m_globalFixupsOffset;
    hkInt32 m_virtualFixupsOffset;
    hkInt32 m_exportsOffset;
    hkInt32 m_importsOffset;
    hkInt32 m_endOffset;
};

class hkPackfileHeader {
public:
    hkPackfileSectionHeader* getSectionHeader(void* baseAddress, int i) const;

    hkInt32 m_magic[2];
    hkInt32 m_userTag;
    hkInt32 m_fileVersion;
    unsigned char m_layoutRules[4];
    hkInt32 m_numSections;
};

class hkNativePackfileUtils {
public:
    static void unloadInPlace(void* buffer, int bufferSize);
};

// src: PC_PDB_2019 0x14174ac90
void hkNativePackfileUtils::unloadInPlace(void* buffer, int bufferSize) {
    hkPackfileHeader* header = static_cast<hkPackfileHeader*>(buffer);
    for (int sectionIndex = 0; sectionIndex < header->m_numSections; ++sectionIndex) {
        hkPackfileSectionHeader* section = header->getSectionHeader(buffer, sectionIndex);
        if (section->getVirtualFixupsSize()) {
            const hkInt32* virtualFixups = static_cast<const hkInt32*>(
                hkAddByteOffset(buffer, section->m_absoluteDataStart + section->m_virtualFixupsOffset));
            for (int i = 0; i < section->getVirtualFixupsSize() / 4; i += 3) {
                const int srcOff = virtualFixups[i];
                if (srcOff == -1) {
                    continue;
                }
                const hkTypeInfo* typeInfo = reinterpret_cast<const hkTypeInfo*>(
                    (static_cast<hkUint64>(static_cast<hkInt64>(virtualFixups[i + 1])) << 32) |
                    static_cast<hkUint32>(virtualFixups[i + 2]));
                if (typeInfo) {
                    typeInfo->cleanupLoadedObject(
                        hkAddByteOffset(hkAddByteOffset(buffer, srcOff), section->m_absoluteDataStart));
                }
            }
        }
    }
}
}   // namespace f4m_14174ac90

// @f4 0x14174ad70
namespace f4m_14174ad70 {
// src: PC_PDB_2019 0x14174ad70 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142dc3498[];
extern uint8_t DAT_142dc34a8[];
extern uint8_t DAT_142dc34f0[];
extern uint8_t DAT_142dc3550[];
extern uint8_t DAT_142dc35a0[];
extern uint8_t DAT_142dc3600[];
extern uint8_t DAT_142dc3668[];
extern uint8_t DAT_142dc3698[];
extern uint8_t DAT_142dc36b8[];
extern uint8_t DAT_143830bfc;
extern uint8_t DAT_143830bfd;
extern uint8_t DAT_143830bfe;
extern uint8_t DAT_143830bff;
int32_t FUN_141654840(uint8_t*, uint8_t*);
uint8_t* FUN_1417f9e30();
void FUN_1416550c0(uint8_t*, uint32_t, uint32_t);

uint8_t* FUN_14174ad70(uint8_t* a0, uint8_t* a1, uint8_t* a2)
{
    uint64_t l48[8];
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint8_t* v3;
    uint8_t* v4;
    uint8_t* v5;
    uint8_t* v6;
    uint8_t* v7;
    uint8_t* v8;
    uint8_t* v9;
    uint8_t* v10;
    uint8_t* v11;
    uint8_t* v12;
    uint8_t* v13;
    uint8_t* v14;
    uint8_t* v15;
    uint8_t* v16;
    uint32_t t0;
    uint8_t t1;
    uint8_t t2;
    uint8_t t3;
    uint8_t t4;
    uint8_t t5;
    uint8_t t6;
    uint8_t t7;
    uint8_t t8;
    uint8_t* r9;
    int32_t r10;
    if (((uint64_t)a1 == (uint64_t)0)) {
        if (((uint64_t)a2 != (uint64_t)0)) {
            *(uint64_t*)(a2) = (uint64_t)DAT_142dc3498;
            v0 = a2;
        } else {
            v0 = 0;
        }
        *(uint32_t*)(a0) = 1;
        return a0;
    } else {
        FUN_1416550c0(((uint8_t*)l48), ((uint32_t)a1 | 0xffffffffu), 0x40);
        t0 = *(uint32_t*)(a1);
        *(uint32_t*)((uint8_t*)l48) = 0x57e0e057;
        *(uint32_t*)((uint8_t*)l48 + 0x4) = 0x10c0c010;
        *(uint8_t*)((uint8_t*)l48 + 0x28) = (uint8_t)0x0;
        *(uint32_t*)((uint8_t*)l48 + 0x38) = 0;
        if ((t0 == 0x57e0e057)) {
            if ((*(uint32_t*)(a1 + 0x4) == 0x10c0c010)) {
                t1 = DAT_143830bfc;
                if ((*(uint8_t*)(a1 + 0x10) != (uint8_t)t1)) {
                    if (((uint64_t)a2 != (uint64_t)0)) {
                        *(uint64_t*)(a2) = (uint64_t)DAT_142dc34f0;
                        v1 = a2;
                        v2 = DAT_142dc34f0;
                    } else {
                        v1 = 0;
                        v2 = (uint8_t*)(uint32_t)t1;
                    }
                    *(uint32_t*)(a0) = 1;
                    return a0;
                } else {
                    t2 = DAT_143830bfd;
                    t3 = *(uint8_t*)(a1 + 0x11);
                    if ((t3 != (uint8_t)t2)) {
                        if (((uint64_t)a2 != (uint64_t)0)) {
                            *(uint64_t*)(a2) = (uint64_t)DAT_142dc3550;
                            v3 = a2;
                            v4 = DAT_142dc3550;
                        } else {
                            v3 = 0;
                            v4 = (uint8_t*)(uint32_t)t2;
                        }
                        *(uint32_t*)(a0) = 1;
                        return a0;
                    } else {
                        t4 = DAT_143830bfe;
                        t5 = *(uint8_t*)(a1 + 0x12);
                        if ((t5 != (uint8_t)t4)) {
                            if (((uint64_t)a2 != (uint64_t)0)) {
                                *(uint64_t*)(a2) = (uint64_t)DAT_142dc35a0;
                                v5 = a2;
                                v6 = DAT_142dc35a0;
                            } else {
                                v5 = 0;
                                v6 = (uint8_t*)(uint32_t)t4;
                            }
                            *(uint32_t*)(a0) = 1;
                            return a0;
                        } else {
                            t6 = DAT_143830bff;
                            t7 = *(uint8_t*)(a1 + 0x13);
                            if ((t7 != (uint8_t)t6)) {
                                if (((uint64_t)a2 != (uint64_t)0)) {
                                    *(uint64_t*)(a2) = (uint64_t)DAT_142dc3600;
                                    v7 = a2;
                                    v8 = DAT_142dc3600;
                                } else {
                                    v7 = 0;
                                    v8 = (uint8_t*)(uint32_t)t6;
                                }
                                *(uint32_t*)(a0) = 1;
                                return a0;
                            } else {
                                if (((uint8_t)((uint8_t)a1 & (uint8_t)0x3) != (uint8_t)0x0)) {
                                    if (((uint64_t)a2 != (uint64_t)0)) {
                                        *(uint64_t*)(a2) = (uint64_t)DAT_142dc3668;
                                        v9 = a2;
                                        v10 = DAT_142dc3668;
                                    } else {
                                        v9 = 0;
                                        v10 = (uint8_t*)(uint32_t)t6;
                                    }
                                    *(uint32_t*)(a0) = 1;
                                    return a0;
                                } else {
                                    t8 = *(uint8_t*)(a1 + 0x28);
                                    if ((t8 == (uint8_t)0xff)) {
                                        if (((uint64_t)a2 != (uint64_t)0)) {
                                            *(uint64_t*)(a2) = (uint64_t)DAT_142dc3698;
                                            v11 = a2;
                                            v12 = DAT_142dc3698;
                                        } else {
                                            v11 = 0;
                                            v12 = (uint8_t*)(uint32_t)t6;
                                        }
                                        *(uint32_t*)(a0) = 1;
                                        return a0;
                                    } else {
                                        r9 = FUN_1417f9e30();
                                        r10 = FUN_141654840((a1 + 0x28), r9);
                                        if (((uint32_t)r10 != 0)) {
                                            if (((uint64_t)a2 != (uint64_t)0)) {
                                                *(uint64_t*)(a2) = (uint64_t)DAT_142dc36b8;
                                                v13 = a2;
                                                v14 = DAT_142dc36b8;
                                            } else {
                                                v13 = 0;
                                                v14 = (uint8_t*)r10;
                                            }
                                            *(uint32_t*)(a0) = 1;
                                            return a0;
                                        } else {
                                            *(uint32_t*)(a0) = 0;
                                            return a0;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            } else {
                if (((uint64_t)a2 != (uint64_t)0)) {
                    *(uint64_t*)(a2) = (uint64_t)DAT_142dc34a8;
                    v15 = a2;
                } else {
                    v15 = 0;
                }
                *(uint32_t*)(a0) = 1;
                return a0;
            }
        } else {
            if (((uint64_t)a2 != (uint64_t)0)) {
                *(uint64_t*)(a2) = (uint64_t)DAT_142dc34a8;
                v16 = a2;
            } else {
                v16 = 0;
            }
            *(uint32_t*)(a0) = 1;
            return a0;
        }
    }
}
}   // namespace f4m_14174ad70

// @f4 0x14174af40
namespace f4m_14174af40 {
struct Layout_14174af40 {
    uint8_t unk00[0x13];
    uint8_t flags13;
    int32_t unk14;
    int32_t total;
    int32_t unk1c;
    int32_t unk20;
    int32_t offset24;
    int32_t offset28;
    int32_t offset2c;
};

void FUN_1416550a0(void* dest, const void* source, uint32_t size);

void FUN_14174af40(Layout_14174af40* source, Layout_14174af40* dest, int32_t index, uint8_t* base, uint8_t* destBase)
{
    FUN_1416550a0(dest, source, 0x13);
    dest->flags13 = source->flags13;
    dest->unk14 = index;
    dest->total = source->total;
    dest->unk1c = source->total;
    dest->unk20 = source->total;
    dest->offset24 = source->total;
    dest->offset28 = source->total - source->offset24 + source->offset28;
    dest->offset2c = source->total - source->offset24 + source->offset2c;

    uint8_t* src = base + source->unk14;
    uint8_t* dst = destBase + index;
    FUN_1416550a0(dst, src, source->total);

    FUN_1416550a0(dst + dest->offset24, src + source->offset24, source->offset28 - source->offset24);
    FUN_1416550a0(dst + dest->offset28, src + source->offset28, source->offset2c - source->offset28);
}
}   // namespace f4m_14174af40
