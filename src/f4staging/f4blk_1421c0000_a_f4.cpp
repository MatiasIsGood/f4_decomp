// src/f4staging/f4blk_1421c0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <new>
#include <cstring>

// @f4 0x1421ca0b0
namespace f4m_1421ca0b0 {
// src: PC_PDB_2019 0x1421ca0b0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class, member RefCount after the virtual table, Release)
    class RefCountImpl
    {
    public:
        virtual ~RefCountImpl();
        void Release();

    protected:
        mutable int RefCount;
    };

    // src: PDB 1.10.155 (class, member RefCount after the virtual table, Release)
    class RefCountNTSImpl
    {
    public:
        virtual ~RefCountNTSImpl();
        void Release() const;

    protected:
        mutable int RefCount;
    };

    // src: PDB 1.10.155 (class template, member pObject, the constructor from a reference and from a pointer, the destructor)
    template <class T>
    class Ptr
    {
    public:
        Ptr(const T& src) : pObject(const_cast<T*>(&src)) {}
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        operator bool() const { return pObject != 0; }
        T* operator->() const { return pObject; }
        operator T*() const { return pObject; }

        T* pObject;
    };

    // src: PDB 1.10.155 (class, member HeapTypeBits)
    class String
    {
    public:
        unsigned __int64 HeapTypeBits;
    };

    namespace GFx
    {
        class ASStringManager;

        // src: PDB 1.10.155 (struct, members, AddRef, Release, ReleaseNode)
        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pLower;
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        // src: PDB 1.10.155 (struct, member pNode)
        struct ASStringNodeHolder
        {
            ASStringNodeHolder(ASStringNode* node = 0) : pNode(node) {}

            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (class, base)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}
        };

        // src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor, operator=)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            void operator=(const ASString& src) { AssignNode(src.pNode); }

        private:
            void AssignNode(ASStringNode* node)
            {
                node->AddRef();
                pNode->Release();
                pNode = node;
            }
        };

        // src: PDB 1.10.155 (class, CreateConstStringNode, CreateConstString)
        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long stringFlags);

            ASString CreateConstString(const char* pstr)
            {
                return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
            }
        };

        // src: PDB 1.10.155 (class template, members Builtins and pStringManager, CreateConstString)
        template <class Builtin, unsigned int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASString CreateConstString(const char* pstr) const { return pStringManager->CreateConstString(pstr); }

            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
        };

        class FileOpenerBase;
        class SharedObjectManagerBase;

        // src: PDB 1.10.155 (class, base, member SType, the state types)
        class State : public RefCountImpl
        {
        public:
            enum StateType
            {
                State_FileOpener = 12,
                State_SharedObject = 0x23
            };

            StateType SType;
        };

        // src: PDB 1.10.155 (classes, base)
        class FileOpenerBase : public State
        {
        };

        // src: PDB 1.10.155 (class, base, the virtual slots up to CreateWriter)
        class SharedObjectVisitor : public RefCountNTSImpl
        {
        };

        class SharedObjectManagerBase : public State
        {
        public:
            virtual bool LoadSharedObject(const String& name, const String& localPath, SharedObjectVisitor* psobj, FileOpenerBase* pfo) = 0;
            virtual SharedObjectVisitor* CreateWriter(const String& name, const String& localPath, FileOpenerBase* pfileOpener) = 0;
        };

        // src: PDB 1.10.155 (class, the state access methods, GetFileOpener, GetSharedObjectManager)
        class StateBag
        {
        public:
            virtual StateBag* GetStateBagImpl() const;
            virtual ~StateBag();
            virtual void SetState(State::StateType state, State* pstate);
            virtual State* GetStateAddRef(State::StateType state) const;

            Ptr<FileOpenerBase> GetFileOpener() const { return *(FileOpenerBase*)GetStateAddRef(State::State_FileOpener); }
            Ptr<SharedObjectManagerBase> GetSharedObjectManager() const;
        };

        // src: PC_PDB_2019 0x1421c75b0 (function name; kept copy)
        // the library defines it after the class
        inline Ptr<SharedObjectManagerBase> StateBag::GetSharedObjectManager() const
        {
            return *(SharedObjectManagerBase*)GetStateAddRef(State::State_SharedObject);
        }

        // src: PDB 1.10.155 (class template, member RefCount after the virtual table)
        template <class T, int Id>
        class RefCountBase
        {
        public:
            virtual ~RefCountBase();

        protected:
            mutable int RefCount;
        };

        // src: PDB 1.10.155 (class, bases StateBag after the reference count, the root pointer)
        class Movie : public RefCountBase<Movie, 327>, public StateBag
        {
        public:
            void* pASMovieRoot;
        };

        // src: PDB 1.10.155 (class, base)
        class MovieImpl : public Movie
        {
        };

        // src: PDB 1.10.155 (class, member pMovieImpl after the reference-counting head, GetMovieImpl)
        class ASMovieRootBase
        {
        public:
            MovieImpl* GetMovieImpl() const { return pMovieImpl; }

        private:
            unsigned char unknown000[0x10];
            MovieImpl* pMovieImpl;
        };

        namespace AS3
        {
            class Object;
            class Class;

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class, base)
            class MovieRoot : public ASMovieRootBase
            {
            };

            // src: PDB 1.10.155 (enumeration, the first and the last built-in string: the count only)
            enum BuiltinType
            {
                AS3Builtin_Count = 65
            };

            // src: PDB 1.10.155 (class, base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            // src: PDB 1.10.155 (class template, base, the first three virtual slots, the reference count word)
            template <int Id>
            class RefCountBaseGC
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

            private:
                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (class template, member pObject, GetPtr)
            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (class, the error record, the error identifier, ThrowError (called as FUN_1420d83f0, the map has no
            // name for it), the string manager reference); the members are gaps
            class VM
            {
            public:
                // src: PDB 1.10.155 (enumeration, the file write error)
                enum ErrorID
                {
                    eFileWriteError = 0x5dd
                };

                // src: PDB 1.10.155 (class, members ID and Message, the constructor)
                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    ErrorID ID;
                    ASString Message;
                };

                void FUN_1420d83f0(const Error& e);

                StringManager& GetStringManager() const { return StringManagerRef; }

            private:
                unsigned char unknown000[0x10];
                StringManager& StringManagerRef;
                unsigned char unknown018[0x2b8];
            };

            // src: PDB 1.10.155 (class, base, members pMovieRoot, GetMovieImpl)
            class ASVM : public VM
            {
            public:
                MovieRoot* pMovieRoot;

                MovieRoot* GetMovieRoot() const { return pMovieRoot; }
            };

            // src: PDB 1.10.155 (class, base, member pVM, GetVM); the members before it are one gap
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

            private:
                unsigned char unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (class, base, member pTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return pTraits.GetPtr()->GetVM(); }

                SPtr<Traits> pTraits;
                unsigned char unknown030[0x10];
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_events
                {
                    // src: PDB 1.10.155 (class, base, members VMRef and pImpl); the members are gaps
                    class EventDispatcher : public fl::Object
                    {
                    public:
                        unsigned char unknown040[0x18];
                    };
                }

                namespace fl_net
                {
                    // src: PDB 1.10.155 (class, base, members DataObj, Name and LocalPath, FlushImpl, flush)
                    class SharedObject : public fl_events::EventDispatcher
                    {
                    public:
                        void flush(ASString& result, long minDiskSpace);

                    protected:
                        bool FlushImpl(SharedObjectVisitor* writer);

                    private:
                        void* DataObj;
                        String Name;
                        String LocalPath;
                    };

                    // written after the Scaleform GFx 4.3 source's structure: the shared object's data is written out through the
                    // movie's shared object manager; the result is the text "flushed", or a file write error is raised
                    void SharedObject::flush(ASString& result, long minDiskSpace)
                    {
                        ASVM& machine = static_cast<ASVM&>(GetVM());
                        MovieRoot* movieRoot = machine.GetMovieRoot();
                        MovieImpl* movie = movieRoot->GetMovieImpl();

                        bool written = false;
                        Ptr<SharedObjectManagerBase> manager = movie->GetSharedObjectManager();
                        if (manager)
                        {
                            Ptr<SharedObjectVisitor> writer = *manager->CreateWriter(Name, LocalPath, movie->GetFileOpener());
                            written = FlushImpl(writer);
                            if (!written)
                                machine.FUN_1420d83f0(VM::Error(VM::eFileWriteError, machine));
                            else
                            {
                                result = machine.GetStringManager().CreateConstString("flushed");
                            }
                        }
                        else
                        {
                            machine.FUN_1420d83f0(VM::Error(VM::eFileWriteError, machine));
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1421ca0b0

// @f4 0x1421ca2b0
namespace f4m_1421ca2b0 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/Net/AS3_Obj_Net_SharedObject.cpp:737 (Classes::fl_net::SharedObject::getLocal),
//      :43 (ASSharedObjectLoader), :321 (Instances::fl_net::SharedObject ctor); AS3_Obj_Net_SharedObject.h;
//      Src/Kernel/SF_Hash.h, SF_Array.h, SF_String.h, SF_RefCount.h; Src/GFx/GFx_ASString.h, GFx_SharedObject.h,
//      GFx_Loader.h (StateBag); Src/GFx/AS3/Abc/AS3_Abc_Type.h (SPtr); Src/GFx/AS3/AS3_GC.h (RefCountBaseGC)
// src: PC_PDB_2019 0x1421ca2b0

namespace Scaleform {
typedef unsigned int     UInt32;
typedef int              SInt32;
typedef __int64          SPInt;
typedef unsigned __int64 UPInt;

class SysAllocPaged;
struct AllocInfo;
class MemoryHeap
{
public:
    struct HeapDesc;
    class LimitHandler;
    virtual ~MemoryHeap() {}
    virtual void        CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void        DestroyArena(UPInt arena) = 0;
    virtual bool        ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void        SetLimitHandler(LimitHandler* handler) = 0;
    virtual void        SetLimit(UPInt newLimit) = 0;
    virtual void        AddRef() = 0;
    virtual void        Release() = 0;
    virtual void*       Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*       Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*       Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void        Free(void* ptr) = 0;
};
extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

// src: Scaleform GFx 4.3.28 Src/Kernel/SF_Atomic.h:147 (AtomicOpsRaw_4ByteImpl, MSVC branch), :621 (AtomicOpsRaw_DefImpl),
//      :674 (AtomicOpsRaw<4>), :695 (AtomicOps)
struct AtomicOpsRaw_4ByteImpl
{
    typedef long T;
    typedef volatile T* InterlockTPtr;
    inline static T     ExchangeAdd_NoSync(volatile T* p, T val)         { return _InterlockedExchangeAdd((InterlockTPtr)p, val); }
};

template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
    typedef typename O::T O_T;
};

template<int size>
struct AtomicOpsRaw;

template<>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
{
};

template<class C>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)>       Ops;
    typedef typename Ops::T               T;
    typedef volatile typename Ops::T*     PT;
    union C2T_union { C c; T t; };

public:
    inline static C     ExchangeAdd_NoSync(volatile C* p, C val)        { C2T_union u; u.c = val; u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t); return u.c; }
};

// src: Scaleform GFx 4.3.28 Src/Kernel/SF_String.h (String, DataDesc)
class String
{
public:
    struct DataDesc
    {
        UPInt   Size;
        volatile SInt32 RefCount;
        char    Data[1];
        void Release()
        {
            if ((AtomicOps<SInt32>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                DAT_146577eb0->Free(this);
        }
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;
    inline DataDesc* GetData() const
    {
        DataDescUnion u;
        u.pData = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)3);
        return u.pData;
    }
    String();
    String(const char* data);
    ~String() { GetData()->Release(); }
};

// src: Scaleform GFx 4.3.28 Src/Kernel/SF_RefCount.h (Pickable)
template <typename T>
class Pickable
{
public:
    Pickable() : pV(NULL) {}
    explicit Pickable(T* p) : pV(p) {}
    template <typename OT>
    Pickable(const Pickable<OT>& other) : pV(other.GetPtr()) {}

public:
    Pickable& operator =(const Pickable& other)
    {
        pV = other.pV;
        return *this;
    }

public:
    T* GetPtr() const { return pV; }

private:
    T* pV;
};

// src: Scaleform GFx 4.3.28 Src/Kernel/SF_RefCount.h
class RefCountImplCore
{
protected:
    int RefCount;
public:
    RefCountImplCore() : RefCount(1) { }
    RefCountImplCore(const RefCountImplCore&) : RefCount(1) { }
    void operator=(const RefCountImplCore&) { }
    //x() : RefCount(1) { }
    virtual ~RefCountImplCore();
};
class RefCountImpl : public RefCountImplCore
{
public:
    void AddRef();
    void Release();
};

class RefCountNTSImplCore
{
protected:
    mutable int RefCount;
public:
    RefCountNTSImplCore() : RefCount(1) { }
    virtual ~RefCountNTSImplCore();
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};

template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
public:
    RefCountBaseStatImpl() { }
};

template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
public:
    RefCountBase() : RefCountBaseStatImpl<RefCountImpl, Stat>() { }
};

template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
public:
    RefCountBaseNTS() : RefCountBaseStatImpl<RefCountNTSImpl, Stat>() { }
};

// src: Scaleform GFx 4.3.28 Src/Kernel/SF_RefCount.h:364
template<class C>
class Ptr
{
protected:
    C   *pObject;

public:
    Ptr() : pObject(0)
    { }
    Ptr(C &robj) : pObject(&robj)
    { }
    Ptr(const Ptr<C> &src)
    {
        if (src.pObject) src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr()
    {
        if (pObject) pObject->Release();
    }

    C* GetPtr() const        { return pObject; }
    C* operator -> () const { return pObject; }
    operator C* () const    { return pObject; }
};

// src: Scaleform GFx 4.3.28 Src/Kernel/SF_Allocator.h
template<int SID = 2>
class AllocatorBaseGH
{
public:
    static void Free(void* p)
    {
        if (p)
            DAT_146577eb0->Free(p);
    }
};
template<class T>
class ConstructorMov
{
public:
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i=0; i<count; ++i, --p)
            p->~T();
    }
};
template<class T, int SID = 2>
struct AllocatorGH : AllocatorBaseGH<SID>, ConstructorMov<T>
{
};
template<class T, int SID>
struct AllocatorLH
{
};

// src: Scaleform GFx 4.3.28 Src/Kernel/SF_Array.h
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
private:
    UPInt Capacity;
};

template<class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    ArrayDataBase()
        : Data(0), Size(0), Policy() {}

    ~ArrayDataBase()
    {
        Allocator::DestructArray(Data, Size);
        Allocator::Free(Data);
    }

    T*          Data;
    UPInt       Size;
    SizePolicy  Policy;
};

template<class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    ArrayData()
        : BaseType() { }
};

template<class ArrayData>
class ArrayBase
{
public:
    ArrayBase()
        : Data() {}

    ArrayData Data;
};

template<class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
{
public:
    typedef ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> > BaseType;

    Array() : BaseType() {}
};

// src: Scaleform GFx 4.3.28 Src/Kernel/SF_Hash.h
template<class C, class U, class HashF>
struct HashNode
{
    C   First;
    U   Second;

    struct NodeRef
    {
        const C*   pFirst;
        const U*   pSecond;

        NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) { }

        inline UPInt GetHash() const { return HashF()(*pFirst); }
    };

    template<class K>
    bool operator == (const K& src) const   { return (First == src); }

    template<class K>
    static UPInt CalcHash(const K& data)   { return HashF()(data); }
    inline UPInt GetHash() const           { return HashF()(First); }

    struct NodeHashF
    {
        template<class K>
        UPInt operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF
    {
        template<class K>
        UPInt operator()(const K& data) const { return HashNode<C,U,HashF>::CalcHash(data); }
    };
};

template<class C, class HashF>
class HashsetNodeEntry
{
public:
    SPInt NextInChain;
    C     Value;

    bool    IsEmpty() const                      { return NextInChain == -2; }
    UPInt   GetCachedHash(UPInt maskValue) const { return HashF()(Value) & maskValue; }
};

template<class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    template<class CRef>
    inline void Add(void* pmemAddr, const CRef& key)
    {
        UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

    template<class K>
    C* GetAlt(const K& key)
    {
        SPInt   index = findIndexAlt(key);
        if (index >= 0)
            return &E(index).Value;
        return 0;
    }

private:
    template<class K>
    SPInt findIndexAlt(const K& key) const
    {
        if (pTable == NULL)
            return -1;
        UPInt hashValue = AltHashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }

    template<class K>
    SPInt findIndexCore(const K& key, UPInt hashValue) const
    {
        UPInt           index = hashValue;
        const Entry*    e     = &E(index);

        if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
            return -1;

        while(1)
        {
            if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
            {
                return index;
            }

            index = e->NextInChain;
            if (index == (UPInt)-1)
                break;

            e = &E(index);
        }
        return -1;
    }

    template<class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue);

    Entry& E(UPInt index)
    {
        return *(((Entry*) (pTable + 1)) + index);
    }
    const Entry& E(UPInt index) const
    {
        return *(((Entry*) (pTable + 1)) + index);
    }

    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };
    TableType*  pTable;
};

template<class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> BaseType;

    template<class CRef>
    inline void Add(const CRef& key)
    {
        BaseType::Add(this, key);
    }
};

template<class C, class U, class HashF, int SID>
class HashUncachedLH
{
public:
    typedef Scaleform::HashNode<C, U, HashF>                             NodeType;
    typedef HashsetNodeEntry<NodeType, typename NodeType::NodeHashF>    Entry;
    typedef HashSet<NodeType, typename NodeType::NodeHashF,
                    typename NodeType::NodeAltHashF, AllocatorLH<C, SID>, Entry> Container;

    Container   mHash;

    inline void    Add(const C& key, const U& value)
    {
        typename NodeType::NodeRef e(key, value);
        mHash.Add(e);
    }

    inline U*  Get(const C& key)
    {
        NodeType* p = mHash.GetAlt(key);
        return p ? &p->Second : 0;
    }
};

namespace GFx {

class ASStringManager;
struct ASStringNode
{
    const char*      pData;
    ASStringManager* pManager;
    ASStringNode*    pNextAlloc;
    int              RefCount;
    UInt32           HashFlags;
    UInt32           Size;
    void ReleaseNode();
    void AddRef()  { RefCount++; }
    void Release() { if (--RefCount == 0) ReleaseNode(); }
};
class ASString;
class ASStringManager
{
public:
    ASStringNode* CreateStringNode(const char* pstr);
    inline ASString CreateString(const char* pstr);
};

// src: Scaleform GFx 4.3.28 Src/GFx/GFx_ASString.h
class ASString
{
public:
    explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
    ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    const char* ToCStr() const      { return pNode->pData; }
    UInt32      GetHashFlags() const { return pNode->HashFlags; }

    void Append(const char* str, UPInt len);
    void Append(const ASString& str);

    void operator += (const char* str)      { Append(str, strlen(str)); }
    void operator += (const ASString& str)  { Append(str); }

    bool operator == (const ASString& str) const { return pNode == str.pNode; }

    ASStringNode* pNode;
};

inline ASString ASStringManager::CreateString(const char* pstr)
{
    return ASString(CreateStringNode(pstr));
}

struct ASStringHashFunctor
{
    inline UPInt  operator() (const ASString& str) const
    {
        return str.GetHashFlags();
    }
};

template<class U>
class ASStringHash : public HashUncachedLH<ASString, U, ASStringHashFunctor, 324>
{
};

// src: Scaleform GFx 4.3.28 Src/GFx/GFx_Loader.h (State, StateBag)
class State : public RefCountBase<State, 2>
{
public:
    enum StateType
    {
        State_None         = 0,
        State_FileOpener   = 12,
        State_SharedObject = 35
    };
protected:
    StateType SType;
public:
    State(StateType st = State_None) : SType(st) { }
    virtual ~State() { }
    inline StateType GetStateType() const { return SType; }
};

class File;
class Log;
class FileOpenerBase : public State
{
public:
    FileOpenerBase() : State(State_FileOpener) { }
    virtual File* OpenFile(const char* purl, int flags = 0, int mode = 0) = 0;
    virtual __int64 GetFileModifyTime(const char* purl) = 0;
    virtual File* OpenFileEx(const char* purl, Log* plog, int flags = 0, int mode = 0) = 0;
};

class SharedObjectVisitor : public RefCountBaseNTS<SharedObjectVisitor, 2>
{
public:
    virtual void Begin() = 0;
    virtual void PushObject(const String& name) = 0;
    virtual void PushArray(const String& name) = 0;
    virtual void AddProperty(const String& name, const String& value, int type) = 0;
    virtual void PopObject() = 0;
    virtual void PopArray() = 0;
    virtual void End() = 0;
};

class SharedObjectManagerBase;

class FileTypeConstants
{
};

class StateBag : public FileTypeConstants
{
protected:
    virtual StateBag* GetStateBagImpl() const;

public:
    virtual ~StateBag () { }

    virtual void        SetState(State::StateType state, State* pstate);
    virtual State*      GetStateAddRef(State::StateType state) const;
    virtual void        GetStatesAddRef(State** pstateList, const State::StateType* pstates, unsigned count) const;

    inline Ptr<FileOpenerBase> GetFileOpener() const
    {
        return *(FileOpenerBase*)GetStateAddRef(State::State_FileOpener);
    }
    inline Ptr<SharedObjectManagerBase> GetSharedObjectManager() const;
};

// src: Scaleform GFx 4.3.28 Src/GFx/GFx_SharedObject.h
class SharedObjectManagerBase : public State
{
public:
    SharedObjectManagerBase() : State(State_SharedObject) {}
    virtual bool LoadSharedObject(const String& name, const String& localPath,
                                  SharedObjectVisitor* psobj, FileOpenerBase* pfo) = 0;
    virtual SharedObjectVisitor* CreateWriter(const String& name, const String& localPath,
                                              FileOpenerBase* pfileOpener) = 0;
};

inline Ptr<SharedObjectManagerBase> StateBag::GetSharedObjectManager() const
{
    return *(SharedObjectManagerBase*) GetStateAddRef(State::State_SharedObject);
}

class ASMovieRootBase;

class Movie : public RefCountBase<Movie, 327>, public StateBag
{
public:
    Ptr<ASMovieRootBase> pASMovieRoot;
    Movie();
    ~Movie();
};

class StateBagImpl : public RefCountBase<StateBagImpl, 2>, public StateBag
{
};

// src: Scaleform GFx 4.3.28 Src/GFx/GFx_PlayerImpl.h:294, :888
class MovieImpl : public Movie
{
public:
    char Pad20[0xa0];
    Ptr<StateBagImpl> pStateBag;
    MovieImpl(MemoryHeap* pheap);
    ~MovieImpl();
    virtual StateBag* GetStateBagImpl() const { return pStateBag.GetPtr(); }
};

// src: Scaleform GFx 4.3.28 Src/GFx/GFx_ASMovieRootBase.h
class ASMovieRootBase : public RefCountBase<ASMovieRootBase, 327>
{
protected:
    MovieImpl* pMovieImpl;
public:
    MovieImpl* GetMovieImpl() const { return pMovieImpl; }
};

namespace AS3 {

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_GC.h:66
template <int Stat>
class RefCountBaseGC
{
    template <typename T> friend class SPtr;

    enum
    {
        Mask_State = 0x7,
        Shift_State = 28,
        Flag_ToBeFinalized = 0x0400000,
        Mask_RefCount = 0x03FFFFF
    };

    enum States
    {
        State_InUse = 0
    };

public:
    virtual ~RefCountBaseGC();

private:
    UPInt pRCCRaw;
    const RefCountBaseGC* pNext;
    const RefCountBaseGC* pPrev;
    mutable UInt32 RefCount;

    void Increment() const
    {
        ++RefCount;
    }
    unsigned Decrement() const
    {
        return ((--RefCount) & Mask_RefCount);
    }
    bool IsRefCntZero() const { return (RefCount & Mask_RefCount) == 0; }

    void SetState(States c) const
    {
        RefCount = (RefCount & ~(Mask_State << Shift_State)) |
                   (((UInt32)c & Mask_State) << Shift_State);
    }

    void ReleaseInternal() const;

    void AddRef() const
    {
        Increment();
        SetState(State_InUse);
        RefCount &= ~Flag_ToBeFinalized;
    }

    void Release() const
    {
        if (IsRefCntZero())
            return;

        Decrement();
        ReleaseInternal();
    }
};

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/Abc/AS3_Abc_Type.h:134
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
    typedef SPtr<T> SelfType;

    SPtr(ObjType* v = NULL)
        : pObject(v)
    {
        AddRef();
    }
    SPtr(const SPtr<ObjType>& other)
        : pObject(other.pObject)
    {
        AddRef();
    }
    ~SPtr()
    {
        Release();
    }
    SPtr(Pickable<ObjType> v)
        : pObject(v.GetPtr())
    {
    }

    SelfType& operator =(const SelfType& other)
    {
        return Set(other);
    }
    SelfType& operator =(ObjType* p)
    {
        return SetPtr(p);
    }

    SelfType& SetPtr(ObjType* p);
    SelfType& Set(const SelfType& other)
    {
        if (&other != this)
        {
            other.AddRef();
            Release();

            pObject = other.pObject;
        }

        return *this;
    }

    ObjType* operator->() const
    {
        return pObject;
    }
    operator ObjType*() const
    {
        return pObject;
    }

private:
    void AddRef() const
    {
        if (pObject)
            pObject->AddRef();
    }
    void Release()
    {
        if (pObject)
        {
            if ((UPInt)pObject & 1)
                pObject = (ObjType*)((UPInt)pObject - 1);
            else
            {
                pObject->Release();
            }
        }
    }

    mutable ObjType* pObject;
};

template <typename T>
inline SPtr<T>& SPtr<T>::SetPtr(ObjType* p)
{
    if (p != pObject)
    {
        if (p)
            p->AddRef();
        Release();

        pObject = p;
    }

    return *this;
}

class VM;
class Traits : public RefCountBaseGC<328>
{
public:
    char Pad28[0x80 - 0x28];
    VM*  pVM;
    VM&   GetVM() const { return *pVM; }
    void* Alloc() const;
};

namespace InstanceTraits {
class Traits : public AS3::Traits
{
};
}

class Object : public RefCountBaseGC<328>
{
public:
    SPtr<Traits> pTraits;
    char         Pad30[0x50 - 0x30];
    const Traits& GetTraits() const { return *pTraits; }
    VM&           GetVM() const { return GetTraits().GetVM(); }
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

namespace Instances { namespace fl_events {
class EventDispatcher : public fl::Object
{
protected:
    EventDispatcher(InstanceTraits::Traits& t);
    char Pad50[0x58 - 0x50];
};
}}

namespace InstanceTraits { namespace fl_net { class SharedObject; } }

namespace Instances { namespace fl_net {
class SharedObject : public Instances::fl_events::EventDispatcher
{
    friend class InstanceTraits::fl_net::SharedObject;
protected:
    SharedObject(InstanceTraits::Traits& t);
public:
    bool    SetNameAndLocalPath(const ASString& name, const ASString& localPath);
    void    SetDataObject(Object* pobj) { DataObj = pobj; }

protected:
    SPtr<Instances::fl::Object> DataObj;
    String                      Name;
    String                      LocalPath;
};

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/Obj/Net/AS3_Obj_Net_SharedObject.cpp:321
inline SharedObject::SharedObject(InstanceTraits::Traits& t)
: Instances::fl_events::EventDispatcher(t)
{
}
}}

namespace InstanceTraits { namespace fl_net {
class SharedObject : public InstanceTraits::Traits
{
public:
    static Pickable<Instances::fl_net::SharedObject> MakeInstance(SharedObject& t)
    {
        return Pickable<Instances::fl_net::SharedObject>(new(t.Alloc()) Instances::fl_net::SharedObject(t));
    }
};
}}

namespace ClassTraits {
class Traits : public AS3::Traits
{
public:
    char Pad88[0xc8 - 0x88];
    InstanceTraits::Traits* ITraits;
    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }
};
}

class Class : public Object
{
public:
    InstanceTraits::Traits& GetInstanceTraits() const
    {
        return static_cast<ClassTraits::Traits*>((Traits*)pTraits)->GetInstanceTraits();
    }
};

// src: Scaleform GFx 4.3.28 Src/GFx/GFx_ASString.h:884 (ASStringBuiltinManagerT), AS3_StringManager.h:156
class StringManager
{
public:
    ASStringNode*    Builtins[0x41];
    ASStringManager* pStringManager;
    ASString CreateString(const char* pstr) const { return pStringManager->CreateString(pstr); }
};

class MovieRoot : public GFx::ASMovieRootBase
{
};

class VM
{
public:
    char           Pad0[0x10];
    StringManager& StringManagerRef;
    StringManager& GetStringManager() const { return StringManagerRef; }
    Pickable<Instances::fl::Object> MakeObject() const;
};

class ASVM : public VM
{
public:
    char       Pad18[0x2d0 - 0x18];
    MovieRoot* pMovieRoot;
    MovieRoot* GetMovieRoot() const { return pMovieRoot; }
};

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/Obj/Net/AS3_Obj_Net_SharedObject.cpp:43
class ASSharedObjectLoader : public SharedObjectVisitor
{
public:
    ASSharedObjectLoader(VM* pvm, Instances::fl::Object* psobj)
        : pVM(pvm), pData(psobj), bArrayIsTop(false) {}

    virtual void Begin();
    virtual void PushObject(const String& name);
    virtual void PushArray(const String& name);
    virtual void AddProperty(const String& name, const String& value, int type);
    virtual void PopObject();
    virtual void PopArray();
    virtual void End();

private:
    VM*                             pVM;
    Instances::fl::Object*          pData;
    Array<Instances::fl::Object*>   ObjectStack;
    bool                            bArrayIsTop;
};

namespace Classes { namespace fl_net {

class SharedObject : public Class
{
public:
    StringManager& GetStringManager() const { return GetVM().GetStringManager(); }

    void getLocal(SPtr<Instances::fl_net::SharedObject>& result, const ASString& name, const ASString& localPath, bool secure);

protected:
    typedef ASStringHash< SPtr<Instances::fl_net::SharedObject> >     SOLookupType;
    SOLookupType        SharedObjects;
};

void SharedObject::getLocal(SPtr<Instances::fl_net::SharedObject>& result, const ASString& name, const ASString& localPath, bool secure)
{
    ASString strFullPath = GetStringManager().CreateString(localPath.ToCStr());
    strFullPath += ":";
    strFullPath += name;

    SPtr<Instances::fl_net::SharedObject>* psavedObj = SharedObjects.Get(strFullPath);
    if (psavedObj)
    {
        // Found a stored shared obj; return it
        result = *psavedObj;
        return;
    }

    InstanceTraits::fl_net::SharedObject& itr = static_cast<InstanceTraits::fl_net::SharedObject&>(GetInstanceTraits());
    SPtr<Instances::fl_net::SharedObject> pthis = itr.MakeInstance(itr);

    // If name and directory aren't formatted correctly, fail
    if (!pthis->SetNameAndLocalPath(name, localPath))
    {
        result = NULL;
        return;
    }

    ASVM& vm = static_cast<ASVM&>(GetVM());
    MovieRoot* proot = vm.GetMovieRoot();
    MovieImpl* pmovie = proot->GetMovieImpl();

    SPtr<Instances::fl::Object> pdataObj = vm.MakeObject();
    ASSharedObjectLoader   loader(&vm, pdataObj);

    Ptr<SharedObjectManagerBase> psoMgr = pmovie->GetSharedObjectManager();
    FileOpenerBase*  pfileopener = pmovie->GetFileOpener();
    Scaleform::String strName(name.ToCStr());
    Scaleform::String strLocalPath(localPath.ToCStr());
    if (!psoMgr || !psoMgr->LoadSharedObject(strName, strLocalPath, &loader, pfileopener))
    {
        result = NULL;
        return;
    }
    else
    {
        pthis->SetDataObject(pdataObj);
        result = pthis;
        // Store for future lookup
        SharedObjects.Add(strFullPath, pthis);
    }
}

}}
}}}
}   // namespace f4m_1421ca2b0

// @f4 0x1421ca740
namespace f4m_1421ca740 {
// src: PC_PDB_2019 0x1421ca740

namespace Scaleform {
namespace GFx {

struct ASStringNode
{
    const char* pData;          // +0x00
    void* pManager;             // +0x08
    ASStringNode* pNextAlloc;   // +0x10
    unsigned long RefCount;     // +0x18
    unsigned long HashFlags;    // +0x1c
    unsigned int Size;          // +0x20

    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode() throw();
};

class ASStringManager
{
public:
    char pad00[0x40];
    ASStringNode EmptyStringNode;
};

class ASConstString
{
public:
    ASStringNode* pNode;

    ASStringNode* ToUpperNode() const throw();
    const char* ToCStr() const { return pNode->pData; }
};

class ASString : public ASConstString
{
public:
    ASString(ASStringNode* pnode)
    {
        pNode = pnode;
        pNode->AddRef();
    }

    ASString(const ASString& other)
    {
        pNode = other.pNode;
        pNode->AddRef();
    }

    ~ASString()
    {
        pNode->Release();
    }

    ASString& operator=(const ASString& other)
    {
        ASStringNode* newNode = other.pNode;
        newNode->AddRef();
        pNode->Release();
        pNode = newNode;
        return *this;
    }

    ASString ToUpper() const
    {
        return ASString(ToUpperNode());
    }
};

namespace AS3 {

class Value
{
public:
    unsigned long Flags;
    unsigned long pad04;
    void* Bonus;
    unsigned long long value[2];
};

class StringManager
{
public:
    char pad00[0x208];
    ASStringManager* pStringManager;

    ASString CreateEmptyString()
    {
        return ASString(&pStringManager->EmptyStringNode);
    }
};

class MovieRoot;

class VM
{
public:
    char pad00[0x10];
    StringManager* StringManagerRef;

    StringManager& GetStringManager() const { return *StringManagerRef; }
};

class ASVM : public VM
{
public:
    char pad18[0x2d0 - 0x18];
    MovieRoot* pMovieRoot;

    MovieRoot* GetMovieRoot() const { return pMovieRoot; }
};

class Traits
{
public:
    char pad00[0x80];
    VM* pVM;

    VM& GetVM() const { return *pVM; }
};

class Object
{
public:
    char pad00[0x28];
    Traits* pTraits;

    Traits& GetTraits() const { return *pTraits; }
    VM& GetVM() const { return GetTraits().GetVM(); }
    StringManager& GetStringManager() const { return GetVM().GetStringManager(); }
};

namespace Instances {
namespace fl {

class Object : public AS3::Object
{
public:
    char pad30[0x40 - 0x30];
};

} // namespace fl

namespace fl_events {

class EventDispatcher : public fl::Object
{
public:
    char pad40[0x58 - 0x40];
};

} // namespace fl_events

namespace fl_net {
class URLRequest;
class URLLoader;
}
} // namespace Instances

class MovieRoot;

} // namespace AS3

class LoadQueueEntry
{
public:
    enum LoadMethod
    {
        LM_None = 0,
        LM_Get  = 1,
        LM_Post = 2
    };
};

namespace AS3 {

namespace Instances {
namespace fl_net {

class URLRequest : public fl::Object
{
public:
    ASString Url;           // +0x40 (64)
    Value DataObj;          // +0x48 (72)
    ASString Method;        // +0x68 (104)
    ASString ContentType;   // +0x70 (112)
    void* Headers;          // +0x78 (120)

    ASString methodGet()
    {
        ASString result = GetStringManager().CreateEmptyString();
        methodGet(result);
        return result;
    }

    void methodGet(ASString& result)
    {
        result = Method;
    }
};

class URLLoader : public fl_events::EventDispatcher
{
public:
    unsigned long bytesLoaded;  // +0x58 (88)
    unsigned long bytesTotal;   // +0x5c (92)
    Value data;                 // +0x60 (96)
    ASString dataFormat;        // +0x80 (128)

    void load(Value const& result, URLRequest* request);
};

} // namespace fl_net
} // namespace Instances

class MovieRoot
{
public:
    void AddNewLoadQueueEntry(Instances::fl_net::URLRequest* request, Instances::fl_net::URLLoader* loader, GFx::LoadQueueEntry::LoadMethod method) throw();
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void Scaleform::GFx::AS3::Instances::fl_net::URLLoader::load(
    Scaleform::GFx::AS3::Value const& result,
    Scaleform::GFx::AS3::Instances::fl_net::URLRequest* request)
{
    ASVM& asvm = static_cast<ASVM&>(GetVM());
    MovieRoot* movieRoot = asvm.GetMovieRoot();

    LoadQueueEntry::LoadMethod method = LoadQueueEntry::LM_None;
    ASString methodStr = request->methodGet().ToUpper();
    if (std::strcmp(methodStr.ToCStr(), "GET") == 0)
        method = LoadQueueEntry::LM_Get;
    else if (std::strcmp(methodStr.ToCStr(), "POST") == 0)
        method = LoadQueueEntry::LM_Post;

    movieRoot->AddNewLoadQueueEntry(request, this, method);
}
}   // namespace f4m_1421ca740

// @f4 0x1421ca910
namespace f4m_1421ca910 {
namespace Scaleform {
namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode() throw();
    char pad[0x18];
    unsigned int RefCount;   // 0x18
};

class ASString
{
public:
    ASString(ASStringNode* node) throw() : pNode(node) { ++pNode->RefCount; }
    ASString(const ASString& o) throw() : pNode(o.pNode) { ++pNode->RefCount; }
    ~ASString() throw()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            node->ReleaseNode();
    }
    ASString& operator=(const ASString& o) throw()
    {
        ASStringNode* n = o.pNode;
        ++n->RefCount;
        ASStringNode* old = pNode;
        if (--old->RefCount == 0)
            old->ReleaseNode();
        pNode = n;
        return *this;
    }
    ASStringNode* pNode;
};

namespace AS3 {

struct BuiltinStrings
{
    char pad[0x40];
    ASStringNode node;
};

struct StringManager
{
    char pad[0x208];
    BuiltinStrings* builtins;
};

class VM
{
public:
    char pad0[0x10];
    StringManager* StringManagerRef;
};

class Traits
{
public:
    char pad[0x80];
    VM* pVM;
};

namespace Instances { namespace fl_net {

class URLRequest
{
public:
    char pad[0x28];
    Traits* pTraits;
    char pad2[0x68 - 0x30];
    ASString Method;
    ASString methodGet();
};

// src: PC_PDB_2019 0x1421ca910
ASString URLRequest::methodGet()
{
    ASString result(&pTraits->pVM->StringManagerRef->builtins->node);
    result = Method;
    return result;
}

} }

} } }
}   // namespace f4m_1421ca910

// @f4 0x1421cafb0
namespace f4m_1421cafb0 {
// src: PC_PDB_2019 0x1421cafb0
// Scaleform/GFx/AS3/Obj/Net/AS3_Obj_Net_All.cpp (template from Scaleform/Kernel/SF_Hash.h)

namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

namespace Alg
{
    unsigned char UpperBit(UPInt val);
}

struct AllocInfo
{
    AllocInfo(unsigned int statId = 0) : StatId(statId) {}

    unsigned int StatId;
};

class SysAllocPaged;
struct HeapDesc;
class LimitHandler;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};

}

extern Scaleform::MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

namespace Scaleform
{

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

template <class C>
class FixedSizeHash
{
public:
    static UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
    {
        const unsigned char* data = (const unsigned char*)data_in;
        UPInt h = seed;
        while (size > 0)
        {
            size--;
            h = (h << 16) + (h << 6) - h + (UPInt)data[size];
        }
        return h;
    }

    UPInt operator()(const C& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        int size = sizeof(C);
        return SDBM_Hash(p, size);
    }
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C>
class IdentityHash
{
public:
    UPInt operator()(const C& data) const { return (UPInt)data; }
};

template <class C, class U, class HashF = FixedSizeHash<C> >
struct HashNode
{
    typedef C FirstType;
    typedef U SecondType;

    struct NodeHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return HashF()(data); }
    };

    UPInt GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(void*, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->Alloc(size, &info);
    }
    static void Free(void* p)
    {
        if (p)
            DAT_146577eb0->Free(p);
    }
};

template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(void* pheap, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheap)->Alloc(size, &info);
    }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

template <class C, class HashF>
class HashsetEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> SelfType;
    typedef Allocator AllocatorType;
    typedef Entry EntryType;

    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    HashSetBase() : pTable(0) {}

    void Clear();

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key)
    {
        const UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue);

    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }

    void setRawCapacity(void* pheapAddr, UPInt newSize);

    TableType* pTable;
};

}


namespace Scaleform
{
    template <class C>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }
        C* operator->() const { return pObject; }

        C* pObject;
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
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

        class ASString
        {
        public:
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };
    }
}

namespace Scaleform
{
    namespace GFx
    {
        struct ASStringHashFunctor
        {
            UPInt operator()(const ASString& str) const { return str.pNode->HashFlags; }
        };

        namespace AS3
        {
            template <int Stat>
            class RefCountCollector;

            // src: Scaleform SDK (Kernel/SF_RefCountGC.h)
            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF
                };

                virtual ~RefCountBaseGC();

                void Release() const
                {
                    if ((RefCount & Mask_RefCount) == 0)
                        return;
                    --RefCount;
                    ReleaseInternal();
                }

            private:
                void ReleaseInternal() const;

            public:
                RefCountBaseGC* pPrev;
                RefCountBaseGC* pNext;
                RefCountCollector<Stat>* pRCC;
                mutable unsigned int RefCount;
            };

            template <class T>
            class SPtr
            {
            public:
                ~SPtr()
                {
                    if (pObject)
                    {
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

                T* pObject;
            };

            namespace Instances
            {
                namespace fl_net
                {
                    class SharedObject : public RefCountBaseGC<328>
                    {
                    };
                }
            }
        }
    }
}

typedef Scaleform::HashNode<Scaleform::GFx::ASString, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_net::SharedObject>, Scaleform::GFx::ASStringHashFunctor> NodeType;
typedef Scaleform::HashSetBase<NodeType, NodeType::NodeHashF, NodeType::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::GFx::ASString, 324>,
                               Scaleform::HashsetNodeEntry<NodeType, NodeType::NodeHashF> > HashSetType;

template <>
void HashSetType::setRawCapacity(void* pheapAddr, Scaleform::UPInt newSize)
{
    if (newSize == 0)
    {
        Clear();
        return;
    }

    if (newSize < 8)
        newSize = 8;
    else
    {
        int bits = Scaleform::Alg::UpperBit(newSize - 1) + 1;
        newSize = Scaleform::UPInt(1) << bits;
    }

    SelfType newHash;
    newHash.pTable = (TableType*)AllocatorType::Alloc(pheapAddr, sizeof(TableType) + sizeof(EntryType) * newSize);

    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    Scaleform::UPInt i, n;

    for (i = 0; i < newSize; i++)
        newHash.E(i).NextInChain = -2;

    if (pTable)
    {
        for (i = 0, n = pTable->SizeMask; i <= n; i++)
        {
            EntryType* e = &E(i);
            if (e->IsEmpty() == false)
            {
                newHash.Add(pheapAddr, e->Value);
                e->Clear();
            }
        }

        AllocatorType::Free(pTable);
    }

    pTable = newHash.pTable;
    newHash.pTable = 0;
}
}   // namespace f4m_1421cafb0
