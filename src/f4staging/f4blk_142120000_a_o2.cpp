// src/f4staging/f4blk_142120000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdarg.h>
#include <intrin.h>

// @f4 0x14212a020
namespace f4m_14212a020 {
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


void* FUN_14212a020(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->vf3(2);
    return apArg2;
}
}   // namespace f4m_14212a020

// @f4 0x14212a040
namespace f4m_14212a040 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_14212a040()
{
    return true;
}
}   // namespace f4m_14212a040

// @f4 0x14212a050
namespace f4m_14212a050 {
// src: PC_PDB_2019 0x14212a050

namespace Scaleform {

class LogMessageId {
public:
    LogMessageId(int id) : Id(id) {}
    LogMessageId(const LogMessageId& other) : Id(other.Id) {}

    int Id;
};

namespace GFx {

class LogState {
public:
    void LogMessageByType(LogMessageId messageType, const char* pfmt, ...);

private:
    virtual void v00();
    virtual void v01(LogMessageId& messageType, const char* pfmt, va_list args);

    void* reserved[4];
};

void LogState::LogMessageByType(LogMessageId messageType, const char* pfmt, ...)
{
    va_list args;
    va_start(args, pfmt);

    LogMessageId copy = messageType;
    v01(copy, pfmt, args);
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14212a050

// @f4 0x14212a080
namespace f4m_14212a080 {
struct CommandTarget_14212a080
{
    virtual void unk00();
    virtual void unk08(uint32_t* value, void* arg3, void* arg4);
};

struct DispatchSource_14212a080
{
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint64_t unk18;                      
    CommandTarget_14212a080* target;     
};

extern "C" CommandTarget_14212a080* FUN_1421afab0(CommandTarget_14212a080* current);

void FUN_14212a080(DispatchSource_14212a080* source, const uint32_t& value, void* arg3, void* arg4)
{
    CommandTarget_14212a080* target = source->target;
    if (target == 0)
    {
        CommandTarget_14212a080* result = FUN_1421afab0(target);
        target = result;
        if (result == 0)
            return;
    }

    uint32_t localValue = value;
    target->unk08(&localValue, arg3, arg4);
}
}   // namespace f4m_14212a080

// @f4 0x14212a0e0
namespace f4m_14212a0e0 {
// src: PC_PDB_2019 0x14212a0e0
// Scaleform::GFx::StateBag::SetLog(Scaleform::Log* log)
// Scaleform/GFx/GFx_Log.cpp

namespace Scaleform {
class Log;
namespace GFx {
class LogState;
class StateBag
{
public:
    void SetLog(Log* log);
};
} // namespace GFx
} // namespace Scaleform

extern "C" void* DAT_146577eb0;
extern "C" void FUN_14210ec90(void* p);
extern "C" Scaleform::GFx::LogState* FUN_142129bb0(Scaleform::GFx::LogState* self, Scaleform::Log* log);

void Scaleform::GFx::StateBag::SetLog(Scaleform::Log* log)
{
    void* memory = ((void* (__fastcall*)(void*, unsigned __int64, unsigned))(*(void***)DAT_146577eb0)[10])(DAT_146577eb0, 0x28, 0);
    LogState* state;
    if (memory)
        state = FUN_142129bb0((LogState*)memory, log);
    else
        state = 0;
    ((void (__fastcall*)(void*, int, LogState*))(*(void***)this)[2])(this, 2, state);
    if (state)
        FUN_14210ec90(state);
}
}   // namespace f4m_14212a0e0

// @f4 0x14212a1a0
namespace f4m_14212a1a0 {
void FUN_14210ebf0(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_14212a1a0(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        FUN_14210ebf0(object);
    destination->object = source->object;
    return destination;
}
}   // namespace f4m_14212a1a0

// @f4 0x14212a2b0
namespace f4m_14212a2b0 {
void FUN_14210ebf0(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_14212a2b0(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        FUN_14210ebf0(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace f4m_14212a2b0

// @f4 0x14212a2f0
namespace f4m_14212a2f0 {
void FUN_14210ebf0(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_14212a2f0(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        FUN_14210ebf0(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace f4m_14212a2f0

// @f4 0x14212a350
namespace f4m_14212a350 {
void FUN_14210ebf0(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_14212a350(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        FUN_14210ebf0(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace f4m_14212a350

// @f4 0x14212a3b0
namespace f4m_14212a3b0 {
void FUN_1421281b0(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_14212a3b0(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        FUN_1421281b0(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace f4m_14212a3b0

// @f4 0x14212a490
namespace f4m_14212a490 {
struct Object;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    void* m10; // +0x10
    unsigned short m18; // +0x18
    uint8_t pad1a[0x2];
    int m1c; // +0x1c
    unsigned char m20; // +0x20
    uint8_t pad21[0x7];
    unsigned char m28; // +0x28
    uint8_t pad29[0x7];
    void* m30; // +0x30
    void* m38; // +0x38
    void* m40; // +0x40
};

void FUN_142122ec0(void*);

void* FUN_14212a490(Object* apArg1)
{
    FUN_142122ec0(&apArg1->m20);
    FUN_142122ec0(&apArg1->m28);
    apArg1->m30 = 0;
    apArg1->m38 = 0;
    apArg1->m40 = 0;
    apArg1->m0 = 0;
    apArg1->m10 = 0;
    apArg1->m8 = 0;
    apArg1->m1c = 0;
    apArg1->m18 = 0;
    return apArg1;
}
}   // namespace f4m_14212a490

// @f4 0x14212a500
namespace f4m_14212a500 {
// src: PC_PDB_2019 0x14212a500
// Scaleform::GFx::ImageResource::ImageResource(Render::ImageSource* pimageSrc, Resource::ResourceUse use)
// (Scaleform/GFx/GFx_LoaderImpl.cpp): an image resource made from an image source; the source is kept and the
// delegate image is left empty until the image is created.

extern const void* const DAT_142eafc20[];   // Scaleform::GFx::Resource vtable
extern const void* const DAT_142eb02b0[];   // Scaleform::GFx::ImageResource vtable
extern const void* const DAT_142eb01e0[];   // Scaleform::GFx::ImageResource::ImageDelegate vtable

namespace Scaleform
{
    // src: Scaleform SDK (AtomicInt: a volatile value)
    template <class T>
    class AtomicInt
    {
    public:
        // Reads the previous value (kept for its volatile access), then stores the new one.
        void Store_Release(T val)
        {
            T old = Value;
            old = Value;
            Value = val;
        }

        volatile T Value;
    };

    // src: Scaleform SDK (AtomicPtr: a volatile pointer)
    template <class T>
    class AtomicPtr
    {
    public:
        AtomicPtr() { Store_Release(0); }

        // Stores the pointer, then reads it back.
        void Store_Release(T* val)
        {
            Value = val;
            T* check = Value;
        }

        T* volatile Value;
    };

    // src: Scaleform SDK (RefCountImplCore)
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;   // 08
    };

    // src: Scaleform SDK (RefCountVImpl: virtual AddRef/Release)
    class RefCountVImpl : public RefCountImplCore
    {
    public:
        virtual void AddRef();
        virtual void Release();
    };

    // src: Scaleform SDK (Ptr<C>, reduced)
    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}

        Ptr& operator=(C* p)
        {
            if (p)
                p->AddRef();
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }

        C* pObject;
    };

namespace Render
{
    // src: Scaleform SDK (Render::ImageBase)
    class ImageBase : public RefCountVImpl
    {
    };

    class Texture;

    // src: Scaleform SDK (Render::Image, reduced)
    class Image : public ImageBase
    {
    public:
        Image() : pUpdateSync(0), pInverseMatrix(0) {}
        virtual ~Image();

        AtomicPtr<Texture> pTexture;   // 10
        void* pUpdateSync;          // 18
        void* pInverseMatrix;       // 20
    };

    class ImageSource : public ImageBase
    {
    };
}

namespace GFx
{
    // src: Scaleform SDK (ResourceKey)
    class ResourceKey
    {
    public:
        ResourceKey();

        void* pKeyInterface;   // 00
        void* hKeyData;        // 08
    };

    // src: Scaleform SDK (Resource: ref count and owning library)
    class Resource
    {
    public:
        enum ResourceUse
        {
            Use_None = 0,
            Use_Bitmap = 1
        };

        // The derived class passes its vtable: the base one is in place while the count is set.
        Resource(const void* const* pvtable)
        {
            vfptr = DAT_142eafc20;
            RefCount.Store_Release(1);
            pLib = 0;
            vfptr = pvtable;
        }

        const void* const* vfptr;   // 00
        AtomicInt<int> RefCount;    // 08
        void* pLib;                 // 10
    };

    // src: Scaleform SDK (ImageResource)
    class ImageResource : public Resource
    {
    public:
        // src: Scaleform SDK (ImageResource::ImageDelegate)
        class ImageDelegate : public Render::Image
        {
        public:
            ImageDelegate()
            {
                *reinterpret_cast<const void* const**>(this) = DAT_142eb01e0;
            }

            Ptr<Render::Image> pImage;   // 28
        };

        ImageResource(Render::ImageSource* pimageSrc, ResourceUse use) throw();

        void SetImageSource(Render::ImageSource* pimageSrc)
        {
            if (pImage && pImage != &Delegate)
                pImage->Release();
            pImage = pimageSrc;
            Delegate.pImage = 0;
            if (pImage)
                pImage->AddRef();
        }

        Render::ImageBase* pImage;   // 18
        ImageDelegate Delegate;      // 20
        ResourceKey Key;             // 50
        ResourceUse UseType;         // 60
    };

    ImageResource::ImageResource(Render::ImageSource* pimageSrc, ResourceUse use) throw()
        : Resource(DAT_142eb02b0), pImage(0)
    {
        SetImageSource(pimageSrc);
        UseType = use;
    }
}
}
}   // namespace f4m_14212a500

// @f4 0x14212ab50
namespace f4m_14212ab50 {
struct Object;
struct Object2;

struct Object
{
    void* m0;
    volatile int m8;
    uint8_t padc[0x4];
    int m10;
    volatile int m14;
    void* m18;
};

struct Object2
{
    uint8_t pad0[0x60];
    void* m60;
};

extern unsigned char DAT_142d274a0[];
extern bool DAT_142eb9f00[];
extern unsigned char DAT_142eb9f18[];
void FUN_14210ebf0(void*);
void FUN_14212f2c0(void*, Object*);

Object* FUN_14212ab50(Object* apArg1, Object2* apArg2, int apArg3)
{
    (&apArg1->m0)[0] = DAT_142d274a0;
    apArg1->m10 = apArg3;
    (&apArg1->m8)[0] = 1;
    (&apArg1->m0)[0] = DAT_142eb9f00;
    apArg1->m14 = 0;
    apArg1->m0 = DAT_142eb9f18;
    if (apArg2 != 0)
    {
        FUN_14210ebf0(apArg2);
    }
    (&apArg1->m18)[0] = apArg2;
    FUN_14212f2c0(apArg2->m60, apArg1);
    return apArg1;
}
}   // namespace f4m_14212ab50

// @f4 0x14212abc0
namespace f4m_14212abc0 {
struct Object;

struct Object
{
    int m0; // +0x0
    unsigned int m4; // +0x4
    uint8_t pad8[0x8];
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
    uint8_t pad2c[0x4];
    int m30; // +0x30
    uint8_t pad34[0x4];
    void* m38; // +0x38
    void* m40; // +0x40
    unsigned short m48; // +0x48
    uint8_t pad4a[0x2];
    int m4c; // +0x4c
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    unsigned char m58; // +0x58
    uint8_t pad59[0x7];
    void* m60; // +0x60
    void* m68; // +0x68
    void* m70; // +0x70
};

void FUN_142122ec0(void*);

Object* FUN_14212abc0(Object* apArg1)
{
    apArg1->m4 = 0xffffffff;
    apArg1->m0 = 0;
    apArg1->m10 = 0;
    apArg1->m18 = 0;
    (&apArg1->m20)[0] = 0x3f800000;
    apArg1->m28 = 0;
    FUN_142122ec0(&apArg1->m50);
    FUN_142122ec0(&apArg1->m58);
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    apArg1->m70 = 0;
    apArg1->m30 = 0;
    apArg1->m40 = 0;
    apArg1->m38 = 0;
    apArg1->m4c = 0;
    apArg1->m48 = 0;
    apArg1->m24 = 1;
    return apArg1;
}
}   // namespace f4m_14212abc0

// @f4 0x14212ac30
namespace f4m_14212ac30 {
namespace Scaleform
{
class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

private:
    volatile int RefCount;
};

class RefCountVImpl : public RefCountImplCore
{
public:
    void AddRef();
};

class File : public RefCountVImpl
{};

template <class T>
class Ptr
{
public:

    Ptr() : pObject(nullptr) {}

    explicit Ptr(T* object)
    {
        if (object)
        {
            object->AddRef();
        }
        pObject = object;
    }

    T* operator->() const { return pObject; }

private:
    T* pObject;
};

namespace GFx
{
class Resource
{
public:
    void AddRef();
};

class MovieDataDef : public Resource
{};
class MovieDefImpl : public Resource
{};

class ImageResource;
class MovieDefBindStates;
class LogState;
class ParseControl;
class ProgressHandler;
class TaskManager;
class ImageFileHandlerRegistry;
class ZlibSupportBase;
class ASSupport;
class ResourceWeakLib;
class LoaderTask;

class LoaderImpl
{
public:
    void RegisterLoadProcess(LoaderTask* task);
};

// src: PC_PDB_2019 type layout
class LoadStates : public RefCountVImpl
{
public:
    Ptr<MovieDefBindStates> pBindStates;
    Ptr<LogState> pLog;
    Ptr<ParseControl> pParseControl;
    Ptr<ProgressHandler> pProgressHandler;
    Ptr<TaskManager> pTaskManager;
    Ptr<ImageFileHandlerRegistry> pImageFileHandlerRegistry;
    Ptr<ZlibSupportBase> pZlibSupport;
    Ptr<ASSupport> pAS2Support;
    Ptr<ASSupport> pAS3Support;
    Ptr<ResourceWeakLib> pWeakResourceLib;
    Ptr<LoaderImpl> pLoaderImpl;
};

class FileTypeConstants
{
public:
    enum FileFormatType
    {
        File_Unknown
    };
};

extern const void* const DAT_142d274a0[];
extern const void* const DAT_142eb9f00[];
extern const void* const DAT_142eb9f18[];
extern const void* const DAT_142eba118[];

// src: PC_PDB_2019 type layout
class MovieImageLoadTask
{
public:
    MovieImageLoadTask(MovieDataDef* pdef, MovieDefImpl* pdefImpl, File* pin,
                       FileTypeConstants::FileFormatType format, LoadStates* pls);

private:
    void InitializeTask();


    // src: Reference-count base layout
    struct RefCountStorage
    {
        const void* const* DispatchTable;
        volatile int RefCount;
    };

    // src: Task initialization and the movie image task type
    enum TaskId
    {
        Task_MovieImage = 0x20002
    };

    enum TaskState
    {
        State_Idle
    };

    RefCountStorage RefCountBase;
    TaskId Id;
    volatile TaskState State;
    Ptr<LoadStates> pLoadStates;
    Ptr<MovieDataDef> pDef;
    Ptr<MovieDefImpl> pDefImpl;
    Ptr<File> pImageFile;
    FileTypeConstants::FileFormatType ImageFormat;
    Ptr<ImageResource> pImageRes;
};

inline void MovieImageLoadTask::InitializeTask()
{
    RefCountBase.DispatchTable = DAT_142d274a0;
    Id = Task_MovieImage;
    RefCountBase.RefCount = 1;
    RefCountBase.DispatchTable = DAT_142eb9f00;
    State = State_Idle;
}

// src: PC_PDB_2019 0x14212ac30
MovieImageLoadTask::MovieImageLoadTask(MovieDataDef* pdef, MovieDefImpl* pdefImpl, File* pin,
                                       FileTypeConstants::FileFormatType format, LoadStates* pls)
    : pLoadStates((InitializeTask(), RefCountBase.DispatchTable = DAT_142eb9f18, pls))
    , pDef((pls->pLoaderImpl->RegisterLoadProcess(reinterpret_cast<LoaderTask*>(this)),
            RefCountBase.DispatchTable = DAT_142eba118, pdef))
    , pDefImpl(pdefImpl)
    , pImageFile(pin)
    , ImageFormat(format)
    , pImageRes()
{
}
}
}
}   // namespace f4m_14212ac30

// @f4 0x14212ad20
namespace f4m_14212ad20 {
extern void FUN_14212abc0(uint64_t);
extern void FUN_1422f9d80(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

int64_t FUN_14212ad20(int64_t argument1,uint64_t argument2)
{
  FUN_1422f9d80((uint64_t)(argument1), (uint64_t)(0), (uint64_t)(argument2), (uint64_t)(0), (uint64_t)(0));
  FUN_14212abc0((uint64_t)(argument1 + 0x280));
  *(uint16_t *)(argument1 + 0x300) = 0;
  return argument1;
}
}   // namespace f4m_14212ad20

// @f4 0x14212ae30
namespace f4m_14212ae30 {
struct Object_1421275e0;

class MemoryManager_14212ae30 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* block);
};

extern Object_1421275e0* DAT_146577eb0;

struct RefBlock_14212ae30 {
    uint32_t unk00;
    uint32_t unk04;
    long refCount;  
};

struct Slot_14212ae30 {
    int64_t key;             
    uint64_t unk08;          
    uint64_t refPtr;         
    void* unk28;             
};

struct Table_14212ae30 {
    uint64_t unk00;
    uint64_t lastIndex;      
    Slot_14212ae30 slots[1];
};

void FUN_14210ec90(void* ptr);

void FUN_14212ae30(Table_14212ae30** self)
{
    Table_14212ae30* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            Slot_14212ae30& slot = (*self)->slots[index];
            if (slot.key != -2) {
                void* ptr = slot.unk28;
                if (ptr)
                    FUN_14210ec90(ptr);

                RefBlock_14212ae30* block = (RefBlock_14212ae30*)(slot.refPtr & 0xfffffffffffffffc);
                if (_InterlockedDecrement(&block->refCount) == 0)
                    ((MemoryManager_14212ae30*)DAT_146577eb0)->unk60(block);

                slot.key = -2;
            }
        }
        ((MemoryManager_14212ae30*)DAT_146577eb0)->unk60(*self);
        *self = 0;
    }
}
}   // namespace f4m_14212ae30

// @f4 0x14212afa0
namespace f4m_14212afa0 {
struct Allocator_14212afa0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* block);
};

extern Allocator_14212afa0* DAT_146577eb0;

void FUN_14210ec90(void* ptr);

struct Block_14212afa0
{
    uint64_t unk00;
    long refCount;   
};

struct Owner_14212afa0
{
    uint64_t tagged;         
    void* ptr;               
};

void FUN_14212afa0(Owner_14212afa0* owner)
{
    if (owner->ptr != 0)
        FUN_14210ec90(owner->ptr);

    Block_14212afa0* block = (Block_14212afa0*)(owner->tagged & ~(uint64_t)3);
    if (_InterlockedDecrement(&block->refCount) == 0)
        DAT_146577eb0->unk60(block);
}
}   // namespace f4m_14212afa0
