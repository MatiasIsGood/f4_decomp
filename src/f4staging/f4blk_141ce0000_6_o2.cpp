// src/f4staging/f4blk_141ce0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiRefObject.h"

// @f4 0x141ce6000
namespace f4m_141ce6000 {
extern int DAT_14384eedc;
extern unsigned char DAT_14609a150[];
extern void* DAT_14609a148;
void* FUN_141ce81c0(void*);

void FUN_141ce6000()
{
    if (DAT_14609a148 == 0)
    {
        DAT_14609a148 = FUN_141ce81c0(DAT_14609a150);
    }
    DAT_14384eedc = 0x10000;
}
}   // namespace f4m_141ce6000

// @f4 0x141ce6040
namespace f4m_141ce6040 {
extern void* DAT_14609a148;
void FUN_141ce87c0(void*);

void FUN_141ce6040()
{
    if (DAT_14609a148 != 0)
    {
        FUN_141ce87c0(DAT_14609a148);
        DAT_14609a148 = 0;
    }
}
}   // namespace f4m_141ce6040

// @f4 0x141ce61d0
namespace f4m_141ce61d0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

struct SpinBackoff_141ce61d0 {
    SpinBackoff_141ce61d0() : uiSpins(0) {}
    void Yield()
    {
        if (uiSpins < 10000) {
            ++uiSpins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    unsigned int uiSpins;
};

namespace BSTextureArray {
class StaticTexture_141ce61d0Base {
public:
    virtual void V00(); virtual void V08(); virtual void V10(); virtual void V18(); virtual void V20();
    virtual void V28(); virtual void V30(); virtual void V38(); virtual void V40(); virtual void V48();
    virtual void V50(); virtual void V58(); virtual void V60(); virtual void V68(); virtual void V70();
    virtual void V78(); virtual void V80(); virtual void V88(); virtual void V90(); virtual void V98();
    virtual void VA0(); virtual void VA8(); virtual void VB0(); virtual void VB8(); virtual void VC0();
    virtual void VC8(); virtual void VD0(); virtual void VD8(); virtual void VE0(); virtual void VE8();
    virtual void VF0(); virtual void VF8(); virtual void V100(); virtual void V108(); virtual void V110();
    virtual void V118(); virtual void V120(); virtual void V128(); virtual void V130(); virtual void V138();
    virtual void V140();
};
class StaticTexture : public StaticTexture_141ce61d0Base {
public:
    struct LoadDesc;
    virtual unsigned int QueueSlices(LoadDesc* apToLoadA, unsigned int auiLoadCount);
    unsigned int LoadSlices(LoadDesc* apToLoadA, unsigned int auiLoadCount);

    unsigned char pad08[0x40];
    unsigned int uiSliceCount;
    unsigned int uiMipCount;
    unsigned int uiLoadCount;
    volatile unsigned int uiStreamLoadedCount;
    unsigned int uiLooseLoadedCount;
    unsigned int uiFailureCount;
};

// src: PC_PDB_2019 0x141ce61d0
unsigned int StaticTexture::LoadSlices(LoadDesc* apToLoadA, unsigned int auiLoadCount)
{
    unsigned int uiQueued = QueueSlices(apToLoadA, auiLoadCount);
    SpinBackoff_141ce61d0 kBackoff;
    while (uiStreamLoadedCount + uiFailureCount + uiLooseLoadedCount != uiLoadCount)
        kBackoff.Yield();
    return uiQueued;
}
}
}   // namespace f4m_141ce61d0

// @f4 0x141ce6570
namespace f4m_141ce6570 {
// Four counters of one block take part in this test: the whole at +0x50, one count that stands on its
// own at +0x54, and the two counts at +0x58 and +0x5C, which are stored next to each other and read
// together as the run they form.
struct Parts
{
    uint8_t head[0x50];
    uint32_t whole;    // +0x50
    uint32_t single;   // +0x54
    uint32_t first;    // +0x58
    uint32_t second;   // +0x5C
};

// FUN_141ce6570  // src: unknown
//
// Whether the block's parts fill its whole: the count that stands on its own, plus the two counts
// stored beside each other, against the whole. The comparison is made on the summed parts, so the
// answer says nothing about how much is missing when it is no. Nothing is written and nothing is
// called; the yes or no is the only result.
bool FUN_141ce6570(const Parts* parts)
{
    const uint32_t* pair = &parts->first;

    return parts->single + pair[0] + pair[1] == parts->whole;
}
}   // namespace f4m_141ce6570

// @f4 0x141ce6590
namespace f4m_141ce6590 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

namespace BSTextureArray {

class NiTexture {
public:
    uint8_t pad00[0x48];
};

class StaticTexture : public NiTexture {
public:
    uint32_t uiSliceCount;
    uint32_t uiMipCount;
    uint32_t uiLoadCount;
    volatile uint32_t uiStreamLoadedCount;
    uint32_t uiLooseLoadedCount;
    uint32_t uiFailureCount;

    void WaitLoadSlices() const;
};

// src: PC_PDB_2019 0x141ce6590
void StaticTexture::WaitLoadSlices() const
{
    uint32_t spins = 0;
    uint32_t loaded = uiStreamLoadedCount + uiFailureCount + uiLooseLoadedCount;
    if (loaded != uiLoadCount) {
        do {
            unsigned long sleepTime;
            if (spins < 10000) {
                ++spins;
                sleepTime = 0;
            } else {
                sleepTime = 1;
            }
            Sleep(sleepTime);
            loaded = uiStreamLoadedCount + uiFailureCount + uiLooseLoadedCount;
        } while (loaded != uiLoadCount);
    }
}

}
}   // namespace f4m_141ce6590

// @f4 0x141ce68c0
namespace f4m_141ce68c0 {
struct Object;

struct Member60_Object
{
	char data[0x10];
};

struct Member70_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x58];
	Member60_Object k60;
	Member70_Object k70;
};

extern void* DAT_142e33378[];
void FUN_141ce6100();
void FUN_141b10fd0(void*);
void FUN_141b10d00(void*);
void FUN_141cee2e0(void*, unsigned int);

Object* FUN_141ce68c0(Object* apThis, unsigned int auiArg1)
{
	FUN_141ce6100();
	apThis->pVtable = DAT_142e33378;
	FUN_141b10fd0(&apThis->k60);
	FUN_141b10d00(&apThis->k70);
	FUN_141cee2e0(&apThis->k60, (unsigned int)auiArg1);
	return apThis;
}
}   // namespace f4m_141ce68c0

// @f4 0x141ce6920
namespace f4m_141ce6920 {
class PtrArr : public BSTArrayHeapAllocator, public BSTArrayBase {
};

struct StaticTexture {
    void* vtable;
    uint8_t pad8[0x58];
    PtrArr ContainedIDs;
};

extern unsigned char DAT_142e33378[];
extern unsigned char DAT_142e33218[];
void FUN_141b10fc0(void*);
void FUN_141b11250(void*);
void FUN_141ba4af0(StaticTexture*);

static inline void ClearContainedIDs(PtrArr* a)
{
    if (a->data != 0)
    {
        a->Deallocate();
        a->size = 0;
    }
}

void FUN_141ce6920(StaticTexture* self)
{
    self->vtable = DAT_142e33378;
    ClearContainedIDs(&self->ContainedIDs);
    ClearContainedIDs(&self->ContainedIDs);
    FUN_141b10fc0(&self->ContainedIDs.size);
    FUN_141b11250(&self->ContainedIDs);
    self->vtable = DAT_142e33218;
    FUN_141ba4af0(self);
}
}   // namespace f4m_141ce6920

// @f4 0x141ce69a0
namespace f4m_141ce69a0 {
extern unsigned char DAT_1461e0900[];
struct VolatileSlot
{
    volatile uint32_t value; // +0x0
};

struct LoadDesc
{
    uint32_t m0; // +0x0
    uint32_t m4; // +0x4
    uint32_t m8; // +0x8
    uint32_t mc; // +0xc
    uint32_t m10; // +0x10
    uint32_t m14; // +0x14
};
extern "C" unsigned char FUN_141ce65f0(__int64, __int64, __int64);
__int64 FUN_141cee2e0(__int64, int) throw();
void* FUN_141d0f4b0(__int64, __int64);

int FUN_141ce69a0(__int64 a0, __int64 a1, int a2)
{
    unsigned int v1007;
    unsigned int v1008;
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1026;
    unsigned int v1027;
    
    __int64 v1040;
    __int64 v1041;
    __int64 v1042;
    __int64 v1043;
    __int64 v1044;
    __int64 v1045;
    __int64 v1046;
    __int64 v1047;
    __int64 v1048;
    __int64 v1049;
    __int64 v1050;
    __int64 v1051;
    __int64 v1052;
    unsigned int v1053;
    unsigned char v1054;
    __int64 v1056;
    unsigned char v1055;
    __int64 v1058;
    __int64 v1059;
    unsigned char v1064;
    __int64 v1073;
    __int64 v1074;
    __int64 v1075;
    __int64 v1076;
    unsigned int v1077;
    __int64 v1078;
    __int64 v1079;
    __int64 v1080;
    __int64 v1081;
    __int64 v1082;
    unsigned int v1084;
    unsigned int v1087;
    __int64 t10;
    __int64 t11;
    unsigned char t14;
    __int64 t24;
    __int64 t25;
    v1007 = (unsigned int)((unsigned int)0);
    v1008 = (unsigned int)((unsigned int)(a2));
    v1009 = (__int64)((__int64)(a1));
    v1010 = (__int64)((__int64)(a0));
    __int64 v1002;
    if ((unsigned int)(a2) > (unsigned int)*(int*)((char*)((__int64)(a0)) + 72)) {
        v1011 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 56));
        if (v1011 != (__int64)0) {
            v1012 = (__int64)((__int64)DAT_1461e0900);
            FUN_141d0f4b0((__int64)(v1012), (__int64)(v1011));
            *(__int64*)((char*)(v1010) + 56) = (__int64)(v1007);
        }
        v1026 = (__int64)(v1010 + (__int64)96);
        if ((__int64)*(__int64*)((char*)(v1010) + 96) != v1007) {
            *(int*)((char*)(v1026) + 16) = (int)((unsigned int)(v1007));
        }
        v1027 = (unsigned int)(v1008);
        v1002 = (__int64)FUN_141cee2e0((__int64)(v1026), (int)((int)(v1027)));
        *(int*)((char*)(v1010) + 72) = (int)(v1008);
    }
    ((VolatileSlot*)((char*)(v1010) + 88))->value = (unsigned int)((unsigned int)(v1007));
    *(int*)((char*)(v1010) + 80) = (int)(v1008);
    *(int*)((char*)(v1010) + 92) = (int)(v1008);
    *(int*)((char*)(v1010) + 84) = (int)((unsigned int)(v1007));
    if (v1008 != (unsigned int)0) {
        v1040 = (__int64)(v1009 + (__int64)12);
        do {
            v1041 = (unsigned int)(*(int*)((char*)(v1040)));
            *(unsigned char*)((char*)(v1040) + 8) = (unsigned char)((unsigned char)0);
            if ((unsigned int)(v1041) < (unsigned int)*(int*)((char*)(v1010) + 72)) {
                t10 = (__int64)(v1041 << (int)1);
                v1042 = (__int64)(v1041 + t10);
                v1043 = (__int64)(*(__int64*)((char*)(v1010) + 96));
                v1044 = (unsigned int)(*(int*)((char*)(v1043) + (v1042)*4 + 4));
                t11 = (__int64)(v1042 << (int)2);
                v1045 = (__int64)(v1043 + t11);
                v1046 = (unsigned int)(*(int*)((char*)(v1040) - 8));
                v1047 = (unsigned int)(*(int*)((char*)(v1045)));
                v1048 = (__int64)(v1046 << (unsigned char)32);
                v1049 = (__int64)(v1044 << (unsigned char)32);
                v1050 = (__int64)(v1049 | v1047);
                v1051 = (unsigned int)(*(int*)((char*)(v1040) - 12));
                v1052 = (__int64)(v1048 | v1051);
                v1053 = (unsigned int)(*(int*)((char*)(v1040) - 4));
                v1054 = (unsigned char)(v1050 == v1052);
                v1055 = (bool)((int)*(int*)((char*)(v1045) + 8) == (int)(v1053));
                t14 = (unsigned char)(v1055 & v1054);
                if (t14 != (unsigned char)0) {
                    *(unsigned char*)((char*)(v1040) + 8) = (unsigned char)((unsigned char)1);
                    *(int*)((char*)(v1010) + 92) -= (int)1;
                    *(int*)((char*)(v1010) + 88) += (int)1;
                    continue;
                }
                v1056 = (unsigned int)((unsigned int)(v1007));
                v1058 = (__int64)&((LoadDesc*)(v1009))[v1056];
                v1059 = (__int64)(v1010);
                v1064 = (unsigned char)FUN_141ce65f0((__int64)(v1059), (__int64)(v1058), (__int64)(v1045));
                if ((__int64)*(__int64*)((char*)(v1010) + 56) == (__int64)0) goto L141ce6ad7;
                if ((unsigned char)*(unsigned char*)((char*)(v1040) + 8) != (unsigned char)0) {
                    *(int*)((char*)(v1010) + 92) -= (int)1;
                    if (v1064 != (unsigned char)0) {
                        *(int*)((char*)(v1010) + 88) += (int)1;
                    }
                    v1073 = (unsigned int)(*(int*)((char*)(v1040)));
                    t24 = (v1073 << (int)1);
                    v1074 = (__int64)(v1073 + t24);
                    v1075 = (__int64)(*(__int64*)((char*)(v1010) + 96));
                    t25 = (__int64)(v1074 << (int)2);
                    v1076 = (__int64)(v1075 + t25);
                    v1077 = (unsigned int)(*(int*)((char*)(v1040) - 4));
                    *(int*)((char*)(v1076) + 8) = (int)(v1077);
                    v1078 = (unsigned int)(*(int*)((char*)(v1040) - 8));
                    v1079 = (unsigned int)(*(int*)((char*)(v1040) - 12));
                    v1080 = (__int64)(v1078 << (unsigned char)32);
                    v1081 = (__int64)(v1080 | v1079);
                    *(int*)((char*)(v1076)) = (int)((unsigned int)(v1081));
                    v1082 = (__int64)((unsigned __int64)(v1081) >> (unsigned char)32);
                    *(int*)((char*)(v1076) + 4) = (int)((unsigned int)(v1082));
                }
            }
        } while (((++v1007), (v1040 = (__int64)(v1040 + (__int64)24)), v1007) < v1008);
        L141ce6ad7:;
    }
    v1084 = (unsigned int)(v1008 - (unsigned int)*(int*)((char*)(v1010) + 92));
    v1087 = (unsigned int)(v1084);
    return (int)((int)(v1087));
}
}   // namespace f4m_141ce69a0

// @f4 0x141ce6b00
namespace f4m_141ce6b00 {
void FUN_141b0f450(void* manager, uint32_t* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1461e0900;

inline void* MemoryManagerAllocate(size_t size) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

inline void MemoryManagerFree(void* memory) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

// BSResource::FileID  // src: PDB 1.10.155
struct BSResourceFileID {
    uint32_t file;   // 00
    uint32_t ext;    // 04

    uint64_t Combined() const { return static_cast<uint64_t>(file) | (static_cast<uint64_t>(ext) << 32); }
};

// BSResource::ID  // src: PDB 1.10.155
struct BSResourceID {
    BSResourceFileID fileID;  // 00
    uint32_t dir;             // 08
};

// BSTextureArray::StaticTexture::LoadDesc  // src: PDB 1.10.155
struct LoadDesc {
    uint32_t idFileLo;   // 00
    uint32_t idFileHi;   // 04
    uint32_t idDir;      // 08
    uint32_t index;      // 0c
    uint32_t priority;   // 10
    bool success;        // 14

    LoadDesc() : idFileLo(0), idFileHi(0), idDir(0) {}

    void SetID(const BSResourceID& id) {
        idDir = id.dir;
        uint64_t file = id.fileID.Combined();
        idFileLo = static_cast<uint32_t>(file);
        idFileHi = static_cast<uint32_t>(file >> 32);
    }

    static void* operator new[](size_t size) { return MemoryManagerAllocate(size); }
    static void operator delete[](void* memory) { MemoryManagerFree(memory); }
};

struct StaticTextureVTable {
    char pad[0x148];
    void (*StartLoadSlices)(void* self, LoadDesc* descs, unsigned int count, unsigned int index);
};

struct ContainedIDsArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// BSTextureArray::StaticTextureIndexed  // src: PDB 1.10.155
struct StaticTextureIndexed {
    StaticTextureVTable* vtbl;
    char pad08[0x18 - 0x08];
    unsigned int uiFlags;
    char pad1C[0x30 - 0x1C];
    void* spStream;
    void* pRendererTexture;
    unsigned char DesiredDegradeLevel;
    char pad41;
    unsigned char m_bIsDDX : 1;
    unsigned char m_bIsSRGB : 1;
    unsigned char padBits : 6;
    char pad43[0x48 - 0x43];
    unsigned int uiSliceCount;
    unsigned int uiMipCount;
    unsigned int uiLoadCount;
    unsigned int uiStreamLoadedCount;
    unsigned int uiLooseLoadedCount;
    unsigned int uiFailureCount;
    ContainedIDsArray ContainedIDs;
};

void FUN_141ce7580(ContainedIDsArray* destination, ContainedIDsArray* source);
void FUN_140125260(void* destination, const void* source);
void FUN_141d0f4a0(void* renderer, void* texture);
void FUN_141d0f4b0(void* renderer, void* texture);

// BSTextureArray::StaticTextureIndexed::CopyFrom  // src: PDB 1.10.155
void FUN_141ce6b00(StaticTextureIndexed* self, StaticTextureIndexed* source, bool shareMemory)
{
    if (source == self)
        return;

    if (shareMemory) {
        ContainedIDsArray& selfIDs = self->ContainedIDs;
        if (selfIDs.data != 0)
            selfIDs.size = 0;
        FUN_141ce7580(&source->ContainedIDs, &selfIDs);

        void* oldTexture = self->pRendererTexture;
        if (oldTexture != 0)
            FUN_141d0f4b0(&DAT_1461e0900, oldTexture);

        self->uiSliceCount = source->uiSliceCount;
        self->uiMipCount = source->uiMipCount;
        self->uiLoadCount = source->uiLoadCount;
        self->uiStreamLoadedCount = source->uiStreamLoadedCount;
        self->uiLooseLoadedCount = source->uiLooseLoadedCount;
        self->uiFailureCount = source->uiFailureCount;
        self->uiFlags = source->uiFlags;
        FUN_140125260(&self->spStream, &source->spStream);

        void* texture = source->pRendererTexture;
        self->pRendererTexture = texture;
        FUN_141d0f4a0(&DAT_1461e0900, texture);

        self->DesiredDegradeLevel = source->DesiredDegradeLevel;
        StaticTextureIndexed* dst = self;
        const StaticTextureIndexed* srcTex = source;
        dst->m_bIsDDX = srcTex->m_bIsDDX;
        dst->m_bIsSRGB = srcTex->m_bIsSRGB;
    }
    else {
        self->uiMipCount = source->uiMipCount;
        self->uiSliceCount = 0;
        LoadDesc* descs = new LoadDesc[source->uiLoadCount];

        uint32_t i;
        for (i = 0; i < source->uiLoadCount; ++i) {
            const BSResourceID& id = static_cast<BSResourceID*>(source->ContainedIDs.data)[i];
            LoadDesc& desc = descs[i];
            desc.SetID(id);
            descs[i].index = i;
            descs[i].priority = 0;
            descs[i].success = false;
        }

        self->vtbl->StartLoadSlices(self, descs, source->uiLoadCount, i);
        delete[] descs;
    }
}
}   // namespace f4m_141ce6b00

// @f4 0x141ce6d20
namespace f4m_141ce6d20 {
// The engine's dynamic array over the shared bases.  src: RTTI (class key)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }
};

namespace BSResource
{
    // src: PDB 1.10.155
    struct FileID
    {
        unsigned int uiFile;
        unsigned int uiExt;

        // The file and extension hashes as one 64-bit key.  src: reasoned name
        uint64_t QKey() const { return (static_cast<uint64_t>(uiExt) << 32) | uiFile; }
        bool operator==(const FileID& arRHS) const { return QKey() == arRHS.QKey(); }
    };

    // src: PDB 1.10.155
    struct ID : FileID
    {
        unsigned int uiDir;

        bool operator==(const ID& arRHS) const { return FileID::operator==(arRHS) & (uiDir == arRHS.uiDir); }
    };
}

// src: RTTI
class NiObject : public NiRefObject
{
};

// src: RTTI; field offsets from public modding-community layouts, field names reasoned
class NiTexture : public NiObject
{
public:
    const char* pName;
    unsigned int uiFormat;
    unsigned int uiFlags;
    NiTexture* pPrev;
    NiTexture* pNext;
    void* pSourceData;
    void* pRendererData;
    unsigned short usWidth;
    unsigned short usHeight;
    unsigned int uiMipLevels;
};

class BSTextureArray
{
public:
    // src: PDB 1.10.155
    class StaticTexture : public NiTexture
    {
    public:
        unsigned int uiSliceCount;
        unsigned int uiMipCount;
        unsigned int uiLoadCount;
        volatile unsigned int uiStreamLoadedCount;
        unsigned int uiLooseLoadedCount;
        unsigned int uiFailureCount;
    };

    // src: PC_PDB_2019 0x141ce6d20 (layout)
    class StaticTextureIndexed : public StaticTexture
    {
    public:
        BSTArray<BSResource::ID, BSTArrayHeapAllocator> ContainedIDs;

        unsigned int FindSlice(BSResource::ID const& arID) const;
    };
};

// src: PC_PDB_2019 0x141ce6d20
unsigned int BSTextureArray::StaticTextureIndexed::FindSlice(BSResource::ID const& arID) const
{
    unsigned int uiSlice = 0xFFFFFFFF;
    for (unsigned int i = 0; i < uiSliceCount; ++i)
    {
        if (ContainedIDs[i] == arID)
        {
            uiSlice = i;
            break;
        }
    }
    return uiSlice;
}
}   // namespace f4m_141ce6d20
