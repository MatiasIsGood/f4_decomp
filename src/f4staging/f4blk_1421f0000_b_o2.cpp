// src/f4staging/f4blk_1421f0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <string.h>

// @f4 0x1421fb050
namespace f4m_1421fb050 {
extern "C" {
extern void (__stdcall* DAT_142c17538)(void* criticalSection);
extern void (__stdcall* DAT_142c17530)(void* criticalSection);
}

namespace Scaleform { namespace GFx { struct ResourceId; struct ExportTable; } }
int64_t FUN_1421efba0(const Scaleform::GFx::ExportTable* exportsByResourceId, const Scaleform::GFx::ResourceId& rid);

namespace Scaleform {

struct String {
    void* pData;
};

namespace GFx {

struct ResourceId {
    uint32_t Id;

    ResourceId(const ResourceId& other) : Id(other.Id) {}
};

struct ExportEntry {
    int64_t nextInChain;
    String name;
    ResourceId id;
    uint32_t hashValue;
    uint64_t reserved;
};

struct ExportTable {
    ExportEntry* pTable;
};


struct ResourceLock {
    uint8_t criticalSection[0x28];
};

struct LoadTaskData {
    uint8_t unknown00[0xe4];
    int32_t loadState;
    uint8_t unknownE8[0x60];
    ResourceLock resourceLock;     // 0x148
    uint8_t unknown170[0x18];
    ExportTable exportsByResourceId; // 0x188

    const String* GetNameOfExportedResource(const ResourceId& rid) const
    {
        int64_t index = FUN_1421efba0(&exportsByResourceId, rid);
        if (index >= 0) {
            ExportEntry* entry = &exportsByResourceId.pTable[index + 1];
            if (entry) {
                return &entry->name;
            }
        }
        return 0;
    }
};

struct ResourceLocker {
    LoadTaskData* pLockedData;

    void Enter(LoadTaskData* data)
    {
        pLockedData = 0;
        if (data->loadState < 2) {
            pLockedData = data;
            DAT_142c17538(&data->resourceLock);
        }
    }

    void Leave()
    {
        if (pLockedData) {
            DAT_142c17530(&pLockedData->resourceLock);
        }
    }
};

struct MovieDataDef {
    uint8_t unknown00[0x40];
    LoadTaskData* pData;
};

struct MovieDefBindStates {
    uint8_t unknown00[0x18];
    MovieDataDef* pDataDef;
};

struct MovieDefImpl {
    uint8_t unknown00[0x38];
    MovieDefBindStates* pBindData;

    const String* GetNameOfExportedResource(ResourceId rid) const;
};

// src: PC_PDB_2019 0x1421fb050
const String* MovieDefImpl::GetNameOfExportedResource(ResourceId rid) const
{
    ResourceLocker locker;
    locker.Enter(pBindData->pDataDef->pData);
    const String* name = pBindData->pDataDef->pData->GetNameOfExportedResource(rid);
    locker.Leave();
    return name;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421fb050

// @f4 0x1421fb120
namespace f4m_1421fb120 {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* criticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* criticalSection);

namespace Scaleform {

class Lock
{
public:
    void DoLock() { EnterCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(cs)); }
    void Unlock() { LeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(cs)); }

    uint64_t cs[5];

    class Locker
    {
    public:
        Lock* pLock;
        Locker(Lock* lock) : pLock(lock) { pLock->DoLock(); }
        ~Locker() { pLock->Unlock(); }
    };
};

namespace GFx {

class ExecuteTag;

namespace TimelineDef {
struct Frame
{
    ExecuteTag** pTagPtrList;
    unsigned int TagCount;

    Frame(const Frame& other) : pTagPtrList(other.pTagPtrList), TagCount(other.TagCount) {}
};
}

namespace MovieDataDef {

enum MovieLoadState
{
    LS_Uninitialized,
    LS_LoadingFrames,
    LS_LoadFinished,
    LS_LoadCanceled,
    LS_LoadError
};

class LoadTaskData
{
public:
    TimelineDef::Frame const GetPlaylist(int frameNumber) const;

    uint8_t baseAndHeader[0xe4];
    MovieLoadState LoadState;
    uint8_t loadingFields[0x190 - 0xe8];
    mutable Lock PlaylistLock;
    TimelineDef::Frame* PlaylistData;
    uint64_t PlaylistSize;
    uint64_t PlaylistPolicy;
};

// src: PC_PDB_2019 0x1421fb120
TimelineDef::Frame const LoadTaskData::GetPlaylist(int frameNumber) const
{
    if (LoadState >= LS_LoadFinished)
        return PlaylistData[frameNumber];
    Lock::Locker guard(&PlaylistLock);
    return PlaylistData[frameNumber];
}

}
}
}
}   // namespace f4m_1421fb120

// @f4 0x1421fb1c0
namespace f4m_1421fb1c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
};

void FUN_1421fb120(void*, void*);

void* FUN_1421fb1c0(Object* apArg1, void* apArg2)
{
    FUN_1421fb120(apArg1->m40, apArg2);
    return apArg2;
}
}   // namespace f4m_1421fb1c0

// @f4 0x1421fb2c0
namespace f4m_1421fb2c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* FUN_1421fb2c0(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace f4m_1421fb2c0

// @f4 0x1421fb2d0
namespace f4m_1421fb2d0 {
namespace Scaleform {

class String {
public:
    void* pData;
};

namespace GFx {

class LoadStates {
public:
    const String& GetRelativePath() const;   // src: PC_PDB_2019 0x1421fb2d0
private:
    char reserved[0x68];
    String RelativePath;
};

const String& LoadStates::GetRelativePath() const {
    return RelativePath;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421fb2d0

// @f4 0x1421fb5e0
namespace f4m_1421fb5e0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
};


void* FUN_1421fb5e0(Object* apArg1)
{
    return apArg1->m20->m38;
}
}   // namespace f4m_1421fb5e0

// @f4 0x1421fb5f0
namespace f4m_1421fb5f0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1421fb5f0();
};

int BGSActionData::FUN_1421fb5f0() {
    return 0;
}
}   // namespace f4m_1421fb5f0

// @f4 0x1421fb600
namespace f4m_1421fb600 {
// addr: 0x1421fb600
// src: reasoned from disassembly and shared symbol map

namespace Scaleform {

    const char* GetShortFilename(const char* name);

    union DataDescUnion_1421fb600 {
        void* pData;
        unsigned __int64 HeapTypeBits;
    };

    struct DataDesc_1421fb600 {
        char pad[0xc];
        char Data[1];
    };

    class String final {
    public:
        String(const char* text);

        inline DataDesc_1421fb600* GetData() const
        {
            DataDescUnion_1421fb600 u;
            u.pData = pData;
            u.HeapTypeBits = (u.HeapTypeBits & ~(unsigned __int64)3);
            return (DataDesc_1421fb600*)u.pData;
        }

        const char* ToCStr() const { return GetData()->Data; }

        void* pData;
    };

    namespace GFx {

        struct LoadTaskData_1421fb600 {
            const char* GetFileURL() const { return FileURL.ToCStr(); }

            char pad[0x48];
            String FileURL;
        };

        class MovieDataDef_1421fb600 {
        public:
            virtual String FUN_1421fb600() const;
            const char* GetFileURL() const { return pData->GetFileURL(); }

            char pad[0x18];
            LoadTaskData_1421fb600* pData;
        };

        String MovieDataDef_1421fb600::FUN_1421fb600() const
        {
            return String(GetShortFilename(GetFileURL()));
        }

    }

}
}   // namespace f4m_1421fb600

// @f4 0x1421fb640
namespace f4m_1421fb640 {
void FUN_142122ec0(void*, void*);

void* FUN_1421fb640(void* apArg1, void* apArg2)
{
    FUN_142122ec0(apArg2, apArg2);
    return apArg2;
}
}   // namespace f4m_1421fb640

// @f4 0x1421fb660
namespace f4m_1421fb660 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};


void* FUN_1421fb660(Object* apArg1)
{
    if (apArg1 != 0)
    {
        return &apArg1->m20;
    }
    return 0;
}
}   // namespace f4m_1421fb660

// @f4 0x1421fb670
namespace f4m_1421fb670 {
namespace Scaleform { namespace GFx {
class MovieDefImpl { public: virtual unsigned int GetResourceTypeCode() const; };
// src: PC_PDB_2019 0x1421fb670
unsigned int MovieDefImpl::GetResourceTypeCode() const { return 0x8000; }
} }
}   // namespace f4m_1421fb670

// @f4 0x1421fb680
namespace f4m_1421fb680 {
namespace Scaleform { namespace GFx {
class MovieDefImpl { public: virtual unsigned int FUN_1421fb680() const; };
// src: PC_PDB_2019 0x1421fb680
unsigned int MovieDefImpl::FUN_1421fb680() const { return 0x300; }
} }
}   // namespace f4m_1421fb680

// @f4 0x1421fb690
namespace f4m_1421fb690 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual unsigned char vf2();
};


int FUN_1421fb690(Object* apArg1)
{
    return apArg1->vf2();
}
}   // namespace f4m_1421fb690

// @f4 0x1421fb6b0
namespace f4m_1421fb6b0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    Object2* m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0x78];
    int m78; // +0x78
};


int FUN_1421fb6b0(Object* apArg1)
{
    return apArg1->m40->m78;
}
}   // namespace f4m_1421fb6b0

// @f4 0x1421fb6c0
namespace f4m_1421fb6c0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x18];
    Object3* m18; // +0x18
};

struct Object3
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
};


void FUN_1421fb6c0(Object* apArg1)
{
    apArg1->m38->m18->vf17();
}
}   // namespace f4m_1421fb6c0

// @f4 0x1421fb6e0
namespace f4m_1421fb6e0 {
struct Entry
{
    uint8_t unknown000[0x38];
};

struct ArrayData
{
    Entry* entries;
    uint64_t count;
};

struct Object
{
    uint8_t unknown000[0x200];
    ArrayData* data;
};

Entry* FUN_1421fb6e0(Object* object, uint64_t index)
{
    ArrayData* data = object->data;
    if (data != NULL && index < data->count)
        return data->entries + index;
    return NULL;
}
}   // namespace f4m_1421fb6e0

// @f4 0x1421fb700
namespace f4m_1421fb700 {
struct Entry
{
    uint8_t unknown000[0x38];
};

struct ArrayData
{
    Entry* entries;
    uint64_t count;
};

struct Object
{
    uint8_t unknown000[0x200];
    ArrayData* data;
};

Entry* FUN_1421fb700(Object* object, uint64_t index)
{
    ArrayData* data = object->data;
    if (data != NULL && index < data->count)
        return data->entries + index;
    return NULL;
}
}   // namespace f4m_1421fb700

// @f4 0x1421fb720
namespace f4m_1421fb720 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x200];
    Object2* m200; // +0x200
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object3
{
    void* m0; // +0x0
};


void* FUN_1421fb720(Object* apArg1, Object3* apArg2)
{
    if (apArg1->m200 != 0)
    {
        apArg2->m0 = apArg1->m200->m8;
        return apArg1->m200->m0;
    }
    apArg2->m0 = 0;
    return 0;
}
}   // namespace f4m_1421fb720

// @f4 0x1421fb750
namespace f4m_1421fb750 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x200];
    Object2* m200; // +0x200
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object3
{
    void* m0; // +0x0
};


void* FUN_1421fb750(Object* apArg1, Object3* apArg2)
{
    if (apArg1->m200 != 0)
    {
        apArg2->m0 = apArg1->m200->m8;
        return apArg1->m200->m0;
    }
    apArg2->m0 = 0;
    return 0;
}
}   // namespace f4m_1421fb750

// @f4 0x1421fb8f0
namespace f4m_1421fb8f0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace GFx {

class StateBag
{
public:
    uint8_t unknown000[0x10];
};

class StateBagBase
{
public:
    uint8_t unknown000[0x10];
};

class StateBagImpl : public StateBagBase, public StateBag
{
};

class MovieDef
{
public:
    uint8_t unknown000[8];
};

class MovieDefImpl : public MovieDef
{
public:
    StateBagImpl* pStateBag;
};

}
}

Scaleform::GFx::StateBag* FUN_1421fb8f0(const Scaleform::GFx::MovieDefImpl* object)
{
    Scaleform::GFx::StateBagImpl* stateBag = object->pStateBag;
    if (stateBag != NULL)
        return stateBag;
    return NULL;
}
}   // namespace f4m_1421fb8f0

// @f4 0x1421fb900
namespace f4m_1421fb900 {
// Empty stub: returns immediately without touching any state.
void FUN_1421fb900() {
}
}   // namespace f4m_1421fb900

// @f4 0x1421fb910
namespace f4m_1421fb910 {
// Empty stub: returns immediately without touching any state.
void FUN_1421fb910() {
}
}   // namespace f4m_1421fb910

// @f4 0x1421fb920
namespace f4m_1421fb920 {
// Empty stub: returns immediately without touching any state.
void FUN_1421fb920() {
}
}   // namespace f4m_1421fb920

// @f4 0x1421fb930
namespace f4m_1421fb930 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1421fb930();
};

int BGSActionData::FUN_1421fb930() {
    return 0;
}
}   // namespace f4m_1421fb930

// @f4 0x1421fb940
namespace f4m_1421fb940 {
int FUN_1421fb940()
{
    return 2;
}
}   // namespace f4m_1421fb940

// @f4 0x1421fb950
namespace f4m_1421fb950 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1421fb950();
};

int BGSActionData::FUN_1421fb950() {
    return 0;
}
}   // namespace f4m_1421fb950

// @f4 0x1421fb960
namespace f4m_1421fb960 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    Object2* m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0x54];
    int m54; // +0x54
};


int FUN_1421fb960(Object* apArg1)
{
    return apArg1->m40->m54;
}
}   // namespace f4m_1421fb960

// @f4 0x1421fb970
namespace f4m_1421fb970 {
struct Inner_1421fb970
{
    void** vtable;
};

struct Middle_1421fb970
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Inner_1421fb970* inner;   
};

struct Outer_1421fb970
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    Middle_1421fb970* middle; 
};

void FUN_1421fb970(Outer_1421fb970* outer)
{
    Inner_1421fb970* inner = outer->middle->inner;
    ((void (*)(Inner_1421fb970*))inner->vtable[9])(inner);
}
}   // namespace f4m_1421fb970

// @f4 0x1421fb980
namespace f4m_1421fb980 {
extern float DAT_142c54428;

struct Inner_1421fb980
{
    char pad00[0x60];
    float minValue;   
    char pad64[4];
    float maxValue;   
};

struct Object_1421fb980
{
    char pad00[0x40];
    Inner_1421fb980* inner;   
};

float FUN_1421fb980(Object_1421fb980* object)
{
    Inner_1421fb980* inner = object->inner;
    return ceilf((inner->maxValue - inner->minValue) * DAT_142c54428);
}
}   // namespace f4m_1421fb980

// @f4 0x1421fb9a0
namespace f4m_1421fb9a0 {
struct Inner_1421fb9a0
{
    char pad00[0x60];
    float low;
    char pad64[4];
    float high;
};

struct Mid_1421fb9a0
{
    char pad00[0x40];
    Inner_1421fb9a0* inner;
};

struct MidHolder_1421fb9a0
{
    char pad00[0x18];
    Mid_1421fb9a0* mid;
};

struct Outer_1421fb9a0
{
    char pad00[0x38];
    MidHolder_1421fb9a0* holder;
};

extern float DAT_142c54428;

float FUN_1421fb9a0(Outer_1421fb9a0* outer)
{
    Inner_1421fb9a0* inner = outer->holder->mid->inner;
    float span = inner->high - inner->low;
    return ceilf(span * DAT_142c54428);
}
}   // namespace f4m_1421fb9a0

// @f4 0x1421fb9d0
namespace f4m_1421fb9d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x1e8];
    int m1e8; // +0x1e8
};


bool FUN_1421fb9d0(Object* apArg1)
{
    return (apArg1->m1e8 > 0);
}
}   // namespace f4m_1421fb9d0

// @f4 0x1421fb9e0
namespace f4m_1421fb9e0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    Object2* m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0x1e8];
    int m1e8; // +0x1e8
};


bool FUN_1421fb9e0(Object* apArg1)
{
    return (apArg1->m40->m1e8 > 0);
}
}   // namespace f4m_1421fb9e0

// @f4 0x1421fb9f0
namespace f4m_1421fb9f0 {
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
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
};


void FUN_1421fb9f0(Object* apArg1)
{
    apArg1->m18->vf17();
}
}   // namespace f4m_1421fb9f0

// @f4 0x1421fba00
namespace f4m_1421fba00 {
// Empty stub: returns immediately without touching any state.
void FUN_1421fba00() {
}
}   // namespace f4m_1421fba00

// @f4 0x1421fba10
namespace f4m_1421fba10 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern void FUN_1421fd2a0(uint64_t, uint64_t);
extern void FUN_1421fe790(uint64_t, uint64_t, uint64_t);

void FUN_1421fba10(int64_t argument1)
{
  EnterCriticalSection((void *)(argument1 + 400));
  FUN_1421fd2a0((uint64_t)(argument1 + 0x1b8), (uint64_t)(*(uint32_t *)(argument1 + 0x74)));
  FUN_1421fd2a0((uint64_t)(argument1 + 0x1d0), (uint64_t)(*(uint32_t *)(argument1 + 0x74)));
  *(uint32_t *)(argument1 + 0x1e8) = 0;
  LeaveCriticalSection((void *)(argument1 + 400));
  FUN_1421fe790((uint64_t)(argument1), (uint64_t)(*(uint32_t *)(argument1 + 0x74)), (uint64_t)(2));
  return;
}
}   // namespace f4m_1421fba10

// @f4 0x1421fbf40
namespace f4m_1421fbf40 {
// src: PDB 1.10.155

namespace Scaleform {
namespace GFx {

class GFxResourceKey
{
public:
    void* pKeyInterface;
    void* pKeyData;
};

// A string handle whose payload sits at +0xc behind two tag bits.
class String
{
public:
    const char* ToCStr() const
    {
        return (const char*)(((uintptr_t)pData & ~(uintptr_t)3) + 0xc);
    }

    const void* pData;
};

struct FileKey
{
    void* pUnk00;      // +0x00
    void* pUnk08;      // +0x08
    String Filename;   // +0x10
    uint64_t fileSize; // +0x18
    uint64_t unk20;    // +0x20
    uint64_t modTime;  // +0x28
};

class GFxMovieDataDefFileKeyInterface
{
public:
    bool KeyEquals(const FileKey* pkey, const GFxResourceKey& key) const;
};

bool GFxMovieDataDefFileKeyInterface::KeyEquals(const FileKey* pkey, const GFxResourceKey& key) const
{
    if (this != key.pKeyInterface)
        return false;
    const FileKey* pother = (const FileKey*)key.pKeyData;
    return pkey->fileSize == pother->fileSize &&
           pkey->modTime == pother->modTime &&
           pkey->unk20 == pother->unk20 &&
           strcmp(pkey->Filename.ToCStr(), pother->Filename.ToCStr()) == 0;
}

}
}
}   // namespace f4m_1421fbf40

// @f4 0x1421fbfb0
namespace f4m_1421fbfb0 {
struct Node_1421fbfb0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};

struct Object_1421fbfb0 {
    void* key;
    Node_1421fbfb0* node;
};

static inline bool InnerEqual_1421fbfb0(const Node_1421fbfb0* a, const Node_1421fbfb0* b)
{
    return a->unk10 == b->unk10
        && a->unk18 == b->unk18
        && a->unk20 == b->unk20
        && a->unk30 == b->unk30
        && a->unk38 == b->unk38
        && a->unk40 == b->unk40
        && a->unk48 == b->unk48;
}

bool FUN_1421fbfb0(void* key, Node_1421fbfb0* other, Object_1421fbfb0* pair)
{
    if (key != pair->key)
        return false;

    Node_1421fbfb0* node = pair->node;
    return other->unk10 == node->unk10
        && InnerEqual_1421fbfb0((Node_1421fbfb0*)other->unk18, (Node_1421fbfb0*)node->unk18);
}
}   // namespace f4m_1421fbfb0
