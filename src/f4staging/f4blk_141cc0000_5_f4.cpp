// src/f4staging/f4blk_141cc0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <new>
#include <type_traits>

// @f4 0x141cc51d0
namespace f4m_141cc51d0 {
class NiObject {
public:
    virtual ~NiObject();
    unsigned int refCount;
};

class BSMultiBoundShape : public NiObject {
public:
    BSMultiBoundShape();
    virtual ~BSMultiBoundShape();
    unsigned int cullResult;
};

class BSMultiBoundAABB : public BSMultiBoundShape {
public:
    BSMultiBoundAABB(const NiPoint3& c, const NiPoint3& h) : center(c), halfExtents(h) {}
    virtual ~BSMultiBoundAABB();
    __declspec(align(16)) NiPoint3 center;
    __declspec(align(16)) NiPoint3 halfExtents;
};

class BSIOStreamTraits {
public:
    unsigned int Read(void* dest, unsigned int size);
};
class BSIStream {
public:
    virtual ~BSIStream();
    BSIOStreamTraits traits;
};

class ScrapHeap {
public:
    void* Allocate(size_t size, size_t alignment);
    void Deallocate(void*);
};

extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;
class MemoryManager {
public:
    ScrapHeap* GetThreadScrapHeap();

    static MemoryManager* GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
protected:
    static void UpdateInitState(char*, unsigned int*);
};

struct InstanceRenderer;
struct InstanceRendererVTable {
    void* earlierMethods[40];
    void* (*createVertexStream)(InstanceRenderer*, unsigned int*, const void*, unsigned int, void*);
};
struct InstanceRenderer { InstanceRendererVTable* vtable; };
extern "C" InstanceRenderer* DAT_145c08f08;

class BSMultiStreamInstanceTriShape {
public:
    struct InstanceGroup {
        InstanceGroup(const NiPoint3& arCenter, const NiPoint3& arHalfExtends, bool abVisible,
            unsigned int auiNumTriangles, unsigned int auiInstanceCount, BSIStream* apIStream,
            unsigned int auiFloatsPerInstance);
        BSMultiBoundAABB Bound;
        void* pVertexStream;
        unsigned int uiNumTriangles, uiInstanceCount;
        bool bVisible, bHidden;
    };
};

static_assert(sizeof(BSMultiStreamInstanceTriShape::InstanceGroup) == 0x60, "InstanceGroup layout");

// src: PC_PDB_2019 0x141cc51d0
BSMultiStreamInstanceTriShape::InstanceGroup::InstanceGroup(
    const NiPoint3& arCenter, const NiPoint3& arHalfExtends, bool abVisible, unsigned int auiNumTriangles,
    unsigned int auiInstanceCount, BSIStream* apIStream, unsigned int auiFloatsPerInstance) :
    Bound(arCenter, arHalfExtends), uiNumTriangles(auiNumTriangles), uiInstanceCount(auiInstanceCount),
    bVisible(abVisible), bHidden(false)
{
    unsigned int uiSize = auiInstanceCount * auiFloatsPerInstance * sizeof(unsigned short);
    void* buffer = MemoryManager::GetSingleton()->GetThreadScrapHeap()->Allocate(0x40000, 8);
    apIStream->traits.Read(buffer, uiSize);
    pVertexStream = DAT_145c08f08->vtable->createVertexStream(DAT_145c08f08, &uiSize, buffer, 0, 0);
    MemoryManager::GetSingleton()->GetThreadScrapHeap()->Deallocate(buffer);
}
}   // namespace f4m_141cc51d0

// @f4 0x141cc5b30
namespace f4m_141cc5b30 {
extern void* DAT_142e30710;
extern void* DAT_142e30720;

struct Stream_141cc5b30 {
    virtual void Delete(int32_t flags);
    virtual int32_t Open(); // +0x08
    uint32_t unk08;
    volatile long flags;    // +0x0C
};

struct StreamPtr_141cc5b30 {
    Stream_141cc5b30* ptr;
    __forceinline StreamPtr_141cc5b30() : ptr(0) {}
    __forceinline ~StreamPtr_141cc5b30() {
        Stream_141cc5b30* s = ptr;
        if (s) {
            long cur = s->flags;
            long prev, next;
            do {
                prev = cur;
                next = cur - 0x1000;
                cur = _InterlockedCompareExchange(&s->flags, next, cur);
            } while (cur != prev);
            if ((next & 0xFFFFF000) == 0) {
                s->Delete(1);
            }
        }
    }
};

void FUN_141b41d40(void* str);
void FUN_141b41d70(void* dst, const void* src);
void FUN_141b41e60(void* str);
int32_t FUN_141b7d440(const char* name, StreamPtr_141cc5b30* out, uint32_t unk, void* loc);

struct FixedStr_141cc5b30 {
    void* p;
    __forceinline FixedStr_141cc5b30() { FUN_141b41d40(this); }
    __forceinline ~FixedStr_141cc5b30() { FUN_141b41e60(this); }
};

struct InitObj_141cc5b30 {
    StreamPtr_141cc5b30 sp; // +0x00
    bool openOk;            // +0x08
    uint8_t pad09[7];
    FixedStr_141cc5b30 fs;  // +0x10
    __forceinline InitObj_141cc5b30() : sp(), openOk(false), fs() {}
};

struct BSIStream_141cc5b30 {
    void* vtbl;                // +0x00
    Stream_141cc5b30* stream;  // +0x08
    bool isOpen;               // +0x10
    uint8_t pad11[7];
    void* name;                // +0x18

    BSIStream_141cc5b30* Ctor(const char* fileName, void* loc, bool flag);
};

BSIStream_141cc5b30* BSIStream_141cc5b30::Ctor(const char* fileName, void* loc, bool flag)
{
    {
        InitObj_141cc5b30 init;

        if (FUN_141b7d440(fileName, &init.sp, 0, loc) == 0) {
            Stream_141cc5b30* s = init.sp.ptr;
            bool b = (flag && true);
            long mask = b ? 0xE : 0xA;
            long cur;
            do {
                cur = s->flags;
            } while (_InterlockedCompareExchange(&s->flags, cur | mask, cur) != cur);
            init.openOk = (s->Open() == 0);
        }

        Stream_141cc5b30* s = init.sp.ptr;
        stream = s;
        if (s) {
            long cur = s->flags;
            long prev;
            do {
                prev = cur;
                cur = _InterlockedCompareExchange(&s->flags, cur + 0x1000, cur);
            } while (cur != prev);
        }
        isOpen = init.openOk;
        FUN_141b41d70(&name, &init.fs);
        vtbl = &DAT_142e30710;
    }
    vtbl = &DAT_142e30720;
    return this;
}
}   // namespace f4m_141cc5b30

// @f4 0x141cc5c70
namespace f4m_141cc5c70 {
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const BSFixedString& arOther);
    ~BSFixedString();
    void* pData;
};

namespace BSResource
{
    class Stream
    {
    public:
        virtual ~Stream();
        virtual uint32_t DoOpen();
        virtual void DoClose();
        virtual uint64_t DoGetKey();
        virtual uint32_t DoGetInfo();
        virtual void DoClone();
        virtual uint32_t DoStartReading();
        virtual uint32_t DoStartWriting();
        virtual uint32_t DoFinishReading();
        virtual uint32_t DoFinishWriting();
        virtual uint32_t DoRead();
        virtual uint32_t DoReadAt();
        virtual uint32_t DoWrite();
        virtual uint32_t DoSeek();
        virtual uint32_t DoSetEndOfStream();
        virtual void DoGetName(BSFixedString& arName) const;

        uint32_t uiTotalSize;
        long iFlagsAndRefCount;

        void IncRef()
        {
            long iOld = iFlagsAndRefCount;
            long iPrev;
            do
            {
                iPrev = iOld;
                iOld = _InterlockedCompareExchange(&iFlagsAndRefCount, iOld + 0x1000, iOld);
            } while (iOld != iPrev);
        }

        void DecRef()
        {
            long iOld = iFlagsAndRefCount;
            long iPrev;
            long iNew;
            do
            {
                iPrev = iOld;
                iNew = iOld - 0x1000;
                iOld = _InterlockedCompareExchange(&iFlagsAndRefCount, iNew, iOld);
            } while (iOld != iPrev);

            if ((iNew & 0xfffff000) == 0)
            {
                delete this;
            }
        }
    };
}

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr) { apPtr->IncRef(); }
    static void Release(T* apPtr) { apPtr->DecRef(); }
};

template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(nullptr) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr) RefCountPolicy<T>::Acquire(arOther.pPtr);
    }
    ~BSTSmartPointer()
    {
        if (pPtr) RefCountPolicy<T>::Release(pPtr);
    }
    T* pPtr;
};

struct BSIOStreamBase
{
    static uint32_t Open(BSResource::Stream* apStream, bool abRead, bool abFullReadHint)
    {
        bool bHint = (abRead && abFullReadHint);
        long iBits = bHint ? 0xe : 0xa;
        long iOld;
        do
        {
            iOld = apStream->iFlagsAndRefCount;
        } while (_InterlockedCompareExchange(&apStream->iFlagsAndRefCount, iOld | iBits, iOld) != iOld);
        return apStream->DoOpen();
    }
    BSIOStreamBase(const BSTSmartPointer<BSResource::Stream>& arspStream, bool abRead, bool abFullReadHint)
        : spStream(arspStream)
    {
        if (spStream.pPtr && !(spStream.pPtr->iFlagsAndRefCount & 1))
        {
            uint32_t uiErr = Open(spStream.pPtr, abRead, abFullReadHint);
            bValid = true;
            if (uiErr != 0)
                bValid = false;
        }
        else
        {
            bValid = false;
        }
    }
    BSTSmartPointer<BSResource::Stream> spStream;
    bool bValid;
};

struct BSIOStreamTraits : public BSIOStreamBase
{
    BSIOStreamTraits(const BSTSmartPointer<BSResource::Stream>& arspStream, bool abFullReadHint)
        : BSIOStreamBase(arspStream, true, abFullReadHint)
    {
        if (spStream.pPtr)
        {
            spStream.pPtr->DoGetName(sFileName);
        }
    }
    BSFixedString sFileName;
};

namespace BSTIOStream
{
    template <class Traits>
    class TIStream : public Traits
    {
    public:
        explicit TIStream(const Traits& arTraits) : Traits(arTraits) {}
        virtual ~TIStream();
    };
}

class BSIStream : public BSTIOStream::TIStream<BSIOStreamTraits>
{
public:
    BSIStream(const BSTSmartPointer<BSResource::Stream>& arspSream, bool abFullReadHint);
    virtual ~BSIStream();
};

// src: PC_PDB_2019 0x141cc5c70
BSIStream::BSIStream(const BSTSmartPointer<BSResource::Stream>& arspSream, bool abFullReadHint)
    : BSTIOStream::TIStream<BSIOStreamTraits>(BSIOStreamTraits(arspSream, abFullReadHint))
{
}
}   // namespace f4m_141cc5c70

// @f4 0x141cc5dc0
namespace f4m_141cc5dc0 {
class BSFixedString
{
public:
	~BSFixedString();

	const char* pData;
};

namespace BSResource
{
	class Stream
	{
	public:
		virtual void DeleteThis(uint32_t auiFlags);
		virtual void V01();
		virtual void DoClose();

		void ClearOpenFlags()
		{
			uint32_t uiOld;
			do
			{
				uiOld = static_cast<uint32_t>(uiFlags);
			} while (static_cast<uint32_t>(_InterlockedCompareExchange(&uiFlags, static_cast<long>(uiOld & 0xFFFFFFF1), static_cast<long>(uiOld))) != uiOld);
		}

		void DecRef()
		{
			uint32_t uiObserved = static_cast<uint32_t>(uiFlags);
			uint32_t uiExpected;
			uint32_t uiDesired;
			do
			{
				uiExpected = uiObserved;
				uiDesired = uiExpected - 0x1000;
				uiObserved = static_cast<uint32_t>(_InterlockedCompareExchange(&uiFlags, static_cast<long>(uiDesired), static_cast<long>(uiExpected)));
			} while (uiObserved != uiExpected);
			if ((uiDesired & 0xFFFFF000) == 0)
				DeleteThis(1);
		}

		uint32_t uiTotalSize;
		volatile long uiFlags;
	};
}

struct BSIOStreamTraits
{
};

template <class T>
class BSTSmartPointer
{
public:
	~BSTSmartPointer()
	{
		if (pObject)
			pObject->DecRef();
	}

	T* pObject;
};

namespace BSTIOStream
{
	template <class Traits>
	class TIStream
	{
	public:
		virtual ~TIStream() {}

		BSTSmartPointer<BSResource::Stream> spStream;
		uint64_t uiPosition;
		BSFixedString kName;
	};
}

class BSIStream : public BSTIOStream::TIStream<BSIOStreamTraits>
{
public:
	virtual ~BSIStream();
};

// src: PC_PDB_2019 0x141cc5dc0
BSIStream::~BSIStream()
{
	BSResource::Stream* pstream = spStream.pObject;
	if (pstream)
	{
		pstream->ClearOpenFlags();
		pstream->DoClose();
	}
}
}   // namespace f4m_141cc5dc0

// @f4 0x141cc5e60
namespace f4m_141cc5e60 {
class BSFixedString {
public:
    explicit BSFixedString(const char*);
    BSFixedString(const BSFixedString&);
    ~BSFixedString();
private:
    const char* data;
};
namespace BSResource {
class Location;
enum ErrorCode { kSuccess };
class StreamBase {
public:
    virtual ~StreamBase();
    virtual ErrorCode DoOpen() = 0;
    ErrorCode OpenForWrite() {
        long before;
        do { before = flags; }
        while (_InterlockedCompareExchange(&flags, before | 10, before) != before);
        return DoOpen();
    }
    void IncRef() {
        long observed = flags;
        long before;
        do {
            before = observed;
            observed = _InterlockedCompareExchange(&flags, before + 0x1000, before);
        } while (observed != before);
    }
    void DecRef() {
        long observed = flags;
        long before, remaining;
        do {
            before = observed;
            remaining = static_cast<long>(static_cast<unsigned long>(before) - 0x1000);
            observed = _InterlockedCompareExchange(&flags, remaining, before);
        } while (observed != before);
        if (!(remaining & ~0xfffL))
            delete this;
    }
private:
    unsigned totalSize;
    volatile long flags;
};
class Stream : public StreamBase {};
}
struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Acquire(T* pointer) { pointer->IncRef(); }
    template <class T> static void Release(T* pointer) { pointer->DecRef(); }
};
template <class T, class Policy> class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(0) {}
    BSTSmartPointer(const BSTSmartPointer& other) : pointer(other.pointer) {
        if (other.pointer)
            Policy::Acquire(other.pointer);
    }
    ~BSTSmartPointer() { if (pointer) Policy::Release(pointer); }
    T* operator->() const { return pointer; }
private:
    T* pointer;
};
namespace BSResource {
ErrorCode GetOrCreateStream(const char*, BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>&,
                            bool, Location*);
}
struct BSIOStreamTraits {
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> stream;
    bool good;
    BSFixedString name;

    BSIOStreamTraits(const char* path, BSResource::Location* location)
        : good(false), name(path) {
        if (BSResource::GetOrCreateStream(path, stream, true, location) == BSResource::kSuccess)
            good = stream->OpenForWrite() == BSResource::kSuccess;
    }
};
namespace BSTIOStream {
template <class Traits> class TOStream : public Traits {
public:
    explicit TOStream(const Traits& traits) : Traits(traits) {}
    virtual ~TOStream();
    virtual unsigned Write(const void*, unsigned);
    virtual unsigned Seek(int, unsigned);
};
}
class BSOStream : public BSTIOStream::TOStream<BSIOStreamTraits> {
public:
    BSOStream(const char* path, BSResource::Location* location);
    virtual ~BSOStream();
};
// src: PC_PDB_2019 0x141cc5e60
BSOStream::BSOStream(const char* path, BSResource::Location* location)
    : BSTIOStream::TOStream<BSIOStreamTraits>(BSIOStreamTraits(path, location)) {}
}   // namespace f4m_141cc5e60

// @f4 0x141cc5f80
namespace f4m_141cc5f80 {
extern "C" void FUN_141b41d70(void*, const void*);
class BSFixedString {public:const char* pData;BSFixedString();BSFixedString(const BSFixedString&);~BSFixedString();};
struct BSTSmartPointerIntrusiveRefCount{};
template<class T,class Policy>class BSTSmartPointer {public:T* pPtr;__forceinline BSTSmartPointer(const BSTSmartPointer& other):pPtr(other.pPtr){if(other.pPtr)other.pPtr->IncRefCount();}__forceinline ~BSTSmartPointer(){if(pPtr)pPtr->DecRefCount();}};
namespace BSResource {
enum ErrorCode {EC_OK=0};enum SeekMode{SEEK_BEGIN};struct Info;class AsyncStream;class BSEventFlag;
// src: modding community CommonLibF4 virtual declarations
class StreamBase {public:unsigned uiTotalSize,uiFlags;virtual ~StreamBase();virtual ErrorCode DoOpen()=0;virtual void DoClose()=0;virtual unsigned __int64 DoGetKey()const;virtual ErrorCode DoGetInfo(Info&);
 __forceinline void IncRefCount(){long old=uiFlags,before;do{before=old;old=_InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags),before+0x1000,before);}while(old!=before);}
 __forceinline void DecRefCount(){long old=uiFlags,before,next;do{before=old;next=before-0x1000;old=_InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags),next,before);}while(old!=before);if(!(next&0xfffff000))delete this;}
};
class Stream:public StreamBase {public:virtual ~Stream();virtual void DoClone(BSTSmartPointer<Stream,BSTSmartPointerIntrusiveRefCount>&)const=0;virtual ErrorCode DoRead(void*,unsigned __int64,unsigned __int64&)const=0;virtual ErrorCode DoReadAt(void*,unsigned __int64,unsigned __int64,unsigned __int64&)const;virtual ErrorCode DoWrite(const void*,unsigned __int64,unsigned __int64&)const=0;virtual ErrorCode DoSeek(__int64,SeekMode,unsigned __int64&)const=0;virtual ErrorCode DoSetEndOfStream();virtual ErrorCode DoPrefetchAt(unsigned __int64,unsigned __int64,unsigned)const;virtual ErrorCode DoStartTaggedPrioritizedRead(void*,unsigned __int64,unsigned __int64,unsigned,volatile unsigned*,unsigned&,BSEventFlag*)const;virtual ErrorCode DoWaitTags(volatile unsigned*,unsigned,BSEventFlag*)const;virtual ErrorCode DoPrefetchAll(unsigned)const;virtual bool DoGetName(BSFixedString&)const;
};
}
struct BSIOStreamTraits {
 BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount> spStream;bool bValid;std::aligned_storage<sizeof(BSFixedString),__alignof(BSFixedString)>::type FileNameStorage;
 BSFixedString& name(){return *reinterpret_cast<BSFixedString*>(&FileNameStorage);}
 const BSFixedString& name()const{return *reinterpret_cast<const BSFixedString*>(&FileNameStorage);}
 __forceinline BSIOStreamTraits(const BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>& stream):spStream(stream){
  BSResource::Stream* streamObject=spStream.pPtr;
  if(streamObject && (streamObject->uiFlags&1)){
      long old,before;do{before=streamObject->uiFlags;old=_InterlockedCompareExchange(reinterpret_cast<long*>(&streamObject->uiFlags),before|0xa,before);}while(old!=before);
   BSResource::ErrorCode error=streamObject->DoOpen();bValid=true;if(error!=BSResource::EC_OK)bValid=false;
  }else bValid=false;
  new(&FileNameStorage)BSFixedString();if(spStream.pPtr)spStream.pPtr->DoGetName(name());
 }
 __forceinline BSIOStreamTraits(const BSIOStreamTraits& other):spStream(other.spStream),bValid(other.bValid){FUN_141b41d70(&name(), &other.name());}
 __forceinline ~BSIOStreamTraits(){name().~BSFixedString();}};
namespace BSTIOStream {template<class Traits>class TOStream:public Traits{public:__forceinline TOStream(Traits traits):Traits(traits){}virtual ~TOStream();};}
class BSOStream:public BSTIOStream::TOStream<BSIOStreamTraits>{public:BSOStream(const BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>&);virtual ~BSOStream();};
// src: PC_PDB_2019 0x141cc5f80
BSOStream::BSOStream(const BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>& arspSream):BSTIOStream::TOStream<BSIOStreamTraits>(BSIOStreamTraits(arspSream)){}
}   // namespace f4m_141cc5f80
