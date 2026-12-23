// src/f4staging/f4blk_1420c0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>
#include <string.h>
#include <new>

// @f4 0x1420c31f0
namespace f4m_1420c31f0 {
// src: PC_PDB_2019 0x1420c31f0

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class Value
            {
            public:
                unsigned char m_bytes[32];
            };
        }
    }

    struct ArrayDefaultPolicy
    {
    };

    template <class T, int kStaticCount>
    struct AllocatorDH
    {
    };

    template <class T>
    class ConstructorMov
    {
    public:
        static void Construct(void* apAddress, T const& aValue);
    };

    template <class T, class Allocator, class Policy>
    class ArrayDataBase
    {
    public:
        void ResizeNoConstruct(void const* apData, unsigned long long auiSize);

        T* m_pData;
        unsigned long long m_uiSize;
        unsigned char m_pad0[8];
        void* m_pStaticData;
    };

    template <class T, int kStaticCount, class Policy>
    class ArrayDH : public ArrayDataBase<T, AllocatorDH<T, kStaticCount>, Policy>
    {
    };

    namespace GFx
    {
        namespace AS3
        {
            namespace TR
            {
                class State
                {
                public:
                    void PushOp(Value const& v);

                    unsigned char m_pad0[0x38];
                    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
                };
            }
        }
    }
}

void Scaleform::GFx::AS3::TR::State::PushOp(Scaleform::GFx::AS3::Value const& v)
{
    Scaleform::ArrayDH<Scaleform::GFx::AS3::Value, 2, Scaleform::ArrayDefaultPolicy>& stack = OpStack;

    stack.ResizeNoConstruct(stack.m_pStaticData, stack.m_uiSize + 1);

    Scaleform::ConstructorMov<Scaleform::GFx::AS3::Value>::Construct(&stack.m_pData[stack.m_uiSize - 1], v);
}
}   // namespace f4m_1420c31f0

// @f4 0x1420c3240
namespace f4m_1420c3240 {
namespace Scaleform {

template<class T, int N> struct AllocatorDH {};
struct ArrayDefaultPolicy { uint64_t Capacity; };

namespace GFx { namespace AS3 {
class Value { public: char pad[32]; };
} }

template<class T> struct ConstructorMov
{
    static void Construct(void* p, const T& source);
};

template<class T, class A, class P>
struct ArrayDataBase
{
    void ResizeNoConstruct(const void* pheapAddr, uint64_t newSize);
    T* Data;
    uint64_t Size;
    P Policy;
};

template<class T, int N, class P>
struct ArrayDH : ArrayDataBase<T, AllocatorDH<T, N>, P>
{
    void* pHeap;
    void PushBack(const T& val)
    {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        ConstructorMov<T>::Construct(&this->Data[this->Size - 1], val);
    }
};

namespace GFx { namespace AS3 { namespace TR {

class State
{
public:
    void PushScope(const Value& v);

    void* pTracer;
    uint64_t BCP;
    uint64_t OpcodeCP;
    ArrayDH<Value, 2, ArrayDefaultPolicy> Registers;
    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
    ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;
};

// src: PC_PDB_2019 0x1420c3240
void State::PushScope(const Value& v)
{
    ScopeStack.PushBack(v);
}

} } }
}
}   // namespace f4m_1420c3240

// @f4 0x1420c34e0
namespace f4m_1420c34e0 {
// src: PC_PDB_2019 0x1420c34e0 (function name, class names)
// src: PDB 1.10.155 (members, helper names, layouts, base classes, enum values, virtual slots)
namespace Scaleform
{
    namespace GFx
    {
        // src: PDB 1.10.155 (IdCode values)
        class EventId
        {
        public:
            enum IdCode
            {
                Event_FrameConstructed = 0x1000015,
                Event_ExitFrame = 0x1000016
            };
        };

        // src: PDB 1.10.155 (member, GetPtr)
        template <class T>
        class Ptr
        {
        public:
            T* GetPtr() const { return pObject; }

            T* pObject;
        };

        class MovieImpl;
        class DisplayObjContainer;

        // src: PDB 1.10.155 (member, GetMovieImpl)
        class ASMovieRootBase
        {
        public:
            MovieImpl* GetMovieImpl() const { return pMovieImpl; }

            uint8_t unknown000[0x10];
            MovieImpl* pMovieImpl;
        };

        // src: PDB 1.10.155 (member)
        class Movie
        {
        public:
            uint8_t unknown000[0x18];
            Ptr<ASMovieRootBase> pASMovieRoot;
        };

        // src: PDB 1.10.155 (base, member, IsOptAdvanceListInvalid)
        class MovieImpl : public Movie
        {
        public:
            // bit 19 of the flags marks the optimized advance list as stale
            bool IsOptAdvanceListInvalid() const { return (Flags & 0x80000) != 0; }

            uint8_t unknown020[0x2f60];
            unsigned long Flags;
        };

        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
        };

        class Sprite;

        // src: PDB 1.10.155 (members, GetMovieImpl, GetAvmObjImpl, IsSprite, CharToSprite_Unsafe)
        class DisplayObjectBase
        {
        public:
            virtual ~DisplayObjectBase();

            MovieImpl* GetMovieImpl() const { return pASRoot->GetMovieImpl(); }

            // the AVM object sits AvmObjOffset 32-bit words after the display object
            AvmDisplayObjBase* GetAvmObjImpl() { return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned int*>(this) + AvmObjOffset); }

            bool IsSprite() const { return (Flags & 0x400) != 0; }
            Sprite* CharToSprite_Unsafe();

            uint8_t unknown008[0x18];
            ASMovieRootBase* pASRoot;
            uint8_t unknown028[0x42];
            unsigned short Flags;
            uint8_t unknown06c[0x1];
            unsigned char AvmObjOffset;
            uint8_t unknown06e[0x2];
        };

        // src: PDB 1.10.155 (base, layout)
        class DisplayObject : public DisplayObjectBase
        {
        public:
            uint8_t unknown070[0x20];
        };

        // src: PDB 1.10.155 (base, members)
        class InteractiveObject : public DisplayObject
        {
        public:
            InteractiveObject* pPlayNext;
            InteractiveObject* pPlayPrev;
            InteractiveObject* pPlayNextOpt;
            InteractiveObject* pPlayPrevOpt;
            uint8_t unknown0b0[0x28];
        };

        // src: PDB 1.10.155 (base, slot GetCurrentFrame, IsInPlayList, AddToOptimizedPlayList)
        class Sprite : public InteractiveObject
        {
        public:
            virtual void unknownVirtual008();
            virtual void unknownVirtual010();
            virtual void unknownVirtual018();
            virtual void unknownVirtual020();
            virtual void unknownVirtual028();
            virtual void unknownVirtual030();
            virtual void unknownVirtual038();
            virtual void unknownVirtual040();
            virtual void unknownVirtual048();
            virtual void unknownVirtual050();
            virtual void unknownVirtual058();
            virtual void unknownVirtual060();
            virtual void unknownVirtual068();
            virtual void unknownVirtual070();
            virtual void unknownVirtual078();
            virtual void unknownVirtual080();
            virtual void unknownVirtual088();
            virtual void unknownVirtual090();
            virtual void unknownVirtual098();
            virtual void unknownVirtual0a0();
            virtual void unknownVirtual0a8();
            virtual void unknownVirtual0b0();
            virtual void unknownVirtual0b8();
            virtual void unknownVirtual0c0();
            virtual void unknownVirtual0c8();
            virtual void unknownVirtual0d0();
            virtual void unknownVirtual0d8();
            virtual void unknownVirtual0e0();
            virtual void unknownVirtual0e8();
            virtual void unknownVirtual0f0();
            virtual void unknownVirtual0f8();
            virtual void unknownVirtual100();
            virtual void unknownVirtual108();
            virtual void unknownVirtual110();
            virtual void unknownVirtual118();
            virtual void unknownVirtual120();
            virtual void unknownVirtual128();
            virtual void unknownVirtual130();
            virtual void unknownVirtual138();
            virtual void unknownVirtual140();
            virtual void unknownVirtual148();
            virtual void unknownVirtual150();
            virtual void unknownVirtual158();
            virtual void unknownVirtual160();
            virtual void unknownVirtual168();
            virtual void unknownVirtual170();
            virtual void unknownVirtual178();
            virtual void unknownVirtual180();
            virtual void unknownVirtual188();
            virtual void unknownVirtual190();
            virtual void unknownVirtual198();
            virtual void unknownVirtual1a0();
            virtual void unknownVirtual1a8();
            virtual void unknownVirtual1b0();
            virtual void unknownVirtual1b8();
            virtual void unknownVirtual1c0();
            virtual void unknownVirtual1c8();
            virtual void unknownVirtual1d0();
            virtual void unknownVirtual1d8();
            virtual void unknownVirtual1e0();
            virtual void unknownVirtual1e8();
            virtual void unknownVirtual1f0();
            virtual void unknownVirtual1f8();
            virtual void unknownVirtual200();
            virtual void unknownVirtual208();
            virtual void unknownVirtual210();
            virtual void unknownVirtual218();
            virtual void unknownVirtual220();
            virtual void unknownVirtual228();
            virtual void unknownVirtual230();
            virtual void unknownVirtual238();
            virtual void unknownVirtual240();
            virtual void unknownVirtual248();
            virtual void unknownVirtual250();
            virtual void unknownVirtual258();
            virtual void unknownVirtual260();
            virtual void unknownVirtual268();
            virtual void unknownVirtual270();
            virtual void unknownVirtual278();
            virtual void unknownVirtual280();
            virtual void unknownVirtual288();
            virtual void unknownVirtual290();
            virtual void unknownVirtual298();
            virtual void unknownVirtual2a0();
            virtual void unknownVirtual2a8();
            virtual void unknownVirtual2b0();
            virtual void unknownVirtual2b8();
            virtual void unknownVirtual2c0();
            virtual void unknownVirtual2c8();
            virtual void unknownVirtual2d0();
            virtual void unknownVirtual2d8();
            virtual void unknownVirtual2e0();
            virtual void unknownVirtual2e8();
            virtual void unknownVirtual2f0();
            virtual void unknownVirtual2f8();
            virtual void unknownVirtual300();
            virtual void unknownVirtual308();
            virtual void unknownVirtual310();
            virtual void unknownVirtual318();
            virtual void unknownVirtual320();
            virtual void unknownVirtual328();
            virtual void unknownVirtual330();
            virtual void unknownVirtual338();
            virtual void unknownVirtual340();
            virtual void unknownVirtual348();
            virtual void unknownVirtual350();
            virtual unsigned int GetCurrentFrame() const;

            bool IsInPlayList() const;
            void AddToOptimizedPlayList();
        };

        inline Sprite* DisplayObjectBase::CharToSprite_Unsafe()
        {
            return static_cast<Sprite*>(this);
        }

        namespace AS3
        {
            // src: PDB 1.10.155 (QueueEvents)
            class EventChains
            {
            public:
                void QueueEvents(EventId::IdCode id);
            };

            // src: PDB 1.10.155 (base, member, QueueEventChain)
            class MovieRoot : public ASMovieRootBase
            {
            public:
                void QueueEventChain(EventId::IdCode id) { mEventChains.QueueEvents(id); }

                uint8_t unknown018[0x138];
                EventChains mEventChains;
            };

            // src: PDB 1.10.155 (ToAS3Root); forced inline, as the library declares it
            __forceinline MovieRoot* ToAS3Root(MovieImpl* movie)
            {
                return static_cast<MovieRoot*>(movie->pASMovieRoot.GetPtr());
            }

            // src: PDB 1.10.155 (base, members, SetFirstFrameCalledFlag)
            class AvmDisplayObj : public AvmDisplayObjBase
            {
            public:
                void SetFirstFrameCalledFlag(bool set = true)
                {
                    if (set)
                    {
                        Flags |= 2;
                    }
                    else
                    {
                        Flags &= ~2;
                    }
                }

                uint8_t unknown008[0x10];
                DisplayObject* pDispObj;
                uint8_t unknown020[0x10];
                unsigned char Flags;
                uint8_t unknown031[0x7];
            };

            // src: PDB 1.10.155 (base, layout)
            class AvmInteractiveObj : public AvmDisplayObj
            {
            public:
                uint8_t unknown038[0x10];
            };

            // src: PDB 1.10.155 (base, layout)
            class AvmDisplayObjContainer : public AvmInteractiveObj
            {
            public:
                uint8_t unknown048[0x8];
            };

            // src: PDB 1.10.155 (base, member, GetSprite, GetCurrentSprite, IsNeedExecuteFrameFlagSet, SetNeedExecuteFrameFlag, QueueFrameScript)
            class AvmSprite : public AvmDisplayObjContainer
            {
            public:
                Sprite* GetSprite() const { return static_cast<Sprite*>(pDispObj); }
                unsigned int GetCurrentSprite() const { return GetSprite()->GetCurrentFrame(); }
                bool IsNeedExecuteFrameFlagSet() const { return (Flags & 2) != 0; }

                // setting the flag also puts a listed sprite on the optimized play list
                void SetNeedExecuteFrameFlag(bool set = true)
                {
                    if (set)
                    {
                        Flags |= 2;
                        if (GetSprite()->IsInPlayList())
                        {
                            GetSprite()->AddToOptimizedPlayList();
                        }
                    }
                    else
                    {
                        Flags &= ~2;
                    }
                }

                void QueueFrameScript(unsigned int frame);

                uint8_t unknown050[0x18];
                unsigned char Flags;
            };

            // src: PDB 1.10.155 (ToAvmDisplayObj); forced inline, as the library declares it
            __forceinline AvmDisplayObj* ToAvmDisplayObj(DisplayObject* object)
            {
                if (!object)
                {
                    return 0;
                }
                return static_cast<AvmDisplayObj*>(object->GetAvmObjImpl());
            }

            // src: PDB 1.10.155 (ToAvmSprite); forced inline, as the library declares it
            __forceinline AvmSprite* ToAvmSprite(InteractiveObject* object)
            {
                return static_cast<AvmSprite*>(static_cast<AvmDisplayObj*>(object->GetAvmObjImpl()));
            }

            // src: PDB 1.10.155 (base, member, QueueFrameActions)
            class FrameCounter : public InteractiveObject
            {
            public:
                void QueueFrameActions();

                Ptr<DisplayObjContainer> pRoot;
            };

            void FrameCounter::QueueFrameActions()
            {
                MovieRoot* root = ToAS3Root(GetMovieImpl());
                root->QueueEventChain(EventId::Event_FrameConstructed);

                // walk the play list backwards from the stage; which list depends on whether the optimized one is valid
                if (GetMovieImpl()->IsOptAdvanceListInvalid())
                {
                    for (InteractiveObject* object = pPlayPrev; object; object = object->pPlayPrev)
                    {
                        ToAvmDisplayObj(object)->SetFirstFrameCalledFlag();
                        if (object->IsSprite())
                        {
                            AvmSprite* sprite = ToAvmSprite(object->CharToSprite_Unsafe());
                            if (sprite->IsNeedExecuteFrameFlagSet())
                            {
                                sprite->QueueFrameScript(sprite->GetCurrentSprite());
                                sprite->SetNeedExecuteFrameFlag(false);
                            }
                        }
                    }
                }
                else
                {
                    for (InteractiveObject* object = pPlayPrevOpt; object; object = object->pPlayPrevOpt)
                    {
                        ToAvmDisplayObj(object)->SetFirstFrameCalledFlag();
                        if (object->IsSprite())
                        {
                            AvmSprite* sprite = ToAvmSprite(object->CharToSprite_Unsafe());
                            if (sprite->IsNeedExecuteFrameFlagSet())
                            {
                                sprite->QueueFrameScript(sprite->GetCurrentSprite());
                                sprite->SetNeedExecuteFrameFlag(false);
                            }
                        }
                    }
                }

                root->QueueEventChain(EventId::Event_ExitFrame);
            }
        }
    }
}
}   // namespace f4m_1420c34e0

// @f4 0x1420c3600
namespace f4m_1420c3600 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x158];
    Object2* m158; // +0x158
};

struct Object2
{
    uint8_t pad0[0x118];
    void* m118; // +0x118
};

void FUN_1420c34e0(void*);

void FUN_1420c3600(Object* apArg1)
{
    FUN_1420c34e0(apArg1->m158->m118);
}
}   // namespace f4m_1420c3600

// @f4 0x1420c3620
namespace f4m_1420c3620 {
struct Object;

struct Object
{
    uint8_t pad0[0x118];
    void* m118; // +0x118
};

void FUN_1420c34e0(void*);

void FUN_1420c3620(Object* apArg1)
{
    FUN_1420c34e0(apArg1->m118);
}
}   // namespace f4m_1420c3620

// @f4 0x1420c37b0
namespace f4m_1420c37b0 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Abc
{
// Variable-length 30-bit reader (no name in the shared symbol map).
int FUN_1421a8890(const unsigned char*& ptr);

bool Read(const unsigned char*& ptr, unsigned long& v);
}
}
}
}

// src: PC_PDB_2019 0x1420c37b0
bool Scaleform::GFx::AS3::Abc::Read(const unsigned char*& ptr, unsigned long& v)
{
    v = FUN_1421a8890(ptr);
    return true;
}
}   // namespace f4m_1420c37b0

// @f4 0x1420c37d0
namespace f4m_1420c37d0 {
int FUN_1421a8890(const unsigned char*& ptr);

bool FUN_1420c37d0(const unsigned char*& ptr, unsigned long& v)
{
    v = FUN_1421a8890(ptr);
    return true;
}
}   // namespace f4m_1420c37d0

// @f4 0x1420c37f0
namespace f4m_1420c37f0 {
// src: PC_PDB_2019 0x1420c37f0
// Scaleform::GFx::AS3::SocketBuffer::Read(File&) (Scaleform/GFx/AS3/AS3_All.cpp): reads a length-prefixed block of bytes
// from the stream into the buffer, one byte at a time, then rewinds the buffer.

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef unsigned char UByte;
    typedef unsigned int UInt32;
    typedef __int64 SInt64;

    // src: PC_PDB_2019 (AllocatorLH<T,SID>)
    template <class T, int SID>
    struct AllocatorLH
    {
    };

    // src: PC_PDB_2019 (ArrayConstPolicy<MinCapacity,Granularity,NeverShrink>)
    template <int MinCapacity, int Granularity, bool NeverShrink>
    struct ArrayConstPolicy
    {
        UPInt Capacity;
    };

    // src: PC_PDB_2019 (ArrayData)
    template <class T, class Allocator, class SizePolicy>
    struct ArrayData
    {
        void Resize(UPInt newSize);

        T*         Data;     // 00
        UPInt      Size;     // 08
        SizePolicy Policy;   // 10
    };

    // src: Scaleform (ArrayBase: the array interface over its ArrayData)
    template <class ArrayDataType>
    class ArrayBase
    {
    public:
        void Resize(UPInt newSize) { Data.Resize(newSize); }

        ArrayDataType Data;
    };

    // src: PC_PDB_2019 (ArrayLH<T,SID,SizePolicy>)
    template <class T, int SID, class SizePolicy>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
    {
    public:
        T& operator[](UPInt index) { return this->Data.Data[index]; }
    };

    // src: Scaleform (File: the abstract stream; vtable order checked against ??_7File@Scaleform@@6B@, SeekToBegin = slot 16)
    class File
    {
    public:
        virtual ~File();
        virtual const char* GetFilePath() = 0;
        virtual bool IsValid() = 0;
        virtual bool IsWritable() = 0;
        virtual int Tell() = 0;
        virtual SInt64 LTell() = 0;
        virtual int GetLength() = 0;
        virtual SInt64 LGetLength() = 0;
        virtual int GetErrorCode() = 0;
        virtual int Write(const UByte* pbufer, int numBytes) = 0;
        virtual int Read(UByte* pbufer, int numBytes) = 0;
        virtual int SkipBytes(int numBytes) = 0;
        virtual int BytesAvailable() = 0;
        virtual bool Flush() = 0;
        virtual int Seek(int offset, int origin) = 0;
        virtual SInt64 LSeek(SInt64 offset, int origin) = 0;
        virtual int SeekToBegin();

        UInt32 ReadUInt32() { UInt32 v = 0; Read((UByte*)&v, 4); return v; }
        UByte ReadUByte() { UByte v = 0; Read(&v, 1); return v; }

        volatile int RefCount;   // 08
    };

    namespace GFx { namespace AS3 {

    // src: PC_PDB_2019 (layout)
    class SocketBuffer : public File
    {
    public:
        void Read(File& str);

        ArrayLH<UByte, 327, ArrayConstPolicy<0, 4, true> > Data;   // 10
        int readPosition;                                         // 28
    };

    void SocketBuffer::Read(File& str)
    {
        UInt32 size = str.ReadUInt32();
        Data.Resize(size);
        for (UInt32 i = 0; i < size; ++i)
            Data[i] = str.ReadUByte();
        SeekToBegin();
    }

    }}
}
}   // namespace f4m_1420c37f0

// @f4 0x1420c3890
namespace f4m_1420c3890 {
int FUN_1420c3890(int64_t argument1,uint64_t argument2,int argument3)
{
  memcpy((void *)(argument2), (const void *)((int64_t)*(int *)(argument1 + 0x28) + *(int64_t *)(argument1 + 0x10)), (size_t)((int64_t)argument3));
  *(int *)(argument1 + 0x28) = *(int *)(argument1 + 0x28) + argument3;
  return argument3;
}
}   // namespace f4m_1420c3890

// @f4 0x1420c38d0
namespace f4m_1420c38d0 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef unsigned long UInt32;

    typedef __int64 SPInt;

    namespace Alg
    {
        template <class T>
        inline T Min(T a, T b) { return (a < b) ? a : b; }
    }

    class StringDataPtr
    {
    public:
        StringDataPtr(const char* pstr, UPInt sz) : pStr(pstr), Size(sz) {}

        const char* ToCStr() const { return pStr; }
        UPInt GetSize() const { return Size; }
        SPInt FindLastChar(char c, UPInt initialPos = ~UPInt(0)) const;
        StringDataPtr GetTrimLeft(UPInt size) const
        {
            const UPInt lsize = Alg::Min(Size, size);
            return StringDataPtr(pStr + lsize, Size - lsize);
        }

        const char* pStr;
        UPInt Size;
    };

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{
    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* p) : pV(p) {}
        enum AddRefType { AddRef };
        Pickable(T* p, AddRefType) : pV(p)
        {
            if (pV)
                pV->AddRef();
        }
        T* GetPtr() const { return pV; }

        T* pV;
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASConstString
        {
        public:
            ASConstString(ASStringNode* pnode) : pNode(pnode) {}

            UPInt GetSize() const { return pNode->Size; }
            bool IsEmpty() const { return GetSize() == 0; }
            const char* ToCStr() const { return pNode->pData; }
            ASStringNode* SubstringNode(int start, int end) const;

            ASStringNode* pNode;
        };

        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* pnode) : ASConstString(pnode) { pNode->AddRef(); }
            ASString(const ASString& src) : ASConstString(src.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            ASString Substring(int start, int end) const { return ASString(SubstringNode(start, end)); }
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, UInt32 stringFlags);
            ASString CreateConstString(const char* pstr, UPInt length, UInt32 stringFlags = 0) { return ASString(CreateConstStringNode(pstr, length, stringFlags)); }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }
            ASStringNode* CreateStringNode(const char* pstr, UPInt length);
            ASString CreateString(const char* pstr, UPInt length) { return ASString(CreateStringNode(pstr, length)); }
        };

        namespace AS3
        {
            // GC ref-counted base: the count shares its dword with GC flag bits
            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF,
                    Mask_Flags = 0x70400000
                };

                void AddRef()
                {
                    ++RefCount;
                    RefCount &= ~Mask_Flags;
                }
                void Release()
                {
                    if ((RefCount & Mask_RefCount) != 0)
                    {
                        --RefCount;
                        ReleaseInternal();
                    }
                }

            private:
                void ReleaseInternal() const;

            public:
                void* unk00[4];
                unsigned RefCount;
            };

            // AS3 smart pointer: a set low bit marks a pointer that holds no reference
            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}

                SPtr& operator=(const Pickable<T>& v) { return Pick(v.GetPtr()); }
                // SPtr<T>::SetPtr: the symbol map only names the identical-code-folded SPtr<GASRefCountBase> copy
                SPtr& FUN_1420d1930(T* p);
                SPtr& operator=(T* p) { return FUN_1420d1930(p); }
                SPtr& SetPtr(T* p);
                SPtr& Pick(T* p)
                {
                    if (p != pObject)
                    {
                        Release();
                        pObject = p;
                    }
                    return *this;
                }

            private:
                void Release()
                {
                    if (pObject)
                    {
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

            public:
                T* pObject;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            class NamespaceSet : public GASRefCountBase
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    class Namespace : public GASRefCountBase
                    {
                    };
                }
            }

            class Traits
            {
            public:
                // Traits flag bit 5 clear: an instance (not a class) traits
                bool IsInstanceTraits() const { return ((unsigned char)~(unsigned char)((unsigned __int64)Flags >> 5) & 1) != 0; }
                enum { Traits_QName = 12 };
                int GetTraitsType() const { return TraitsType; }

                void* unk00[14];
                __int64 Flags;
                int TraitsType;
            };

            // stand-in: only the traits pointer is reached here
            class Object
            {
            public:
                Traits& GetTraits() const { return *pTraits; }

                void* unk00[5];
                Traits* pTraits;
            };

            struct WeakProxy
            {
                int RefCount;
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kString = 10,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15
                };

                Value() : Flags(kUndefined), Bonus() {}

                static const Value& GetUndefined();

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsString() const { return GetKind() == kString; }
                // object-kind test written as a switch (compiles to add eax,-0xc)
                bool IsObjectKind() const
                {
                    switch (GetKind())
                    {
                    case kObject:
                    case kClass:
                    case kFunction:
                    case kThunkFunction:
                        return true;
                    default:
                        return false;
                    }
                }
                Object* GetObject() const { return (Object*)value.VS.p1; }
                void AssignUnsafe(const Value& other);
                // copies other without an AddRef; other is left as is
                void PickUnsafe(const Value& other)
                {
                    Flags = other.Flags;
                    Bonus = other.Bonus;
                    value = other.value;
                }
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                void Release()
                {
                    if (IsWeakRef())
                    {
                        WeakProxy* p = Bonus.pWeakProxy;
                        if (--p->RefCount == 0)
                            DAT_146577eb0->Free(p);
                        Bonus.pWeakProxy = 0;
                        value.VS.p1 = 0;
                        value.VS.p2 = 0;
                        ClearKindAndWeak(Flags);
                    }
                    else
                        ReleaseInternal();
                }
                static void ClearKindAndWeak(unsigned& flags) { flags &= ~(0x1Fu | 0x200u); }
                void ReleaseIfRefCounted()
                {
                    if (IsRefCounted())
                        Release();
                }

            private:
                void ReleaseInternal();

            public:
                const ASString& AsString() const { return reinterpret_cast<const ASString&>(value.VS.p1); }
                __declspec(noalias) void Assign(const ASString& v);
                Value& operator=(const ASString& v)
                {
                    Assign(v);
                    return *this;
                }

                unsigned Flags;
                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                    void* pPtr;
                } Bonus;
                union
                {
                    struct
                    {
                        void* p1;
                        void* p2;
                    } VS;
                } value;
            };
        }
    }
}

// Value::GetUndefined()::v, its init guard and its atexit destructor thunk (unnamed in the symbol map)
extern Scaleform::GFx::AS3::Value DAT_146577d08;
extern unsigned int DAT_146577d28;
void __cdecl FUN_142c01110();

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            inline const Value& Value::GetUndefined()
            {
                if (!(DAT_146577d28 & 1))
                {
                    DAT_146577d28 |= 1;
                    ::new (&DAT_146577d08) Value();
                    atexit(FUN_142c01110);
                }
                return DAT_146577d08;
            }

            namespace Abc
            {
                enum NamespaceKind
                {
                    NS_Public = 0
                };

                enum MultinameKind
                {
                    MN_QName = 0,
                    MN_RTQName = 1,
                    MN_RTQNameA = 9,
                    MN_RTQNameL = 5,
                    MN_RTQNameLA = 13,
                    MN_MultinameL = 6,
                    MN_MultinameLA = 14,
                    MN_Typename = 16,
                    MN_RTNS = 2,
                    MN_RTName = 4,
                    // set when the name was written with a leading '@'
                    MN_Attr = 8
                };
            }

            namespace InstanceTraits
            {
                namespace fl
                {
                    class Namespace
                    {
                    public:
                        Pickable<Instances::fl::Namespace> MakeInternedInstance(Abc::NamespaceKind kind, const ASString& uri, const Value& prefix);
                    };
                }
            }

            namespace ClassTraits
            {
                namespace fl
                {
                    // stand-in: only the instance traits pointer is reached here
                    class Namespace
                    {
                    public:
                        InstanceTraits::fl::Namespace& GetInstanceTraits() const { return *ITraits; }

                        void* unk00[25];
                        InstanceTraits::fl::Namespace* ITraits;
                    };
                }
            }

            class StringManager
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
                ASString CreateString(const char* pstr, UPInt length) { return pStringManager->CreateString(pstr, length); }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            struct TypeInfo
            {
                void* unk00[2];
                const char* Name;
                const char* PkgName;
            };

            // stand-in: only the fields reached here
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace.pObject; }
                ClassTraits::fl::Namespace& GetClassTraitsNamespace() const { return *TraitsNamespace.pObject; }
                Pickable<Instances::fl::Namespace> MakeInternedNamespace(Abc::NamespaceKind kind, const ASString& uri) const;

                void* unk00[2];
                StringManager& StringManagerRef;
                void* unk18[50];
                SPtr<Instances::fl::Namespace> PublicNamespace;
                void* unk1b0[6];
                SPtr<ClassTraits::fl::Namespace> TraitsNamespace;
            };

            inline Pickable<Instances::fl::Namespace> MakePickable(Instances::fl::Namespace* p)
            {
                if (p)
                    p->AddRef();
                return Pickable<Instances::fl::Namespace>(p);
            }

            inline Pickable<Instances::fl::Namespace> VM::MakeInternedNamespace(Abc::NamespaceKind kind, const ASString& uri) const
            {
                if (uri.IsEmpty())
                    return Pickable<Instances::fl::Namespace>(&GetPublicNamespace(), Pickable<Instances::fl::Namespace>::AddRef);
                InstanceTraits::fl::Namespace& itr = GetClassTraitsNamespace().GetInstanceTraits();
                return itr.MakeInternedInstance(kind, uri, Value::GetUndefined());
            }

            namespace Abc
            {
                class Multiname
                {
                public:
                    int GetKind() const { return Kind; }
                    int GetNameInd() const { return NameIndex; }
                    int GetNamespaceInd() const { return NamespaceIndex; }
                    bool IsAnyType() const { return Kind == MN_QName && NameIndex == 0 && NamespaceIndex == 0; }

                    int NamespaceIndex;
                    int NamespaceSetIndex;
                    int NameIndex;
                    int Kind;
                };
            }

            // stand-in: the value stack keeps a pointer to its top value
            class VSBase
            {
            public:
                Value& Top() const { return *pCurrent; }
                __forceinline void PopBack()
                {
                    Top().ReleaseIfRefCounted();
                    --pCurrent;
                }
                // drops the top without releasing it (its reference was picked)
                __forceinline void Drop() { --pCurrent; }

                Value* pCurrent;
            };

            namespace Instances
            {
                namespace fl
                {
                    // stand-in: only the local name and the namespace are reached here
                    class QName : public AS3::Object
                    {
                    public:
                        const ASString& GetLocalName() const { return LocalName; }
                        Namespace* GetNamespace() const { return pNamespace; }

                        void* unk30[2];
                        ASString LocalName;
                        Namespace* pNamespace;
                    };
                }
            }

            class VMFile
            {
            public:
                ASString GetInternedString(UPInt ind);
                Instances::fl::Namespace& GetInternedNamespace(UPInt ind);
                NamespaceSet& GetInternedNamespaceSet(UPInt ind);
            };

            struct StackReader;

            class Multiname
            {
            public:
                friend struct StackReader;

            protected:
                void PickRTNameUnsafe(VSBase& vs);

            public:

                __forceinline void PostProcessName()
                {
                    if (Name.IsString())
                    {
                        const ASString str = Name.AsString();
                        if (!str.IsEmpty() && str.ToCStr()[0] == '@')
                        {
                            Kind |= Abc::MN_Attr;
                            ASStringNode* node = str.SubstringNode(1, (int)str.GetSize());
                            node->AddRef();
                            {
                                ASStringNode* view = node;
                                Name.Assign(reinterpret_cast<const ASString&>(view));
                            }
                            node->Release();
                        }
                    }
                }

                int Kind;
                SPtr<GASRefCountBase> Obj;
                Value Name;
            };

            inline bool IsQNameObject(const Value& v)
            {
                return v.IsObjectKind() && v.GetObject() && v.GetObject()->GetTraits().GetTraitsType() == Traits::Traits_QName &&
                       v.GetObject()->GetTraits().IsInstanceTraits();
            }

            class FlashUI
            {
            public:
                enum OutputMessageType
                {
                    Output_Message,
                    Output_Warning,
                    Output_Error
                };

                virtual ~FlashUI();
                virtual void Output(OutputMessageType type, const char* msg);
            };

            // stand-in: only the fields reached here
            class VMState
            {
            public:
                FlashUI& GetUI() const { return UI; }
                bool IsException() const { return HandleException; }

                void* unk00[4];
                FlashUI& UI;
                void* unk28[16];
                bool HandleException;
            };

            class ValueStack : public VSBase
            {
            };

            struct StackReader
            {
                VMState& GetVM() const { return VMRef; }
                void CheckObject(const Value& v) const;

            protected:
                void Read(Multiname& obj);

            public:
                VMState& VMRef;
                ValueStack& OpStack;
            };

            // src: PC_PDB_2019 0x1420c38d0
            void StackReader::Read(Multiname& obj)
            {
                switch (obj.Kind)
                {
                case Abc::MN_Typename:
                    GetVM().GetUI().Output(FlashUI::Output_Error, "Reading chained multiname in itself.");
                    Read(obj);
                    break;
                case Abc::MN_RTQNameL:
                case Abc::MN_RTQNameLA:
                    obj.PickRTNameUnsafe(OpStack);
                    // fall through: the namespace is below the name
                case Abc::MN_RTQName:
                case Abc::MN_RTQNameA:
                    CheckObject(OpStack.Top());
                    if (GetVM().IsException())
                        return;
                    obj.Obj.SetPtr(static_cast<Instances::fl::Namespace*>(OpStack.Top().value.VS.p1));
                    obj.Kind &= ~(Abc::MN_RTQName | 2);
                    OpStack.PopBack();
                    break;
                case Abc::MN_MultinameL:
                case Abc::MN_MultinameLA:
                    obj.PickRTNameUnsafe(OpStack);
                    break;
                default:
                    break;
                }
            }
        }
    }
}
}   // namespace f4m_1420c38d0

// @f4 0x1420c3c80
namespace f4m_1420c3c80 {
// src: PC_PDB_2019 0x1420c3c80
// Scaleform::Render::ShapeDataFloatTempl<Scaleform::Array<unsigned char, 2,
// Scaleform::ArrayDefaultPolicy> >::ReadEdge(ShapePosInfo*, float*) const,
// from Scaleform/GFx/AS3/AS3_All.cpp.

namespace Scaleform {

typedef size_t        UPInt;
typedef unsigned char UByte;
typedef unsigned char UInt8;
typedef unsigned      UInt32;

// Resize policy of the light-heap arrays. Only the capacity field is stored.
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    bool  NeverShrinking() const { return false; }
    UPInt GetCapacity() const { return Capacity; }
    void  SetCapacity(UPInt capacity) { Capacity = capacity; }
private:
    UPInt Capacity;
};

// General purpose array of plain data: pointer, size, capacity policy.
template<class T, int SID = 0, class SizePolicy = ArrayDefaultPolicy>
class Array
{
public:
    typedef T ValueType;

    UPInt GetSize() const { return Size; }
    T     ValueAt(UPInt index) const { return pData[index]; }

    T*         pData;
    UPInt      Size;
    SizePolicy Policy;
};

// Light-heap array used for the style tables; only its size matters here.
template<class T>
class ArrayLH
{
public:
    T*    pData;
    UPInt Size;
    ArrayDefaultPolicy Policy;
};

namespace Render {

enum ShapePathType
{
    Shape_NewPath  = 1,
    Shape_NewLayer = 2,
    Shape_EndShape = 0
};

enum PathEdgeType
{
    Edge_LineTo  = 1,
    Edge_QuadTo  = 2,
    Edge_CubicTo = 3,
    Edge_EndPath = 0
};

struct ShapePosInfo
{
    unsigned Pos;
    int StartX, StartY;
    int LastX, LastY;
    unsigned FillBase, StrokeBase;
    unsigned NumFillBits, NumStrokeBits;
    unsigned Fill0, Fill1, Stroke;
    float Sfactor;
    bool Initialized;
};

struct FillStyleType;
struct StrokeStyleType;

struct PathDataPackerTypes
{
};

// Reads the packed path records out of the shape byte container.
template<class ContainerType>
class PathDataDecoder : public PathDataPackerTypes
{
public:
    PathDataDecoder(const ContainerType& data) : pData(&data) {}

    char ReadChar(unsigned pos) const
    {
        return (char)pData->ValueAt(pos);
    }

    float ReadFloat(unsigned pos) const
    {
        float v = 0;
        UInt8* p = (UInt8*)&v;
        p[0] = pData->ValueAt(pos+0);
        p[1] = pData->ValueAt(pos+1);
        p[2] = pData->ValueAt(pos+2);
        p[3] = pData->ValueAt(pos+3);
        return v;
    }

private:
    const ContainerType* pData;
};

// Float-backed shape data. The byte container is owned by the caller and
// referenced through Data; the style tables follow the interface subobject.
template<class ContainerType>
class ShapeDataFloatTempl
{
    enum DataTags
    {
        Tag_NewLayer = 0,
        Tag_NewPath  = 1,
        Tag_MoveTo   = 2,
        Tag_LineTo   = 3,
        Tag_QuadTo   = 4,
        Tag_CubicTo  = 5,
        Tag_EndPath  = 6,
        Tag_EndShape = 7
    };

public:
    virtual PathEdgeType ReadEdge(ShapePosInfo* pos, float* coord) const;

private:
    UPInt      RefCount;
    int        Status;
    int        Unused14;
    ArrayLH<FillStyleType>   Fills;
    ArrayLH<StrokeStyleType> Strokes;
    ContainerType*           Data;
    unsigned   StartingPos;
    float      StartX, StartY;
    float      LastX, LastY;
};

//------------------------------------------------------------------------
template<class ContainerType>
PathEdgeType ShapeDataFloatTempl<ContainerType>::ReadEdge(
    ShapePosInfo* pos, float* coord) const
{
    PathEdgeType ret = Edge_EndPath;
    PathDataDecoder<ContainerType> decoder(*Data);
    char tag = decoder.ReadChar(pos->Pos); ++pos->Pos;
    if (tag != Tag_EndPath)
    {
        ret = Edge_LineTo;
        coord[0] = decoder.ReadFloat(pos->Pos); pos->Pos += 4;
        coord[1] = decoder.ReadFloat(pos->Pos); pos->Pos += 4;
        if (tag == Tag_QuadTo || tag == Tag_CubicTo)
        {
            ret = Edge_QuadTo;
            coord[2] = decoder.ReadFloat(pos->Pos); pos->Pos += 4;
            coord[3] = decoder.ReadFloat(pos->Pos); pos->Pos += 4;
        }
        if (tag == Tag_CubicTo)
        {
            ret = Edge_CubicTo;
            coord[4] = decoder.ReadFloat(pos->Pos); pos->Pos += 4;
            coord[5] = decoder.ReadFloat(pos->Pos); pos->Pos += 4;
        }
    }
    return ret;
}

template class ShapeDataFloatTempl<
    Array<unsigned char, 2, ArrayDefaultPolicy> >;

}} // Scaleform::Render
}   // namespace f4m_1420c3c80

// @f4 0x1420c3f00
namespace f4m_1420c3f00 {
// src: reasoned names for the byte-array lookup, runtime objects, and value ownership.
struct ByteArrayClass;
struct ApplicationDomain;

struct ScriptVM
{
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64;
    ApplicationDomain* currentDomain;
};

struct MovieRuntime
{
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    ScriptVM* vm;
};

struct MovieContext
{
    uint64_t : 64, : 64, : 64;
    MovieRuntime* runtime;
};

namespace Scaleform { namespace GFx {
class Value { public: class ObjectInterface; };
class Value::ObjectInterface
{
public:
    uint64_t : 64;
    MovieContext* movie;
    bool ReadFromByteArray(void* aBuffer, unsigned char* aBytes, size_t aLength) const;
};
} }

struct StringView
{
    const char* data;
    size_t length;
};

struct Namespace
{
    uint64_t : 64, : 64, : 64, : 64;
    uint32_t refCount;
};

struct ValueFlags
{
    enum
    {
        LastPlainKind = 9
    };

    uint32_t kind : 5;
    uint32_t : 4;
    uint32_t ownsStorage : 1;
    uint32_t : 22;
};

struct BoxedValue
{
    ValueFlags flags;
    uint32_t : 32;
    uint32_t* storageRefCount;
    void* data;
    void* auxiliary;
};

struct Multiname
{
    uint32_t kind;
    Namespace* nameSpace;
    BoxedValue name;
};

struct ObjectTraits
{
    uint64_t : 64, : 64, : 64, : 64, : 64;
    ByteArrayClass* objectClass;
};

struct ScriptObject
{
    struct Operations
    {
        uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
        void (*initializeTraits)(ScriptObject*);
    };

    Operations* operations;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    ObjectTraits* traits;
};

struct ByteArrayValue
{
    uint64_t : 64, : 64, : 64, : 64, : 64;
    ScriptObject* object;
};

struct ValueHeap
{
    struct Operations
    {
        uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
        uint64_t : 64, : 64, : 64, : 64;
        void (*free)(ValueHeap*, void*);
    };

    Operations* operations;
};

extern ValueHeap* DAT_146577eb0;
extern const char DAT_142eb3898[]; // src: STRING "flash.utils.ByteArray"
void FUN_1420618a0(Multiname* name, ScriptVM* vm, const StringView* text);
ByteArrayClass* FUN_1420cc820(ScriptVM* vm, const Multiname* name, ApplicationDomain* domain);
bool FUN_1420b48d0(ByteArrayClass* actual, ByteArrayClass* expected);
void FUN_1422a2820(ByteArrayValue* value, void* buffer, size_t length);
void FUN_1420c6890(BoxedValue* value);
void FUN_1420c6790(Namespace* nameSpace, uint32_t refCount);

bool Scaleform::GFx::Value::ObjectInterface::ReadFromByteArray(void* aBuffer, unsigned char* aBytes, size_t aLength) const
{
    ByteArrayValue* value = reinterpret_cast<ByteArrayValue*>(aBuffer);
    void* buffer = aBytes;
    size_t length = aLength;
    ScriptVM* vm = movie->runtime->vm;
    StringView className = {DAT_142eb3898, sizeof("flash.utils.ByteArray") - 1};
    Multiname name;
    FUN_1420618a0(&name, vm, &className);

    ByteArrayClass* byteArrayClass = FUN_1420cc820(vm, &name, vm->currentDomain);
    bool transferred;
    if (byteArrayClass)
    {
        ScriptObject* object = value->object;
        if (!object->traits)
            object->operations->initializeTraits(object);
        if (FUN_1420b48d0(object->traits->objectClass, byteArrayClass))
        {
            FUN_1422a2820(value, buffer, length);
            transferred = true;
        }
        else
        {
            transferred = false;
        }
    }
    else
    {
        transferred = false;
    }

    BoxedValue& boxedName = name.name;
    ValueFlags flags = boxedName.flags;
    if (static_cast<int>(flags.kind) > ValueFlags::LastPlainKind)
    {
        if (static_cast<unsigned char>(flags.ownsStorage) != 0)
        {
            uint32_t* refCount = boxedName.storageRefCount;
            uint32_t remaining = *refCount - 1;
            *refCount = remaining;
            if (remaining == 0)
                DAT_146577eb0->operations->free(DAT_146577eb0, refCount);
            boxedName.storageRefCount = 0;
            boxedName.data = 0;
            boxedName.auxiliary = 0;
            boxedName.flags.kind = 0;
            boxedName.flags.ownsStorage = 0;
        }
        else
        {
            FUN_1420c6890(&boxedName);
        }
    }

    Namespace* nameSpace = name.nameSpace;
    if (nameSpace && !(reinterpret_cast<uintptr_t>(nameSpace) & 1))
    {
        if (nameSpace->refCount & 0x3fffff)
        {
            uint32_t refCount = --nameSpace->refCount;
            FUN_1420c6790(nameSpace, refCount);
        }
    }
    return transferred;
}
}   // namespace f4m_1420c3f00
