// src/f4staging/f4blk_1400c0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1400c80a0
namespace f4m_1400c80a0 {
struct Object;

struct Member18_Object
{
	char data[0x18];
};

struct Member30_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x18];
	Member18_Object k18;
	Member30_Object k30;
};

void FUN_141b41ed0(void*);
void FUN_1400cd930(unsigned __int64, void*);

void FUN_1400c80a0(Object* apThis, void*, unsigned __int64 auiArg2)
{
	FUN_141b41ed0(&apThis->k30);
	FUN_1400cd930(auiArg2, &apThis->k18);
}
}   // namespace f4m_1400c80a0

// @f4 0x1400c80e0
namespace f4m_1400c80e0 {
struct Object;

struct Member18_Object
{
	char data[0x98];
};

struct Memberb0_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x18];
	Member18_Object k18;
	Memberb0_Object kb0;
};

void FUN_1400cd6e0(unsigned __int64, void*);

void FUN_1400c80e0(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	FUN_1400cd6e0(auiArg1, &apThis->k18);
	FUN_1400cd6e0(auiArg2, &apThis->kb0);
}
}   // namespace f4m_1400c80e0

// @f4 0x1400c8120
namespace f4m_1400c8120 {
struct Obj {
    char m_pad_0[0x98];
    char m_arr[1];
};

extern "C" void FUN_1400cd480(unsigned __int64, void*);
void FUN_1400c8120(Obj* self, unsigned __int64 a) { FUN_1400cd480(a, self->m_arr); }
}   // namespace f4m_1400c8120

// @f4 0x1400c8140
namespace f4m_1400c8140 {
class TESForm;
class BGSKeyword;

class BGSSaveGameBuffer
{
public:
    void SaveFormID(const TESForm* apForm, unsigned int auiFlags);
    void SaveVariableSizedValue(unsigned int auiValue);
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t index) const { return ((T*)this->data)[index]; }
};

class BSExtraData
{
public:
    virtual ~BSExtraData();
    char pad08[0x10];
};

class ExtraIgnoredAttractKeywords : public BSExtraData
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

    BSTArray<const BGSKeyword*, BSTArrayHeapAllocator> IgnoredKeywordsA;    // 0x18
};

// src: PC_PDB_2019 0x1400c8140
void ExtraIgnoredAttractKeywords::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    uint32_t count = &IgnoredKeywordsA ? IgnoredKeywordsA.GetSize() : 0;
    apSaveGameBuffer->SaveVariableSizedValue(count);
    for (uint32_t i = 0; i < count; ++i)
        apSaveGameBuffer->SaveFormID((const TESForm*)IgnoredKeywordsA[i], 0);
}
}   // namespace f4m_1400c8140

// @f4 0x1400c81c0
namespace f4m_1400c81c0 {
// src: PC_PDB_2019 0x1400c81c0
// ExtraIgnoredAttractKeywords::LoadGame (Shared/ExtraData/ExtraDataObjects.cpp): reads the keyword count, then each
// keyword form ID.

class TESForm
{
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(unsigned int auiFormID);
};

class BGSKeyword : public TESForm
{
};

// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>, reduced)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize);

    T& operator[](unsigned int auiIndex) { T* pData = (T*)this->data; return pData[auiIndex]; }
};

// src: PC_PDB_2019 (BGSLoadGameBuffer, reduced)
class BGSLoadGameBuffer
{
public:
    unsigned int LoadVariableSizedValue();
    bool LoadFormID(unsigned int& auiFormID);
};

class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

// src: PC_PDB_2019 (BSExtraData, reduced)
class BSExtraData
{
public:
    virtual ~BSExtraData();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    BSExtraData* pNext;     // 08
    char unk10[0x08];       // 10
};

// src: PC_PDB_2019 (ExtraIgnoredAttractKeywords)
class ExtraIgnoredAttractKeywords : public BSExtraData
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    BSTArray<const BGSKeyword*> IgnoredKeywords;   // 18
};

void ExtraIgnoredAttractKeywords::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    unsigned int uiCount = apLoadGameBuffer->LoadVariableSizedValue();
    IgnoredKeywords.SetSize(uiCount);
    for (unsigned int i = 0; i < uiCount; ++i)
    {
        const BGSKeyword*& rpKeyword = IgnoredKeywords[i];
        unsigned int uiFormID = 0;
        apLoadGameBuffer->LoadFormID(uiFormID);
        rpKeyword = dynamic_cast<BGSKeyword*>(TESForm::GetFormByNumericID(uiFormID));
    }
}
}   // namespace f4m_1400c81c0

// @f4 0x1400c8270
namespace f4m_1400c8270 {
struct ByteStream_1400c8270 {
    uint8_t unk00[0x10];
    const uint8_t* cursor;
};

struct Record_1400c8270 {
    uint8_t unk00[0x18];
    uint64_t packed;
    uint8_t first[4];
    uint8_t second[4];
    uint8_t third[4];
};

static inline void ReadFour_1400c8270(ByteStream_1400c8270* stream, uint8_t* dest)
{
    dest[0] = *stream->cursor++;
    dest[1] = *stream->cursor++;
    dest[2] = *stream->cursor++;
    dest[3] = *stream->cursor++;
}

void FUN_1400c8270(Record_1400c8270* record, ByteStream_1400c8270* stream)
{
    uint32_t value = 0;
    ReadFour_1400c8270(stream, (uint8_t*)&value);
    ReadFour_1400c8270(stream, record->first);
    ReadFour_1400c8270(stream, record->second);
    ReadFour_1400c8270(stream, record->third);
    record->packed = value;
}
}   // namespace f4m_1400c8270

// @f4 0x1400c83c0
namespace f4m_1400c83c0 {
struct ExtraAnimGraphPreload;
struct Object2;
struct Object3;
struct Object4;

struct ExtraAnimGraphPreload
{
    void* m0;
    void* m8;
    unsigned short m10;
    unsigned char m12;
    uint8_t pad13[0x5];
    void* m18;
    uint8_t pad20[0x10];
    unsigned char m30;
    uint8_t pad31[0x17];
    void* m48;
    void* m50;
    void* m58;
    void* m60;
    void* m68;
    void* m70;
    int m78;
    uint8_t pad7c[0x4];
    void* m80;
    void* m88;
    void* m90;
    void* m98;
    void* ma0;
    void* ma8;
    int mb0;
    uint8_t padb4[0x4];
    void* mb8;
    void* mc0;
    void* mc8;
    void* md0;
    void* md8;
    void* me0;
    int me8;
    uint8_t padec[0x4];
    unsigned int mf0;
    uint8_t padf4[0x14];
    unsigned char m108;
    uint8_t pad109[0x7];
    unsigned int m110;
    uint8_t pad114[0x14];
    unsigned char m128;
    uint8_t pad129[0x7];
    unsigned int m130;
    uint8_t pad134[0x14];
    unsigned char m148;
    uint8_t pad149[0x7];
    int m150;
    unsigned short m154;
    unsigned char m156;
    uint8_t pad157[0x1];
    void* pRace;
    int m160;
    unsigned char m164;
};

struct Object2
{
    void* m0;
    uint8_t pad8[0x8];
    unsigned char m10;
};

struct Object3
{
    int m0;
};

struct Object4
{
    unsigned int m0;
};

struct Arena
{
    void* head;
    void* self;
    void* a;
    void* b;
    void* c;
    void* d;
    int e;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

extern unsigned char DAT_142c4bdf0;
extern unsigned char DAT_142c53cd0;
extern unsigned char DAT_142c53cf8;
extern unsigned char DAT_142c4a948;
extern unsigned char DAT_142c496c8;
void* FUN_1408216e0(void*, void*);
void* FUN_141b10d00(void*);
unsigned char FUN_141b10d50(Object3*, void*, int, int);
void* FUN_141b10fd0(void*);

void* FUN_1400c83c0(ExtraAnimGraphPreload* apThis, void* apRace)
{
    StackObj20 tmp;
    apThis->m12 = 0xce;
    apThis->m0 = &DAT_142c4bdf0;
    apThis->m8 = 0;
    apThis->m10 = 0;
    FUN_1408216e0(&apThis->m18, apRace);
    apThis->m0 = &DAT_142c53cd0;
    apThis->m18 = &DAT_142c53cf8;
    FUN_141b10fd0(&apThis->m30);
    Object2* sub = (Object2*)&apThis->m30;
    FUN_141b10d00(&sub->m10);
    tmp.m0 = &DAT_142c4a948;
    Object3* sub2 = (Object3*)&sub->m10;
    sub2->m0 = 0;
    tmp.m8 = sub;
    unsigned char result4 = FUN_141b10d50(sub2, &tmp, 0 + 7, 0 + 0x20);
    tmp.m0 = &DAT_142c496c8;
    if (result4 != 0)
    {
        void* value7 = sub->m0;
        Object4* cur = (Object4*)value7;
        unsigned __int64 cur2 = (unsigned int)(0 + 7);
        do
        {
            if (cur != 0)
            {
                cur->m0 = 0x80000000;
                FUN_141b10d00((uint8_t*)cur + 0x18);
            }
            cur = (Object4*)((uint8_t*)cur + 0x20);
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
        sub2->m0 = 7;
    }
    Arena* arena = (Arena*)&apThis->m48;
    arena->head = 0;
    arena->self = &arena->head;
    arena->a = 0;
    arena->b = 0;
    arena->c = 0;
    arena->d = 0;
    arena->e = 0;
    Arena* arena2 = (Arena*)&apThis->m80;
    arena2->head = 0;
    arena2->self = &arena2->head;
    arena2->a = 0;
    arena2->b = 0;
    arena2->c = 0;
    arena2->d = 0;
    arena2->e = 0;
    Arena* arena3 = (Arena*)&apThis->mb8;
    arena3->head = 0;
    arena3->self = &arena3->head;
    arena3->a = 0;
    arena3->b = 0;
    arena3->c = 0;
    arena3->d = 0;
    arena3->e = 0;
    apThis->mf0 = 0x80000000;
    FUN_141b10d00(&apThis->m108);
    apThis->m110 = 0x80000000;
    FUN_141b10d00(&apThis->m128);
    apThis->m130 = 0x80000000;
    FUN_141b10d00(&apThis->m148);
    (&apThis->m150)[0] = 0;
    apThis->pRace = apRace;
    apThis->m154 = 0;
    apThis->m156 = 0;
    apThis->m160 = 0;
    (&apThis->m164)[0] = 0;
    return apThis;
}
}   // namespace f4m_1400c83c0

// @f4 0x1400c8590
namespace f4m_1400c8590 {
extern const unsigned char DAT_142c4bdf0[];
extern const unsigned char DAT_142c53cd0[];
extern const unsigned char DAT_142c53cf8[];

struct SimpleAnimationGraphManagerHolder;

extern "C" void FUN_1400c8fb0(void* preload);
extern "C" void FUN_1400c9030(void* preload);
extern "C" void FUN_1400d2ec0(void* array);
extern "C" void FUN_1400d3290(void* arena);
extern "C" void FUN_140821720(SimpleAnimationGraphManagerHolder* holder);
extern "C" void FUN_141b10fc0(BSTArrayBase* array);
extern "C" void FUN_141b11be0(void* allocator);

struct BSExtraDataVtbl;

// Shared extra-data record header.  src: PDB 1.10.155
struct BSExtraData
{
    BSExtraDataVtbl* __vftable;   // 00
    BSExtraData* pNext;           // 08
    unsigned __int16 usFlags;     // 10
    unsigned __int8 cEtype;       // 12
};

// Interface subobject of the animation graph holder.  src: PDB 1.10.155
struct IAnimationGraphManagerHolderVtbl;

struct IAnimationGraphManagerHolder
{
    IAnimationGraphManagerHolderVtbl* __vftable;  // 00
};

// Holds the animation graph manager of an object.  src: PDB 1.10.155
struct SimpleAnimationGraphManagerHolder
{
    IAnimationGraphManagerHolderVtbl* __vftable;  // 00
    void* spAnimationGraphManager;                // 08
    void* spLoadingTask;                          // 10
};

// A subgraph id, an engine handle for one animation subgraph.  src: PDB 1.10.155
struct SubgraphIdentifier
{
    unsigned __int64 ulIdentifier;
};

// BSTSmallArray<SubgraphIdentifier, 2>: two subgraph ids stored inline before the array spills to the heap.
struct SubgraphIdArray
{
    unsigned int uiAllocSize : 31;             // 00
    unsigned int uiUsingInternalBuffer : 1;    // 00:31
    union
    {
        void* pExternal;                       // 08
        SubgraphIdentifier Internal[2];
    } Buffer;
    BSTArrayBase base;                         // 18
};

// BSTArray<BSTSmallArray<SubgraphHandle, 2>, BSTArrayHeapAllocator>.  src: PDB 1.10.155
struct SubGraphHandleArray
{
    void* pData;                // 00
    unsigned int uiCapacity;    // 08
    unsigned int uiPad;         // 0C
    BSTArrayBase base;          // 10
};

// Page list of one object arena.  src: PDB 1.10.155
struct BSTObjectArena
{
    struct Page* pHead;        // 00
    struct Page** ppTail;      // 08
    struct Page* pCurr;        // 10
    struct Page* pAvail;       // 18
    char* pCurrAddPos;         // 20
    char* pCurrHeadPos;        // 28
    unsigned int Size;         // 30
};

struct TESRace;

// Preloads the animation graphs an extra-data record needs.  src: PDB 1.10.155
struct ExtraAnimGraphPreload : BSExtraData, SimpleAnimationGraphManagerHolder
{
    SubGraphHandleArray SubGraphHandleA;      // 30
    BSTObjectArena DefaultIdleManagerRootsA;  // 48
    BSTObjectArena WeaponIdleManagerRootsA;   // 80
    BSTObjectArena FurnitureIdleManagerRootsA; // B8
    SubgraphIdArray DefaultSubGraphID;        // F0
    SubgraphIdArray WeaponSubGraphID;         // 110
    SubgraphIdArray FurnitureSubGraphID;      // 130
    unsigned int hFurniture;                  // 150
    bool bInitialGraphsSet;                   // 154
    bool bFurnitureGraphSet;                  // 155
    bool bUse;                                // 156
    TESRace* pRace;                           // 158
    unsigned int hActor;                      // 160
    bool bTaskCompleted;                      // 164

    // ExtraAnimGraphPreload::~ExtraAnimGraphPreload  src: PDB 1.10.155
    void FUN_1400c8590();
};

void ExtraAnimGraphPreload::FUN_1400c8590()
{
    BSExtraData::__vftable = (BSExtraDataVtbl*)DAT_142c53cd0;
    SimpleAnimationGraphManagerHolder::__vftable = (IAnimationGraphManagerHolderVtbl*)DAT_142c53cf8;

    if (!bInitialGraphsSet)
        FUN_1400c8fb0(this);
    if (!bFurnitureGraphSet)
        FUN_1400c9030(this);

    SubgraphIdArray* pArray = &FurnitureSubGraphID;
    void* pBuffer = pArray->uiUsingInternalBuffer ? (void*)&pArray->Buffer : pArray->Buffer.pExternal;
    if (pBuffer != nullptr)
    {
        FUN_141b11be0(pArray);
        pArray->base.size = 0;
    }
    FUN_141b10fc0(&pArray->base);

    pArray = &WeaponSubGraphID;
    pBuffer = pArray->uiUsingInternalBuffer ? (void*)&pArray->Buffer : pArray->Buffer.pExternal;
    if (pBuffer != nullptr)
    {
        FUN_141b11be0(pArray);
        pArray->base.size = 0;
    }
    FUN_141b10fc0(&pArray->base);

    pArray = &DefaultSubGraphID;
    pBuffer = pArray->uiUsingInternalBuffer ? (void*)&pArray->Buffer : pArray->Buffer.pExternal;
    if (pBuffer != nullptr)
    {
        FUN_141b11be0(pArray);
        pArray->base.size = 0;
    }
    FUN_141b10fc0(&pArray->base);

    FUN_1400d3290(&FurnitureIdleManagerRootsA);
    FUN_1400d3290(&WeaponIdleManagerRootsA);
    FUN_1400d3290(&DefaultIdleManagerRootsA);
    FUN_1400d2ec0(&SubGraphHandleA);
    FUN_140821720(this);
    BSExtraData::__vftable = (BSExtraDataVtbl*)DAT_142c4bdf0;
}
}   // namespace f4m_1400c8590

// @f4 0x1400c86d0
namespace f4m_1400c86d0 {
extern "C" int DAT_143792a30;

// src: reasoned - reads a global dword
int FUN_1400c86d0()
{
    return DAT_143792a30;
}
}   // namespace f4m_1400c86d0

// @f4 0x1400c8970
namespace f4m_1400c8970 {
// src: PC_PDB_2019 0x1400c8970

enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_7 = 7
};

struct BSExtraData
{
    virtual ~BSExtraData();
    void* next;
    uint16_t type;
    char pad[6];
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* p) throw()
    {
        if (p && _InterlockedDecrement(&p->m_refCount) == 0)
        {
            delete p;
        }
    }
};

class BSAnimationGraphManager
{
public:
    virtual ~BSAnimationGraphManager() throw();
    long m_refCount;
};

template <class T, class RefCounter = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() throw() : m_ptr(0) {}
    ~BSTSmartPointer() throw()
    {
        RefCounter::Release(m_ptr);
    }

    T* m_ptr;
};

class SimpleAnimationGraphManagerHolder
{
public:
    virtual ~SimpleAnimationGraphManagerHolder();
    virtual void vt1();
    virtual void vt2();
    virtual void vt3();
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& aOut) const throw();

    bool GetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& aOut) const throw()
    {
        return GetAnimationGraphManagerImpl(aOut);
    }

    void* m_pad08;
    void* m_pad10;
};

struct SubgraphHandle
{
    uint64_t handle;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t i) { return ((T*)Allocator::data)[i]; }
    const T& operator[](uint32_t i) const { return ((const T*)Allocator::data)[i]; }
};

template <class T, unsigned int N>
class BSTSmallArray
{
public:
    char data[0x20];
};

template <class T, class HandleT>
class BSPointerHandle
{
public:
    uint32_t handle;
    bool operator!=(const BSPointerHandle& rhs) const { return handle != rhs.handle; }
};

template <unsigned int A, unsigned int B>
class BSUntypedPointerHandle
{
};

namespace AnimationSystemUtils
{
    bool IsAnimationSubGraphLoaded(
        const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& aMgr,
        const BSTSmallArray<SubgraphHandle, 2>& aHandles,
        const IO_TASK_PRIORITY& aPriority = IO_TASK_PRIORITY_7) throw();
}

extern "C" const BSPointerHandle<struct TESObjectREFR, BSUntypedPointerHandle<21, 5> > DAT_1438cce04;

class ExtraAnimGraphPreload : public BSExtraData, public SimpleAnimationGraphManagerHolder
{
public:
    bool IsFinishedLoading() throw();

    BSTArray<BSTSmallArray<SubgraphHandle, 2>, BSTArrayHeapAllocator> SubGraphHandleA;
    char m_pad48[0x150 - 0x48];
    BSPointerHandle<struct TESObjectREFR, BSUntypedPointerHandle<21, 5> > hFurniture;
    bool bInitialGraphsSet;
    bool bFurnitureGraphSet;
    bool bUse;
    void* pRace;
    BSPointerHandle<struct Actor, BSUntypedPointerHandle<21, 5> > hActor;
    bool bTaskCompleted;
};

bool ExtraAnimGraphPreload::IsFinishedLoading() throw()
{
    bool bFinished = false;
    if (bTaskCompleted)
    {
        BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spanimGraphMgr;
        if (GetAnimationGraphManager(spanimGraphMgr))
        {
            if (AnimationSystemUtils::IsAnimationSubGraphLoaded(spanimGraphMgr, SubGraphHandleA[0]))
            {
                if (AnimationSystemUtils::IsAnimationSubGraphLoaded(spanimGraphMgr, SubGraphHandleA[2]))
                {
                    bFinished = true;
                    if (hFurniture != DAT_1438cce04)
                    {
                        bFinished = AnimationSystemUtils::IsAnimationSubGraphLoaded(spanimGraphMgr, SubGraphHandleA[5]) != 0;
                    }
                }
                else
                {
                    bFinished = false;
                }
            }
            else
            {
                bFinished = false;
            }
        }
    }
    return bFinished;
}
}   // namespace f4m_1400c8970

// @f4 0x1400c8ba0
namespace f4m_1400c8ba0 {
struct ExtraAnimGraphPreload;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct ExtraAnimGraphPreload
{
    uint8_t pad0[0x148];
    unsigned char m148; // +0x148
};

struct Object2
{
    Object4* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object4
{
    virtual void* vf0(int);
    int m8; // +0x8
};

struct Object5
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object6
{
    virtual void vf0() throw();
    virtual void* vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_140023740(void*, void*);
unsigned char FUN_140d71a40(void*);
Object3* FUN_14161b790(void*, void*, bool);
void* FUN_141b0efd0(void*, int, int, unsigned char);
void* FUN_141b0f450(void*, void*);

unsigned char FUN_1400c8ba0(ExtraAnimGraphPreload* apThis, Object2* aspAnimGraph)
{
    void* tmp;
    tmp = 0;
    FUN_140023740(&apThis->m148, &tmp);
    if (tmp != 0)
    {
        void* value4 = tmp;
        if (DAT_1438cce00 != 2)
        {
            void* value2 = tmp;
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            value4 = value2;
        }
        void* result3 = FUN_141b0efd0(DAT_1438cc980, 0x3d0, 0x10, 1);
        Object3* value8 = 0;
        if (result3 != 0)
        {
            unsigned char result4;
            result4 = FUN_140d71a40(value4);
            Object3* result5 = (Object3*)(FUN_14161b790(result3, value4, (0 == result4)));
            value8 = result5;
        }
        Object5* value15 = (Object5*)value4;
        if ((void*)value8 != (void*)aspAnimGraph->m0)
        {
            void* __restrict value10 = value4;
            Object4* value11 = aspAnimGraph->m0;
            if (value8 != 0)
            {
                void* value9 = aspAnimGraph->m0;
                _InterlockedIncrement((long*)&value8->m8);
                value10 = tmp;
                value11 = (Object4*)value9;
            }
            void* value14 = value10;
            aspAnimGraph->m0 = (Object4*)value8;
            if (value11)
            {
                long result6 = _InterlockedExchangeAdd((long*)&value11->m8, -1);
                if ((result6 - 1) == 0)
                {
                    value11->vf0(1);
                }
                value14 = tmp;
            }
            value15 = (Object5*)value14;
        }
        bool value17 = (aspAnimGraph->m0 != 0);
        Object6* sub = (Object6*)&value15->m20;
        long result8 = _InterlockedDecrement((long*)&sub->m8);
        if ((0x3ff & (result8)) == 0)
        {
            sub->vf1();
        }
        return value17;
    }
    return 0;
}
}   // namespace f4m_1400c8ba0

// @f4 0x1400c8fb0
namespace f4m_1400c8fb0 {
class Ref_1400c8fb0
{
public:
    virtual void* DeletingDtor(uint32_t flags);
    volatile long refCount;
};

class Source_1400c8fb0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual bool Get(Ref_1400c8fb0** out);
};

struct Target_1400c8fb0
{
    char pad00[0x18];
    Source_1400c8fb0 source;    // 0x18
    char pad20[0x30 - 0x18 - sizeof(void*)];
    char* dest;                 // 0x30
    char pad38[0x164 - 0x38];
    bool enabled;               // 0x164
};

void FUN_140803be0(Ref_1400c8fb0** ref, void* dest) throw();

void FUN_1400c8fb0(Target_1400c8fb0* self)
{
    if (self->enabled)
    {
        Ref_1400c8fb0* ref = 0;
        if (self->source.Get(&ref))
        {
            FUN_140803be0(&ref, self->dest);
            FUN_140803be0(&ref, self->dest + 0x40);
        }
        Ref_1400c8fb0* r = ref;
        if (r && _InterlockedDecrement(&r->refCount) == 0)
            r->DeletingDtor(1);
    }
}
}   // namespace f4m_1400c8fb0
