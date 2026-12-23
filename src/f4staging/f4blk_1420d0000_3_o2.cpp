// src/f4staging/f4blk_1420d0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420d32d0
namespace f4m_1420d32d0 {
namespace Scaleform { namespace GFx { namespace AS3 {
class Object;
class Value;
class VM;
class AbsoluteIndex {
    __int64 Index;
public:
    bool operator<(unsigned __int64 other) { return Index < 0 ? true : static_cast<unsigned __int64>(Index) < other; }
    unsigned Get() const { return static_cast<unsigned>(Index); }
};
class CheckResult {
    bool Result;
};
class SlotInfo {
    char data[40];
public:
    CheckResult SetSlotValue(VM&, const Value&, Object* const) const;
};
class Slots {
    struct Pair {
        void* Key;
        __int64 Prev;
        SlotInfo Value;
    };
    unsigned __int64 FirstOwnSlotNum;
    const Slots* Parent;
    struct VArrayType {
        Pair* Data;
        unsigned __int64 Size, Capacity;
        const Pair& operator[](__int64 i) const { return Data[i]; }
    } VArray;
    void* Set;
public:
    const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const {
        if (ind < FirstOwnSlotNum)
            return Parent->GetSlotInfo(ind);
        return VArray[ind.Get() - FirstOwnSlotNum].Value;
    }
};
class GASRefCountBase { char state[40]; };
class Traits : public GASRefCountBase, public Slots {
    AbsoluteIndex FirstOwnSlotInd;
    unsigned __int64 FixedValueSlotNumber;
    unsigned MemSize;
    __int64 Flags;
    unsigned TraitsType;
    VM* pVM;
public:
    VM& GetVM() const { return *pVM; }
    const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const { return Slots::GetSlotInfo(ind); }
    CheckResult SetSlotValue(AbsoluteIndex ind, const Value& v, Object* const obj);
};
// src: PC_PDB_2019 0x1420d32d0
CheckResult Traits::SetSlotValue(AbsoluteIndex ind, const Value& v, Object* const obj) {
    return GetSlotInfo(ind).SetSlotValue(GetVM(), v, obj);
}
}}}
}   // namespace f4m_1420d32d0

// @f4 0x1420d3390
namespace f4m_1420d3390 {
// Empty stub: returns immediately without touching any state.
void FUN_1420d3390() {
}
}   // namespace f4m_1420d3390

// @f4 0x1420d33a0
namespace f4m_1420d33a0 {
void FUN_1420d33a0(int64_t argument1,uint8_t argument2)
{
  *(uint32_t *)(argument1 + 0xb8) = *(uint32_t *)(argument1 + 0xb8) & 0xfff0ffff;
  *(uint32_t *)(argument1 + 0xb8) = *(uint32_t *)(argument1 + 0xb8) | ((argument2 & 0xf) << 0x10);
  return;
}
}   // namespace f4m_1420d33a0

// @f4 0x1420d35d0
namespace f4m_1420d35d0 {
struct Value;
struct Multiname;
struct VTable;
struct VM;
struct SlotInfo;

struct CheckResult
{
    CheckResult(bool r = false) : Result(r) {}
    CheckResult(const CheckResult& o) : Result(o.Result) {}
    operator bool() const { return Result; }
    bool Result;
};

struct SlotOut
{
    SlotOut() : Value(0) {}
    int Value;
};

struct Traits
{
    uint8_t pad0[0x90];
    Traits* pBase;
};

Traits* FUN_1420ae7f0(VM*, Value const*);
VTable* FUN_1420ae460(void*);
SlotInfo* FUN_14209a7c0(void*, void*, void*, void*, void*);
unsigned char* FUN_1420d2630(void*, SlotOut*, void*, void*, void*, void*);

CheckResult FUN_1420d35d0(VM& vm, Traits* ot, Value const& _this, Multiname const& mn, Value const& value)
{
    SlotOut out;
    if (ot == 0)
        ot = FUN_1420ae7f0(&vm, &_this);
    Traits* base = ot->pBase;
    if (base != 0)
    {
        unsigned __int64 index = 0;
        SlotInfo* slot = FUN_14209a7c0(&vm, base, (void *)(&mn), &index, 0);
        return CheckResult(slot != 0 && *FUN_1420d2630(slot, &out, &vm, (void *)(&value), (void *)(&_this), FUN_1420ae460(base)) != 0);
    }
    return CheckResult(false);
}
}   // namespace f4m_1420d35d0

// @f4 0x1420d36c0
namespace f4m_1420d36c0 {
extern const char DAT_142eb38b0[];
extern const char DAT_142d1a378[];

namespace Scaleform {
class RefCountVImpl { public: void Release() throw(); };
namespace GFx {
class Value;
class ASStringNode { public: void ReleaseNode() throw(); int pad[6]; int RefCount; };
class TextField { public: char pad[0xfc]; unsigned int Flags; bool SetTextValue(const char* text, bool html, bool flag) throw(); };
namespace AS3 {
template <int N> class RefCountBaseGC {
    void ReleaseInternal() const throw();
public:
    char pad[0x20];
    unsigned int RefCount;
    friend class Scaleform::GFx::Value;
};
class Traits {
public:
    char pad[0x70];
    unsigned char Flags;
    char pad2[7];
    int TraitsType;
};
class DisplayNode {
public:
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void vfn6();
    virtual void vfn7();
    virtual void vfn8();
    virtual void vfn9();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual void vfn16();
    virtual void vfn17();
    virtual void vfn18();
    virtual void vfn19();
    virtual void vfn20();
    virtual void vfn21();
    virtual void vfn22();
    virtual void vfn23();
    virtual void vfn24();
    virtual void vfn25();
    virtual void vfn26();
    virtual void vfn27();
    virtual void vfn28();
    virtual void vfn29();
    virtual void vfn30();
    virtual void vfn31();
    virtual void vfn32();
    virtual void vfn33();
    virtual void vfn34();
    virtual void vfn35();
    virtual void vfn36();
    virtual void vfn37();
    virtual void vfn38();
    virtual void vfn39();
    virtual void vfn40();
    virtual void vfn41();
    virtual void vfn42();
    virtual void vfn43();
    virtual void vfn44();
    virtual void vfn45();
    virtual void vfn46();
    virtual void vfn47();
    virtual void vfn48();
    virtual void vfn49();
    virtual void vfn50();
    virtual void vfn51();
    virtual void vfn52();
    virtual void vfn53();
    virtual void vfn54();
    virtual void vfn55();
    virtual void vfn56();
    virtual void vfn57();
    virtual void vfn58();
    virtual void vfn59();
    virtual void vfn60();
    virtual void vfn61();
    virtual void vfn62();
    virtual void vfn63();
    virtual void vfn64();
    virtual void vfn65();
    virtual void vfn66();
    virtual void vfn67();
    virtual void vfn68();
    virtual void vfn69();
    virtual void vfn70();
    virtual void vfn71();
    virtual void vfn72();
    virtual void vfn73();
    virtual void vfn74();
    virtual void vfn75();
    virtual void vfn76();
    virtual void vfn77();
    virtual void vfn78();
    virtual void vfn79();
    virtual void vfn80();
    virtual int GetKind();
};
class Object {
public:
    char pad[0x28];
    Traits* pTraits;
    char pad2[0x30];
    DisplayNode* pDispObj;
};
}

class Value {
public:
    class ObjectInterface;
    void* pObjectInterface;
    unsigned int Type;
    unsigned int pad;
    union { const char* pStr; void* pData; unsigned long long bits; } mValue;
    Value(const char* s) { pObjectInterface = 0; Type = 6; mValue.pStr = s; }
    ~Value()
    {
        if ((unsigned char)(Type >> 6) & 1) {
            switch ((int)(Type & 0x8f)) {
            case 6: {
                ASStringNode* n = (ASStringNode*)mValue.pData;
                if (--n->RefCount == 0) n->ReleaseNode();
                break;
            }
            case 7:
                ((RefCountVImpl*)((char*)mValue.pData - 0x18))->Release();
                break;
            case 8:
            case 9:
            case 10: {
                AS3::RefCountBaseGC<328>* o = (AS3::RefCountBaseGC<328>*)mValue.pData;
                if (o->RefCount & 0x3fffff) { --o->RefCount; o->ReleaseInternal(); }
                break;
            }
            case 11: {
                AS3::RefCountBaseGC<328>* o = (AS3::RefCountBaseGC<328>*)(mValue.bits & ~2ULL);
                if (o->RefCount & 0x3fffff) { --o->RefCount; o->ReleaseInternal(); }
                break;
            }
            }
        }
    }
};

class Value::ObjectInterface {
public:
    void* vtbl;
    void* pMovieRoot;
    bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj) throw();
    bool SetText(void* pdata, const char* ptext, bool reqHtml) throw();
};

// src: PC_PDB_2019 0x1420d36c0
bool Value::ObjectInterface::SetText(void* pdata, const char* ptext, bool reqHtml)
{
    AS3::Object* obj = (AS3::Object*)pdata;
    AS3::Traits* traits = obj->pTraits;
    unsigned char traitsFlags = traits->Flags;
    if ((unsigned int)(traits->TraitsType - 0x11) >= 0xc || !((unsigned char)~(unsigned char)(traitsFlags >> 5) & 1))
        return false;
    AS3::DisplayNode* node = obj->pDispObj;
    if (node->GetKind() != 4) {
        Value v(ptext);
        return SetMember(pdata, reqHtml ? DAT_142eb38b0 : DAT_142d1a378, v, true);
    }
    TextField* tf = (TextField*)node;
    bool isHtml = ((unsigned char)(tf->Flags >> 1) & 1) != 0;
    if (reqHtml) {
        if (!isHtml) tf->Flags |= 2;
    } else if (isHtml) {
        tf->Flags &= ~2u;
    }
    tf->SetTextValue(ptext, reqHtml, true);
    return true;
}
} }
}   // namespace f4m_1420d36c0

// @f4 0x1420d3840
namespace f4m_1420d3840 {
extern const char DAT_142eb38b0[];
extern const char DAT_142d1a378[];

namespace Scaleform {
class RefCountVImpl { public: void Release() throw(); };
namespace GFx {
class Value;
class ASStringNode { public: void ReleaseNode() throw(); int pad[6]; int RefCount; };
class TextField { public: void SetText(const wchar_t* text, bool html) throw(); };
namespace AS3 {
template <int N> class RefCountBaseGC {
    void ReleaseInternal() const throw();
public:
    char pad[0x20];
    unsigned int RefCount;
    friend class Scaleform::GFx::Value;
};
class Traits {
public:
    char pad[0x70];
    unsigned char Flags;
    char pad2[7];
    int TraitsType;
};
class DisplayNode {
public:
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void vfn6();
    virtual void vfn7();
    virtual void vfn8();
    virtual void vfn9();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual void vfn16();
    virtual void vfn17();
    virtual void vfn18();
    virtual void vfn19();
    virtual void vfn20();
    virtual void vfn21();
    virtual void vfn22();
    virtual void vfn23();
    virtual void vfn24();
    virtual void vfn25();
    virtual void vfn26();
    virtual void vfn27();
    virtual void vfn28();
    virtual void vfn29();
    virtual void vfn30();
    virtual void vfn31();
    virtual void vfn32();
    virtual void vfn33();
    virtual void vfn34();
    virtual void vfn35();
    virtual void vfn36();
    virtual void vfn37();
    virtual void vfn38();
    virtual void vfn39();
    virtual void vfn40();
    virtual void vfn41();
    virtual void vfn42();
    virtual void vfn43();
    virtual void vfn44();
    virtual void vfn45();
    virtual void vfn46();
    virtual void vfn47();
    virtual void vfn48();
    virtual void vfn49();
    virtual void vfn50();
    virtual void vfn51();
    virtual void vfn52();
    virtual void vfn53();
    virtual void vfn54();
    virtual void vfn55();
    virtual void vfn56();
    virtual void vfn57();
    virtual void vfn58();
    virtual void vfn59();
    virtual void vfn60();
    virtual void vfn61();
    virtual void vfn62();
    virtual void vfn63();
    virtual void vfn64();
    virtual void vfn65();
    virtual void vfn66();
    virtual void vfn67();
    virtual void vfn68();
    virtual void vfn69();
    virtual void vfn70();
    virtual void vfn71();
    virtual void vfn72();
    virtual void vfn73();
    virtual void vfn74();
    virtual void vfn75();
    virtual void vfn76();
    virtual void vfn77();
    virtual void vfn78();
    virtual void vfn79();
    virtual void vfn80();
    virtual int GetKind();
};
class Object {
public:
    char pad[0x28];
    Traits* pTraits;
    char pad2[0x30];
    DisplayNode* pDispObj;
};
}

class Value {
public:
    class ObjectInterface;
    void* pObjectInterface;
    unsigned int Type;
    unsigned int pad;
    union { const wchar_t* pWStr; void* pData; unsigned long long bits; } mValue;
    Value(const wchar_t* s) { pObjectInterface = 0; Type = 7; mValue.pWStr = s; }
    ~Value()
    {
        if ((unsigned char)(Type >> 6) & 1) {
            switch ((int)(Type & 0x8f)) {
            case 6: {
                ASStringNode* n = (ASStringNode*)mValue.pData;
                if (--n->RefCount == 0) n->ReleaseNode();
                break;
            }
            case 7:
                ((RefCountVImpl*)((char*)mValue.pData - 0x18))->Release();
                break;
            case 8:
            case 9:
            case 10: {
                AS3::RefCountBaseGC<328>* o = (AS3::RefCountBaseGC<328>*)mValue.pData;
                if (o->RefCount & 0x3fffff) { --o->RefCount; o->ReleaseInternal(); }
                break;
            }
            case 11: {
                AS3::RefCountBaseGC<328>* o = (AS3::RefCountBaseGC<328>*)(mValue.bits & ~2ULL);
                if (o->RefCount & 0x3fffff) { --o->RefCount; o->ReleaseInternal(); }
                break;
            }
            }
        }
    }
};

class Value::ObjectInterface {
public:
    void* vtbl;
    void* pMovieRoot;
    bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj) throw();
    bool SetText(void* pdata, const wchar_t* ptext, bool reqHtml) throw();
};

// src: PC_PDB_2019 0x1420d3840
bool Value::ObjectInterface::SetText(void* pdata, const wchar_t* ptext, bool reqHtml)
{
    AS3::Object* obj = (AS3::Object*)pdata;
    AS3::Traits* traits = obj->pTraits;
    unsigned char traitsFlags = traits->Flags;
    if ((unsigned int)(traits->TraitsType - 0x11) >= 0xc || !((unsigned char)~(unsigned char)(traitsFlags >> 5) & 1))
        return false;
    AS3::DisplayNode* node = obj->pDispObj;
    if (node->GetKind() != 4) {
        Value v(ptext);
        return SetMember(pdata, reqHtml ? DAT_142eb38b0 : DAT_142d1a378, v, true);
    }
    ((TextField*)node)->SetText(ptext, reqHtml);
    return true;
}
} }
}   // namespace f4m_1420d3840

// @f4 0x1420d3990
namespace f4m_1420d3990 {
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

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events
{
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

    class TextEvent : public Event
    {
    public:
        void SetText(const ASString& t);

        ASString Text;
    };

    // src: PC_PDB_2019 0x1420d3990
    void TextEvent::SetText(const ASString& t)
    {
        Text = t;
    }
} } } } }
}   // namespace f4m_1420d3990

// @f4 0x1420d3a80
namespace f4m_1420d3a80 {
namespace Scaleform {
struct MemoryHeap {
    virtual void pad00() = 0;
    virtual void pad08() = 0;
    virtual void pad10() = 0;
    virtual void pad18() = 0;
    virtual void pad20() = 0;
    virtual void pad28() = 0;
    virtual void pad30() = 0;
    virtual void pad38() = 0;
    virtual void pad40() = 0;
    virtual void pad48() = 0;
    virtual void pad50() = 0;
    virtual void pad58() = 0;
    virtual void Free(void* ptr) = 0;
};
}

extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct WeakProxy {
    unsigned int UseCount;
    void Release() {
        if (--UseCount == 0) {
            DAT_146577eb0->Free(this);
        }
    }
};

class Value {
public:
    enum KindType {
        kUndefined = 0,
        kUInt = 3,
        kNamespace = 10
    };

    struct VU {
        union {
            unsigned int VUInt;
            void* VPtr;
        };
        void* VPad;
    };

    unsigned int Flags;
    unsigned int pad04;
    WeakProxy* VWeak;
    VU value;

private:
    void ReleaseInternal();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return (Flags & 0x200) != 0; }

    void Release() {
        if (IsRefCounted()) {
            if (IsWeakRef()) {
                VWeak->Release();
                VWeak = 0;
                value.VPtr = 0;
                value.VPad = 0;
                Flags &= ~0x21Fu;
            } else {
                ReleaseInternal();
            }
        }
    }

    void SetUInt32(unsigned int v);
};

void Value::SetUInt32(unsigned int v) {
    Release();
    Flags = (Flags & ~0x1Fu) | kUInt;
    VU u;
    u.VUInt = v;
    value = u;
}

}
}
}
}   // namespace f4m_1420d3a80

// @f4 0x1420d3b00
namespace f4m_1420d3b00 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
public:
    unsigned long Flags;     // +0x00
    unsigned __int64 Bonus;  // +0x08

    union VU {
        VU(int v) : m_int(v) {}
        VU(unsigned v) : m_uint(v) {}
        VU(double v) : m_num(v) {}

        int m_int;
        unsigned int m_uint;
        double m_num;
        void* pV;
        unsigned char m_bytes[16];
    } value;   // +0x10

    void SetUInt32Unsafe(unsigned int v);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1420d3b00
void Scaleform::GFx::AS3::Value::SetUInt32Unsafe(unsigned int v)
{
    Flags = (Flags & ~0x1Cu) | 3u;
    value = v;
}
}   // namespace f4m_1420d3b00

// @f4 0x1420d3b30
namespace f4m_1420d3b30 {
struct RefCountedBlock_1420d3b30
{
    int32_t refCount;                 
};

struct MemoryManagerVtbl_1420d3b30;

struct MemoryManager_1420d3b30
{
    MemoryManagerVtbl_1420d3b30* vtbl; 
};

struct MemoryManagerVtbl_1420d3b30
{
    void* unk00;                      
    void* unk08;                      
    void* unk10;                      
    void* unk18;                      
    void* unk20;                      
    void* unk28;                      
    void* unk30;                      
    void* unk38;                      
    void* unk40;                      
    void* unk48;                      
    void* unk50;                      
    void* unk58;                      
    void (*unk60)(MemoryManager_1420d3b30* self, void* block); 
};

struct Object_1420d3b30
{
    uint32_t flags;                    
    RefCountedBlock_1420d3b30* block;  
    void* unk10;                       
    void* unk18;                       
};

extern MemoryManager_1420d3b30* DAT_146577eb0;

void FUN_1420c6890(Object_1420d3b30* object);

void FUN_1420d3b30(Object_1420d3b30* object)
{
    uint32_t flags = object->flags;
    int type = flags & 0x1f;
    if (type > 9)
    {
        if (((uint8_t)(flags >> 9) & 1) != 0)
        {
            RefCountedBlock_1420d3b30* block = object->block;
            if (--block->refCount == 0)
            {
                MemoryManager_1420d3b30* manager = DAT_146577eb0;
                manager->vtbl->unk60(manager, block);
            }
            object->block = 0;
            object->flags &= 0xfffffde0;
            object->unk10 = 0;
            object->unk18 = 0;
            return;
        }
        FUN_1420c6890(object);
    }
    object->flags &= 0xffffffe0;
}
}   // namespace f4m_1420d3b30

// @f4 0x1420d3be0
namespace f4m_1420d3be0 {
void FUN_1420d33c0(void*, int, void*);

void FUN_1420d3be0(void* apArg1, void* apArg2)
{
    FUN_1420d33c0(apArg1, 0, apArg2);
}
}   // namespace f4m_1420d3be0

// @f4 0x1420d3bf0
namespace f4m_1420d3bf0 {
namespace Scaleform {
    typedef unsigned __int64 UPInt;

    struct AllocInfo {
        unsigned StatId;
        AllocInfo(unsigned statId = 0) : StatId(statId) {}
    };

    class MemoryHeap {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void v7();
        virtual void v8();
        virtual void v9();
        virtual void v10();
        virtual void* Realloc(void* oldPtr, UPInt newSize);
        virtual void Free(void* ptr);
        virtual void v13();
        virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
    };
}

extern Scaleform::MemoryHeap* DAT_146577eb0; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
    class Memory {
    public:
        static void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo& info) { return DAT_146577eb0->AllocAutoHeap(thisPtr, size, &info); }
        static void Free(void* p) { DAT_146577eb0->Free(p); }
    };

    namespace GFx {
        class Movie;
        namespace Value { class ObjectInterface; }

        class ASUserData
        {
        public:
            virtual void v0();
            virtual void OnDestroy(Movie* pmovie, void* pobject);
            void SetLastObjectValue(Value::ObjectInterface* pobjIfc, void* pdata, bool isdobj);

            char pad08[0x10 - 8];
            Value::ObjectInterface* pLastObjectInterface;       // 0x10
        };

        class Movie
        {
        public:
            char pad00[0x38];
            Value::ObjectInterface* pObjectInterface;           // 0x38
        };

        namespace AS3 {
            class Object
            {
            public:
                struct UserDataHolder
                {
                    Movie* pMovieView;
                    ASUserData* pData;
                };

                void SetUserData(Movie* pmovieView, ASUserData* puserData, bool isdobj);

                char pad00[0x38];
                UserDataHolder* pUserDataHolder;                // 0x38
            };

            // src: PC_PDB_2019 0x1420d3bf0
            void Object::SetUserData(Movie* pmovieView, ASUserData* puserData, bool isdobj)
            {
                UserDataHolder* holder = pUserDataHolder;
                if (holder)
                {
                    if (holder->pData)
                    {
                        holder->pData->SetLastObjectValue(0, 0, false);
                        holder->pData->OnDestroy(holder->pMovieView, this);
                        holder->pData = 0;
                    }
                    if (pUserDataHolder)
                        Memory::Free(pUserDataHolder);
                }
                holder = (UserDataHolder*)Memory::AllocAutoHeap(this, sizeof(UserDataHolder), AllocInfo(0x151));
                if (holder)
                {
                    holder->pMovieView = pmovieView;
                    holder->pData = puserData;
                }
                pUserDataHolder = holder;
                if (puserData)
                    puserData->SetLastObjectValue(pmovieView->pObjectInterface, this, isdobj);
            }
        }
    }
}
}   // namespace f4m_1420d3bf0

// @f4 0x1420d3ce0
namespace f4m_1420d3ce0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class GASRefCountBase {
public:
    char reserved[0x20];
    uint32_t refCount;
};

class Value;

template <int N>
class RefCountBaseGC {
    friend class STPtr;
private:
    void ReleaseInternal() const;
};

class STPtr {
    GASRefCountBase* pObject;

    static GASRefCountBase* MakeAddr(const Value& v);

public:
    STPtr& SetValue(const Value& v);
};

STPtr& STPtr::SetValue(const Value& v) // src: PC_PDB_2019 0x1420d3ce0
{
    GASRefCountBase* const newPtr = MakeAddr(v);
    if (newPtr != pObject) {
        if (pObject) {
            uintptr_t base = (uintptr_t)pObject & ~(uintptr_t)6;
            if (base & 1) {
                const unsigned count = (unsigned)(uintptr_t)pObject & 6u;
                pObject = (GASRefCountBase*)(base + ((uintptr_t)count - 1));
            } else {
                GASRefCountBase* const obj = (GASRefCountBase*)base;
                const uint32_t count = obj->refCount;
                if ((count & 0x3fffffu) != 0) {
                    obj->refCount = count - 1;
                    ((RefCountBaseGC<328>*)obj)->ReleaseInternal();
                }
            }
        }
        pObject = newPtr;
        if (newPtr) {
            GASRefCountBase* const obj = (GASRefCountBase*)((uintptr_t)newPtr & ~(uintptr_t)7);
            obj->refCount = (obj->refCount + 1) & 0x8fbfffffu;
        }
    }
    return *this;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420d3ce0

// @f4 0x1420d3d60
namespace f4m_1420d3d60 {
// src: PC_PDB_2019 0x1420d3d60
// Scaleform::GFx::AS3::Instances::fl::GlobalObjectCPP::SetValueArray

namespace Scaleform { namespace GFx { namespace AS3 {

class AbsoluteIndex
{
public:
    __int64 Index;      // 0x00
};

class Value
{
public:
    void Assign(const Value& v);

private:
    unsigned long Flags;        // 0x00
    unsigned int m_bonusFlags;  // 0x04
    void* Bonus;                // 0x08
    struct VU
    {
        void* pFirst;           // 0x10
        void* pSecond;          // 0x18
    } value;
};

template <class T>
class ArrayLH
{
public:
    T& operator[](unsigned int index)
    {
        return m_data[index];
    }

private:
    T* m_data;          // 0x00
    int m_size;         // 0x08
    int m_capacity;     // 0x0C
};

namespace Instances { namespace fl {

class GlobalObjectCPP
{
public:
    void SetValueArray(AbsoluteIndex ind, const Value& v);

private:
    unsigned char m_state[0xB0];    // 0x00
    ArrayLH<Value> Values;          // 0xB0
};

void GlobalObjectCPP::SetValueArray(AbsoluteIndex ind, const Value& v)
{
    Values[static_cast<unsigned int>(ind.Index)].Assign(v);
}

} } // namespace Instances::fl

} } } // namespace Scaleform::GFx::AS3
}   // namespace f4m_1420d3d60
