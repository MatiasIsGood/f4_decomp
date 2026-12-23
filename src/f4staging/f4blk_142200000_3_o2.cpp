// src/f4staging/f4blk_142200000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142203810
namespace f4m_142203810 {
struct Result_142203810
{
    void* unk00;
    void* unk08;
};

struct Vtbl_142203810
{
    void* unk00;
    void (*unk08)(void* self, void* arg);
};

extern uint32_t DAT_14657eb68;
extern Vtbl_142203810* DAT_14657eb60;
extern uint8_t DAT_142c01740;
extern uint8_t DAT_142ecaae0;

void FUN_142936bcc(void* arg);

Result_142203810* FUN_142203810(Result_142203810* result, void* arg)
{
    if ((DAT_14657eb68 & 1) == 0)
    {
        DAT_14657eb68 |= 1;
        DAT_14657eb60 = (Vtbl_142203810*)&DAT_142ecaae0;
        FUN_142936bcc(&DAT_142c01740);
    }

    Vtbl_142203810* vtbl = DAT_14657eb60;
    vtbl->unk08(&DAT_14657eb60, arg);

    result->unk00 = &DAT_14657eb60;
    result->unk08 = arg;
    return result;
}
}   // namespace f4m_142203810

// @f4 0x142203890
namespace f4m_142203890 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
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
};


void FUN_142203890(Object* apArg1)
{
    apArg1->m10->vf8();
}
}   // namespace f4m_142203890

// @f4 0x1422038a0
namespace f4m_1422038a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
    void* m38; // +0x38
};

void FUN_1421fc8d0(void*, Object*, void*);

void FUN_1422038a0(Object* apArg1)
{
    FUN_1421fc8d0(apArg1->m38, apArg1, apArg1->m30);
}
}   // namespace f4m_1422038a0

// @f4 0x1422038b0
namespace f4m_1422038b0 {
// FUN_1422038b0: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t FUN_1422038b0(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_1422038b0

// @f4 0x1422038c0
namespace f4m_1422038c0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x78];
    int m78; // +0x78
};

struct Object2
{
    int m0; // +0x0
};


Object2* FUN_1422038c0(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m78;
    return apArg2;
}
}   // namespace f4m_1422038c0

// @f4 0x1422038d0
namespace f4m_1422038d0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
};


void FUN_1422038d0(Object* apArg1)
{
    apArg1->m10->vf4();
}
}   // namespace f4m_1422038d0

// @f4 0x1422038e0
namespace f4m_1422038e0 {
struct Object;

struct Object
{
    uint8_t pad0[0xf8];
    void* mf8; // +0xf8
};


void* FUN_1422038e0(Object* apArg1)
{
    return apArg1->mf8;
}
}   // namespace f4m_1422038e0

// @f4 0x1422038f0
namespace f4m_1422038f0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};


void* FUN_1422038f0(Object* apArg1)
{
    return apArg1->m10->m20;
}
}   // namespace f4m_1422038f0

// @f4 0x142203900
namespace f4m_142203900 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
};


void FUN_142203900(Object* apArg1)
{
    apArg1->m10->vf3();
}
}   // namespace f4m_142203900

// @f4 0x142203910
namespace f4m_142203910 {
namespace Scaleform
{
    template <class T>
    class Ptr
    {
    public:
        T* GetPtr() const { return pObject; }

        T* pObject;
    };

    namespace GFx
    {
        class ImageCreator;

        class MovieDefBindStates
        {
        public:
            void* unk00[4];
            Ptr<ImageCreator> pImageCreator;
        };

        class LoadStates
        {
        public:
            enum
            {
                LoadImageData = 0x80
            };

            ImageCreator* GetLoadTimeImageCreator(unsigned int loadConstants) const;

            void* unk00[2];
            Ptr<MovieDefBindStates> pBindStates;
        };

        // src: PC_PDB_2019 0x142203910
        ImageCreator* LoadStates::GetLoadTimeImageCreator(unsigned int loadConstants) const
        {
            ImageCreator* creator = 0;
            if (!(loadConstants & LoadImageData))
            {
                ImageCreator* bound = pBindStates.GetPtr()->pImageCreator.GetPtr();
                if (bound)
                    creator = bound;
            }
            return creator;
        }
    }
}
}   // namespace f4m_142203910

// @f4 0x142203930
namespace f4m_142203930 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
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
};


void FUN_142203930(Object* apArg1)
{
    apArg1->m10->vf7();
}
}   // namespace f4m_142203930

// @f4 0x142203940
namespace f4m_142203940 {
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


void* FUN_142203940(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->vf3(0x10);
    return apArg2;
}
}   // namespace f4m_142203940

// @f4 0x142203970
namespace f4m_142203970 {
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


void* FUN_142203970(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->vf3(0x11);
    return apArg2;
}
}   // namespace f4m_142203970

// @f4 0x1422039b0
namespace f4m_1422039b0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5(void*);
};


void* FUN_1422039b0(Object* apArg1, void* apArg2)
{
    apArg1->m10->vf5(apArg2);
    return apArg2;
}
}   // namespace f4m_1422039b0

// @f4 0x1422039e0
namespace f4m_1422039e0 {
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


void* FUN_1422039e0(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->vf3(0x1d);
    return apArg2;
}
}   // namespace f4m_1422039e0

// @f4 0x142203a00
namespace f4m_142203a00 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_142203a00()
{
    return true;
}
}   // namespace f4m_142203a00

// @f4 0x142203a10
namespace f4m_142203a10 {
extern void FUN_1421fc360(uint64_t);
extern void FUN_1421fddf0(uint64_t, uint64_t);

void FUN_142203a10(int64_t argument1,char argument2)
{
  int64_t value1;

  if (argument2 != '\0') {
    FUN_1421fc360((uint64_t)(*(uint64_t *)(argument1 + 0x38)));
  }
  if (((*(int64_t *)(argument1 + 0x30) != 0) && (argument2 == '\0')) &&
     (value1 = *(int64_t *)(*(int64_t *)(argument1 + 0x30) + 0x38), value1 != 0)) {
    FUN_1421fddf0((uint64_t)(value1), (uint64_t)(3));
  }
  return;
}
}   // namespace f4m_142203a10

// @f4 0x142203a60
namespace f4m_142203a60 {
namespace Scaleform {

template <class C>
class Ptr {
public:
	C* pObject;
	C* operator->() const { return pObject; }
	operator C*() const { return pObject; }
	C* GetPtr() const { return pObject; }
};

class RefCountImplCore {
public:
	virtual ~RefCountImplCore();
	volatile int RefCount;
};

class File;
class Log;

class FileOpenerBase : public RefCountImplCore {
public:
	virtual File* OpenFile(const char* purl, int flags, int modes);
	virtual long long GetFileModifyTime(const char* purl);
	virtual File* OpenFileEx(const char* purl, Log* plog, int flags, int modes);
};

namespace GFx {

class Loader {
public:
	enum LoadConstants { LoadQuietOpen = 0x00200000 };
};

class State : public RefCountImplCore {
public:
	int SType;
};

template <class Derived>
class LogBase {
public:
	virtual ~LogBase();
	void LogError(const char* pfmt, ...) const;
};

class LogState : public State, public LogBase<LogState> {
public:
	Log* GetLog() const { return pLog ? pLog.GetPtr() : FUN_1421afab0(); }
	static Log* FUN_1421afab0();
	Ptr<Log> pLog;
};

class MovieDefBindStates : public RefCountImplCore {
public:
	Ptr<FileOpenerBase> pFileOpener;
};

class LoadStates : public RefCountImplCore {
public:
	File* OpenFile(const char* pfilename, unsigned loadConstants);
	Log* GetLog() const { return pLog->GetLog(); }

	Ptr<MovieDefBindStates> pBindStates;
	Ptr<LogState> pLog;
};

// src: PC_PDB_2019 0x142203a60
File* LoadStates::OpenFile(const char* pfilename, unsigned loadConstants)
{
	FileOpenerBase* pfileOpener = pBindStates->pFileOpener;
	if (!pfileOpener) {
		if (pLog && !(loadConstants & Loader::LoadQuietOpen))
			pLog->LogError("Loader failed to open '%s', FileOpener not installe", pfilename);
		return 0;
	}
	return pBindStates->pFileOpener->OpenFileEx(pfilename, (loadConstants & Loader::LoadQuietOpen) ? 0 : GetLog(), 0x21, 0666);
}

}
}
}   // namespace f4m_142203a60

// @f4 0x142203b00
namespace f4m_142203b00 {
// src: PC_PDB_2019 0x142203b00

namespace Scaleform { namespace Render {

// A packed 32-bit color: either raw or as byte channels.
class Color
{
public:
    unsigned long Raw;      // 0x00
};

}} // Scaleform::Render

namespace Scaleform { namespace GFx {

// SWF tag codes; the color readers only care where the alpha tags begin.
enum TagType
{
    Tag_DefineShape2 = 0x16
};

class Stream
{
public:
    void ReadRgb(Render::Color* pc);
    void ReadRgba(Render::Color* pc);
};

// State of the movie being read. The input stream is the first member.
struct SWFProcessInfo
{
    Stream          Stream;                                     // 0x000
    unsigned char   m_unk[0x310 - sizeof(Scaleform::GFx::Stream)]; // 0x001
};

// Tracks the loading of one movie: its stream, the tags read so far and the
// alternate stream a nested load can switch to.
class LoadProcess
{
public:
    // The stream the next tag field is read from.
    Stream* GetStream()
    {
        return !pAltStream ? &ProcessInfo.Stream : pAltStream;
    }

    void ReadRgbaTag(Render::Color* pc, TagType tagType);

private:
    unsigned char   m_unk00[0x50];      // 0x000, loader task state and cached parse settings
    SWFProcessInfo  ProcessInfo;        // 0x050, header and input stream of the movie
    unsigned char   m_unk360[0xB8];     // 0x360, JPEG tables, frame tag arrays and counters
    Stream*         pAltStream;         // 0x418, stream used while loading a nested movie
};

void LoadProcess::ReadRgbaTag(Render::Color* pc, TagType tagType)
{
    if (tagType <= Tag_DefineShape2)
        GetStream()->ReadRgb(pc);
    else
        GetStream()->ReadRgba(pc);
}

}} // Scaleform::GFx
}   // namespace f4m_142203b00

// @f4 0x142203b30
namespace f4m_142203b30 {
void FUN_14210ec90(void*, void*);

void FUN_142203b30(void* apArg1, void* apArg2)
{
    FUN_14210ec90(apArg2, apArg2);
}
}   // namespace f4m_142203b30

// @f4 0x142203b40
namespace f4m_142203b40 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

template <int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicy
{
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    bool NeverShrinking() const { return NeverShrink; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    UPInt Capacity;
};

}

namespace Scaleform {
template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
    static void Construct(void* p) { ::new(p) T; }
    static void Construct(void* p, const T& source) { ::new(p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        unsigned char* pdata = (unsigned char*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};
}

namespace Scaleform {
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    typedef Allocator AllocatorType;

    void Resize(UPInt newSize);
    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    ArrayData Data;
};
}

namespace Scaleform {
namespace GFx {
class ExecuteTag;
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x142203b40
template <>
void ArrayData<Scaleform::GFx::ExecuteTag*, AllocatorGH<Scaleform::GFx::ExecuteTag*, 2>, ArrayConstPolicy<32, 16, false>>::Resize(UPInt newSize)
{
    UPInt oldSize = this->Size;
    BaseType::ResizeNoConstruct(this, newSize);
    if (newSize > oldSize)
        AllocatorType::ConstructArray(this->Data + oldSize, newSize - oldSize);
}
}
}   // namespace f4m_142203b40

// @f4 0x142203bc0
namespace f4m_142203bc0 {
extern uint64_t FUN_142041230(uint64_t);
extern void FUN_142123970(uint64_t, uint64_t);
extern void FUN_142124670(uint64_t);

void FUN_142203bc0(int64_t argument1,int64_t argument2)
{
  char value1;

  argument1 = argument1 + 0x68;
  FUN_142123970((uint64_t)(argument1), (uint64_t)((*(uint64_t *)(*(int64_t *)(argument2 + 0x40) + 0x48) & 0xfffffffffffffffc)
                        + 0xc));
  value1 = (char)FUN_142041230((uint64_t)(argument1));
  if (value1 == '\0') {
    FUN_142124670((uint64_t)(argument1));
    return;
  }
  return;
}
}   // namespace f4m_142203bc0

// @f4 0x142203c80
namespace f4m_142203c80 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual unsigned char vf1();
};


bool FUN_142203c80(Object* apArg1)
{
    if (apArg1->m30 == 0)
    {
        return 0;
    }
    return (apArg1->m30->vf1() != 0);
}
}   // namespace f4m_142203c80

// @f4 0x142203cb0
namespace f4m_142203cb0 {
// src: PC_PDB_2019 0x142203cb0
namespace Scaleform {

template <int A, int B, int C> struct ArrayConstPolicy {};
template <class T, int SID> struct AllocatorGH {};
template <class T, class Allocator, class SizePolicy> struct ArrayData
{
    T* Data;
    unsigned __int64 Size;
};
template <class ArrayData> class ArrayBase
{
public:
    ArrayData Data;
    unsigned __int64 GetSize() const { return Data.Size; }
    void Clear();
};
template <class T, int SID, class SizePolicy> class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> > {};

namespace GFx {

class ExecuteTag;

class DataAllocator
{
public:
    unsigned char* pCurrent;
    unsigned __int64 BytesLeft;
    void* Alloc(unsigned __int64 bytes)
    {
        bytes = (bytes + 7) & ~(unsigned __int64)7;
        if (bytes <= BytesLeft)
        {
            void* p = pCurrent;
            pCurrent += bytes;
            BytesLeft -= bytes;
            return p;
        }
        return OverflowAlloc(bytes);
    }
private:
    void* OverflowAlloc(unsigned __int64 bytes);
};

struct LoadData_142203cb0
{
    char pad[0x10];
    DataAllocator TagMemAllocator; // +0x10
};

class TimelineDef
{
public:
    struct Frame
    {
        ExecuteTag** pTagPtrList;
        unsigned int TagCount;
        Frame() : pTagPtrList(0), TagCount(0) {}
    };
};

class LoadProcess
{
public:
    char pad[0x38];
    LoadData_142203cb0* pLoadData; // +0x38

    void* AllocTagMemory(unsigned __int64 bytes) { return pLoadData->TagMemAllocator.Alloc(bytes); }
    TimelineDef::Frame TagArrayToFrame(Array<ExecuteTag*, 2, ArrayConstPolicy<32, 16, 0> >& tagArray);
};

TimelineDef::Frame LoadProcess::TagArrayToFrame(Array<ExecuteTag*, 2, ArrayConstPolicy<32, 16, 0> >& tagArray)
{
    TimelineDef::Frame frame;
    if (tagArray.GetSize())
    {
        unsigned __int64 memSize = sizeof(ExecuteTag*) * tagArray.GetSize();
        frame.pTagPtrList = (ExecuteTag**)AllocTagMemory(memSize);
        if (frame.pTagPtrList)
        {
            memcpy(frame.pTagPtrList, tagArray.Data.Data, memSize);
            frame.TagCount = (unsigned int)tagArray.GetSize();
        }
        tagArray.Clear();
    }
    return frame;
}

}
}
}   // namespace f4m_142203cb0

// @f4 0x142203d50
namespace f4m_142203d50 {
// GFx::InteractiveObject vftables (DisplayObject part, second part)
extern const void* const DAT_142ecab70[];
extern const void* const DAT_142ecaf20[];

namespace Scaleform
{
    template <class C>
    class Ptr
    {
    public:
        Ptr(C* p)
        {
            if (p)
                p->AddRef();
            pObject = p;
        }

        C* pObject;
    };

    namespace GFx
    {
        class ASMovieRootBase;
        class InteractiveObject;

        class Resource
        {
        public:
            void AddRef();
        };

        class MovieDefImpl : public Resource
        {
        };

        class ResourceId
        {
        public:
            ResourceId(const ResourceId& src) : Id(src.Id) {}

            unsigned long Id;
        };

        // stand-in without virtuals: the game's vftables here have no symbol-map names,
        // so the ctors store them by hand.
        class DisplayObject
        {
        public:
            enum
            {
                Mask_InteractiveObject = 0x80
            };

            DisplayObject(ASMovieRootBase* pasRoot, InteractiveObject* pparent, ResourceId id);

            void SetInteractiveObjectFlag() { Flags |= Mask_InteractiveObject; }

            const void* const* vfptr;
            void* unk08[2];
            const void* const* vfptr18;
            void* unk20[9];
            unsigned short unk68;
            unsigned short Flags;
            unsigned int unk6c;
            void* unk70[4];
        };

        class InteractiveObject : public DisplayObject
        {
        public:
            InteractiveObject(MovieDefImpl* pbindingDefImpl, ASMovieRootBase* pasRoot, InteractiveObject* pparent, ResourceId id);

            InteractiveObject* pPlayNext;
            InteractiveObject* pPlayPrev;
            InteractiveObject* pPlayNextOpt;
            InteractiveObject* pPlayPrevOpt;
            Ptr<MovieDefImpl> pDefImpl;
            unsigned long Flags;
            short TabIndex;
            unsigned short FocusGroupMask;
            unsigned char RollOverCnt;
            void (*pDisplayCallback)(void*);
            void* DisplayCallbackUserPtr;
        };

        // src: PC_PDB_2019 0x142203d50
        InteractiveObject::InteractiveObject(MovieDefImpl* pbindingDefImpl, ASMovieRootBase* pasRoot, InteractiveObject* pparent, ResourceId id)
            : DisplayObject(pasRoot, pparent, id),
              pDefImpl((vfptr = DAT_142ecab70, vfptr18 = DAT_142ecaf20, pbindingDefImpl)),
              Flags(0x10), TabIndex(0), FocusGroupMask(0), RollOverCnt(0), pDisplayCallback(0), DisplayCallbackUserPtr(0)
        {
            SetInteractiveObjectFlag();
            pPlayNext = pPlayPrev = 0;
            pPlayNextOpt = pPlayPrevOpt = 0;
        }
    }
}
}   // namespace f4m_142203d50

// @f4 0x142203e10
namespace f4m_142203e10 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    uint8_t pad20[0x90];
    void* mb0; // +0xb0
};

extern unsigned char DAT_142ecab70[];
extern unsigned char DAT_142ecaf20[];
void FUN_142128e20(void*);
void FUN_1421e3ef0(void*);
void FUN_142204b80(Object*);

void FUN_142203e10(Object* apArg1)
{
    apArg1->m0 = DAT_142ecab70;
    apArg1->m18 = DAT_142ecaf20;
    FUN_142204b80(apArg1);
    if (apArg1->mb0 != 0)
    {
        FUN_142128e20(apArg1->mb0);
    }
    FUN_1421e3ef0(apArg1);
}
}   // namespace f4m_142203e10

// @f4 0x142203e60
namespace f4m_142203e60 {
namespace Scaleform {
class MemoryHeap {
public:
    virtual void VUnk000();
    virtual void VUnk001();
    virtual void VUnk002();
    virtual void VUnk003();
    virtual void VUnk004();
    virtual void VUnk005();
    virtual void VUnk006();
    virtual void VUnk007();
    virtual void VUnk008();
    virtual void VUnk009();
    virtual void VUnk010();
    virtual void VUnk011();
    virtual void Free(void* p);   // 60
};
}
extern Scaleform::MemoryHeap* DAT_146577eb0;   // Scaleform::Memory::pGlobalHeap
namespace Scaleform {
template <class C>
class Ptr {
public:
    const Ptr<C>& operator=(const Ptr<C>& src);
    C* pObject;
};
namespace GFx {
class CharacterHandle {
public:
    ~CharacterHandle();
    void operator delete(void* p) { DAT_146577eb0->Free(p); }
    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount <= 0)
            delete this;
    }
    int RefCount;   // 00
};
}
}

using namespace Scaleform;

// src: PC_PDB_2019 0x142203e60
template <>
const Ptr<GFx::CharacterHandle>& Ptr<GFx::CharacterHandle>::operator=(const Ptr<GFx::CharacterHandle>& src) {
    if (src.pObject)
        src.pObject->AddRef();
    if (pObject)
        pObject->Release();
    pObject = src.pObject;
    return *this;
}
}   // namespace f4m_142203e60

// @f4 0x142203ed0
namespace f4m_142203ed0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    uint8_t pad20[0x90];
    void* mb0; // +0xb0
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
    virtual void vf12(void*);
};

extern Object2* DAT_146577eb0;
extern unsigned char DAT_142ecab70[];
extern unsigned char DAT_142ecaf20[];
void FUN_142128e20(void*);
void FUN_1421e3ef0(void*);
void FUN_142204b80(Object*, int);

void* FUN_142203ed0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ecab70;
    apArg1->m18 = DAT_142ecaf20;
    FUN_142204b80(apArg1, apArg2);
    if (apArg1->mb0 != 0)
    {
        FUN_142128e20(apArg1->mb0);
    }
    FUN_1421e3ef0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142203ed0

// @f4 0x142203f40
namespace f4m_142203f40 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_InteractiveObject.cpp, InteractiveObject::AddToOptimizedPlayList
// src: PC_PDB_2019 0x142203f40

namespace Scaleform {

typedef unsigned int  UInt32;
typedef unsigned short UInt16;

template<int Mask, class T> inline bool G_IsFlagSet(T v) { return (v & Mask) != 0; }

namespace GFx {

class InteractiveObject;

class MovieImpl
{
public:
    enum { Flag_OptimizedAdvanceListInvalid = 0x080000, Flag2_OptAdvListMarker = 0x0008 };
    char   pad0[0x2f70];
    InteractiveObject* pPlayListOptHead;
    char   pad1[0x2f80 - 0x2f78];
    UInt32 Flags;
    UInt32 Flags2;
    bool IsOptAdvanceListInvalid() const { return G_IsFlagSet<Flag_OptimizedAdvanceListInvalid>(Flags); }
    bool GetOptAdvListMarker() const { return (Flags2 & Flag2_OptAdvListMarker) != 0; }
};

class ASRootStandIn
{
public:
    char       pad[0x10];
    MovieImpl* pMovieImpl;
    MovieImpl* GetMovieImpl() const { return pMovieImpl; }
};

class DisplayObjectBase
{
public:
    enum { Mask_Unloaded = 0x10, Mask_Unloading = 0x1000 };
    virtual ~DisplayObjectBase();
    char          pad08[0x18];
    ASRootStandIn* pASRoot;
    char          pad28[4];
    int           Depth;
    char          pad30[0x6a - 0x30];
    UInt16        Flags;
    char          pad6c[0x90 - 0x6c];

    bool IsUnloaded() const { return (Flags & Mask_Unloaded) != 0; }
    bool IsUnloadQueuedUp() const { return (Depth < -1); }
    bool IsUnloading() const { return (Flags & Mask_Unloading) != 0 || IsUnloadQueuedUp(); }
    MovieImpl* GetMovieImpl() const { return pASRoot->GetMovieImpl(); }
};

class InteractiveObject : public DisplayObjectBase
{
public:
    enum
    {
        Mask_OptAdvList                     = 0x200000,
        Mask_MarkedToRemoveFromOptAdvList   = 0x400000,
        Mask_OptAdvListMarker               = 0x800000
    };
    InteractiveObject* pPlayNext;
    InteractiveObject* pPlayPrev;
    InteractiveObject* pPlayNextOpt;
    InteractiveObject* pPlayPrevOpt;
    void*              pDefImpl;
    UInt32             Flags;

    bool IsOptAdvListFlagSet() const { return (Flags & Mask_OptAdvList) != 0; }
    void SetOptAdvListFlag() { Flags |= Mask_OptAdvList; }
    void ClearMarkToRemoveFromOptimizedPlayListFlag() { Flags &= (~Mask_MarkedToRemoveFromOptAdvList); }
    bool GetOptAdvListMarker() const { return (Flags & Mask_OptAdvListMarker) != 0; }
    void SetOptAdvListMarker(bool v) { (v) ? Flags |= Mask_OptAdvListMarker : Flags &= (~Mask_OptAdvListMarker); }
    bool FUN_142204880() const;
    bool IsInPlayList() const { return FUN_142204880(); }
    bool IsValidOptAdvListMember(MovieImpl* proot) const
    {
        return IsOptAdvListFlagSet() && proot->GetOptAdvListMarker() == GetOptAdvListMarker();
    }
    void AddToOptimizedPlayList();
};

void InteractiveObject::AddToOptimizedPlayList()
{
    MovieImpl* proot = GetMovieImpl();
    if (IsOptAdvListFlagSet() || proot->IsOptAdvanceListInvalid())
    {
        ClearMarkToRemoveFromOptimizedPlayListFlag();
        return;
    }
    if (IsUnloaded() || IsUnloading() || !IsInPlayList())
        return;

    InteractiveObject* pcur = pPlayPrev;
    for (; pcur && !pcur->IsValidOptAdvListMember(proot); pcur = pcur->pPlayPrev)
        ;

    if (pcur)
    {
        pPlayNextOpt        = pcur->pPlayNextOpt;
        pPlayPrevOpt        = pcur;
        if (pPlayNextOpt)
            pPlayNextOpt->pPlayPrevOpt = this;
        pcur->pPlayNextOpt  = this;
    }
    else
    {
        pPlayNextOpt            = proot->pPlayListOptHead;
        pPlayPrevOpt            = 0;
        if (pPlayNextOpt)
            pPlayNextOpt->pPlayPrevOpt = this;
        proot->pPlayListOptHead = this;
    }
    SetOptAdvListFlag();
    SetOptAdvListMarker(proot->GetOptAdvListMarker());
    ClearMarkToRemoveFromOptimizedPlayListFlag();
}

}}
}   // namespace f4m_142203f40
