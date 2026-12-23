// src/f4staging/f4blk_141a40000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141a4b010
namespace f4m_141a4b010 {
// src: PC_PDB_2019 0x141a4b010
namespace hkbInternal {
struct hksInstruction { unsigned int code; };
namespace hks {
struct Node { hksInstruction buf[256]; hksInstruction* data; Node* next; };
struct Vec {
  void* m_state;
  char pad[0x418];
  Node* m_firstNode;
  Node* m_currentNode;
  char pad3[0x10];
  unsigned int m_size;
};
hksInstruction& FUN_141a4b010(const Vec* self, unsigned int index)
{
  unsigned int blk = index >> 8;
  unsigned int idx = index & 0xff;
  if ((self->m_size >> 8) == blk)
    return self->m_currentNode->data[idx];
  Node* n = self->m_firstNode;
  if (blk) {
    unsigned long long i = blk;
    do { n = n->next; } while (--i);
  }
  return n->data[idx];
}
}
}
}   // namespace f4m_141a4b010

// @f4 0x141a4b070
namespace f4m_141a4b070 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class FunctionGenerationState
{
public:
    uint8_t unknown000[0x1e10];
};

struct DynamicVector
{
    uint8_t unknown000[0x7840];
    FunctionGenerationState* data;
    DynamicVector* next;
    uint8_t unknown850[0x10];
    DynamicVector* firstPage;
    DynamicVector* inlinePage;
    uint8_t unknown870[0x10];
    uint32_t count;
};

FunctionGenerationState& FUN_141a4b070(const DynamicVector* object, uint32_t index)
{
    uint32_t pageIndex = index >> 2;
    uint32_t elementIndex = index & 3;
    if ((object->count >> 2) == pageIndex)
    {
        DynamicVector* page = object->inlinePage;
        return page->data[elementIndex];
    }
    DynamicVector* page = object->firstPage;
    if (pageIndex != 0)
    {
        uint64_t remaining = pageIndex;
        do
        {
            page = page->next;
        } while (--remaining != 0);
    }
    return page->data[elementIndex];
}
}   // namespace f4m_141a4b070

// @f4 0x141a4b0d0
namespace f4m_141a4b0d0 {
// src: PC_PDB_2019 0x141a4b0d0
// Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp: element access of the chunked vector. Elements live in
// nodes of NodeSize items; the current (last) node is reached directly, others by walking from the first node.

namespace hkbInternal
{
    struct lua_State;
    enum HksObjectType { };

namespace hks
{
    struct StructProto;

    template <typename T, unsigned int NodeSize, unsigned int Growth>
    class HksDynamicVector
    {
    public:
        struct Node
        {
            T m_storage[NodeSize];      // 0x000
            T* m_data;                  // 0x180
            Node* m_next;               // 0x188
            Node* m_prev;               // 0x190
        };

        T& operator[](unsigned int index) const;

        lua_State* m_state;             // 0x000
        Node m_stackNode;               // 0x008
        Node* m_firstNode;              // 0x1a0
        Node* m_currentNode;            // 0x1a8
        T* m_bufferCurrentPlace;        // 0x1b0
        T* m_bufferNextPlace;           // 0x1b8
        unsigned int m_size;            // 0x1c0
        unsigned int m_storageSize;     // 0x1c4
    };

    template <typename T, unsigned int NodeSize, unsigned int Growth>
    T& HksDynamicVector<T, NodeSize, Growth>::operator[](unsigned int index) const
    {
        unsigned int nodeIndex = index / NodeSize;
        unsigned int offset = index % NodeSize;
        if (m_size / NodeSize == nodeIndex)
        {
            return m_currentNode->m_data[offset];
        }
        Node* node = m_firstNode;
        for (unsigned int i = 0; i < nodeIndex; ++i)
        {
            node = node->m_next;
        }
        return node->m_data[offset];
    }

    class CodeGenerator
    {
    public:
        class FunctionGenerationState
        {
        public:
            class TypeInfo
            {
            public:
                HksObjectType m_type;           // 0x00
                const StructProto* m_proto;     // 0x08
                int m_isStaticType;             // 0x10
            };
        };
    };

    template class HksDynamicVector<CodeGenerator::FunctionGenerationState::TypeInfo, 16, 2>;
}
}
}   // namespace f4m_141a4b0d0

// @f4 0x141a4b130
namespace f4m_141a4b130 {
int64_t FUN_141a4b130(int64_t argument1,uint64_t argument2)
{
  return *(int64_t *)(argument1 + 0x168) + (argument2 & 0xffffffff) * 0x18;
}
}   // namespace f4m_141a4b130

// @f4 0x141a4b150
namespace f4m_141a4b150 {
struct Obj_141a4b150
{
    char pad[120];
    unsigned char f;
    unsigned char FUN_141a4b150();
};

unsigned char Obj_141a4b150::FUN_141a4b150()
{
    return f;
}
}   // namespace f4m_141a4b150

// @f4 0x141a4b160
namespace f4m_141a4b160 {
// src: PC_PDB_2019 0x141a4b160
// hkbInternal::hks::`anonymous namespace'::SafePattern::operator enum hkbInternal::hks::state_type
// The pattern keeps a pointer to its runtime state record; the record's first byte is the state.

namespace hkbInternal {
namespace hks {
namespace {

enum state_type : unsigned char {
    STATE_INVALID = 0,
    STATE_ACTIVE,
    STATE_INACTIVE,
};

struct PatternState {
    state_type state;   // +0x00
};

class SafePattern {
public:
    PatternState* m_pState;   // +0x00

    operator state_type();
};

SafePattern::operator state_type()
{
    return m_pState->state;
}

} // namespace
} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a4b160

// @f4 0x141a4b170
namespace f4m_141a4b170 {
struct Cursor_141a4b170 {
    uint8_t* begin;
    uint8_t* limit;
};

uint8_t FUN_141a4b170(Cursor_141a4b170* cursor)
{
    uint8_t result = 0;
    uint8_t* p = cursor->begin;
    if (p <= cursor->limit)
        result = *p;
    return result;
}
}   // namespace f4m_141a4b170

// @f4 0x141a4b180
namespace f4m_141a4b180 {
void FUN_141a4be20(void*);

void* FUN_141a4b180(void* apArg1)
{
    FUN_141a4be20(apArg1);
    return apArg1;
}
}   // namespace f4m_141a4b180

// @f4 0x141a4b1b0
namespace f4m_141a4b1b0 {
// src: PC_PDB_2019 0x141a4b1b0

namespace hkbInternal { namespace LuaPlus {

class LuaObject;
class LuaState { public: int LessThan(const LuaObject&, const LuaObject&); };
class LuaObject {
public:
    LuaState* state;
    unsigned int tag;
    unsigned char storage[28];

    unsigned int RawType() const { return tag & 15; }
    unsigned int Type() const {
        const unsigned int type = RawType();
        if (type == 9 || type == 10) return 6;
        return type;
    }
    bool IsNumber() const { return Type() == 3; }
    bool IsString() const { return Type() == 4; }
    bool IsWString() const { return Type() == 9; }
    bool operator<(const LuaObject& other) const {
        return state->LessThan(*this, other) != 0;
    }
};
struct KeyValue { LuaObject key, value; bool operator<(const KeyValue&) const; };

bool KeyValue::operator<(const KeyValue& right) const
{
    if (key.Type() == right.key.Type())
        return key < right.key;
    if (key.IsNumber())
        return true;
    if (key.IsString())
    {
        if (right.key.IsWString() || right.key.IsNumber())
            return false;
        return true;
    }
    return false;
}
} }
}   // namespace f4m_141a4b1b0

// @f4 0x141a4b230
namespace f4m_141a4b230 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

int FUN_141a14e60(void*, void*, void*);

bool FUN_141a4b230(Object* apArg1, void* apArg2)
{
    return ((FUN_141a14e60(apArg1->m0, apArg1, apArg2)) != 0);
}
}   // namespace f4m_141a4b230

// @f4 0x141a4b250
namespace f4m_141a4b250 {
namespace hkbInternal {
namespace LuaPlus {

struct LuaObject
{
    char pad[0x28];
    ~LuaObject();
};

}
}

void FreeDefaultAlignedAllocation(void* ptr);

struct Target
{
    char pad0[0x10];
    hkbInternal::LuaPlus::LuaObject m10;
    hkbInternal::LuaPlus::LuaObject m38;
};

void* FUN_141a4b250(Target* aObject, int aFlag)
{
    hkbInternal::LuaPlus::LuaObject* object38 = &aObject->m38;
    hkbInternal::LuaPlus::LuaObject* object10 = &aObject->m10;
    object38->~LuaObject();
    object10->~LuaObject();
    if (aFlag & 1)
        FreeDefaultAlignedAllocation(aObject);
    return aObject;
}
}   // namespace f4m_141a4b250

// @f4 0x141a4b2a0
namespace f4m_141a4b2a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142df8fb8[];
void FUN_140003110(void*);
void FUN_141a34760(Object*, int);

void* FUN_141a4b2a0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142df8fb8;
    FUN_141a34760(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_141a4b2a0

// @f4 0x141a4b2e0
namespace f4m_141a4b2e0 {
void FUN_140003110(void*);
void FUN_141a223c0(void*, int);

void* FUN_141a4b2e0(void* apArg1, int apArg2)
{
    FUN_141a223c0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_141a4b2e0

// @f4 0x141a4b310
namespace f4m_141a4b310 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
    uint8_t pad38[0x20];
    unsigned char m58; // +0x58
    uint8_t pad59[0x8f];
    unsigned char me8; // +0xe8
    uint8_t pade9[0x931f];
    unsigned char m9408; // +0x9408
};

extern unsigned char DAT_142df7628[];
void FUN_140003110(void*);
void FUN_141a1e600(void*);
void FUN_141a223c0(void*);
void FUN_141a2c2b0(void*, int);

void* FUN_141a4b310(Object* apArg1, int apArg2)
{
    FUN_141a2c2b0(&apArg1->m9408, apArg2);
    FUN_141a223c0(&apArg1->me8);
    FUN_141a1e600(&apArg1->m58);
    apArg1->m30 = DAT_142df7628;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_141a4b310

// @f4 0x141a4b370
namespace f4m_141a4b370 {
void FUN_140003110(void *object);

extern void *DAT_142df6cc8;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *FUN_141a4b370(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_142df6cc8;
    if (flags & 1)
        FUN_140003110(object);
    return object;
}
}   // namespace f4m_141a4b370

// @f4 0x141a4b3a0
namespace f4m_141a4b3a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142df7628[];
void FUN_140003110(Object*, unsigned char);

void* FUN_141a4b3a0(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142df7628;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_141a4b3a0

// @f4 0x141a4b3d0
namespace f4m_141a4b3d0 {
void FUN_140003110(void*);
void FUN_141a122e0(void*, int);

void* FUN_141a4b3d0(void* apArg1, int apArg2)
{
    FUN_141a122e0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_141a4b3d0

// @f4 0x141a4b400
namespace f4m_141a4b400 {
void FUN_140003110(void*);
void FUN_141a4a9e0(void*, int);

void* FUN_141a4b400(void* apArg1, int apArg2)
{
    FUN_141a4a9e0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_141a4b400

// @f4 0x141a4b430
namespace f4m_141a4b430 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142df8b78[];
void FUN_140003110(Object*, unsigned char);

void* FUN_141a4b430(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142df8b78;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_141a4b430

// @f4 0x141a4b460
namespace f4m_141a4b460 {
void FUN_140003110(void*);
void FUN_141a26a80(void*, int);

void* FUN_141a4b460(void* apArg1, int apArg2)
{
    FUN_141a26a80(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_141a4b460

// @f4 0x141a4b490
namespace f4m_141a4b490 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142df8b78[];
void FUN_140003110(Object*, unsigned char);

void* FUN_141a4b490(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142df8b78;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_141a4b490

// @f4 0x141a4b4c0
namespace f4m_141a4b4c0 {
void FUN_140003110(void*);
void FUN_141a36070(void*, int);

void* FUN_141a4b4c0(void* apArg1, int apArg2)
{
    FUN_141a36070(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_141a4b4c0

// @f4 0x141a4b4f0
namespace f4m_141a4b4f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142df8b78[];
void FUN_140003110(Object*, unsigned char);

void* FUN_141a4b4f0(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142df8b78;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_141a4b4f0

// @f4 0x141a4b520
namespace f4m_141a4b520 {
void FUN_140003110(void*);
void FUN_141a170a0(void*, int);

void* FUN_141a4b520(void* apArg1, int apArg2)
{
    FUN_141a170a0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_141a4b520

// @f4 0x141a4b550
namespace f4m_141a4b550 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142df8fb8[];
void FUN_140003110(void*);
void FUN_141a34760(Object*, int);

void* FUN_141a4b550(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142df8fb8;
    FUN_141a34760(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_141a4b550

// @f4 0x141a4b590
namespace f4m_141a4b590 {
void FUN_140003110(void*);
void FUN_141a2c2b0(void*, int);

void* FUN_141a4b590(void* apArg1, int apArg2)
{
    FUN_141a2c2b0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_141a4b590

// @f4 0x141a4b5c0
namespace f4m_141a4b5c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142df7628[];
void FUN_140003110(Object*, unsigned char);

void* FUN_141a4b5c0(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142df7628;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_141a4b5c0

// @f4 0x141a4b5f0
namespace f4m_141a4b5f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142df8fb8[];
void FUN_140003110(void*);
void FUN_141a34760(Object*, int);

void* FUN_141a4b5f0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142df8fb8;
    FUN_141a34760(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_141a4b5f0

// @f4 0x141a4b630
namespace f4m_141a4b630 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142df7628[];
void FUN_140003110(Object*, unsigned char);

void* FUN_141a4b630(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142df7628;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_141a4b630

// @f4 0x141a4b660
namespace f4m_141a4b660 {
void FUN_140003110(void*);
void FUN_141a4a1f0(void*, int);

void* FUN_141a4b660(void* apArg1, int apArg2)
{
    FUN_141a4a1f0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_141a4b660

// @f4 0x141a4b690
namespace f4m_141a4b690 {
void FUN_140003110(void*);
void FUN_141a4aba0(void*, int);

void* FUN_141a4b690(void* apArg1, int apArg2)
{
    FUN_141a4aba0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_141a4b690

// @f4 0x141a4b6c0
namespace f4m_141a4b6c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142df8fb8[];
void FUN_140003110(void*);
void FUN_141a34760(Object*, int);

void* FUN_141a4b6c0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142df8fb8;
    FUN_141a34760(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_141a4b6c0

// @f4 0x141a4b700
namespace f4m_141a4b700 {
void FUN_140003110(void*);
void FUN_141a142d0(void*, int);

void* FUN_141a4b700(void* apArg1, int apArg2)
{
    FUN_141a142d0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_141a4b700

// @f4 0x141a4b730
namespace f4m_141a4b730 {
void FUN_140003110(void*);
void FUN_141a142d0(void*, int);

void* FUN_141a4b730(void* apArg1, int apArg2)
{
    FUN_141a142d0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_141a4b730

// @f4 0x141a4b8b0
namespace f4m_141a4b8b0 {
extern void FUN_141a03300(uint64_t, uint64_t, uint64_t);

int64_t * FUN_141a4b8b0(int64_t argument1,int64_t *argument2,uint32_t argument3,uint32_t argument4)
{
  int64_t value1;

  FUN_141a03300((uint64_t)(argument1), (uint64_t)(argument3), (uint64_t)(argument4));
  value1 = *(int64_t *)(argument1 + 0x48);
  *argument2 = argument1;
  *(int *)(argument2 + 1) = (int)((value1 - *(int64_t *)(argument1 + 0x50)) >> 4);
  return argument2;
}
}   // namespace f4m_141a4b8b0

// @f4 0x141a4b9d0
namespace f4m_141a4b9d0 {
namespace hkbInternal
{
    struct HksObject
    {
        uint32_t m_Type;
        uint32_t m_Pad;
        uint32_t m_Value;
        uint32_t m_Pad2;
    };
    struct LuaState;
    namespace LuaPlus
    {
        class LuaObject
        {
        public:
            LuaState* m_state;
            HksObject m_object;
            LuaObject* m_next;
            LuaObject* m_prev;
            bool GetBoolean() const;
        };
    }
}

// src: PC_PDB_2019 0x141a4b9d0
bool hkbInternal::LuaPlus::LuaObject::GetBoolean() const
{
    unsigned int t = m_object.m_Type & 0xFu;
    return !!(t ? (t != 1 || m_object.m_Value != 0) : 0);
}
}   // namespace f4m_141a4b9d0

// @f4 0x141a4ba00
namespace f4m_141a4ba00 {
// src: PC_PDB_2019 0x141a4ba00  
struct FUN_141a4ba00
{
    void* ptr;                // 0x00
    void* getPtr() const;
};

void* FUN_141a4ba00::getPtr() const
{
    return ptr;
}
}   // namespace f4m_141a4ba00

// @f4 0x141a4ba10
namespace f4m_141a4ba10 {
// src: PC_PDB_2019 0x141a4ba10  hkbInternal::lua_State* hkbInternal::LuaPlus::LuaState::GetCState() const
struct FUN_141a4ba10
{
    FUN_141a4ba10();
};

FUN_141a4ba10::FUN_141a4ba10()
{
}
}   // namespace f4m_141a4ba10

// @f4 0x141a4ba20
namespace f4m_141a4ba20 {
struct ErrorContext_141a4ba20
{
    void* unk00;      
    int32_t code;     
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct ErrorSource_141a4ba20
{
    void* unk00;
    int32_t code;     
};

void FUN_141a15b60(ErrorContext_141a4ba20* context, ErrorSource_141a4ba20* source);
void FUN_141a15d70(ErrorContext_141a4ba20* context, void* target, void* arg);
void FUN_141a15c50(ErrorContext_141a4ba20* context);

void* FUN_141a4ba20(void* target, void* arg, void* extra)
{
    ErrorSource_141a4ba20 source;
    source.unk00 = target;
    source.code = -10002;

    ErrorContext_141a4ba20 context;
    FUN_141a15b60(&context, &source);
    FUN_141a15d70(&context, arg, extra);
    FUN_141a15c50(&context);

    return arg;
}
}   // namespace f4m_141a4ba20

// @f4 0x141a4ba80
namespace f4m_141a4ba80 {
struct StackObj20
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

void FUN_141a15b60(void*, void*);

void* FUN_141a4ba80(void* apArg1, void* apArg2)
{
    StackObj20 tmp;
    tmp.m0 = apArg1;
    tmp.m8 = 0xffffd8ee;
    FUN_141a15b60(apArg2, &tmp);
    return apArg2;
}
}   // namespace f4m_141a4ba80

// @f4 0x141a4bba0
namespace f4m_141a4bba0 {
extern void FUN_141a05f20(uint64_t, uint64_t, uint64_t);

void FUN_141a4bba0(int64_t argument1,uint64_t argument2,uint32_t argument3)
{
  FUN_141a05f20((uint64_t)(argument1), (uint64_t)(0x200), (uint64_t)(argument2));
  *(uint32_t *)(argument1 + 0x420) = argument3;
  *(uint8_t *)(argument1 + 0x200) = 0;
  *(uint64_t *)(argument1 + 0x400) = 0;
  *(uint64_t *)(argument1 + 0x408) = 0;
  *(uint64_t *)(argument1 + 0x410) = 0;
  *(uint64_t *)(argument1 + 0x418) = 0;
  *(uint64_t *)(argument1 + 0x424) = 0;
  *(uint32_t *)(argument1 + 0x42c) = 2;
  return;
}
}   // namespace f4m_141a4bba0

// @f4 0x141a4bdd0
namespace f4m_141a4bdd0 {
// src: PC_PDB_2019 0x141a4bdd0
//
// hkbInternal::MakeString: wrap an interned script string in the tagged value the
// script VM passes around, and hand that value back.

namespace hkbInternal
{
	namespace hks
	{
		// Header every chunk of the script heap starts with.
		class GenericChunkHeader
		{
		public:
			void* m_pChunk;      // +0x00
		};

		// An interned string: its length bits, a hash and the characters.
		class InternString : public GenericChunkHeader
		{
		public:
			unsigned long long m_lengthbits;   // +0x08
			unsigned int       m_hash;         // +0x10
			char               m_data[30];     // +0x14
		};
	}

	// The value part of a script object: whichever of these the tag selects.
	union HksValue
	{
		void*              m_pObject;
		hks::InternString* m_pString;
		int                m_int;
		double             m_real;
	};

	// A tagged script value.
	struct HksObject
	{
		unsigned int t;   // +0x00
		HksValue     v;   // +0x08
	};

	HksObject MakeString(hks::InternString* str);
}

hkbInternal::HksObject hkbInternal::MakeString(hks::InternString* str)
{
	// The tag the VM uses for a string value.
	enum { HKS_TYPE_STRING = 4 };

	HksObject obj;
	obj.t = HKS_TYPE_STRING;
	obj.v.m_pString = str;
	HksObject copy = obj;
	return copy;
}
}   // namespace f4m_141a4bdd0

// @f4 0x141a4bdf0
namespace f4m_141a4bdf0 {
struct Object;

struct Object
{
    uint8_t pad0[0x420];
    int m420; // +0x420
};

unsigned char FUN_141a10f10(Object*, void*, int);

bool FUN_141a4bdf0(Object* apArg1, void* apArg2, int apArg3)
{
    if (apArg3 != apArg1->m420)
    {
        return 0;
    }
    return ((FUN_141a10f10(apArg1, apArg2, apArg3)) != 0);
}
}   // namespace f4m_141a4bdf0
