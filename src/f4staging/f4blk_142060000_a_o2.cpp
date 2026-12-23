// src/f4staging/f4blk_142060000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14206a070
namespace f4m_14206a070 {
class HandleManager_142068630;

class Manager_14206a070
{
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

extern HandleManager_142068630* DAT_146577eb0;
extern const char DAT_142eaf3b8;
extern const char DAT_142eaf388;

void FUN_142085550(void* object, uint32_t arg2, uint32_t arg3, uint32_t arg4);
void FUN_14210ec90(void* arg);
void FUN_14210ead0(void* object);

struct TableEntry_14206a070
{
    int64_t key;                              
    uint64_t unk08;                           
    uint64_t unk10;                           
    uint64_t unk18;                           
};

struct Table_14206a070
{
    uint64_t unk00;                           
    uint64_t lastIndex;                       
    TableEntry_14206a070 entries[1];          
};

struct TableRef_14206a070
{
    Table_14206a070* table;                   

    void ClearKeys()
    {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index)
        {
            if (table->entries[index].key != -2)
                table->entries[index].key = -2;
        }
    }

    void Release()
    {
        if (table)
            (*reinterpret_cast<Manager_14206a070**>(&DAT_146577eb0))->unk60(table);
        table = 0;
    }
};

struct Object_14206a070
{
    const void* vtable;                       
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
    const void* secondVtable;                 
    uint64_t unk60;                           
    uint64_t unk68;                           
    uint64_t unk70;                           
    uint64_t unk78;                           
    uint64_t unk80;                           
    TableRef_14206a070 first;                 
    uint32_t unk90;                           
    uint8_t flags;                            
    uint8_t unk95;                            
    uint8_t unk96;                            
    uint8_t unk97;                            
    void* subObject;                          
};

void FUN_14206a070(Object_14206a070* object)
{
    object->flags |= 0x20;
    object->vtable = &DAT_142eaf3b8;
    FUN_142085550(object, 2, 0, 0);

    if (object->subObject)
        FUN_14210ec90(object->subObject);

    if (object->first.table)
    {
        object->first.ClearKeys();
        object->first.Release();
    }

    object->secondVtable = &DAT_142eaf388;
    FUN_14210ead0(object);
}
}   // namespace f4m_14206a070

// @f4 0x14206a120
namespace f4m_14206a120 {
class MemoryHeap {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void Free(void* memory);
};

extern MemoryHeap* DAT_146577eb0;

struct RefCounted {
    int32_t refCount;
};

struct Value {
    void FUN_1420c6890();
    void FUN_14206a120();

    uint32_t flags;
    uint32_t pad04;
    RefCounted* object;
    void* p10;
    void* p18;
};

// Releases the value's payload.
void Value::FUN_14206a120() {
    uint32_t bits = flags;
    int32_t kind = bits & 0x1f;
    if (kind > 9) {
        bool isShared = ((bits >> 9) & 1) != 0;
        if (isShared) {
            RefCounted* shared = object;
            if (--shared->refCount == 0) {
                DAT_146577eb0->Free(shared);
            }
            object = 0;
            flags &= 0xfffffde0;
            p10 = 0;
            p18 = 0;
        } else {
            FUN_1420c6890();
        }
    }
}
}   // namespace f4m_14206a120

// @f4 0x14206a180
namespace f4m_14206a180 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18;
    void FUN_14206a180();
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    unsigned int m0;
    uint8_t pad4[0x4];
    Object4* m8;
    void* m10;
    void* m18;
};

struct Object4
{
    int m0;
};

struct Object5
{
    virtual void vf0();
    virtual void vf2();
    virtual void vf1();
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

extern Object5* DAT_146577eb0;
void FUN_1420c6890(void*);

void Object::FUN_14206a180()
{
    Object2* value = this->m18;
    int count;
    count = 2;
    void* value11;
    do
    {
        value11 = value->m0;
        count--;
        if (((int)(0x1f & value->m0->m0)) > 9)
        {
            void* __restrict value10;
            if (0 != (((uint8_t)(value->m0->m0 >> 9) & 1)))
            {
                Object3* value3 = value->m0;
                void* value6;
                value6 = value->m0->m8;
                if (--value->m0->m8->m0 == 0)
                {
                    DAT_146577eb0->vf12(value6);
                }
                value3->m0 &= -0x220;
                value3->m8 = 0;
                value3->m10 = 0;
                value10 = value3;
                value3->m18 = 0;
            }
            else
            {
                FUN_1420c6890(value->m0);
                value10 = (value->m0);
            }
            value11 = value10;
        }
        (*(__int64*)&value->m0) += -0x20;
    } while (0 != (count));
}
}   // namespace f4m_14206a180

// @f4 0x14206ace0
namespace f4m_14206ace0 {
struct Member18
{
	char data[0x18];
};

struct Member30
{
	char data[0x8];
};

struct Object
{
	char pad00[0x18];
	Member18 k18;
	Member30 k30;
};
void FUN_1420674f0(void* apThis);
void FUN_1420672e0(void* apThis);
void FUN_14210ead0(Object* apThis);

void FUN_14206ace0(Object* apThis)
{
	FUN_1420674f0(&apThis->k30);
	FUN_1420672e0(&apThis->k18);
	FUN_14210ead0(apThis);
}
}   // namespace f4m_14206ace0

// @f4 0x14206ad10
namespace f4m_14206ad10 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kInt = 2, kUInt = 3, kNumber = 4 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        VU() {}
        VU(int32_t value) : VInt(value) {}

        int32_t VInt;
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    void SetKind(uint32_t kind) { flags = (flags & ~kKindMask) | kind; }

    void SetSInt32(int32_t v)
    {
        SetKind(kInt);
        value = VU(v);
    }

    uint32_t flags;  // src: reasoned (the value is at +0x10)
    void* bonus;
    VU value;
};

// The ActionScript 3 virtual machine.  src: RTTI
class VM {
public:
    bool IsException() const { return exceptionPending; }

    uint8_t pad000[0xA8];
    bool exceptionPending;  // src: reasoned (tested before the call)
};

// The script result of a native method and the native value it is set from when the holder goes away.
// src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    ~UnboxArgV0();

    VM& vm;
    Value& result;
    R r;
};

template <class R>
UnboxArgV0<R>::~UnboxArgV0()
{
    if (!vm.IsException()) {
        Value& value = result;
        value.SetSInt32(r);
    }
}

// The holder's destructor.  src: modding community (Buffout 4 PDB)
template UnboxArgV0<long>::~UnboxArgV0();

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_14206ad10

// @f4 0x14206ad50
namespace f4m_14206ad50 {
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

    bool IsNull() const {
        return pNode == reinterpret_cast<ASStringNode*>(&pNode->pManager->NullStringNode);
    }

    ~ASString() {
        pNode->Release();
    }
};

namespace AS3 {

struct VM {
    char pad00[0xA8];
    bool Exception;
};

class Value {
public:
    enum KindType {
        kString = 10,
        kObject = 12
    };

    struct VU {
        ASStringNode* VStr;
        void* VObj2;
    };

    union {
        unsigned int Flags;
        struct {
            unsigned int Kind : 5;
        } bf;
    };
    unsigned int pad04;
    void* VWeak;
    VU value;

    void SetNull() {
        bf.Kind = kObject;
        VU vu;
        vu.VStr = 0;
        value = vu;
    }

    void SetString(const ASString& s) {
        if (s.IsNull()) {
            SetNull();
        } else {
            bf.Kind = kString;
            VU vu;
            vu.VStr = s.pNode;
            value = vu;
            value.VStr->AddRef();
        }
    }
};

struct StringResult {
    VM* pVM;
    Value* pResult;
    ASString Str;

    ~StringResult();
};

StringResult::~StringResult() {
    if (!pVM->Exception) {
        pResult->SetString(Str);
    }
}

}
}
}
}   // namespace f4m_14206ad50

// @f4 0x14206ae10
namespace f4m_14206ae10 {
struct Object;

struct Object
{
	char* p0;
	char pad08[0x10];
	unsigned __int64 u18;
};

extern char DAT_142eaff90[];
void FUN_14210ec90(unsigned __int64);
void FUN_14210ead0(Object*);

void FUN_14206ae10(Object* apThis)
{
	apThis->p0 = DAT_142eaff90;
	unsigned __int64 v0 = apThis->u18;
	if (v0)
	{
	FUN_14210ec90(v0);
	}
	FUN_14210ead0(apThis);
}
}   // namespace f4m_14206ae10

// @f4 0x14206ae60
namespace f4m_14206ae60 {
struct ScriptObject;
struct ScriptReference;
extern void FUN_1420c6790(ScriptReference*);
extern void FUN_14206e5c0(ScriptObject*);

struct ScriptReference {
    unsigned& ReferenceFlags() {
        return *reinterpret_cast<unsigned*>(reinterpret_cast<char*>(this) + 0x20);
    }
};

inline ScriptReference*& Property(ScriptObject* object, size_t index)
{
    return *reinterpret_cast<ScriptReference**>(reinterpret_cast<char*>(object) + 0x2d8 + index * sizeof(ScriptReference*));
}

static inline void ReleaseProperty(ScriptReference*& property)
{
    ScriptReference* reference = property;
    if (reference) {
        uintptr_t tagged = reinterpret_cast<uintptr_t>(reference);
        if (tagged & 1)
            property = reinterpret_cast<ScriptReference*>(tagged - 1);
        else if (reference->ReferenceFlags() & 0x3fffff) {
            --reference->ReferenceFlags();
            FUN_1420c6790(reference);
        }
    }
}

void FUN_14206ae60(ScriptObject* object)
{
    ReleaseProperty(Property(object, 28));
    ReleaseProperty(Property(object, 27));
    ReleaseProperty(Property(object, 26));
    ReleaseProperty(Property(object, 25));
    ReleaseProperty(Property(object, 24));
    ReleaseProperty(Property(object, 23));
    ReleaseProperty(Property(object, 22));
    ReleaseProperty(Property(object, 21));
    ReleaseProperty(Property(object, 20));
    ReleaseProperty(Property(object, 19));
    ReleaseProperty(Property(object, 18));
    ReleaseProperty(Property(object, 17));
    ReleaseProperty(Property(object, 16));
    ReleaseProperty(Property(object, 15));
    ReleaseProperty(Property(object, 14));
    ReleaseProperty(Property(object, 13));
    ReleaseProperty(Property(object, 12));
    ReleaseProperty(Property(object, 11));
    ReleaseProperty(Property(object, 10));
    ReleaseProperty(Property(object, 9));
    ReleaseProperty(Property(object, 8));
    ReleaseProperty(Property(object, 7));
    ReleaseProperty(Property(object, 6));
    ReleaseProperty(Property(object, 5));
    ReleaseProperty(Property(object, 4));
    ReleaseProperty(Property(object, 3));
    ReleaseProperty(Property(object, 2));
    ReleaseProperty(Property(object, 1));
    ReleaseProperty(Property(object, 0));
    FUN_14206e5c0(object);
}
}   // namespace f4m_14206ae60
