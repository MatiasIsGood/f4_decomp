// src/f4staging/f4blk_142220000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142225050
namespace f4m_142225050 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

extern "C" void FUN_1420c6790(RCntPtr* p);

RCntPtr** target_142225050(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                FUN_1420c6790(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace f4m_142225050

// @f4 0x1422250c0
namespace f4m_1422250c0 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

extern "C" void FUN_1420c6790(RCntPtr* p);

RCntPtr** target_1422250c0(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                FUN_1420c6790(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace f4m_1422250c0

// @f4 0x142225150
namespace f4m_142225150 {
struct RefCounted_14222d0b0;

struct Object_142225150;

Object_142225150* FUN_1421ac4c0(void* context, void* arg, long long sentinel);
void FUN_1421aca00(RefCounted_14222d0b0*);

struct Object_142225150
{
    void* unk000;
    void* unk008;
    void* unk010;
    int refCount;
};

struct Level3_142225150
{
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0a0;
    void* unk0a8;
    void* unk0b0;
    void* unk0b8;
    void* unk0c0;
    void* unk0c8;
    void* unk0d0;
    void* unk0d8;
    void* unk0e0;
    void* unk0e8;
    void* unk0f0;
    void* unk0f8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1a0;
    void* unk1a8;
    void* unk1b0;
    void* unk1b8;
    void* unk1c0;
    void* unk1c8;
    void* unk1d0;
    void* unk1d8;
    void* unk1e0;
    void* unk1e8;
    void* unk1f0;
    void* unk1f8;
    void* unk200;
    void* unk208;
};

struct Level2_142225150
{
    void* unk000;
    void* unk008;
    Level3_142225150* unk010;
};

struct Level1_142225150
{
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    Level2_142225150* unk080;
};

struct MainObject_142225150
{
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    Level1_142225150* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    Object_142225150* unk060;
};

void FUN_142225150(MainObject_142225150* object, void* arg)
{
    void* context = object->unk028->unk080->unk010->unk208;
    Object_142225150* newObject = FUN_1421ac4c0(context, arg, -1);
    newObject->refCount += 2;
    Object_142225150* oldObject = object->unk060;
    if (--oldObject->refCount == 0)
        FUN_1421aca00(reinterpret_cast<RefCounted_14222d0b0*>(oldObject));
    object->unk060 = newObject;
    if (--newObject->refCount == 0)
        FUN_1421aca00(reinterpret_cast<RefCounted_14222d0b0*>(newObject));
}
}   // namespace f4m_142225150

// @f4 0x142225250
namespace f4m_142225250 {
namespace Scaleform { namespace GFx
{
    class ASStringManager;

    class ASStringNode
    {
    public:
        void AddRef() { RefCount++; }
        void Release()
        {
            if (--RefCount == 0)
                ReleaseNode();
        }

        void ReleaseNode();

        const char*      pData;
        ASStringManager* pManager;
        ASStringNode*    pNextAlloc;
        uint32_t         RefCount;
        uint32_t         HashFlags;
        uint32_t         Size;
    };

    class ASConstString
    {
    protected:
        void AssignNode(ASStringNode* pnode) const
        {
            pnode->AddRef();
            pNode->Release();
            pNode = pnode;
        }

        mutable ASStringNode* pNode;
    };

    class ASString : public ASConstString
    {
    public:
        void operator=(const ASString& src) { AssignNode(src.pNode); }
    };
} }

namespace Scaleform { namespace GFx { namespace AS3
{
    class Value;
} } }

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_gfx {
    using namespace Scaleform::GFx;
    using namespace Scaleform::GFx::AS3;

    class Event
    {
    public:
        virtual ~Event();

        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
        uint64_t unk48;
        uint64_t unk50;
        uint64_t unk58;
    };

    class MouseCursorEvent : public Event
    {
    public:
        void SetCursor(ASString const& c);

        ASString cursor;
    };

    // src: PC_PDB_2019 0x142225250
    void MouseCursorEvent::SetCursor(ASString const& c)
    {
        cursor = c;
    }
} } } } }
}   // namespace f4m_142225250

// @f4 0x142225280
namespace f4m_142225280 {
namespace Scaleform {

struct KeyModifiers
{
    uint8_t States;
};

namespace GFx {

class EventId
{
public:
    uint8_t ConvertKeyCodeToAscii() const;

    EventId& operator=(const EventId& o)
    {
        Id = o.Id;
        WcharCode = o.WcharCode;
        KeyCode = o.KeyCode;
        AsciiCode = o.AsciiCode;
        RollOverCnt = o.RollOverCnt;
        ControllerIndex = o.ControllerIndex;
        KeysState = o.KeysState;
        MouseWheelDelta = o.MouseWheelDelta;
        return *this;
    }

    uint32_t Id;                // 0x00
    uint32_t WcharCode;         // 0x04
    uint32_t KeyCode;           // 0x08
    uint8_t AsciiCode;          // 0x0c
    char pad0d[3];
    uint8_t RollOverCnt;        // 0x10
    char ControllerIndex;       // 0x11
    KeyModifiers KeysState;     // 0x12
    char MouseWheelDelta;       // 0x13
};

namespace AS3 { namespace Instances { namespace fl_events {

class Event
{
public:
    virtual void Dummy0();
    char pad08[0x60 - 0x8];
};

class KeyboardEvent : public Event
{
public:
    void SetEventId(const EventId& eid);

    EventId EvtId;              // 0x60
    char pad74[4];
    int KeyLocation;            // 0x74
};

// src: PC_PDB_2019 0x142225280
void KeyboardEvent::SetEventId(const EventId& eid)
{
    EvtId = eid;
    if (!EvtId.AsciiCode)
        EvtId.AsciiCode = EvtId.ConvertKeyCodeToAscii();
}

}}}}}
}   // namespace f4m_142225280

// @f4 0x142225340
namespace f4m_142225340 {
// src: reasoned 0x142225340
struct ASStringNode_x { char pad[0x18]; int RefCount; void FUN_1421aca00(); };
struct ASStringMgr_x { ASStringNode_x* FUN_1421ac4c0(const wchar_t* s, unsigned n); };
struct Holder1 { char pad[0x80]; struct Holder2* h; };
struct Holder2 { char pad[0x10]; struct Holder3* h; };
struct Holder3 { char pad[0x208]; ASStringMgr_x* mgr; };
struct Vm_x { char pad[0x80]; Holder2* h; };
struct StatusEvent_x {
    char pad[0x28]; Vm_x* vm28; char pad2[0x68 - 0x30]; ASStringNode_x* Level;
};
void FUN_142225340(StatusEvent_x* self, wchar_t ch)
{
    Holder3* h3 = self->vm28->h->h;
    ASStringMgr_x* m = h3->mgr;
    ASStringNode_x* n = m->FUN_1421ac4c0(&ch, 1);
    n->RefCount += 2;
    ASStringNode_x* old = self->Level;
    if (--old->RefCount == 0) old->FUN_1421aca00();
    self->Level = n;
    if (--n->RefCount == 0) n->FUN_1421aca00();
}
}   // namespace f4m_142225340

// @f4 0x1422253d0
namespace f4m_1422253d0 {
void FUN_1420c6790(void);

uint64_t* FUN_1422253d0(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                FUN_1420c6790();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace f4m_1422253d0

// @f4 0x142225450
namespace f4m_142225450 {
void FUN_1420c6790(void);

uint64_t* FUN_142225450(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                FUN_1420c6790();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace f4m_142225450

// @f4 0x142225620
namespace f4m_142225620 {
namespace Scaleform { namespace GFx {

struct ASStringNode
{
    char pad00[0x18];
    int32_t refCount;                   // 0x18
    void ReleaseNode() throw();
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) throw() : pNode(node) { ++pNode->refCount; }
    ~ASString() throw()
    {
        if (--pNode->refCount == 0)
            pNode->ReleaseNode();
    }
    ASString& operator=(const ASString& other) throw()
    {
        ASStringNode* node = other.pNode;
        ++node->refCount;
        ASStringNode* old = pNode;
        if (--old->refCount == 0)
            old->ReleaseNode();
        pNode = node;
        return *this;
    }

    ASStringNode* pNode;
};

class ASStringManager
{
public:
    ASStringNode* CreateStringNode(const wchar_t* pstr, __int64 length) throw();
};

struct VMHeap { char pad[0x208]; ASStringManager* pStringManager; };
struct VMImpl { char pad[0x10]; VMHeap* pHeap; };
struct VMHolder { char pad[0x80]; VMImpl* pVM; };

namespace AS3 { namespace Instances { namespace fl_events {

class TextEvent
{
public:
    void SetText(const wchar_t* pwstr);

    char pad00[0x28];
    VMHolder* pTraits;                  // 0x28
    char pad30[0x60 - 0x30];
    ASString Text;                      // 0x60
};

// src: PC_PDB_2019 0x142225620
void TextEvent::SetText(const wchar_t* pwstr)
{
    ASStringManager& sm = *pTraits->pVM->pHeap->pStringManager;
    ASString str(sm.CreateStringNode(pwstr, -1));
    Text = str;
}

}}}}}
}   // namespace f4m_142225620

// @f4 0x142225680
namespace f4m_142225680 {
// src: reasoned 0x142225680
struct ASStringNode_x { char pad[0x18]; int RefCount; void FUN_1421aca00(); };
struct ASStringMgr_x { ASStringNode_x* FUN_1421ac4c0(const wchar_t* s, unsigned n); };
struct Holder1 { char pad[0x80]; struct Holder2* h; };
struct Holder2 { char pad[0x10]; struct Holder3* h; };
struct Holder3 { char pad[0x208]; ASStringMgr_x* mgr; };
struct Vm_x { char pad[0x80]; Holder2* h; };
struct StatusEvent_x {
    char pad[0x28]; Vm_x* vm28; char pad2[0x60 - 0x30]; ASStringNode_x* Level;
};
void FUN_142225680(StatusEvent_x* self, wchar_t ch)
{
    Holder3* h3 = self->vm28->h->h;
    ASStringMgr_x* m = h3->mgr;
    ASStringNode_x* n = m->FUN_1421ac4c0(&ch, 1);
    n->RefCount += 2;
    ASStringNode_x* old = self->Level;
    if (--old->RefCount == 0) old->FUN_1421aca00();
    self->Level = n;
    if (--n->RefCount == 0) n->FUN_1421aca00();
}
}   // namespace f4m_142225680

// @f4 0x1422256f0
namespace f4m_1422256f0 {
// src: PC_PDB_2019 0x1422256f0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class template, member pObject, the reference-counting members, operator->)
    template <class T>
    class Ptr
    {
    public:
        T* operator->() const { return pObject; }

        T* pObject;
    };

    // src: PDB 1.10.155 (class template, member pObject, GetPtr)
    template <class T>
    class AutoPtr
    {
    public:
        T* operator->() const { return pObject; }
        operator bool() const { return pObject != 0; }

        T* pObject;
    };

    // src: PDB 1.10.155 (struct template, the allocator argument)
    template <class T, int StatTag>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (struct, the default policy)
    struct ArrayDefaultPolicy
    {
    };

    // src: PDB 1.10.155 (class template, members Data, Size and the policy, GetSize)
    template <class T, int HeapId, class Policy>
    class ArrayLH
    {
    public:
        unsigned __int64 GetSize() const { return Size; }

    private:
        T* Data;
        unsigned __int64 Size;
        unsigned __int64 Capacity;
    };

    namespace GFx
    {
        class ASStringManager;

        // src: PDB 1.10.155 (struct, members)
        struct ASStringNode
        {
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
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (class, base, GetHashFlags)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            unsigned __int64 GetHashFlags() const { return pNode->HashFlags; }
        };

        class ASString : public ASConstString
        {
        public:
            bool operator==(const ASString& str) const { return pNode == str.pNode; }
        };

        // src: PDB 1.10.155 (struct, the string hash functor)
        struct ASStringHashFunctor
        {
            unsigned __int64 operator()(const ASString& str) const { return str.GetHashFlags(); }
        };
    }

    // src: PDB 1.10.155 (struct template, members First and Second, the two hash functors)
    template <class KeyT, class MappedT, class HashT>
    struct HashNode
    {
        template <class LookupT>
        bool operator==(const LookupT& src) const { return First == src; }

        template <class LookupT>
        static unsigned __int64 CalcHash(const LookupT& data) { return HashT()(data); }

        struct NodeHashF
        {
            template <class LookupT>
            unsigned __int64 operator()(const LookupT& data) const { return data.GetHash(); }
        };

        struct NodeAltHashF
        {
            template <class LookupT>
            unsigned __int64 operator()(const LookupT& data) const { return HashNode<KeyT, MappedT, HashT>::CalcHash(data); }
        };

        unsigned __int64 GetHash() const { return HashT()(First); }

        KeyT First;
        MappedT Second;
    };

    // src: PDB 1.10.155 (class template, members NextInChain and Value)
    template <class KeyT, class HashT>
    class HashsetNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashT()(Value) & maskValue; }

        __int64 NextInChain;
        KeyT Value;
    };

    // src: PDB 1.10.155 (class template, member pTable, the table header, GetAlt, findIndexAlt, findIndexCore, E)
    template <class KeyT, class HashT, class AltHashF, class AllocT, class Entry>
    class HashSetBase
    {
    public:
        struct TableType
        {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
        };

        template <class LookupT>
        const KeyT* GetAlt(const LookupT& key) const
        {
            __int64 slot = findIndexAlt(key);
            if (slot >= 0)
                return &E(slot).Value;
            return 0;
        }

        TableType* pTable;

    private:
        const Entry& E(unsigned __int64 index) const { return reinterpret_cast<const Entry*>(pTable + 1)[index]; }

        template <class LookupT>
        __int64 findIndexAlt(const LookupT& key) const
        {
            if (pTable == 0)
                return -1;
            unsigned __int64 hashValue = AltHashF()(key) & pTable->SizeMask;
            return findIndexCore(key, hashValue);
        }

        template <class LookupT>
        __int64 findIndexCore(const LookupT& key, unsigned __int64 hashValue) const
        {
            unsigned __int64 slot = hashValue;
            const Entry* entry = &E(slot);

            if (entry->IsEmpty() || (entry->GetCachedHash(pTable->SizeMask) != slot))
                return -1;

            while (1)
            {
                if (entry->GetCachedHash(pTable->SizeMask) == hashValue && entry->Value == key)
                    return slot;

                slot = entry->NextInChain;
                if (slot == (unsigned __int64)-1)
                    break;

                entry = &E(slot);
            }
            return -1;
        }
    };

    // src: PDB 1.10.155 (class template, base)
    template <class KeyT, class HashT, class AltHashF, class AllocT, class Entry>
    class HashSet : public HashSetBase<KeyT, HashT, AltHashF, AllocT, Entry>
    {
    };

    // src: PDB 1.10.155 (class template, member mHash, Get)
    template <class KeyT, class MappedT, class HashT, class AllocT, class NodeT, class Entry, class Container>
    class Hash
    {
    public:
        const MappedT* Get(const KeyT& key) const
        {
            const NodeT* node = mHash.GetAlt(key);
            return node ? &node->Second : 0;
        }

        Container mHash;
    };

    // src: PDB 1.10.155 (class template, base)
    template <class KeyT, class MappedT, class HashT, int StatTag>
    class HashUncachedLH
        : public Hash<KeyT, MappedT, HashT, AllocatorLH<KeyT, StatTag>, HashNode<KeyT, MappedT, HashT>,
                      HashsetNodeEntry<HashNode<KeyT, MappedT, HashT>, typename HashNode<KeyT, MappedT, HashT>::NodeHashF>,
                      HashSet<HashNode<KeyT, MappedT, HashT>, typename HashNode<KeyT, MappedT, HashT>::NodeHashF,
                              typename HashNode<KeyT, MappedT, HashT>::NodeAltHashF, AllocatorLH<KeyT, StatTag>,
                              HashsetNodeEntry<HashNode<KeyT, MappedT, HashT>, typename HashNode<KeyT, MappedT, HashT>::NodeHashF> > >
    {
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (class template, base)
        template <class MappedT>
        class ASStringHash : public HashUncachedLH<ASString, MappedT, ASStringHashFunctor, 324>
        {
        };

        class InteractiveObject;

        // src: PDB 1.10.155 (class, members pParent after the weak-support head and AvmObjOffset)
        class AvmInteractiveObjBase;
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
            virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase() = 0;
        };

        class AvmInteractiveObjBase : public AvmDisplayObjBase
        {
        };

        class DisplayObject
        {
        public:
            InteractiveObject* GetParent() const { return pParent; }

            AvmDisplayObjBase* GetAvmObjImpl()
            {
                return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned long*>(this) + AvmObjOffset);
            }

        private:
            unsigned char unknown000[0x38];
            InteractiveObject* pParent;
            unsigned char unknown040[0x2d];
            unsigned char AvmObjOffset;
        };

        class InteractiveObject : public DisplayObject
        {
        };

        namespace AS3
        {
            class Class;

            template <int Id>
            class RefCountCollector;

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

            class VM;

            // src: PDB 1.10.155 (enumeration, the display object range of the built-in traits types)
            enum BuiltinTraitsType
            {
                Traits_DisplayObject_Begin = 0x11,
                Traits_DisplayObject_End = 0x1d
            };

            // src: PDB 1.10.155 (class, base, members Flags and TraitsType, GetTraitsType, IsInstanceTraits)
            class Traits : public GASRefCountBase
            {
            public:
                BuiltinTraitsType GetTraitsType() const { return TraitsType; }
                bool IsInstanceTraits() const { return (Flags & 0x20) == 0; }

            private:
                unsigned char unknown028[0x48];
                mutable __int64 Flags;
                BuiltinTraitsType TraitsType;
            };

            // src: PDB 1.10.155 (class, base, member pTraits, GetTraits, GetTraitsType)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits.GetPtr(); }
                BuiltinTraitsType GetTraitsType() const { return GetTraits().GetTraitsType(); }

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
                    // src: PDB 1.10.155 (class, base, members VMRef and pImpl, HasEventHandler, WillTrigger)
                    class EventDispatcher : public fl::Object
                    {
                    public:
                        struct Listener;
                        typedef ArrayLH<Listener, 2, ArrayDefaultPolicy> ListenersArray;
                        typedef ASStringHash<ListenersArray*> ListenersHash;

                        // src: PDB 1.10.155 (struct, members CaptureListeners, Listeners, Flags and the two counters)
                        struct EventDispatcherImpl
                        {
                            ListenersHash CaptureListeners;
                            ListenersHash Listeners;
                            unsigned short Flags;
                            unsigned char CaptureButtonHandlersCnt;
                            unsigned char ButtonHandlersCnt;
                        };

                        bool HasEventHandler(const ASString& type, bool useCapture) const;
                        bool WillTrigger(const ASString& type, bool useCapture) const;

                        void* VMRef;
                        AutoPtr<EventDispatcherImpl> pImpl;
                        unsigned char unknown050[8];
                    };
                }
            }

            // src: PDB 1.10.155 (class, base, members pAS3CollectiblePtr and pAS3RawPtr, GetAS3Obj)
            namespace Instances
            {
                namespace fl_display
                {
                    // src: PDB 1.10.155 (class, base, members pLoaderInfo and pDispObj)
                    class DisplayObject : public fl_events::EventDispatcher
                    {
                    public:
                        void* pLoaderInfo;
                        Ptr<GFx::DisplayObject> pDispObj;
                        void* pReleaseProxy;
                    };
                }
            }

            class AvmDisplayObj : public AvmDisplayObjBase
            {
            public:
                Instances::fl_display::DisplayObject* GetAS3Obj() const;

                SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
                Instances::fl_display::DisplayObject* pAS3RawPtr;
                unsigned char unknown018[0x20];
            };

            // the object pointer may carry a set low bit; it is cleared before use
            __forceinline Instances::fl_display::DisplayObject* AvmDisplayObj::GetAS3Obj() const
            {
                union
                {
                    unsigned __int64 bits;
                    Instances::fl_display::DisplayObject* object;
                } held;
                held.object = pAS3RawPtr ? pAS3RawPtr : pAS3CollectiblePtr.GetPtr();
                if (held.bits & 1)
                    held.bits -= 1;
                return held.object;
            }

            // src: PDB 1.10.155 (class, bases)
            class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase
            {
            public:
                virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase();
            };

            // src: PDB 1.10.155 (ToAvmInteractiveObj)
            inline AvmInteractiveObj* ToAvmInteractiveObj(GFx::InteractiveObject* po)
            {
                if (!po)
                    return 0;
                return static_cast<AvmInteractiveObj*>(po->GetAvmObjImpl()->ToAvmInteractiveObjBase());
            }

            namespace Instances
            {
                namespace fl_events
                {
                    // written after the Scaleform GFx 4.3 source's structure: an event is delivered here when this object
                    // listens for it, or, for an instance of a display object type, when an ancestor in the display list does
                    bool EventDispatcher::WillTrigger(const ASString& type, bool useCapture) const
                    {
                        if (HasEventHandler(type, useCapture))
                            return true;
                        BuiltinTraitsType kind = GetTraitsType();
                        if (kind >= Traits_DisplayObject_Begin && kind <= Traits_DisplayObject_End && GetTraits().IsInstanceTraits())
                        {
                            const fl_display::DisplayObject* displayInstance = static_cast<const fl_display::DisplayObject*>(this);

                            if (displayInstance->pDispObj.pObject)
                            {
                                for (GFx::InteractiveObject* ancestor = displayInstance->pDispObj->GetParent(); ancestor; ancestor = ancestor->GetParent())
                                {
                                    fl_display::DisplayObject* ancestorInstance = ToAvmInteractiveObj(ancestor)->GetAS3Obj();
                                    if (ancestorInstance)
                                    {
                                        if (ancestorInstance->HasEventHandler(type, useCapture))
                                            return true;
                                    }
                                }
                            }
                        }
                        return false;
                    }

                    // src: PC_PDB_2019 0x142222300 (function name, parameter names)
                    // @f4-second-body 0x142222300
                    // the event handler test: the capture or the bubble listener table holds a non-empty list for the type
                    bool EventDispatcher::HasEventHandler(const ASString& type, bool useCapture) const
                    {
                        if (pImpl)
                        {
                            ListenersHash& table = (useCapture) ? pImpl->CaptureListeners : pImpl->Listeners;
                            ListenersArray* const* found = table.Get(type);
                            if (found && (*found) && (*found)->GetSize() > 0)
                                return true;
                        }
                        return false;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1422256f0

// @f4 0x142225800
namespace f4m_142225800 {
struct Record_142225800
{
    unsigned char unknown[0x60];
    unsigned __int64 value;
};

void FUN_142225800(const Record_142225800* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_142225800

// @f4 0x142225810
namespace f4m_142225810 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_events {

class AccelerometerEvent
{
public:
    void accelerationXSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    double accelerationX;
};

// src: STRING "accelerationX" (property setter of the ActionScript class flash.events.AccelerometerEvent)
void AccelerometerEvent::accelerationXSet(const Value&, double value)
{
    accelerationX = value;
}

}
}
}
}
}
}   // namespace f4m_142225810

// @f4 0x142225820
namespace f4m_142225820 {
struct Record_142225820
{
    unsigned char unknown[0x68];
    unsigned __int64 value;
};

void FUN_142225820(const Record_142225820* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_142225820

// @f4 0x142225830
namespace f4m_142225830 {
struct Record_142225830
{
    unsigned char unknown[0x68];
    double value;
};

void FUN_142225830(Record_142225830* self, void*, double value)
{
    self->value = value;
}
}   // namespace f4m_142225830

// @f4 0x142225840
namespace f4m_142225840 {
struct Record_142225840
{
    unsigned char unknown[0x70];
    unsigned __int64 value;
};

void FUN_142225840(const Record_142225840* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_142225840

// @f4 0x142225850
namespace f4m_142225850 {
struct Record_142225850
{
    unsigned char unknown[0x70];
    double value;
};

void FUN_142225850(Record_142225850* self, void*, double value)
{
    self->value = value;
}
}   // namespace f4m_142225850

// @f4 0x142225d30
namespace f4m_142225d30 {
namespace Scaleform {
namespace GFx {

struct ASStringNode;

class ASStringManager {
public:
    char pad00[0x68];
    char NullStringNode[1];
};

struct ASStringNode {
    char pad00[0x08];
    ASStringManager* pManager;
    char pad10[0x08];
    unsigned int RefCount;

    void AddRef() {
        ++RefCount;
    }
    void Release() {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();
};

class ASString {
public:
    ASStringNode* pNode;

    void AssignNode(ASStringNode* p) {
        p->AddRef();
        pNode->Release();
        pNode = p;
    }

    void SetNull() {
        AssignNode(reinterpret_cast<ASStringNode*>(&pNode->pManager->NullStringNode));
    }
};

namespace AS3 {

class Value {
public:
    enum KindType {
        kString = 10,
        kObject = 12
    };

    unsigned int Flags;
    unsigned int pad04;
    void* VWeak;
    ASStringNode* VStr;
    void* VObj2;

    KindType GetKind() const {
        return static_cast<KindType>(Flags & 0x1F);
    }

    bool IsNull() const {
        KindType k = GetKind();
        return ((static_cast<unsigned int>(k - kObject) <= 3) || (k == kString)) && (VStr == 0);
    }
};

struct Obj {
    char pad00[0x80];
    Value m_80;

    void GetString(ASString& result);
};

void Obj::GetString(ASString& result) {
    if (m_80.IsNull()) {
        result.SetNull();
    } else {
        result.AssignNode(m_80.VStr);
    }
}

}
}
}
}   // namespace f4m_142225d30

// @f4 0x142225d90
namespace f4m_142225d90 {
struct Record_142225d90
{
    unsigned char unknown[0x60];
    unsigned char value;
};

void FUN_142225d90(const Record_142225d90* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_142225d90

// @f4 0x142225da0
namespace f4m_142225da0 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_events {

class KeyboardEvent
{
public:
    enum { Flag_AltKey = 0x04 };

    void altKeyGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68;
    uint16_t unk70;
    uint8_t flags;
};

// src: STRING "altKey" (property getter of the ActionScript class flash.events.KeyboardEvent)
void KeyboardEvent::altKeyGet(bool& result)
{
    result = (flags & Flag_AltKey) != 0;
}

}
}
}
}
}
}   // namespace f4m_142225da0

// @f4 0x142225db0
namespace f4m_142225db0 {
struct Record_142225db0
{
    unsigned char unknown[0x84];
    unsigned char value;
};

void FUN_142225db0(const Record_142225db0* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_142225db0

// @f4 0x142225dc0
namespace f4m_142225dc0 {
struct Record_142225dc0
{
    unsigned char unknown[0x60];
    unsigned char value;
};

void FUN_142225dc0(const Record_142225dc0* self, unsigned char* result)
{
    *result = self->value;
}
}   // namespace f4m_142225dc0

// @f4 0x142225dd0
namespace f4m_142225dd0 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_events {

class GestureEvent
{
public:
    void altKeySet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    bool altKey;
};

// src: STRING "altKey" (property setter of the ActionScript class flash.events.GestureEvent)
void GestureEvent::altKeySet(const Value&, bool value)
{
    altKey = value;
}

}
}
}
}
}
}   // namespace f4m_142225dd0

// @f4 0x142225de0
namespace f4m_142225de0 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_events {

class KeyboardEvent
{
public:
    enum { Flag_AltKey = 0x04 };

    void altKeySet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68;
    uint16_t unk70;
    uint8_t flags;
};

// src: STRING "altKey" (property setter of the ActionScript class flash.events.KeyboardEvent)
void KeyboardEvent::altKeySet(const Value&, bool value)
{
    if (value)
        flags |= Flag_AltKey;
    else
        flags &= ~Flag_AltKey;
}

}
}
}
}
}
}   // namespace f4m_142225de0

// @f4 0x142225df0
namespace f4m_142225df0 {
struct Record_142225df0
{
    unsigned char unknown[0x84];
    unsigned char value;
};

void FUN_142225df0(Record_142225df0* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_142225df0

// @f4 0x142225e00
namespace f4m_142225e00 {
struct Record_142225e00
{
    unsigned char unknown[0x60];
    unsigned char value;
};

void FUN_142225e00(Record_142225e00* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_142225e00

// @f4 0x142225e10
namespace f4m_142225e10 {
struct Record_142225e10
{
    unsigned char unknown[0x70];
    unsigned __int64 value;
};

void FUN_142225e10(const Record_142225e10* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_142225e10

// @f4 0x142225e20
namespace f4m_142225e20 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

// An ActionScript value: its kind, and the value itself.
class Value
{
public:
    double AsNumber() const { return number; }

    uint64_t unk00, unk08;
    double number;
    uint64_t unk18;
};

namespace Instances {
namespace fl_events {

class GeolocationEvent
{
public:
    void altitudeSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68;
    double altitude;
};

// src: STRING "altitude" (property setter of the ActionScript class flash.events.GeolocationEvent)
void GeolocationEvent::altitudeSet(const Value& result, double value)
{
    // The game stores the number of the result argument, not the new value.
    altitude = result.AsNumber();
}

}
}
}
}
}
}   // namespace f4m_142225e20

// @f4 0x142225e30
namespace f4m_142225e30 {
namespace Scaleform
{
namespace GFx
{
class ASStringManager;
struct ASStringNode
{
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned RefCount;
    unsigned HashFlags;
    unsigned Size;
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }


    void ReleaseNode();
};

class ASStringManager
{
public:
    ASStringNode* GetNullStringNode() { return &NullStringNode; }

private:
    unsigned char allocatorState[0x40];
    ASStringNode EmptyStringNode;
    ASStringNode NullStringNode;
};

class ASConstString
{
protected:
    ASStringNode* pNode;
};

namespace AS3 { class Value; }

class ASString : public ASConstString
{
public:
    ASStringManager* GetManager() const { return pNode->pManager; }
    void operator=(const AS3::Value& value);


    void AssignNode(ASStringNode* node)
    {
        ++node->RefCount;
        pNode->Release();
        pNode = node;
    }
};

namespace AS3
{
class Value
{
public:
    bool IsNull() const
    {
        const unsigned kind = Flags & KindMask;
        return ((kind >= kObject && kind <= kThunkFunction) || kind == kString) && value.VStr == nullptr;
    }

    ASStringNode* GetStringNode() const { return value.VStr; }

private:
    enum KindType { kString = 10, kObject = 12, kThunkFunction = 15, KindMask = 0x1f };

    unsigned Flags;
    uintptr_t Bonus;
    union
    {
        ASStringNode* VStr;
        uintptr_t words[2];
    } value;
};
} // namespace AS3

inline void ASString::operator=(const AS3::Value& value)
{
    if (value.IsNull())
        AssignNode(GetManager()->GetNullStringNode());
    else
        AssignNode(value.GetStringNode());
}

namespace AS3
{

namespace Instances
{
namespace fl_events
{
class StageOrientationEvent
{
public:
    void beforeOrientationGet(ASString& result);

private:
    unsigned char objectState[0x60];
    Value BeforeOrientation;
};

// src: PC_PDB_2019 0x142225e30
void StageOrientationEvent::beforeOrientationGet(ASString& result)
{
    result = BeforeOrientation;
}
} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142225e30

// @f4 0x142225e90
namespace f4m_142225e90 {
struct Record_142225e90
{
    unsigned char unknown[0x5c];
    unsigned char value;
};

void FUN_142225e90(const Record_142225e90* self, unsigned char* result)
{
    *result = self->value & 1;
}
}   // namespace f4m_142225e90

// @f4 0x142225ea0
namespace f4m_142225ea0 {
struct Record_142225ea0
{
    unsigned char unknown[0x80];
    unsigned char value;
};

void FUN_142225ea0(const Record_142225ea0* self, unsigned char* result)
{
    *result = self->value & 1;
}
}   // namespace f4m_142225ea0

// @f4 0x142225eb0
namespace f4m_142225eb0 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_events {

class MouseEvent
{
public:
    enum { Flag_ButtonDown = 0x01 };

    void buttonDownSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint32_t flags;
};

// src: STRING "buttonDown" (property setter of the ActionScript class flash.events.MouseEvent)
void MouseEvent::buttonDownSet(const Value&, bool value)
{
    if (value)
        flags |= Flag_ButtonDown;
    else
        flags &= ~Flag_ButtonDown;
}

}
}
}
}
}
}   // namespace f4m_142225eb0

// @f4 0x142225ed0
namespace f4m_142225ed0 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_events {

class ProgressEvent
{
public:
    void bytesLoadedGet(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    uint64_t bytesLoaded;
};

// src: STRING "bytesLoaded" (property getter of the ActionScript class flash.events.ProgressEvent)
void ProgressEvent::bytesLoadedGet(double& result)
{
    result = static_cast<double>(bytesLoaded);
}

}
}
}
}
}
}   // namespace f4m_142225ed0

// @f4 0x142225ef0
namespace f4m_142225ef0 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_events {

class ProgressEvent
{
public:
    void bytesLoadedSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    uint64_t bytesLoaded;
};

// src: STRING "bytesLoaded" (property setter of the ActionScript class flash.events.ProgressEvent)
void ProgressEvent::bytesLoadedSet(const Value&, double value)
{
    bytesLoaded = static_cast<uint64_t>(value);
}

}
}
}
}
}
}   // namespace f4m_142225ef0

// @f4 0x142225f30
namespace f4m_142225f30 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_events {

class ProgressEvent
{
public:
    void bytesTotalGet(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60;
    uint64_t bytesTotal;
};

// src: STRING "bytesTotal" (property getter of the ActionScript class flash.events.ProgressEvent)
void ProgressEvent::bytesTotalGet(double& result)
{
    result = static_cast<double>(bytesTotal);
}

}
}
}
}
}
}   // namespace f4m_142225f30

// @f4 0x142225f50
namespace f4m_142225f50 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_events {

class ProgressEvent
{
public:
    void bytesTotalSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60;
    uint64_t bytesTotal;
};

// src: STRING "bytesTotal" (property setter of the ActionScript class flash.events.ProgressEvent)
void ProgressEvent::bytesTotalSet(const Value&, double value)
{
    bytesTotal = static_cast<uint64_t>(value);
}

}
}
}
}
}
}   // namespace f4m_142225f50

// @f4 0x142225f90
namespace f4m_142225f90 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_events {

class Event
{
public:
    enum { Flag_Cancelable = 0x02 };

    void cancelableGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50;
    uint32_t unk58;
    uint8_t flags;
};

// src: STRING "cancelable" (property getter of the ActionScript class flash.events.Event)
void Event::cancelableGet(bool& result)
{
    result = (flags & Flag_Cancelable) != 0;
}

}
}
}
}
}
}   // namespace f4m_142225f90

// @f4 0x142225fa0
namespace f4m_142225fa0 {
struct Record_142225fa0
{
    unsigned char unknown[0x6c];
    unsigned char value;
};

void FUN_142225fa0(const Record_142225fa0* self, unsigned* result)
{
    *result = self->value;
}
}   // namespace f4m_142225fa0

// @f4 0x142225fb0
namespace f4m_142225fb0 {
struct Record_142225fb0
{
    unsigned char unknown[0x6c];
    unsigned char value;
};

void FUN_142225fb0(Record_142225fb0* self, void*, unsigned char value)
{
    self->value = value;
}
}   // namespace f4m_142225fb0

// @f4 0x142225fc0
namespace f4m_142225fc0 {
namespace Scaleform {
typedef long SInt32;
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_events {

class MouseEvent
{
public:
    void clickCountGet(SInt32& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method MouseEvent::clickCountGet() is not implemented"
void MouseEvent::clickCountGet(SInt32&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method MouseEvent::clickCountGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_142225fc0

// @f4 0x142225ff0
namespace f4m_142225ff0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_142226010(void*, Object*);

void* FUN_142225ff0(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    FUN_142226010(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_142225ff0
