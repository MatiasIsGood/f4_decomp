// src/f4staging/f4blk_142220000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422278c0
namespace f4m_1422278c0 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    template <class C, class HashF>
    class HashsetNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        UPInt GetCachedHash(UPInt maskValue) const { return HashF()(Value) & maskValue; }

        SPInt NextInChain;
        C Value;
    };

    template <class C, class HashF, class AltHashF, class Entry>
    class HashSetBase
    {
    public:
        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        const Entry& E(UPInt index) const { return ((const Entry*)(pTable + 1))[index]; }

        template <class K>
        SPInt findIndexCore(const K& key, UPInt hashValue) const
        {
            UPInt index = hashValue;
            const Entry* e = &E(index);
            if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
                return -1;
            while (1)
            {
                if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
                    return index;
                index = e->NextInChain;
                if (index == (UPInt)-1)
                    break;
                e = &E(index);
            }
            return -1;
        }

        template <class K>
        SPInt findIndexAlt(const K& key) const
        {
            if (!pTable)
                return -1;
            UPInt hashValue = AltHashF()(key) & pTable->SizeMask;
            return findIndexCore(key, hashValue);
        }

        template <class K>
        const C* GetAlt(const K& key) const
        {
            SPInt index = findIndexAlt(key);
            if (index >= 0)
                return &E(index).Value;
            return 0;
        }

        TableType* pTable;
    };

    template <class C, class U, class HashF>
    struct HashNode
    {
        struct NodeHashF
        {
            UPInt operator()(const HashNode& data) const { return HashF()(data.First); }
        };
        struct NodeAltHashF
        {
            template <class K>
            UPInt operator()(const K& data) const { return HashF()(data); }
        };

        template <class K>
        bool operator==(const K& key) const { return First == key; }

        C First;
        U Second;
    };

    template <class C, class U, class HashF>
    class HashLH
    {
    public:
        typedef HashNode<C, U, HashF> NodeType;
        typedef HashSetBase<NodeType, typename NodeType::NodeHashF, typename NodeType::NodeAltHashF, HashsetNodeEntry<NodeType, typename NodeType::NodeHashF> > ContainerType;

        const U* Get(const C& key) const
        {
            const NodeType* p = mHash.GetAlt(key);
            if (p)
                return &p->Second;
            return 0;
        }

        ContainerType mHash;
    };

    namespace GFx
    {
        class ASStringNode
        {
        public:
            void ReleaseNode();
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }

            const char* pData;
            void* pManager;
            void* pNextAlloc;
            unsigned RefCount;
            unsigned HashFlags;
        };

        class ASString
        {
        public:
            ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            bool operator==(const ASString& str) const { return pNode == str.pNode; }
            UPInt GetHash() const { return pNode->HashFlags; }

            ASStringNode* pNode;
        };

        struct ASStringHashFunctor
        {
            UPInt operator()(const ASString& str) const { return str.GetHash(); }
        };

        namespace AS3
        {
            class VM;
            class Traits;

            namespace Instances
            {
                namespace fl
                {
                    class Object
                    {
                    public:
                        virtual ~Object();

                        void* unk08[4];
                        Traits* pTraits;
                        void* unk30[2];
                    };
                }

                namespace fl_events
                {
                    class EventDispatcher : public fl::Object
                    {
                    public:
                        template <class T>
                        class ArrayLH
                        {
                        public:
                            UPInt GetSize() const { return Size; }

                            T* Data;
                            UPInt Size;
                            UPInt Policy;
                        };

                        typedef ArrayLH<void*> ListenerArr;
                        typedef HashLH<ASString, ListenerArr*, ASStringHashFunctor> ListenersHash;

                        struct EventDispatcherImpl
                        {
                            ListenersHash CaptureListeners;
                            ListenersHash Listeners;
                        };

                        bool HasEventHandler(const ASString& type, bool useCapture) const
                        {
                            if (!pImpl)
                                return false;
                            const ListenersHash& hash = useCapture ? pImpl->CaptureListeners : pImpl->Listeners;
                            ListenerArr* const* parr = hash.Get(type);
                            return parr && *parr && (*parr)->GetSize() > 0;
                        }
                        void hasEventListener(bool& result, const ASString& type);

                        VM* VMRef;
                        EventDispatcherImpl* pImpl;
                    };

                    // src: PC_PDB_2019 0x1422278c0
                    void EventDispatcher::hasEventListener(bool& result, const ASString& type)
                    {
                        result = HasEventHandler(ASString(type), false);
                        if (!result)
                            result = HasEventHandler(ASString(type), true);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1422278c0

// @f4 0x142227c70
namespace f4m_142227c70 {
extern void FUN_1420c6890(void* self);
extern void FUN_1420c6b30(void* self);
extern void FUN_1421aca00(void* self);
namespace Scaleform { namespace GFx {
struct ASStringNode {
    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    unsigned RefCount;
};
class ASStringManager {
public:
    ASStringNode* CreateStringNode(const char*);
};
class ASString {
    ASStringNode* pNode;
public:
    ASString(ASStringManager& manager, const char* name) : pNode(manager.CreateStringNode(name)) { ++pNode->RefCount; }
    ~ASString() { ASStringNode* node = pNode; if (!--node->RefCount) FUN_1421aca00(node); }
};
namespace AS3 {
class CheckResult {
    bool Result;
public:
    CheckResult(bool b) : Result(b) {}
    operator bool() const { return Result; }
};
class Object;
extern void FUN_142065bd0(void*, const ASString&);
class Value {
public:
    unsigned long Flags;
    void* Bonus;
    union { Object* object; void* words[2]; } value;
    Value() : Flags(0), Bonus(0) {}
    Value(const ASString& name) { FUN_142065bd0(this,name); }
    CheckResult Convert2String(ASString&) const;
    ~Value() {
        if (static_cast<int>(Flags & 31) > 9) {
            if (static_cast<unsigned char>(Flags >> 9) & 1) FUN_1420c6b30(this);
            else FUN_1420c6890(this);
        }
    }
};
template<int Stat> class RefCountBaseGC {
    void* links[4];
    mutable unsigned RefCount;
    void ReleaseInternal() const;
public:
    void Release() const {
        if (RefCount & 0x3fffff) { --RefCount; ReleaseInternal(); }
    }
};
template<class T> struct SPtr {
    T* pObject;
    ~SPtr() {
        if (pObject) {
            uintptr_t addr = reinterpret_cast<uintptr_t>(pObject);
            if (addr & 1) pObject = reinterpret_cast<T*>(addr - 1);
            else pObject->Release();
        }
    }
};
namespace Instances { namespace fl { class Namespace; } }
class Multiname {
    unsigned Kind;
    SPtr<RefCountBaseGC<328> > Obj;
    Value Name;
public:
    Multiname(Instances::fl::Namespace&, const Value&);
};
class Object {
public:
    virtual ~Object();
    virtual void AddRef();
    virtual void Release();
    virtual void SetProperty();
    virtual CheckResult GetProperty(const Multiname&, Value&);
};
struct StringManager { void* builtins[65]; ASStringManager* pStringManager; };
struct VM {
    void* runtimeHeader[2];
    StringManager& strings;
    char vmState[400];
    Instances::fl::Namespace* publicNamespace;
};
struct Traits { char traitState[128]; VM* pVM; };
namespace Instances { namespace fl_events {
class NetStatusEvent {
    char objectState[40];
    Traits* pTraits;
    char eventState[48];
    ASString Code, Level;
public:
    void infoSet(const Value& result, const Value& value);
};
// src: PC_PDB_2019 0x142227c70
void NetStatusEvent::infoSet(const Value& result, const Value& value)
{
    Object* object = value.value.object;
    StringManager& strings = pTraits->pVM->strings;
    Multiname mnCode(*pTraits->pVM->publicNamespace, Value(ASString(*strings.pStringManager, "code")));
    Multiname mnLevel(*pTraits->pVM->publicNamespace, Value(ASString(*strings.pStringManager, "level")));
    Value prop;
    if (object->GetProperty(mnCode, prop)) prop.Convert2String(Code);
    if (object->GetProperty(mnLevel, prop)) prop.Convert2String(Level);
}
}}}}}
}   // namespace f4m_142227c70
