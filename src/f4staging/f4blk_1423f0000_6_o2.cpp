// src/f4staging/f4blk_1423f0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>

// @f4 0x1423f6020
namespace f4m_1423f6020 {
struct Source_1423f6020 {
    virtual void unk00(uint32_t flags);
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual uint32_t unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
};

struct Owner_1423f6020 {
    uint8_t unk00[0x10];
    uint8_t buffer[0x1f0];
    uint32_t bufferSize;
};

Source_1423f6020* FUN_1423f6020(Owner_1423f6020* owner, Source_1423f6020* source)
{
    uint32_t size = source->unk20();
    uint8_t* end = (uint8_t*)source + size;
    uint8_t* limit = owner->buffer + owner->bufferSize;
    uint8_t* result = end >= limit ? 0 : end;
    source->unk00(0);
    return (Source_1423f6020*)result;
}
}   // namespace f4m_1423f6020

// @f4 0x1423f6080
namespace f4m_1423f6080 {
uint64_t FUN_1422dd1c0(uint64_t);
class DispatchInterface1423f6080_29 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1423f6080_32 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t FUN_1422dc410(uint64_t);

uint8_t FUN_1423f6080(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    FUN_1422dd1c0(arg3);
    reinterpret_cast<DispatchInterface1423f6080_29*>(arg1)->Invoke(arg2);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface1423f6080_32*>(arg1)->Invoke();
    if ((static_cast<uint8_t>(callResult3) & 10) != 2) {
        return 1;
    }
    FUN_1422dc410(arg3);
    return 1;
}
}   // namespace f4m_1423f6080

// @f4 0x1423f6310
namespace f4m_1423f6310 {
class BufferRecord
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual uint32_t GetSize() const;  // 20
};

// src: reasoned - the record after a_record in the packed buffer, or null at the end.
struct RecordBuffer
{
	BufferRecord* FUN_1423f6310(BufferRecord* a_record) const;

	uint64_t unk000;         // 000
	uint64_t unk008;         // 008
	char     data[0x1F0];    // 010
	uint32_t used;           // 200
};

BufferRecord* RecordBuffer::FUN_1423f6310(BufferRecord* a_record) const
{
	char* next = reinterpret_cast<char*>(a_record) + a_record->GetSize();
	return next >= data + used ? 0 : reinterpret_cast<BufferRecord*>(next);
}
}   // namespace f4m_1423f6310

// @f4 0x1423f6360
namespace f4m_1423f6360 {
struct Cls_1423f6360 {
    uint8_t unk00[0xa0];
    uint8_t unk_a0[0x10];
    uint8_t unk_b0[0x10];
    uint8_t unk_c0[0x10];
};

extern "C" bool FUN_1423f6360(Cls_1423f6360* self)
{
    uint8_t* a = self->unk_c0;
    if (*reinterpret_cast<uint8_t**>(a + 8) != a) {
        goto fail;
    }
    {
        uint8_t* b = self->unk_b0;
        if (*reinterpret_cast<uint8_t**>(b + 8) != b) {
            goto fail;
        }
    }
    {
        uint8_t* c = self->unk_a0;
        if (*reinterpret_cast<uint8_t**>(c + 8) != c) {
            goto fail;
        }
    }
    return true;
fail:
    return false;
}
}   // namespace f4m_1423f6360

// @f4 0x1423f6390
namespace f4m_1423f6390 {
extern "C" void FUN_14203f5b0(void* self);
extern "C" void FUN_142040470(void* self, void* src, int32_t count);

struct Cls_1423f6390 {
    uint8_t unk00[0x20];
    uint8_t unk20[0x28];
    uint8_t unk48[0x08];
};

extern "C" void FUN_1423f6390(Cls_1423f6390* self, void** src)
{
    FUN_14203f5b0(self->unk20);
    while (*src != nullptr) {
        FUN_142040470(self->unk48, self->unk20, -1);
    }
}
}   // namespace f4m_1423f6390

// @f4 0x1423f6430
namespace f4m_1423f6430 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage_Queue.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1423f6430

namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
class Lock
{
    CRITICAL_SECTION cs;
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
template<class T, class B = T> class List
{
public:
    typedef T ValueType;
    void Clear()
    {
        Root.pNext = Root.pPrev = (ValueType*)&Root;
    }
          ValueType* GetFirst()       { return (ValueType*)Root.pNext; }
          ValueType* GetLast ()       { return (ValueType*)Root.pPrev; }
    bool IsEmpty()                   const { return Root.pVoidNext == (const T*)(const B*)&Root; }
    void PushListToBack(List<T>& src)
    {
        if (!src.IsEmpty())
        {
            ValueType* pfirst = src.GetFirst();
            ValueType* plast  = src.GetLast();
            src.Clear();
            plast->pNext   = (ValueType*)&Root;
            pfirst->pPrev  = Root.pPrev;
            Root.pPrev->pNext = pfirst;
            Root.pPrev        = plast;
        }
    }
private:
    ListNode<B> Root;
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorMov
{
};
}
namespace Scaleform {
class   AcquireInterface
{
public:
     virtual ~AcquireInterface() ;
};
class   Waitable : public RefCountBase<Waitable, Stat_Default_Mem>
{
protected:
    struct HandlerArray : public NewOverrideBase<Stat_Default_Mem>
    {
    };
    HandlerArray*      pHandlers;
};
class Mutex : public Waitable, public AcquireInterface
{
    friend class MutexImpl;
    MutexImpl  *pImpl;
public:
     void  DoLock();
     void  Unlock();
    class Locker
    {
    public:
        Mutex *pMutex;
        Locker(Mutex *pmutex)
            { pMutex = pmutex; pMutex->DoLock(); }
        ~Locker()
            { pMutex->Unlock(); }
    };
};
class WaitCondition
{
};
}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix4x4;
    template <typename T>
    class Matrix3x4Data
    {
    };
}}
namespace Scaleform { namespace Render {
class ThreadCommand : public RefCountBase<ThreadCommand, Stat_Default_Mem>
{
};
class ThreadCommandQueue
{
};
}}
namespace Scaleform { namespace Render {
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
class Image : public ImageBase
{
};
}}
namespace Scaleform { namespace Render {
class DrawableImage : public Image, public ListNode<DrawableImage>
{
};
}}
namespace Scaleform { namespace Render {
struct DIQueuePage : public ListNode<DIQueuePage>, public NewOverrideBase<Stat_Default_Mem>
{
};
enum DICommandSetType
{
    DICommand_All,
    DICommand_Displaying
};
class DICommandSet
{
    friend class DICommandQueue;
private:
    DICommandQueue*     pQueue;
    List<DIQueuePage>   QueueList;
};
class DICommandQueue  : public RefCountBase<DICommandQueue, Stat_Default_Mem>,
                        public ListNode<DICommandQueue>
{
public:
    enum DIQueueType
    {
        DIQueue_Active,
        DIQueue_Captured,
        DIQueue_Displaying,
        DIQueue_Free,
        DIQueue_Item_Count
    };
    class ExecuteCommand : public ThreadCommand
    {
    };
protected:
    void            popCommandSet(DICommandSet* cmdSet, DICommandSetType type);
    Mutex               CommandSetMutex;
    WaitCondition       CommandSetWC;
    DICommandSet*       pRTCommands;
    Ptr<DrawableImage>      pCPUModifiedImageList;
    Ptr<DrawableImage>      pGPUModifiedImageList;
    ThreadCommandQueue* pRTCommandQueue;
    Lock                QueueLock;
    Ptr<ExecuteCommand> ExecuteCmd;
    List<DIQueuePage> Queues[DIQueue_Item_Count];
};
}}
namespace Scaleform { namespace Render {
void DICommandQueue::popCommandSet(DICommandSet* cmdSet, DICommandSetType type)
{
    Mutex::Locker mlock(&CommandSetMutex);
    cmdSet->QueueList.PushListToBack(Queues[DIQueue_Displaying]);
    if (type == DICommand_All)
    {
        cmdSet->QueueList.PushListToBack(Queues[DIQueue_Captured]);
        cmdSet->QueueList.PushListToBack(Queues[DIQueue_Active]);
    }
}
}}
}   // namespace f4m_1423f6430

// @f4 0x1423f67b0
namespace f4m_1423f67b0 {
struct Object;
struct Type1_8;

struct Object
{
	char pad00[0x8];
	Type1_8* p8;
	unsigned __int64 u10;
};

struct Type1_8
{
	char pad00[0xb0];
	unsigned __int64 ub0;
};

void FUN_1422d7f40(unsigned __int64, unsigned __int64);

void FUN_1423f67b0(Object* apThis)
{
	FUN_1422d7f40(apThis->p8->ub0, apThis->u10);
}
}   // namespace f4m_1423f67b0
