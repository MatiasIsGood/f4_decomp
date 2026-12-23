// src/f4staging/f4blk_141a50000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x141a50020
namespace f4m_141a50020 {
struct Node_141a50020
{
    uint8_t unk00[0x440];        
    Node_141a50020* unk440;      
    uint8_t unk448[0x18];        
    Node_141a50020* unk460;      
    uint8_t unk468[8];           
    void* unk470;                
};

struct Result_141a50020
{
    Node_141a50020* unk00;       
    Node_141a50020* unk08;       
    Node_141a50020* unk10;       
    uint32_t unk18;              
};

Result_141a50020* FUN_141a50020(Node_141a50020* __restrict node, Result_141a50020* result)
{
    result->unk00 = node;
    if (node->unk470 != 0)
    {
        Node_141a50020* parent = node->unk460;
        result->unk08 = parent;
        result->unk10 = parent->unk440;
        result->unk18 = 0;
    }
    else
    {
        result->unk08 = 0;
        result->unk10 = 0;
        result->unk18 = 0;
    }
    return result;
}
}   // namespace f4m_141a50020

// @f4 0x141a50060
namespace f4m_141a50060 {
struct Node_141a50060
{
    uint8_t unk00[0x1c0];        
    void* unk1c0;                
    uint8_t unk1c8[0x18];        
    Node_141a50060* unk1e0;      
    uint8_t unk1e8[8];           
    void* unk1f0;                
};

struct Result_141a50060
{
    Node_141a50060* unk00;       
    Node_141a50060* unk08;       
    void* unk10;                 
    uint32_t unk18;              
};

Result_141a50060* FUN_141a50060(Node_141a50060* node, Result_141a50060* result)
{
    if (node->unk1f0 != 0)
    {
        result->unk00 = node;
        Node_141a50060* parent = node->unk1e0;
        result->unk08 = parent;
        result->unk10 = parent->unk1c0;
        result->unk18 = 0;
    }
    else
    {
        result->unk00 = node;
        result->unk08 = 0;
        result->unk10 = 0;
        result->unk18 = 0;
    }

    return result;
}
}   // namespace f4m_141a50060

// @f4 0x141a500a0
namespace f4m_141a500a0 {
struct Owner_141a500a0
{
    uint8_t unk00[0x380];      
    void* unk380;              
    uint8_t unk388[0x18];      
    void* unk3a0;              
    uint8_t unk3a8[8];         
    void* unk3b0;              
};

struct Result_141a500a0
{
    Owner_141a500a0* owner;    
    void* unk08;               
    void* unk10;               
    uint32_t unk18;            
};

Result_141a500a0* FUN_141a500a0(Owner_141a500a0* owner, Result_141a500a0* result)
{
    if (owner->unk3b0 != 0)
    {
        result->owner = owner;
        void* a = owner->unk3a0;
        result->unk08 = a;
        result->unk10 = *(void**)((uint8_t*)a + 0x380);
        result->unk18 = 0;
    }
    else
    {
        result->owner = owner;
        result->unk08 = 0;
        result->unk10 = 0;
        result->unk18 = 0;
    }

    return result;
}
}   // namespace f4m_141a500a0

// @f4 0x141a500e0
namespace f4m_141a500e0 {
struct Node_141a500e0
{
    uint8_t unk00[0x560];       
    void* unk560;               
    uint8_t unk568[0x18];       
    Node_141a500e0* unk580;     
    uint8_t unk588[8];          
    void* unk590;               
};

struct Result_141a500e0
{
    Node_141a500e0* unk00;      
    Node_141a500e0* unk08;      
    void* unk10;                
    uint32_t unk18;             
};

Result_141a500e0* FUN_141a500e0(Node_141a500e0* __restrict node, Result_141a500e0* result)
{
    result->unk00 = node;
    if (node->unk590 != 0)
    {
        Node_141a500e0* parent = node->unk580;
        result->unk08 = parent;
        result->unk10 = parent->unk560;
        result->unk18 = 0;
    }
    else
    {
        result->unk08 = 0;
        result->unk10 = 0;
        result->unk18 = 0;
    }
    return result;
}
}   // namespace f4m_141a500e0

// @f4 0x141a50120
namespace f4m_141a50120 {
struct Node_141a50120
{
    uint8_t unk00[0x7840];       
    Node_141a50120* unk7840;     
    uint8_t unk7848[0x18];       
    Node_141a50120* unk7860;     
    uint8_t unk7868[8];          
    Node_141a50120* unk7870;     
};

struct Object_141a50120
{
    Node_141a50120* unk00;       
    Node_141a50120* unk08;       
    Node_141a50120* unk10;       
    uint32_t unk18;              
};

Object_141a50120* FUN_141a50120(Node_141a50120* __restrict node, Object_141a50120* result)
{
    result->unk00 = node;
    if (node->unk7870 != 0)
    {
        Node_141a50120* parent = node->unk7860;
        result->unk08 = parent;
        result->unk10 = parent->unk7840;
        result->unk18 = 0;
    }
    else
    {
        result->unk08 = 0;
        result->unk10 = 0;
        result->unk18 = 0;
    }
    return result;
}
}   // namespace f4m_141a50120

// @f4 0x141a50160
namespace f4m_141a50160 {
struct Nested
{
    uint8_t unknown000[0x60];
    void* unknown060;
};

struct Source;

struct Result
{
    Source* source;
    Nested* unknown008;
    void* unknown010;
    uint32_t unknown018;
};

struct Source
{
    uint8_t unknown000[0x80];
    Nested* unknown080;
    uint8_t unknown088[8];
    void* unknown090;
    Result FUN_141a50160();
};

Result Source::FUN_141a50160()
{
    Result result;
    result.source = this;
    if (unknown090 != 0)
    {
        result.unknown008 = unknown080;
        result.unknown010 = result.unknown008->unknown060;
        result.unknown018 = 0;
    }
    else
    {
        result.unknown008 = 0;
        result.unknown010 = 0;
        result.unknown018 = 0;
    }
    return result;
}
}   // namespace f4m_141a50160

// @f4 0x141a501a0
namespace f4m_141a501a0 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class CodeGenerator
        {
        public:
            class FunctionGenerationState
            {
            public:
                class TypeInfo
                {
                public:
                    uint32_t unk00;
                    uint32_t unk04;
                };
            };
        };

        template <class T, int N, int G>
        class HksDynamicVector
        {
        public:
            class Node
            {
            public:
                uint8_t storage[0x60];
                T* m_data;
                Node* m_next;
                uint32_t m_count;
                uint32_t m_capacity;
            };

            class iterator
            {
            public:
                iterator(HksDynamicVector* container, Node* node, T* pos, uint32_t index)
                    : m_container(container), m_iterNode(node), m_iterPos(pos), m_index(index)
                {
                }

                HksDynamicVector* m_container;
                Node* m_iterNode;
                T* m_iterPos;
                uint32_t m_index;
            };

            iterator getStartIterator();

            lua_State* m_state;
            Node m_stackNode;
            Node* m_firstNode;
            Node* m_currentNode;
            T* m_bufferCurrentPlace;
            T* m_bufferNextPlace;
            uint32_t m_size;
            uint32_t m_storageSize;
        };

        // src: PC_PDB_2019 0x141a501a0
        template <>
        HksDynamicVector<CodeGenerator::FunctionGenerationState::TypeInfo, 4, 2>::iterator
        HksDynamicVector<CodeGenerator::FunctionGenerationState::TypeInfo, 4, 2>::getStartIterator()
        {
            if (m_bufferCurrentPlace != 0)
                return iterator(this, m_firstNode, m_firstNode->m_data, 0);
            return iterator(this, 0, 0, 0);
        }
    }
}
}   // namespace f4m_141a501a0

// @f4 0x141a501e0
namespace f4m_141a501e0 {
struct Owner_141a501e0
{
    uint8_t unk00[0x180];     
    void* unk180;             
    uint8_t unk188[0x18];     
    void* unk1a0;             
    uint8_t unk1a8[8];        
    void* unk1b0;             
};

struct Result_141a501e0
{
    Owner_141a501e0* owner;   
    void* unk08;              
    void* unk10;              
    uint32_t unk18;           
};

Result_141a501e0* FUN_141a501e0(Owner_141a501e0* __restrict owner, Result_141a501e0* result)
{
    result->owner = owner;

    if (owner->unk1b0 != 0)
    {
        void* inner = owner->unk1a0;
        result->unk08 = inner;
        result->unk10 = *(void**)((uint8_t*)inner + 0x180);
        result->unk18 = 0;
    }
    else
    {
        result->unk08 = 0;
        result->unk10 = 0;
        result->unk18 = 0;
    }

    return result;
}
}   // namespace f4m_141a501e0

// @f4 0x141a50220
namespace f4m_141a50220 {
struct Node_141a50220
{
    uint8_t unk00[0x80];
    void* unk80;             
};

struct Owner_141a50220
{
    uint8_t unk00[0xa0];
    Node_141a50220* unkA0;   
    uint8_t unkA8[8];
    void* unkB0;             
};

struct Result_141a50220
{
    Owner_141a50220* owner;  
    Node_141a50220* node;    
    void* unk10;             
    uint32_t unk18;          
};

Result_141a50220* FUN_141a50220(Owner_141a50220* __restrict owner, Result_141a50220* result)
{
    result->owner = owner;

    if (owner->unkB0 != 0)
    {
        Node_141a50220* node = owner->unkA0;
        result->node = node;
        result->unk10 = node->unk80;
        result->unk18 = 0;
    }
    else
    {
        result->node = 0;
        result->unk10 = 0;
        result->unk18 = 0;
    }

    return result;
}
}   // namespace f4m_141a50220

// @f4 0x141a50260
namespace f4m_141a50260 {
// src: PC_PDB_2019 0x141a50260  hkbInternal::hks::ChunkHeader* hkbInternal::hks::ChunkList::getStartPrev()
struct FUN_141a50260
{
    FUN_141a50260();
};

FUN_141a50260::FUN_141a50260()
{
}
}   // namespace f4m_141a50260

// @f4 0x141a50270
namespace f4m_141a50270 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_141a50270();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_141a50270()
{
    return form;
}
}   // namespace f4m_141a50270

// @f4 0x141a50280
namespace f4m_141a50280 {
uint64_t FUN_141a50280(uint64_t base, int32_t index)
{
    return (uint64_t)(int64_t)index * 16 + base;
}
}   // namespace f4m_141a50280

// @f4 0x141a50290
namespace f4m_141a50290 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_141a50290();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_141a50290()
{
    return form;
}
}   // namespace f4m_141a50290

// @f4 0x141a502a0
namespace f4m_141a502a0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
    void* m20; // +0x20
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object2* FUN_141a502a0(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m18;
    apArg2->m8 = apArg1->m20;
    return apArg2;
}
}   // namespace f4m_141a502a0

// @f4 0x141a502c0
namespace f4m_141a502c0 {
namespace hkbInternal {

struct lua_State {
    uint8_t reserved[0x68];
};

struct HksObject {
    union {
        __m128 m_bits;
        struct {
            uint32_t m_type;
            uint32_t m_pad;
            uint64_t m_value;
        } m_fields;
    };
};

struct HksString {
    uint64_t reserved0;
    uint64_t m_size;
    uint32_t reserved16;
    char m_data[1];
};

namespace hks {

struct Metatable {};

enum Metamethod : int {
    METAMETHOD_MODE = 0
};

struct HashTable {
    uint8_t reserved[0x10];
    Metatable* m_meta;
};

HksObject HKS_METATABLE_GET(lua_State const*, Metatable*, Metamethod);

static inline uint32_t objectType(HksObject o) {
    return static_cast<uint32_t>(_mm_cvtsi128_si32(_mm_castps_si128(
        _mm_loadu_ps(reinterpret_cast<const float*>(&o.m_bits)))));
}

static inline uint64_t objectValue(HksObject o) {
    return o.m_fields.m_value;
}

static inline __m128i objectBits(const HksObject& o) {
    return _mm_castps_si128(_mm_loadu_ps(reinterpret_cast<const float*>(&o.m_bits)));
}

} // namespace hks
} // namespace hkbInternal

int FUN_141a502c0(hkbInternal::lua_State* s, hkbInternal::hks::HashTable const* table)
{
    int result = 0;
    hkbInternal::hks::Metatable* meta = table->m_meta;
    if (meta) {
        const hkbInternal::HksObject value =
            hkbInternal::hks::HKS_METATABLE_GET(s, meta, hkbInternal::hks::METAMETHOD_MODE);
        if ((hkbInternal::hks::objectType(value) & 0xf) == 4) {
            const __m128i valueWord = hkbInternal::hks::objectBits(value);
            const uint64_t bits = static_cast<uint64_t>(
                _mm_cvtsi128_si64(_mm_srli_si128(valueWord, 8)));
            const hkbInternal::HksString* str = reinterpret_cast<const hkbInternal::HksString*>(bits);
            const uint64_t length = str->m_size & 0x3fffffffffffffffULL;
            const char* p = str->m_data;
            if (length > 0) {
                uint64_t count = length;
                do {
                    const char c = *p;
                    if (c == 'k') result |= 2;
                    else if (c == 'v') result |= 1;
                    ++p;
                } while (--count != 0);
            }
        }
    }
    return result;
}
}   // namespace f4m_141a502c0

// @f4 0x141a50470
namespace f4m_141a50470 {
namespace hkbInternal {

union HksValue {
    void* ptr;
    unsigned __int64 ui64;
    unsigned char bytes[8];
};

struct HksObject {
    unsigned int t;
    HksValue v;
};

namespace hks {

class InternString;

struct ChunkHeader {
    char pad0[16];
};

class HashTable : public ChunkHeader {
public:
    HksObject getValue(const HksObject* key) const;
};

struct StructSlot {
    InternString* m_name;
    unsigned short m_protoIndex;
    unsigned char m_type;
    unsigned char pad0b[5];
    unsigned char m_slotIndex;
    unsigned char m_position;
    unsigned char pad12[6];
};

struct StructProto {
    unsigned __int64 m_numSlots;
    unsigned __int64 m_unknown08;
    unsigned int m_unknown10;
    unsigned short m_unknown14;
    InternString* m_name;
    StructSlot m_slots[1];

    const StructSlot* findSlot(InternString* name) const {
        for (unsigned __int64 i = 0; i < m_numSlots; ++i) {
            if (m_slots[i].m_name == name) {
                return &m_slots[i];
            }
        }
        return 0;
    }
};

class StructInst : public ChunkHeader {
public:
    HksValue m_slotStorage[2];

    const StructProto* getProto() const {
        return (const StructProto*)m_slotStorage[1].ptr;
    }

    const HashTable* getBacking() const {
        return (const HashTable*)m_slotStorage[3].ptr;
    }

    static HksObject makeObj(unsigned int t, HksValue v) {
        HksObject o;
        o.t = t;
        o.v = v;
        return o;
    }

    HksObject getPosOffset(unsigned char pos) const {
        return makeObj(m_slotStorage[(int)(pos & ~7)].bytes[pos & 7] & 0xf, m_slotStorage[pos]);
    }

    HksObject getAsRegister(const StructSlot* slot) const {
        return getPosOffset(slot->m_position);
    }

    HksObject getValue(const HksObject* key) const;
};

} // namespace hks
} // namespace hkbInternal

extern "C" hkbInternal::HksObject DAT_145b0a498;

namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 0x141a50470
HksObject StructInst::getValue(const HksObject* key) const
{
    if ((key->t & 0xf) == 4) {
        const StructSlot* slot = getProto()->findSlot((InternString*)key->v.ptr);
        if (slot) {
            return getAsRegister(slot);
        }
    }
    const HashTable* backing = getBacking();
    if (backing) {
        return backing->getValue(key);
    }
    return DAT_145b0a498;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a50470

// @f4 0x141a50710
namespace f4m_141a50710 {
namespace hkbInternal {

namespace hks {
struct Metatable;
struct HashTable;
struct UserData;
struct StructInstance;
struct HksGlobal;

struct ChunkHeader {
    void* m_next;
    unsigned __int64 m_flags;
};
}

union HksValue {
    hks::HashTable* table;
    hks::UserData* userData;
    hks::StructInstance* structInst;
    hks::Metatable* metatable;
    uintptr_t raw;
};

struct HksObject {
    unsigned int t;
    HksValue v;
};

struct lua_State : hks::ChunkHeader {
    hks::HksGlobal* m_global;
};

namespace hks {

struct Metatable {
};

struct HashTable {
    void* m_next;
    unsigned __int64 m_flags;
    Metatable* m_metatable;

    HksObject getByString(HksObject key) const;
};

struct UserData {
    void* m_next;
    unsigned __int64 m_flags;
    void* m_env;
    Metatable* m_metatable;
};

struct StructInstance {
    void* m_next;
    unsigned __int64 m_flags;
    void* m_env;
    void* m_prototype;
    Metatable* m_metatable;
};

struct StaticStringCache {
    HksObject m_objects[43];

    HksObject getTypeName(int type) const
    {
        return m_objects[static_cast<__int64>(type) + 27];
    }
};

struct HksMemoryManager {
    void* m_allocator;
    void* m_allocatorUserData;
    unsigned __int64 m_chunkHeaderSize;
    unsigned __int64 m_allocatedBytes;
    unsigned __int64 m_peakBytes;
    unsigned __int64 m_thresholdBytes;
    void* m_freeListHead;
    void* m_freeListTail;
    void* m_chunkListHead;
    void* m_chunkListTail;
    void* m_pageListHead;
    void* m_pageListTail;
    unsigned __int64 m_pageCount;
    unsigned __int64 m_chunkCount;
    unsigned __int64 m_heapLimit;
    unsigned __int64 m_gcStepMultiplier;
    void* m_allocCallback;
    void* m_freeCallback;
    void* m_errorCallback;
    void* m_panicCallback;
};

struct HksGarbageCollector {
    void* m_grayList;
    void* m_grayAgainList;
    void* m_weakList;
    void* m_allObjects;
    void* m_sweepPos;
    void* m_finalizerList;
    unsigned __int64 m_state;
    unsigned __int64 m_pause;
    unsigned __int64 m_stepSize;
    unsigned __int64 m_debt;
    unsigned __int64 m_estimate;
    unsigned __int64 m_totalBytes;
    unsigned __int64 m_markedBytes;
    unsigned __int64 m_threshold;
    void* m_gcCallback;
    void* m_gcUserData;
    void* m_ephemeronList;
    void* m_toBeClosedList;
    void* m_fixedObjects;
    void* m_oldObjects;
    void* m_survivalList;
    void* m_rootList;
    void* m_tempList;
    void* m_markStack;
};

struct HksStringTable {
    void* m_buckets;
    unsigned __int64 m_bucketCount;
    unsigned __int64 m_entryCount;
    unsigned __int64 m_mask;
    void* m_poolHead;
    void* m_poolTail;
    unsigned __int64 m_poolSize;
    unsigned __int64 m_seed;
    void* m_internHead;
    void* m_internTail;
    unsigned __int64 m_internCount;
    unsigned __int64 m_reserved0;
    void* m_pinnedStrings;
};

struct HksGlobal {
    HksMemoryManager m_memory;
    HksGarbageCollector m_gc;
    HksStringTable m_stringTable;
    void* m_rootState;
    HashTable* m_typeMetatables;
    HksObject m_registry;
    HksObject m_globals;
    HksObject m_defaultEnv;
    StaticStringCache m_staticStrings;
};

static inline int getType(HksObject obj)
{
    return static_cast<int>(obj.t & 0xF);
}

static inline HashTable* getTable(HksObject obj)
{
    return obj.v.table;
}

static inline UserData* getUserData(HksObject obj)
{
    return obj.v.userData;
}

static inline StructInstance* getStruct(HksObject obj)
{
    return obj.v.structInst;
}

// src: PC_PDB_2019 0x141a50710
Metatable* getmetatable(lua_State* s, HksObject const* object)
{
    int type = getType(*object);
    switch (type)
    {
    case 5:
        return getTable(*object)->m_metatable;
    case 7:
        return getUserData(*object)->m_metatable;
    case 12:
        return getStruct(*object)->m_metatable;
    default:
    {
        HksObject mt;
        mt = s->m_global->m_typeMetatables->getByString(
            s->m_global->m_staticStrings.getTypeName(type));
        int mtType = static_cast<int>(mt.t & 0xF);
        if (mtType == 0)
            return 0;
        if (mtType == 12)
            return reinterpret_cast<Metatable*>(mt.v.raw | 1);
        return mt.v.metatable;
    }
    }
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a50710

// @f4 0x141a507d0
namespace f4m_141a507d0 {
namespace hkbInternal {

namespace hks {
struct Metatable;
struct HashTable;
struct UserData;
struct StructInstance;
struct HksGlobal;

struct ChunkHeader {
    void* m_next;
    unsigned __int64 m_flags;
};
}

union HksValue {
    hks::HashTable* table;
    hks::UserData* userData;
    hks::StructInstance* structInst;
    hks::Metatable* metatable;
    uintptr_t raw;
};

struct HksObject {
    unsigned int t;
    HksValue v;
};

struct lua_State : hks::ChunkHeader {
    hks::HksGlobal* m_global;
};

namespace hks {

struct Metatable {
};

struct HashTable {
    void* m_next;
    unsigned __int64 m_flags;
    Metatable* m_metatable;

    HksObject getByString(HksObject key) const;
};

struct UserData {
    void* m_next;
    unsigned __int64 m_flags;
    void* m_env;
    Metatable* m_metatable;
};

struct StructInstance {
    void* m_next;
    unsigned __int64 m_flags;
    void* m_env;
    void* m_prototype;
    Metatable* m_metatable;
};

struct StaticStringCache {
    HksObject m_objects[43];

    HksObject getTypeName(int type) const
    {
        return m_objects[static_cast<__int64>(type) + 27];
    }
};

struct HksMemoryManager {
    void* m_allocator;
    void* m_allocatorUserData;
    unsigned __int64 m_chunkHeaderSize;
    unsigned __int64 m_allocatedBytes;
    unsigned __int64 m_peakBytes;
    unsigned __int64 m_thresholdBytes;
    void* m_freeListHead;
    void* m_freeListTail;
    void* m_chunkListHead;
    void* m_chunkListTail;
    void* m_pageListHead;
    void* m_pageListTail;
    unsigned __int64 m_pageCount;
    unsigned __int64 m_chunkCount;
    unsigned __int64 m_heapLimit;
    unsigned __int64 m_gcStepMultiplier;
    void* m_allocCallback;
    void* m_freeCallback;
    void* m_errorCallback;
    void* m_panicCallback;
};

struct HksGarbageCollector {
    void* m_grayList;
    void* m_grayAgainList;
    void* m_weakList;
    void* m_allObjects;
    void* m_sweepPos;
    void* m_finalizerList;
    unsigned __int64 m_state;
    unsigned __int64 m_pause;
    unsigned __int64 m_stepSize;
    unsigned __int64 m_debt;
    unsigned __int64 m_estimate;
    unsigned __int64 m_totalBytes;
    unsigned __int64 m_markedBytes;
    unsigned __int64 m_threshold;
    void* m_gcCallback;
    void* m_gcUserData;
    void* m_ephemeronList;
    void* m_toBeClosedList;
    void* m_fixedObjects;
    void* m_oldObjects;
    void* m_survivalList;
    void* m_rootList;
    void* m_tempList;
    void* m_markStack;
};

struct HksStringTable {
    void* m_buckets;
    unsigned __int64 m_bucketCount;
    unsigned __int64 m_entryCount;
    unsigned __int64 m_mask;
    void* m_poolHead;
    void* m_poolTail;
    unsigned __int64 m_poolSize;
    unsigned __int64 m_seed;
    void* m_internHead;
    void* m_internTail;
    unsigned __int64 m_internCount;
    unsigned __int64 m_reserved0;
    void* m_pinnedStrings;
};

struct HksGlobal {
    HksMemoryManager m_memory;
    HksGarbageCollector m_gc;
    HksStringTable m_stringTable;
    void* m_rootState;
    HashTable* m_typeMetatables;
    HksObject m_registry;
    HksObject m_globals;
    HksObject m_defaultEnv;
    StaticStringCache m_staticStrings;
};

static inline int getType(HksObject obj)
{
    return static_cast<int>(obj.t & 0xF);
}

static inline HashTable* getTable(HksObject obj)
{
    return obj.v.table;
}

static inline UserData* getUserData(HksObject obj)
{
    return obj.v.userData;
}

static inline StructInstance* getStruct(HksObject obj)
{
    return obj.v.structInst;
}

// src: PC_PDB_2019 0x141a507d0
Metatable* getmetatable_register(lua_State* s, HksObject object)
{
    int type = getType(object);
    switch (type)
    {
    case 5:
        return getTable(object)->m_metatable;
    case 7:
        return getUserData(object)->m_metatable;
    case 12:
        return getStruct(object)->m_metatable;
    default:
    {
        HksObject mt;
        mt = s->m_global->m_typeMetatables->getByString(
            s->m_global->m_staticStrings.getTypeName(type));
        int mtType = static_cast<int>(mt.t & 0xF);
        if (mtType == 0)
            return 0;
        if (mtType == 12)
            return reinterpret_cast<Metatable*>(mt.v.raw | 1);
        return mt.v.metatable;
    }
    }
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a507d0

// @f4 0x141a50890
namespace f4m_141a50890 {
namespace hkbInternal {

struct hksInstruction;
struct lua_State;

namespace hks {
struct HashTable;
struct StructInst;
struct UserData;
struct Metatable;
}

struct HksObject {
    uint32_t t;
    uint32_t unk04;
    union {
        hks::HashTable* table;
        hks::StructInst* structInst;
        hks::UserData* userData;
        hks::Metatable* metatable;
        uint64_t raw;
    } v;
};

namespace hks {

enum Metamethod {
    MM_INDEX = 1
};

struct HashTable {
    uint8_t unk00[0x10];
    Metatable* metatable;

    HksObject getValue(const HksObject* key) const;
    HksObject getByNumber(float key) const;
    HksObject getByString(HksObject key) const;
};

struct UserData {
    uint8_t unk00[0x18];
    Metatable* metatable;
};

struct StructInst {
    uint8_t unk00[0x20];
    Metatable* metatable;
    HashTable* extraTable;

    HksObject getValue(const HksObject* key) const;
    HksObject getByString(HksObject key) const;
};

HksObject HKS_METATABLE_GET(const lua_State* s, Metatable* mt, Metamethod mm);
HksObject gettable_event_outofline_table(lua_State* s, HksObject t, const HksObject* k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_outofline_struct(lua_State* s, HksObject t, const HksObject* k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_outofline_other(lua_State* s, HksObject t, const HksObject* k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_outofline_tail(lua_State* s, HksObject t, const HksObject* k, const hksInstruction* pc, const HksObject* mm, uint32_t meta);

HksObject gettable_event_number_outofline_table(lua_State* s, HksObject t, float k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_number_outofline_struct(lua_State* s, HksObject t, float k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_number_outofline_other(lua_State* s, HksObject t, float k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_number_outofline_tail(lua_State* s, HksObject t, float k, const hksInstruction* pc, const HksObject* mm, uint32_t meta);

HksObject gettable_event_string_outofline_table(lua_State* s, HksObject t, HksObject k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_string_outofline_struct(lua_State* s, HksObject t, HksObject k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_string_outofline_other(lua_State* s, HksObject t, HksObject k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_string_outofline_tail(lua_State* s, HksObject t, HksObject k, const hksInstruction* pc, const HksObject* mm, uint32_t meta);

}  // namespace hks

struct GlobalState {
    uint8_t unk00[0x1d0];
    hks::HashTable* typeMetatables;
    uint8_t unk1d8[0x1e0];
    HksObject typeNames[16];
};

struct lua_State {
    uint8_t unk00[0x10];
    GlobalState* global;
};

}  // namespace hkbInternal

static __forceinline uint32_t getType_141a50890(hkbInternal::HksObject o) { return o.t & 0xfU; }
static __forceinline hkbInternal::hks::HashTable* asTable_141a50890(hkbInternal::HksObject o) { return o.v.table; }
static __forceinline hkbInternal::hks::StructInst* asStruct_141a50890(hkbInternal::HksObject o) { return o.v.structInst; }
static __forceinline hkbInternal::hks::UserData* asUserData_141a50890(hkbInternal::HksObject o) { return o.v.userData; }

// src: PC_PDB_2019 0x141a50890
hkbInternal::HksObject gettable_event_141a50890(
    hkbInternal::lua_State* s,
    hkbInternal::HksObject t,
    const hkbInternal::HksObject* k,
    const hkbInternal::hksInstruction* pc,
    uint32_t meta) {
    if (getType_141a50890(t) == 5U) {
        {
            hkbInternal::HksObject res = asTable_141a50890(t)->getValue(k);
            if ((res.t & 0xfU) != 0U) {
                return res;
            }
        }
        return hkbInternal::hks::gettable_event_outofline_table(s, t, k, pc, meta);
    }
    if (getType_141a50890(t) == 12U) {
        {
            hkbInternal::HksObject res = asStruct_141a50890(t)->getValue(k);
            if ((res.t & 0xfU) != 0U) {
                return res;
            }
        }
        return hkbInternal::hks::gettable_event_outofline_struct(s, t, k, pc, meta);
    }
    return hkbInternal::hks::gettable_event_outofline_other(s, t, k, pc, meta);
}
}   // namespace f4m_141a50890

// @f4 0x141a509d0
namespace f4m_141a509d0 {
namespace hkbInternal {

struct hksInstruction;
struct lua_State;

namespace hks {
struct HashTable;
struct StructInst;
}

struct HksObject {
    uint32_t t;
    uint32_t unk04;
    union {
        hks::HashTable* table;
        hks::StructInst* structInst;
        uint64_t raw;
    } v;
};

}  // namespace hkbInternal

extern "C" extern hkbInternal::HksObject DAT_145b0a498;

namespace hkbInternal {
namespace hks {

struct HashTable {
    HksObject getByNumber(float key) const;
};

struct StructInst {
    uint8_t unk00[0x28];
    HashTable* extraTable;

    __forceinline HksObject getByNumber(float key) const {
        if (extraTable) {
            return extraTable->getByNumber(key);
        }
        return DAT_145b0a498;
    }
};

HksObject gettable_event_number_outofline_table(lua_State* s, HksObject t, float k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_number_outofline_struct(lua_State* s, HksObject t, float k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_number_outofline_other(lua_State* s, HksObject t, float k, const hksInstruction* pc, uint32_t meta);

}  // namespace hks
}  // namespace hkbInternal

static __forceinline uint32_t getType_141a509d0(hkbInternal::HksObject o) { return o.t & 0xfU; }
static __forceinline hkbInternal::hks::HashTable* asTable_141a509d0(hkbInternal::HksObject o) { return o.v.table; }
static __forceinline hkbInternal::hks::StructInst* asStruct_141a509d0(hkbInternal::HksObject o) { return o.v.structInst; }

// src: PC_PDB_2019 0x141a509d0
hkbInternal::HksObject gettable_event_number_141a509d0(
    hkbInternal::lua_State* s,
    hkbInternal::HksObject t,
    float k,
    const hkbInternal::hksInstruction* pc,
    uint32_t meta) {
    if (getType_141a509d0(t) == 5U) {
        {
            hkbInternal::HksObject res = asTable_141a509d0(t)->getByNumber(k);
            if ((res.t & 0xfU) != 0U) {
                return res;
            }
        }
        return hkbInternal::hks::gettable_event_number_outofline_table(s, t, k, pc, meta);
    }
    if (getType_141a509d0(t) == 12U) {
        {
            hkbInternal::HksObject res = asStruct_141a509d0(t)->getByNumber(k);
            if ((res.t & 0xfU) != 0U) {
                return res;
            }
        }
        return hkbInternal::hks::gettable_event_number_outofline_struct(s, t, k, pc, meta);
    }
    return hkbInternal::hks::gettable_event_number_outofline_other(s, t, k, pc, meta);
}
}   // namespace f4m_141a509d0

// @f4 0x141a50b40
namespace f4m_141a50b40 {
namespace hkbInternal {

struct hksInstruction;
struct lua_State;

namespace hks {
struct HashTable;
struct StructInst;
struct UserData;
struct Metatable;
}

struct HksObject {
    uint32_t t;
    uint32_t unk04;
    union {
        hks::HashTable* table;
        hks::StructInst* structInst;
        hks::UserData* userData;
        hks::Metatable* metatable;
        uint64_t raw;
    } v;
};

namespace hks {

enum Metamethod {
    MM_INDEX = 1
};

struct HashTable {
    uint8_t unk00[0x10];
    Metatable* metatable;

    HksObject getValue(const HksObject* key) const;
    HksObject getByNumber(float key) const;
    HksObject getByString(HksObject key) const;
};

struct UserData {
    uint8_t unk00[0x18];
    Metatable* metatable;
};

struct StructInst {
    uint8_t unk00[0x20];
    Metatable* metatable;
    HashTable* extraTable;

    HksObject getValue(const HksObject* key) const;
    HksObject getByString(HksObject key) const;
};

HksObject HKS_METATABLE_GET(const lua_State* s, Metatable* mt, Metamethod mm);
HksObject gettable_event_outofline_table(lua_State* s, HksObject t, const HksObject* k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_outofline_struct(lua_State* s, HksObject t, const HksObject* k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_outofline_other(lua_State* s, HksObject t, const HksObject* k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_outofline_tail(lua_State* s, HksObject t, const HksObject* k, const hksInstruction* pc, const HksObject* mm, uint32_t meta);

HksObject gettable_event_number_outofline_table(lua_State* s, HksObject t, float k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_number_outofline_struct(lua_State* s, HksObject t, float k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_number_outofline_other(lua_State* s, HksObject t, float k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_number_outofline_tail(lua_State* s, HksObject t, float k, const hksInstruction* pc, const HksObject* mm, uint32_t meta);

HksObject gettable_event_string_outofline_table(lua_State* s, HksObject t, HksObject k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_string_outofline_struct(lua_State* s, HksObject t, HksObject k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_string_outofline_other(lua_State* s, HksObject t, HksObject k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_string_outofline_tail(lua_State* s, HksObject t, HksObject k, const hksInstruction* pc, const HksObject* mm, uint32_t meta);

}  // namespace hks

struct GlobalState {
    uint8_t unk00[0x1d0];
    hks::HashTable* typeMetatables;
    uint8_t unk1d8[0x1e0];
    HksObject typeNames[16];
};

struct lua_State {
    uint8_t unk00[0x10];
    GlobalState* global;
};

}  // namespace hkbInternal

static __forceinline uint32_t getType_141a50b40(hkbInternal::HksObject o) { return o.t & 0xfU; }
static __forceinline hkbInternal::hks::HashTable* asTable_141a50b40(hkbInternal::HksObject o) { return o.v.table; }
static __forceinline hkbInternal::hks::StructInst* asStruct_141a50b40(hkbInternal::HksObject o) { return o.v.structInst; }
static __forceinline hkbInternal::hks::UserData* asUserData_141a50b40(hkbInternal::HksObject o) { return o.v.userData; }

// src: PC_PDB_2019 0x141a50b40
hkbInternal::HksObject gettable_event_string_141a50b40(
    hkbInternal::lua_State* s,
    hkbInternal::HksObject t,
    hkbInternal::HksObject k,
    const hkbInternal::hksInstruction* pc,
    uint32_t meta) {
    if (getType_141a50b40(t) == 5U) {
        {
            hkbInternal::HksObject res = asTable_141a50b40(t)->getByString(k);
            if ((res.t & 0xfU) != 0U) {
                return res;
            }
        }
        return hkbInternal::hks::gettable_event_string_outofline_table(s, t, k, pc, meta);
    }
    if (getType_141a50b40(t) == 12U) {
        {
            hkbInternal::HksObject res = asStruct_141a50b40(t)->getByString(k);
            if ((res.t & 0xfU) != 0U) {
                return res;
            }
        }
        return hkbInternal::hks::gettable_event_string_outofline_struct(s, t, k, pc, meta);
    }
    return hkbInternal::hks::gettable_event_string_outofline_other(s, t, k, pc, meta);
}
}   // namespace f4m_141a50b40

// @f4 0x141a50d70
namespace f4m_141a50d70 {
namespace hkbInternal { namespace hks {
class Breakpoint {
public:
    enum HitCondition { HIT_LESS = -1, HIT_EQUAL = 0, HIT_GREATER = 1, HIT_ALWAYS = 2 };
    int hitCountMatch();
    uint64_t unk00;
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
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    int m_hitCountTarget;   // 418
    int m_hitCount;         // 41c
    uint64_t unk420;
    uint32_t unk428;
    int m_hitCondition;     // 42c
};
}}

// src: PC_PDB_2019 0x141a50d70
int hkbInternal::hks::Breakpoint::hitCountMatch() {
    switch (m_hitCondition) {
    case HIT_LESS:
        return m_hitCount < m_hitCountTarget;
    case HIT_EQUAL:
        return m_hitCount == m_hitCountTarget;
    case HIT_GREATER:
        return m_hitCount > m_hitCountTarget;
    case HIT_ALWAYS:
        return 1;
    }
    return 0;
}
}   // namespace f4m_141a50d70

// @f4 0x141a50dd0
namespace f4m_141a50dd0 {
extern void (*DAT_142c17b78)(void);

void FUN_141a50dd0(void)
{
    DAT_142c17b78();
    return;
}
}   // namespace f4m_141a50dd0

// @f4 0x141a50de0
namespace f4m_141a50de0 {
extern void (*DAT_142c17b70)(void);

void FUN_141a50de0(void)
{
    DAT_142c17b70();
    return;
}
}   // namespace f4m_141a50de0

// @f4 0x141a50df0
namespace f4m_141a50df0 {
void FUN_141a05a60();

void FUN_141a50df0(void)
{
    FUN_141a05a60();
    return;
}
}   // namespace f4m_141a50df0

// @f4 0x141a50e00
namespace f4m_141a50e00 {
uint64_t FUN_141a50e00(void)
{
    return __rdtsc();
}
}   // namespace f4m_141a50e00

// @f4 0x141a50e10
namespace f4m_141a50e10 {
void FUN_141a13580();

void FUN_141a50e10(void)
{
    FUN_141a13580();
    return;
}
}   // namespace f4m_141a50e10

// @f4 0x141a50e20
namespace f4m_141a50e20 {
extern "C" {
typedef unsigned long (*HtonlFn_141a50e20)(unsigned long);
extern HtonlFn_141a50e20 DAT_142c182f8;
}

uint64_t FUN_141a50e20(uint64_t value)
{
    uint64_t result;
    uint32_t low = (uint32_t)value;
    result = value;
    *(uint32_t*)&result = DAT_142c182f8((uint32_t)(value >> 32));
    *(uint32_t*)((uint8_t*)&result + 4) = DAT_142c182f8(low);
    return result;
}
}   // namespace f4m_141a50e20

// @f4 0x141a50e70
namespace f4m_141a50e70 {
extern "C" {
typedef unsigned long (*HtonlFn)(unsigned long);
extern HtonlFn DAT_142c182e0;
}

uint64_t FUN_141a50e70(uint64_t value)
{
    uint64_t result;
    uint32_t low = (uint32_t)value;
    result = value;
    *(uint32_t*)&result = DAT_142c182e0((uint32_t)(value >> 32));
    *(uint32_t*)((uint8_t*)&result + 4) = DAT_142c182e0(low);
    return result;
}
}   // namespace f4m_141a50e70

// @f4 0x141a50eb0
namespace f4m_141a50eb0 {
// src: PC_PDB_2019 0x141a50eb0

namespace hkbInternal {

struct HksObject_141a50eb0 {
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct CClosure_141a50eb0 {
    uint8_t pad00[0x18];
    void* m_env;
    uint8_t pad20[0x10];
    HksObject_141a50eb0 m_upvalues[1];
};

struct HksGlobal_141a50eb0 {
    uint8_t pad00[0x1c8];
    HksObject_141a50eb0 m_registry;
};

struct ApiStack_141a50eb0 {
    HksObject_141a50eb0* top;
    HksObject_141a50eb0* base;
    uint8_t pad10[0x10];
};

struct lua_State_141a50eb0 {
    uint8_t pad00[0x10];
    HksGlobal_141a50eb0* m_global;
    uint8_t pad18[0x30];
    ApiStack_141a50eb0 m_apistack;
    void* pending;
    HksObject_141a50eb0 globals;
    HksObject_141a50eb0 m_cEnv;
};

void hks_obj_getstack(lua_State_141a50eb0* s, int index, HksObject_141a50eb0* out) {
    HksObject_141a50eb0* o;
    if (index > -10000) {
        if (index > 0) {
            o = s->m_apistack.base + index - 1;
            if (o >= s->m_apistack.top) {
                goto invalid;
            }
        } else if (index < 0) {
            o = s->m_apistack.top + index;
            if (o < s->m_apistack.base) {
                goto invalid;
            }
        } else {
        invalid:
            out->t = 0;
            return;
        }
    } else if (index == -10000) {
        o = &s->m_global->m_registry;
    } else if (index == -10002) {
        o = &s->globals;
    } else if (index == -10001) {
        CClosure_141a50eb0* cl = reinterpret_cast<CClosure_141a50eb0*>(s->m_apistack.base[-1].v);
        void* env = cl->m_env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        o = &s->m_cEnv;
    } else {
        CClosure_141a50eb0* cl = reinterpret_cast<CClosure_141a50eb0*>(s->m_apistack.base[-1].v);
        o = &cl->m_upvalues[-10003 - index];
    }
    *out = *o;
}

} // namespace hkbInternal
}   // namespace f4m_141a50eb0

// @f4 0x141a50fa0
namespace f4m_141a50fa0 {
struct Object
{
    uint8_t unknown000;
};

int FUN_141a50fa0(Object* object)
{
    return (object->unknown000 & 0xf) == 1;
}
}   // namespace f4m_141a50fa0

// @f4 0x141a50fb0
namespace f4m_141a50fb0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace hkbInternal
{
    struct HksObject
    {
        uint8_t unknown000;
    };
}

int FUN_141a50fb0(const hkbInternal::HksObject* x)
{
    return (x->unknown000 & 0xf) == 0xa;
}
}   // namespace f4m_141a50fb0

// @f4 0x141a50fc0
namespace f4m_141a50fc0 {
uint32_t FUN_141a50fc0(const uint32_t* object)
{
    uint32_t value = *object & 0xf;
    return value - 9 <= 1;
}
}   // namespace f4m_141a50fc0

// @f4 0x141a50fe0
namespace f4m_141a50fe0 {
struct Object
{
    uint8_t unknown000;
};

int FUN_141a50fe0(Object* object)
{
    return (object->unknown000 & 0xf) == 9;
}
}   // namespace f4m_141a50fe0

// @f4 0x141a50ff0
namespace f4m_141a50ff0 {
// src: PC_PDB_2019 0x141a50ff0

namespace hkbInternal
{
    // A Lua value: the type tag and the payload.
    struct HksObject
    {
        unsigned int t;
        uint8_t m_value[12];
    };

    // src: PC_PDB_2019 0x141a50ff0
    int hks_obj_isnil(HksObject const* x)
    {
        return (x->t & 0xf) == 0;
    }
}
}   // namespace f4m_141a50ff0
