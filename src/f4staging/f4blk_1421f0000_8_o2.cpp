// src/f4staging/f4blk_1421f0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x1421f8060
namespace f4m_1421f8060 {
struct Source_1421f8060
{
    uint64_t unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
    void* unk20;
    uint64_t unk28;
    void* unk30;
};

struct Dest_1421f8060
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
};
void FUN_1421247a0(void*,void*,void*);
void FUN_1421f6840(void* dest, void* src, void* count);

void FUN_1421f8060(Dest_1421f8060* dest, Source_1421f8060* source)
{
    if (dest == 0)
        return;

    FUN_1421247a0((void*)dest, (void*)source, source->unk08);
    dest->unk10 = source->unk10;
    dest->unk14 = source->unk14;
    void** slot = &dest->unk18;
    slot[0] = 0;
    slot[1] = 0;
    slot[2] = 0;
    slot[3] = source->unk30;
    FUN_1421f6840(slot, source->unk18, source->unk20);
}
}   // namespace f4m_1421f8060

// @f4 0x1421f80c0
namespace f4m_1421f80c0 {
void FUN_1421281b0(void* value);

struct ReferenceHolder
{
    void* unknown000;
};

void FUN_1421f80c0(ReferenceHolder* object, ReferenceHolder* source)
{
    if (object == NULL)
        return;
    void* value = source->unknown000;
    if (value != NULL)
        FUN_1421281b0(value);
    object->unknown000 = source->unknown000;
}
}   // namespace f4m_1421f80c0

// @f4 0x1421f8130
namespace f4m_1421f8130 {
void FUN_1421247a0(void* dest, void* src, void* extra);

struct Item_1421f8130
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};

void FUN_1421f8130(Item_1421f8130* dest, uint64_t count, Item_1421f8130* src)
{
    for (uint64_t i = 0; i < count; ++i)
    {
        if (dest != 0)
        {
            FUN_1421247a0(dest, src, *(void**)((uint8_t*)src + 8));
            dest->unk10 = src->unk10;
        }
        ++dest;
        ++src;
    }
}
}   // namespace f4m_1421f8130

// @f4 0x1421f8450
namespace f4m_1421f8450 {
struct MemoryManager_1421f7e50;

struct Result_1421f8450;
struct Arg1_1421f8450;
struct Arg2_1421f8450;
struct Arg3_1421f8450;
struct Arg4_1421f8450;
struct Allocator_1421f8450;

extern MemoryManager_1421f7e50* DAT_146577eb0;
extern const char DAT_14386d190[];

void* FUN_1421f1600(void* memory, Arg1_1421f8450* a1, Arg2_1421f8450* a2, Arg3_1421f8450* a3, Arg4_1421f8450* a4);
void FUN_1421270d0(Result_1421f8450* result, const char* name, void* value);
void FUN_14210ec90(void* value);

Result_1421f8450* FUN_1421f8450(Result_1421f8450* result, Arg1_1421f8450* a1, Arg2_1421f8450* a2, Arg3_1421f8450* a3, Arg4_1421f8450* a4)
{
    Allocator_1421f8450* allocator = (*reinterpret_cast<Allocator_1421f8450**>(&DAT_146577eb0));
    void* memory = (*(void* (__fastcall**)(Allocator_1421f8450*, int, int))(*reinterpret_cast<void***>(allocator) + 10))(allocator, 0x30, 0);
    void* value;
    if (memory)
        value = FUN_1421f1600(memory, a1, a2, a3, a4);
    else
        value = 0;

    FUN_1421270d0(result, DAT_14386d190, value);

    if (value)
        FUN_14210ec90(value);

    return result;
}
}   // namespace f4m_1421f8450

// @f4 0x1421f84f0
namespace f4m_1421f84f0 {
struct Object;

struct Object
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
    virtual void* vf10(int, int);
};

extern Object* DAT_146577eb0;
extern unsigned char DAT_14386d198[];
void FUN_14210ec90(void*);
void FUN_1421270d0(void*, void*, void*);
void* FUN_1421f16e0(void*, void*, void*);

void* FUN_1421f84f0(void* apArg1, void* apArg2, void* apArg3)
{
    void* result = DAT_146577eb0->vf10(0 + 0x20, 0);
    void* value4;
    if (result != 0)
    {
        void* result2 = FUN_1421f16e0(result, apArg2, apArg3);
        value4 = result2;
    }
    else
    {
        value4 = 0;
    }
    FUN_1421270d0(apArg1, DAT_14386d198, value4);
    if (value4 != 0)
    {
        FUN_14210ec90(value4);
    }
    return apArg1;
}
}   // namespace f4m_1421f84f0

// @f4 0x1421f8570
namespace f4m_1421f8570 {
namespace Scaleform {

class MemoryHeap;

namespace GFx {

struct ResourceBindData;
class LoadStates;

class ResourceData {
public:
    class DataInterface {
    public:
        virtual ~DataInterface();
        virtual void AddRef(void* hdata) = 0;
        virtual void Release(void* hdata) = 0;
        virtual bool CreateResource(void* hdata, ResourceBindData* pbindData, LoadStates* plp, MemoryHeap* pheap) const = 0;
    };

    bool CreateResource(ResourceBindData* pbindData, LoadStates* plp, MemoryHeap* pheap) const;

    DataInterface* pInterface;
    void* hData;
};

// src: PC_PDB_2019 0x1421f8570
bool ResourceData::CreateResource(ResourceBindData* pbindData, LoadStates* plp, MemoryHeap* pheap) const {
    return pInterface ? pInterface->CreateResource(hData, pbindData, plp, pheap) : 0;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421f8570

// @f4 0x1421f85b0
namespace f4m_1421f85b0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1421f85b0()
{
    return false;
}
}   // namespace f4m_1421f85b0

// @f4 0x1421f85c0
namespace f4m_1421f85c0 {
// Empty stub: returns immediately without touching any state.
void FUN_1421f85c0() {
}
}   // namespace f4m_1421f85c0

// @f4 0x1421f85d0
namespace f4m_1421f85d0 {
// Empty stub: returns immediately without touching any state.
void FUN_1421f85d0() {
}
}   // namespace f4m_1421f85d0

// @f4 0x1421f85e0
namespace f4m_1421f85e0 {
// src: PC_PDB_2019 0x1421f85e0
class MemoryHeap {
public:
  virtual void VS0(); virtual void VS1(); virtual void VS2(); virtual void VS3(); virtual void VS4(); virtual void VS5();
  virtual void VS6(); virtual void VS7(); virtual void VS8(); virtual void VS9(); virtual void VS10(); virtual void VS11();
  virtual void Free(void* p);
};
extern MemoryHeap* DAT_146577eb0;
void FUN_1421f29f0(void* arr);
struct StrData { __int64 Size; long RefCount; };
struct SceneInfo { unsigned __int64 Name; unsigned __int64 Pad8; unsigned int Offset; unsigned int NumFrames; char Labels[16]; };
void FUN_1421f85e0(SceneInfo* self)
{
  FUN_1421f29f0(self->Labels);
  StrData* d = (StrData*)(self->Name & ~3ULL);
  if (_InterlockedDecrement(&d->RefCount) == 0)
    DAT_146577eb0->Free(d);
}
}   // namespace f4m_1421f85e0

// @f4 0x1421f8730
namespace f4m_1421f8730 {
namespace Scaleform
{
    typedef size_t UPInt;

    template<class T>
    struct ConstructorMov
    {
        // Destroys the elements from the last to the first.
        // src: PC_PDB_2019 0x1421f8730
        static void DestructArray(T* p, UPInt count)
        {
            p += count - 1;
            for (UPInt i = 0; i < count; ++i, --p)
                p->~T();
        }
    };

    template<class C>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        C* pObject;
    };

    namespace GFx
    {
        class Resource
        {
        public:
            virtual ~Resource();
            void Release();
        };
    }

    namespace GFx { 
    class MovieDefImpl : public GFx::Resource
    {
    };
    } 

    template void ConstructorMov<Ptr<GFx::MovieDefImpl> >::DestructArray(Ptr<GFx::MovieDefImpl>* p, UPInt count);
}
}   // namespace f4m_1421f8730

// @f4 0x1421f8780
namespace f4m_1421f8780 {
namespace Scaleform {

class MemoryHeap {
public:
    virtual void vfn00();
    virtual void vfn08();
    virtual void vfn10();
    virtual void vfn18();
    virtual void vfn20();
    virtual void vfn28();
    virtual void vfn30();
    virtual void vfn38();
    virtual void vfn40();
    virtual void vfn48();
    virtual void vfn50();
    virtual void vfn58();
    virtual void Free(void* ptr);
};

} // namespace Scaleform

extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

class String {
public:
    struct DataDesc {
        unsigned __int64 Size;
        volatile long RefCount;
        char Data[1];

        void Release() {
            if (_InterlockedDecrement(&RefCount) == 0) {
                DAT_146577eb0->Free(this);
            }
        }
    };

    union {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };

    DataDesc* GetData() const {
        return reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<unsigned __int64>(3));
    }

    ~String() {
        GetData()->Release();
    }
};

template <class T>
class ConstructorMov {
public:
    static void DestructArray(T* p, unsigned __int64 count);
};

// src: PC_PDB_2019 0x1421f8780
template <>
void ConstructorMov<String>::DestructArray(String* p, unsigned __int64 count) {
    p += count - 1;
    for (unsigned __int64 i = 0; i < count; ++i, --p) {
        p->~String();
    }
}

} // namespace Scaleform
}   // namespace f4m_1421f8780

// @f4 0x1421f87d0
namespace f4m_1421f87d0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp, MovieDefImpl::DoesDirectlyImport
// src: PC_PDB_2019 0x1421f87d0
namespace Scaleform {

typedef unsigned __int64 UPInt;

struct CRITICAL_SECTION {
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION*);

class Lock {
public:
    CRITICAL_SECTION cs;
    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }
    class Locker {
    public:
        Lock* pLock;
        inline Locker(Lock* plock) { pLock = plock; pLock->DoLock(); }
        inline ~Locker() { pLock->Unlock(); }
    };
};

namespace GFx {

class MovieDefImpl;

template<class T> class Ptr
{
public:
    T* pObject;
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
};

template<class T, int Shift, class Policy> class ArrayLH
{
public:
    T*    Data;
    UPInt Size;
    UPInt Policy;
    UPInt GetSize() const { return Size; }
    T& operator[](UPInt i) const { return Data[i]; }
};

class ArrayDefaultPolicy {};

class MovieDefImpl
{
public:
    bool DoesDirectlyImport(const MovieDefImpl* import);

    class BindTaskData
    {
    public:
        char          Unused0[128];
        ArrayLH<Ptr<MovieDefImpl>, 264, ArrayDefaultPolicy> ImportSourceMovies;
        Lock          ImportSourceLock;
        char          Unused1[64];
    };
private:
    char                    pad0[56];
    Ptr<BindTaskData>       pBindData;
};

bool MovieDefImpl::DoesDirectlyImport(const MovieDefImpl* import)
{
    Lock::Locker loc(&pBindData->ImportSourceLock);

    for (UPInt i = 0; i < pBindData->ImportSourceMovies.GetSize(); i++)
    {
        MovieDefImpl* pdef = pBindData->ImportSourceMovies[i];
        if (pdef == import)
            return true;
    }
    return false;
}

}

}
}   // namespace f4m_1421f87d0

// @f4 0x1421f8a50
namespace f4m_1421f8a50 {
extern "C" {
__declspec(dllimport) void __stdcall EnterCriticalSection(void* lpCriticalSection);
__declspec(dllimport) void __stdcall LeaveCriticalSection(void* lpCriticalSection);
}

struct LockLocker {
    void* pCS;
    LockLocker(void* cs) : pCS(cs) { EnterCriticalSection(pCS); }
    ~LockLocker() { LeaveCriticalSection(pCS); }
};

struct Leaf_1421f8a50 {
    char pad00[0x1E8];
    int Count1E8; // +0x1E8
};

struct Mid2_1421f8a50 {
    char pad00[0x40];
    Leaf_1421f8a50* pLeaf; // +0x40
};

struct Mid1_1421f8a50 {
    char pad00[0x18];
    Mid2_1421f8a50* pMid2; // +0x18
};

struct Target_1421f8a50 {
    char pad00[0x38];
    Mid1_1421f8a50* pMid1; // +0x38
};

struct Mgr_1421f8a50 {
    char pad00[0x80];
    Target_1421f8a50** Data; // +0x80
    unsigned __int64 Size;   // +0x88
    unsigned __int64 pad90;
    char CritSec[0x28];      // +0x98

    Target_1421f8a50* GetAt(unsigned int idx) {
        LockLocker lock(CritSec);
        if (idx >= Size) {
            return 0;
        }
        return Data[idx];
    }
};

struct Root_1421f8a50 {
    char pad00[0x38];
    Mgr_1421f8a50* pMgr; // +0x38
};

struct Movie_1421f8a50 {
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18();
    virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38();
    virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58();
    virtual void v60(); virtual void v68(); virtual void v70(); virtual void v78();
    virtual void v80(); virtual void v88(); virtual void v90(); virtual void v98();
    virtual void va0(); virtual void va8(); virtual void vb0(); virtual void vb8();
    virtual void vc0(); virtual void vc8(); virtual void vd0(); virtual void vd8();
    virtual void ve0(); virtual void ve8(); virtual void vf0(); virtual void vf8();
    virtual void v100(); virtual void v108(); virtual void v110(); virtual void v118();
    virtual void v120(); virtual void v128(); virtual void v130(); virtual void v138();
    virtual void v140(); virtual void v148(); virtual void v150(); virtual void v158();
    virtual void v160(); virtual void v168(); virtual void v170(); virtual void v178();
    virtual void v180(); virtual void v188(); virtual void v190(); virtual void v198();
    virtual void v1a0(); virtual void v1a8(); virtual void v1b0(); virtual void v1b8();
    virtual void v1c0(); virtual void v1c8(); virtual void v1d0(); virtual void v1d8();
    virtual void v1e0(); virtual void v1e8(); virtual void v1f0(); virtual void v1f8();
    virtual void v200(); virtual void v208();
    virtual Root_1421f8a50* GetRoot(); // +0x210
    virtual void v218(); virtual void v220(); virtual void v228(); virtual void v230();
    virtual void v238(); virtual void v240(); virtual void v248(); virtual void v250();
    virtual void v258(); virtual void v260(); virtual void v268(); virtual void v270();
    virtual void v278(); virtual void v280(); virtual void v288(); virtual void v290();
    virtual void v298(); virtual void v2a0(); virtual void v2a8(); virtual void v2b0();
    virtual void v2b8(); virtual void v2c0(); virtual void v2c8(); virtual void v2d0();
    virtual void v2d8(); virtual void v2e0(); virtual void v2e8(); virtual void v2f0();
    virtual void v2f8(); virtual void v300(); virtual void v308(); virtual void v310();
    virtual void v318(); virtual void v320(); virtual void v328(); virtual void v330();
    virtual void v338(); virtual void v340(); virtual void v348(); virtual void v350();
    virtual void v358(); virtual void v360(); virtual void v368(); virtual void v370();
    virtual void v378(); virtual void v380(); virtual void v388(); virtual void v390();
    virtual void v398(); virtual void v3a0(); virtual void v3a8(); virtual void v3b0();
    virtual void OnTarget(Target_1421f8a50* t); // +0x3b8
};

struct Action_1421f8a50 {
    void* pad00;
    unsigned int Idx; // +0x08

    void Execute_1421f8a50(Movie_1421f8a50* movie);
};

void Action_1421f8a50::Execute_1421f8a50(Movie_1421f8a50* movie) {
    Root_1421f8a50* root = movie->GetRoot();
    Target_1421f8a50* t = root->pMgr->GetAt(Idx);
    if (t && t->pMid1->pMid2->pLeaf->Count1E8 > 0) {
        movie->OnTarget(t);
    }
}
}   // namespace f4m_1421f8a50

// @f4 0x1421f8b00
namespace f4m_1421f8b00 {
extern uint64_t FUN_1421f6b40(uint64_t);

void FUN_1421f8b00(uint64_t argument1)
{
  int value1;

  do {
    value1 = (int)FUN_1421f6b40((uint64_t)(argument1));
  } while (value1 == 1);
  return;
}
}   // namespace f4m_1421f8b00

// @f4 0x1421f8b30
namespace f4m_1421f8b30 {
extern "C" {
__declspec(dllimport) void __stdcall EnterCriticalSection(void* lpCriticalSection);
__declspec(dllimport) void __stdcall LeaveCriticalSection(void* lpCriticalSection);
}

struct LockLocker {
    void* pCS;
    LockLocker(void* cs) : pCS(cs) { EnterCriticalSection(pCS); }
    ~LockLocker() { LeaveCriticalSection(pCS); }
};

struct Leaf_1421f8b30 {
    char pad00[0x1E8];
    int Count1E8; // +0x1E8
};

struct Mid2_1421f8b30 {
    char pad00[0x40];
    Leaf_1421f8b30* pLeaf; // +0x40
};

struct Mid1_1421f8b30 {
    char pad00[0x18];
    Mid2_1421f8b30* pMid2; // +0x18
};

struct Target_1421f8b30 {
    char pad00[0x38];
    Mid1_1421f8b30* pMid1; // +0x38
};

struct Mgr_1421f8b30 {
    char pad00[0x80];
    Target_1421f8b30** Data; // +0x80
    unsigned __int64 Size;   // +0x88
    unsigned __int64 pad90;
    char CritSec[0x28];      // +0x98

    Target_1421f8b30* GetAt(unsigned int idx) {
        LockLocker lock(CritSec);
        if (idx >= Size) {
            return 0;
        }
        return Data[idx];
    }
};

struct Root_1421f8b30 {
    char pad00[0x38];
    Mgr_1421f8b30* pMgr; // +0x38
};

struct Movie_1421f8b30 {
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18();
    virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38();
    virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58();
    virtual void v60(); virtual void v68(); virtual void v70(); virtual void v78();
    virtual void v80(); virtual void v88(); virtual void v90(); virtual void v98();
    virtual void va0(); virtual void va8(); virtual void vb0(); virtual void vb8();
    virtual void vc0(); virtual void vc8(); virtual void vd0(); virtual void vd8();
    virtual void ve0(); virtual void ve8(); virtual void vf0(); virtual void vf8();
    virtual void v100(); virtual void v108(); virtual void v110(); virtual void v118();
    virtual void v120(); virtual void v128(); virtual void v130(); virtual void v138();
    virtual void v140(); virtual void v148(); virtual void v150(); virtual void v158();
    virtual void v160(); virtual void v168(); virtual void v170(); virtual void v178();
    virtual void v180(); virtual void v188(); virtual void v190(); virtual void v198();
    virtual void v1a0(); virtual void v1a8(); virtual void v1b0(); virtual void v1b8();
    virtual void v1c0(); virtual void v1c8(); virtual void v1d0(); virtual void v1d8();
    virtual void v1e0(); virtual void v1e8(); virtual void v1f0(); virtual void v1f8();
    virtual void v200(); virtual void v208();
    virtual Target_1421f8b30* GetRoot(); // +0x210
    virtual void v218(); virtual void v220(); virtual void v228(); virtual void v230();
    virtual void v238(); virtual void v240(); virtual void v248(); virtual void v250();
    virtual void v258(); virtual void v260(); virtual void v268(); virtual void v270();
    virtual void v278(); virtual void v280(); virtual void v288(); virtual void v290();
    virtual void v298(); virtual void v2a0(); virtual void v2a8(); virtual void v2b0();
    virtual void v2b8(); virtual void v2c0(); virtual void v2c8(); virtual void v2d0();
    virtual void v2d8(); virtual void v2e0(); virtual void v2e8(); virtual void v2f0();
    virtual void v2f8(); virtual void v300(); virtual void v308(); virtual void v310();
    virtual void v318(); virtual void v320(); virtual void v328(); virtual void v330();
    virtual void v338(); virtual void v340(); virtual void v348(); virtual void v350();
    virtual void v358(); virtual void v360(); virtual void v368(); virtual void v370();
    virtual void v378(); virtual void v380(); virtual void v388(); virtual void v390();
    virtual void v398(); virtual void v3a0(); virtual void v3a8(); virtual void v3b0();
    virtual void OnTarget(Target_1421f8b30* t); // +0x3b8
};

struct Action_1421f8b30 {
    void* pad00;
    unsigned int Idx; // +0x08

    void Execute_1421f8b30(Movie_1421f8b30* movie, Root_1421f8b30* root, bool skipRoot);
};

void Action_1421f8b30::Execute_1421f8b30(Movie_1421f8b30* movie, Root_1421f8b30* root, bool skipRoot) {
    Target_1421f8b30* t = root->pMgr->GetAt(Idx);
    if (t && t->pMid1->pMid2->pLeaf->Count1E8 > 0) {
        if (!skipRoot || t != movie->GetRoot()) {
            movie->OnTarget(t);
        }
    }
}
}   // namespace f4m_1421f8b30

// @f4 0x1421f8bf0
namespace f4m_1421f8bf0 {
namespace Scaleform {
class String;
}
void FUN_1421f8bf0(uint8_t *self,uint8_t *a1,uint64_t a3,uint8_t *a4);
namespace Scaleform {
class String {
public:
    static unsigned __int64 BernsteinHashFunctionCIS(void const *, unsigned __int64, unsigned __int64);
};
}

void FUN_1421ee1c0(uint8_t *, uint8_t *, uint8_t *);
int64_t FUN_1421efe40(uint8_t *, uint8_t *, uint64_t);
void FUN_1421fe0a0(uint8_t *, uint8_t *, uint8_t *);
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(uint8_t *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(uint8_t *);

void FUN_1421f8bf0(uint8_t *self,uint8_t *a1,uint64_t a3,uint8_t *a4)
{
    uint64_t _Var1;
    int64_t v2;
    struct { uint8_t *v; } w_v3;
    uint8_t *this_00;
    uint8_t *home_8;
    struct { uint64_t f0; int64_t f1; } m_s28;

    w_v3.v = (uint8_t *)0x0;
    if (*(int *)(self + 0xe4) < 2) {
        w_v3.v = self;
        EnterCriticalSection((uint8_t *)(self + 0x148));
    }
    this_00 = (uint8_t *)(self + 0x180);
    FUN_1421fe0a0(this_00,a1,a4);
    home_8 = a1;
    if (*(int64_t *)this_00 != 0) {
        _Var1 = Scaleform::String::BernsteinHashFunctionCIS((void const *)((uint8_t *)((int64_t)(*(uint64_t *)a1 & 0xfffffffffffffffc) + 0xc)), *(uint64_t *)(*(uint64_t *)a1 & 0xfffffffffffffffc) & 0x7fffffffffffffff, 0x1505);
        v2 = FUN_1421efe40 ((uint8_t *)this_00,(uint8_t *)&home_8, *(uint64_t *)(*(int64_t *)this_00 + 8) & _Var1);
        if (v2 >= 0) goto LAB_1421f8c96;
    }
    this_00 = (uint8_t *)0x0;
    v2 = 0;
LAB_1421f8c96:
    m_s28.f1 = *(int64_t *)this_00 + (v2 * 5 + 4) * 8;
    m_s28.f0 = a3;
    FUN_1421ee1c0 ((uint8_t *)(self + 0x188), (uint8_t *)(self + 0x188),(uint8_t *)&m_s28.f0);
    if (w_v3.v != (uint8_t *)0x0) {
        LeaveCriticalSection((uint8_t *)(w_v3.v + 0x148));
    }
    return;
}
}   // namespace f4m_1421f8bf0

// @f4 0x1421f8cf0
namespace f4m_1421f8cf0 {
// Scaleform::Hash<GFx::ResourceId, GFx::ResourceHandle, GFx::ResourceId::HashOp, ...>::Find(const ResourceId& key) const
// src: PC_PDB_2019 0x1421f8cf0
struct ResourceId_1421f8cf0
{
    unsigned int Id;
};

// GFx::ResourceId::HashOp
struct HashOp_1421f8cf0
{
    unsigned __int64 operator()(const ResourceId_1421f8cf0& id) const
    {
        unsigned __int64 v = id.Id;
        return (v >> 8) ^ v;
    }
};

struct Table_1421f8cf0
{
    unsigned __int64 EntryCount;
    unsigned __int64 SizeMask;
};

struct Hash_1421f8cf0;

struct ConstIterator_1421f8cf0
{
    const Hash_1421f8cf0* pHash;
    __int64 Index;
    ConstIterator_1421f8cf0(const Hash_1421f8cf0* h, __int64 i) : pHash(h), Index(i) {}
};

struct Hash_1421f8cf0
{
    Table_1421f8cf0* pTable;
    __int64 FUN_1421effb0(const ResourceId_1421f8cf0& key, unsigned __int64 hashValue) const; // HashSetBase::findIndexCore

    __int64 findIndex(const ResourceId_1421f8cf0& key) const
    {
        if (!pTable)
            return -1;
        unsigned __int64 hashValue = HashOp_1421f8cf0()(key) & pTable->SizeMask;
        return FUN_1421effb0(key, hashValue);
    }
    ConstIterator_1421f8cf0 FUN_1421f8cf0(const ResourceId_1421f8cf0& key) const;
};

ConstIterator_1421f8cf0 Hash_1421f8cf0::FUN_1421f8cf0(const ResourceId_1421f8cf0& key) const
{
    __int64 index;
    const Hash_1421f8cf0* owner = this;
    if (!pTable || (index = FUN_1421effb0(key, HashOp_1421f8cf0()(key) & pTable->SizeMask)) < 0) {
        owner = 0;
        index = 0;
    }
    return ConstIterator_1421f8cf0(owner, index);
}
}   // namespace f4m_1421f8cf0

// @f4 0x1421f8d50
namespace f4m_1421f8d50 {
__int64 FUN_142124630(__int64, __int64, int);
__int64 FUN_1421efce0(__int64, __int64, __int64);

__int64 FUN_1421f8d50(__int64 obj, __int64 obj2, __int64 obj3)
{
    __int64 ptr;
    __int64 value2;
    __int64 value3;
    __int64 value = obj3;
    if (*(__int64*)obj != 0) {
        ptr = (*(__int64*)obj3 & -4) + 12;
        value2 = FUN_142124630(ptr, *(__int64*)((char*)ptr - 0xc) & 9223372036854775807, 5381);
        value3 = FUN_1421efce0(obj, (__int64)&value, *(__int64*)((char*)*(__int64*)obj + 8) & value2);
        if (value3 >= 0) {
            *(__int64*)((char*)obj2 + 8) = value3;
            *(__int64*)obj2 = obj;
            return obj2;
        }
    }
    *(__int64*)obj2 = 0;
    *(__int64*)((char*)obj2 + 8) = 0;
    return obj2;
}
}   // namespace f4m_1421f8d50

// @f4 0x1421f8de0
namespace f4m_1421f8de0 {
__int64 FUN_142124630(__int64, __int64, int);
__int64 FUN_1421efd90(__int64, __int64, __int64);

__int64 FUN_1421f8de0(__int64 obj, __int64 obj2, __int64 obj3)
{
    __int64 ptr;
    __int64 value2;
    __int64 value3;
    __int64 value = obj3;
    if (*(__int64*)obj != 0) {
        ptr = (*(__int64*)obj3 & -4) + 12;
        value2 = FUN_142124630(ptr, *(__int64*)((char*)ptr - 0xc) & 9223372036854775807, 5381);
        value3 = FUN_1421efd90(obj, (__int64)&value, *(__int64*)((char*)*(__int64*)obj + 8) & value2);
        if (value3 >= 0) {
            *(__int64*)((char*)obj2 + 8) = value3;
            *(__int64*)obj2 = obj;
            return obj2;
        }
    }
    *(__int64*)obj2 = 0;
    *(__int64*)((char*)obj2 + 8) = 0;
    return obj2;
}
}   // namespace f4m_1421f8de0

// @f4 0x1421f8e70
namespace f4m_1421f8e70 {
// src: PC_PDB_2019 0x1421f8e70
// Scaleform StringHashLH<GFx::ResourceHandle>::FindCaseInsensitive: hashes the key case-insensitively and looks it
// up in the hash set; returns an iterator at the entry, or the end iterator when it is missing.

namespace Scaleform
{
class String
{
public:
    struct DataDesc
    {
        size_t GetSize() const { return Size & 0x7fffffffffffffffULL; }

        size_t Size;
        volatile int RefCount;
        char Data[1];
    };

    DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(size_t)3); }
    size_t GetSize() const { return GetData()->GetSize(); }
    const char* ToCStr() const { return GetData()->Data; }

    static size_t BernsteinHashFunctionCIS(const void* pdataIn, size_t size, size_t seed = 5381);

    struct NoCaseKey
    {
        NoCaseKey(const String& key) : pStr(&key) {}

        const String* pStr;
    };

    struct NoCaseHashFunctor
    {
    };

    size_t HeapTypeBits;
};

namespace GFx
{
class ResourceHandle
{
public:
    void* pResource;
};
}

template <class T, int SID>
struct AllocatorLH
{
};

template <class C, class HashF>
struct StringLH_HashNode
{
    struct NodeHashF
    {
    };

    struct NodeAltHashF
    {
        template <class K>
        size_t operator()(const K& data) const
        {
            return String::BernsteinHashFunctionCIS(data.pStr->ToCStr(), data.pStr->GetSize());
        }
    };

    String First;
    C Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> SelfType;

    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;
    };

    struct Iterator
    {
        Iterator(const SelfType* h, intptr_t i) : pHash(h), Index(i) {}

        const SelfType* pHash;
        intptr_t Index;
    };

    template <class K>
    Iterator FindAlt(const K& key)
    {
        intptr_t index = findIndexAlt(key);
        if (index >= 0)
            return Iterator(this, index);
        return Iterator(0, 0);
    }

    template <class K>
    intptr_t findIndexAlt(const K& key) const
    {
        if (pTable == 0)
            return -1;
        size_t hashValue = AltHashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }

private:
    template <class K>
    intptr_t findIndexCore(const K& key, size_t hashValue) const;

    TableType* pTable;
};

template <class U, int SID, class HashF, class HashNode, class Entry>
class StringHashLH
{
public:
    typedef HashSetBase<HashNode, typename HashNode::NodeHashF, typename HashNode::NodeAltHashF, AllocatorLH<U, SID>,
                        Entry>
        Container;

    typename Container::Iterator FindCaseInsensitive(const String& key);

    Container mHash;
};

typedef StringLH_HashNode<GFx::ResourceHandle, String::NoCaseHashFunctor> ResourceHashNode1421f8e70;
typedef HashsetCachedNodeEntry<ResourceHashNode1421f8e70, ResourceHashNode1421f8e70::NodeHashF> ResourceHashEntry1421f8e70;
typedef StringHashLH<GFx::ResourceHandle, 2, String::NoCaseHashFunctor, ResourceHashNode1421f8e70,
                     ResourceHashEntry1421f8e70>
    ResourceStringHash1421f8e70;

template <>
ResourceStringHash1421f8e70::Container::Iterator ResourceStringHash1421f8e70::FindCaseInsensitive(const String& key)
{
    String::NoCaseKey ikey(key);
    return mHash.FindAlt(ikey);
}
}
}   // namespace f4m_1421f8e70
