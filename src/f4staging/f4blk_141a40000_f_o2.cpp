// src/f4staging/f4blk_141a40000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141a4f0e0
namespace f4m_141a4f0e0 {
namespace hkbInternal {
class HksCompilerSettings { public: size_t getStripSize() const; };
namespace hks {
class CompilerParseAcceptor { public: uint64_t a; };
struct CompilerFuncArg { HksCompilerSettings* m_settings; };
class CompilerFuncObject {
public:
    CompilerParseAcceptor* getAcceptor(CompilerFuncArg* p);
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
    CompilerParseAcceptor m_acceptor;          // e8
    CompilerParseAcceptor* GetStrippedAcceptor() { return reinterpret_cast<CompilerParseAcceptor*>(reinterpret_cast<char*>(this) + 0x9408); }   // stripped-bytecode acceptor at +0x9408 (intervening layout omitted)
};
}}

// src: PC_PDB_2019 0x141a4f0e0
hkbInternal::hks::CompilerParseAcceptor* hkbInternal::hks::CompilerFuncObject::getAcceptor(CompilerFuncArg* p) {
    return p->m_settings->getStripSize() ? GetStrippedAcceptor() : &m_acceptor;
}
}   // namespace f4m_141a4f0e0

// @f4 0x141a4f200
namespace f4m_141a4f200 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal
{
    struct HksObject
    {
        uint64_t value0;
        uint64_t value1;
    };

    namespace hks
    {
        struct HashTable
        {
            HksObject getArrayValue(int index) const;
        };

        struct StructInst
        {
            uint8_t unknown000[0x28];
            HashTable* hashtable;

            HksObject FUN_141a4f200(int index) const;
        };
    }
}

extern hkbInternal::HksObject DAT_145b0a498;

hkbInternal::HksObject hkbInternal::hks::StructInst::FUN_141a4f200(int index) const
{
    HashTable* table = this->hashtable;
    if (table)
        return table->getArrayValue(index);
    return DAT_145b0a498;
}
}   // namespace f4m_141a4f200

// @f4 0x141a4f240
namespace f4m_141a4f240 {
namespace hkbInternal
{
    union HksValue
    {
        void* ptr;
        float number;
        int boolean;
    };

    // Value slot of the Havok Script VM: type tag (low 4 bits) + payload.
    struct HksObject
    {
        unsigned int t;
        HksValue v;
    };

    struct lua_State;

    namespace hks
    {
        class InternString;

        struct StructSlot
        {
            InternString* m_name;
            unsigned short m_protoIndex;
            unsigned char m_type;
            int m_specialSlot;
            unsigned char m_slotIndex;
            unsigned char m_slotPosIndex;
        };

        inline HksObject makeObject(unsigned int t, HksValue v)
        {
            HksObject o;
            o.t = t;
            o.v = v;
            return o;
        }

        class StructInst
        {
        public:
            HksObject getAsRegister(const StructSlot* slot) const;

            void* m_next;
            size_t m_flags;
            HksValue m_slotStorage[1];
        };

        // The slot's value as a register: its payload plus the type tag packed (one byte per slot) in the slot group's first word.
        // src: PC_PDB_2019 0x141a4f240
        HksObject StructInst::getAsRegister(const StructSlot* slot) const
        {
            const size_t pos = slot->m_slotPosIndex;
            return makeObject(reinterpret_cast<const unsigned char*>(&m_slotStorage[pos & ~size_t(7)])[pos & 7] & 0xf, m_slotStorage[pos]);
        }
    }
}
}   // namespace f4m_141a4f240

// @f4 0x141a4f2b0
namespace f4m_141a4f2b0 {
namespace hkbInternal {

struct HksValue {
    uint64_t bits;
};

struct HksObject {
    unsigned int t;
    HksValue v;
};

namespace hks {

class HashTable {
public:
    HksObject getByNumber(float key) const;
};

class StructInst {
public:
    HksObject getByNumber(float key) const;
};

}  // namespace hks

}  // namespace hkbInternal

extern hkbInternal::HksObject DAT_145b0a498;

// src: PC_PDB_2019 0x141a4f2b0
hkbInternal::HksObject hkbInternal::hks::StructInst::getByNumber(float key) const {
    HashTable* table = *reinterpret_cast<HashTable* const*>(reinterpret_cast<const char*>(this) + 0x28);
    if (table) {
        return table->getByNumber(key);
    }
    return DAT_145b0a498;
}
}   // namespace f4m_141a4f2b0

// @f4 0x141a4f2f0
namespace f4m_141a4f2f0 {
namespace hkbInternal
{
namespace hks
{
class InternString;
class StructInst;
class HashTable;
}

union HksValue
{
    hks::HashTable* table;
    void* ptr;
    hks::InternString* str;
    hks::StructInst* tstruct;
    float number;
    int boolean;
};

struct HksObject
{
    unsigned int t;
    HksValue v;

    // Q14: returning through a helper local keeps the tag write/qword reload on the stack slot
    static HksObject make(unsigned int type, HksValue value)
    {
        HksObject obj;
        obj.t = type;
        obj.v = value;
        return obj;
    }
};

extern const HksObject DAT_145b0a498;

namespace hks
{
struct ChunkHeader
{
    unsigned __int64 m_flags;
    ChunkHeader* m_next;
};

struct StructSlot
{
    InternString* m_name;
    unsigned short m_protoIndex;
    unsigned char m_type;
    unsigned char unk0B;
    unsigned int m_specialSlot;
    unsigned char m_slotIndex;
    unsigned char m_slotPosIndex;
    unsigned short unk12;
    unsigned int unk14;
};

struct StructProto
{
    unsigned __int64 m_slotsSize;
    int m_hasMeta;
    int m_hasBacking;
    int m_isForward;
    unsigned short m_protoIndex;
    unsigned short unk16;
    InternString* m_name;
    StructSlot m_slots[1];

    // Q14: taking HksObject by value produces the entry-block 16-byte SSE copy and stack reload
    const StructSlot* findSlot(HksObject key) const
    {
        for (unsigned __int64 i = 0; i < m_slotsSize; ++i)
        {
            if (m_slots[i].m_name == key.v.str)
                return &m_slots[i];
        }
        return 0;
    }
};

class HashTable
{
public:
    HksObject getByString(HksObject key) const;
};

class StructInst : public ChunkHeader
{
public:
    const StructProto* getProto() const
    {
        return static_cast<const StructProto*>(m_slotStorage[1].ptr);
    }

    HashTable* getBackTable() const
    {
        return m_slotStorage[3].table;
    }

    // Q14: 32-bit offset parameter widened in the block-mask expression matches the game's
    // register allocation (proto=r10, this=r11, key=rdi) and bit-mask addressing
    unsigned int getValueTypePosOffset(unsigned int offset) const
    {
        return reinterpret_cast<const unsigned char*>(&m_slotStorage[offset & ~7ull])[offset & 7] & 0xf;
    }

    HksObject getByString(HksObject key) const;

    HksValue m_slotStorage[2];
};

// src: PC_PDB_2019 0x141a4f2f0
HksObject StructInst::getByString(HksObject key) const
{
    const StructSlot* slot = getProto()->findSlot(key);
    if (slot)
    {
        // Q14: reading slot->m_slotPosIndex directly in both arguments preserves CSE and regalloc
        return HksObject::make(getValueTypePosOffset(slot->m_slotPosIndex), m_slotStorage[slot->m_slotPosIndex]);
    }
    if (getBackTable())
        return getBackTable()->getByString(key);
    return DAT_145b0a498;
}
}
}
}   // namespace f4m_141a4f2f0

// @f4 0x141a4f3f0
namespace f4m_141a4f3f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x7df0];
    void* m7df0; // +0x7df0
};


void* FUN_141a4f3f0(Object* apArg1)
{
    return apArg1->m7df0;
}
}   // namespace f4m_141a4f3f0

// @f4 0x141a4f400
namespace f4m_141a4f400 {
// src: PC_PDB_2019 0x141a4f400
//
// hks::getCompilerTypeName: the compiler keeps one name per type code in a table
// of pointers, so the name is the table entry for the code.

extern const char* const DAT_14383b5e0[];

namespace hkbInternal
{
namespace hks
{
const char* getCompilerTypeName(int t);
}

const char* hks::getCompilerTypeName(int t)
{
	const char* const* pNames = DAT_14383b5e0;
	return pNames[t];
}
}
}   // namespace f4m_141a4f400

// @f4 0x141a4f410
namespace f4m_141a4f410 {
struct Object;

struct Object
{
    uint8_t pad0[0x410];
    void* m410; // +0x410
};


void* FUN_141a4f410(Object* apArg1)
{
    return apArg1->m410;
}
}   // namespace f4m_141a4f410

// @f4 0x141a4f420
namespace f4m_141a4f420 {
// src: PC_PDB_2019 0x141a4f420  unsigned int hkbInternal::hks::StringTable::getCount() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int FUN_141a4f420() const;
};

int hkArrayBase::FUN_141a4f420() const
{
    return size;
}
}   // namespace f4m_141a4f420

// @f4 0x141a4f430
namespace f4m_141a4f430 {
// src: REASONED 0x141a4f430
//
// No name for this address survived in the symbol data. It reads as the allocator-side helper
// that turns the element data pointer of the array at +0x50 of its argument back into the block
// header the memory manager keeps in front of that data.

// The block header the memory manager puts in front of an array's element data.
struct AllocationHeader
{
    unsigned __int64 m_flags;      // 0x00
    unsigned __int64 m_size;       // 0x08
};

// The array whose element data the helper is given: the allocator state sits at +0x50 of it.
class ElementArray
{
public:
    unsigned char m_state[0x50];   // the owner's state before the allocator
    void* m_pData;                 // 0x50
};

// The header of the block the array's element data was allocated in.
AllocationHeader* FUN_141a4f430(const void* apUnused, const ElementArray* apArray)
{
    return (AllocationHeader*)((char*)apArray->m_pData - 0x10);
}
}   // namespace f4m_141a4f430

// @f4 0x141a4f440
namespace f4m_141a4f440 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    uint8_t pad0[0x4];
    int m4; // +0x4
};


int FUN_141a4f440(Object* apArg1)
{
    return apArg1->m20->m58->m4;
}
}   // namespace f4m_141a4f440

// @f4 0x141a4f450
namespace f4m_141a4f450 {
// src: PC_PDB_2019 0x141a4f450
// The helper has no name in the development build's symbols; it returns the
// pointer stored just before the end of the array the caller holds.

struct ArrayEndHolder
{
    unsigned char m_state[0x50];    // 0x00
    void** m_end;                   // 0x50
};

extern "C" void* FUN_141a4f450(void* owner, const ArrayEndHolder* holder)
{
    return holder->m_end[-1];
}
}   // namespace f4m_141a4f450

// @f4 0x141a4f460
namespace f4m_141a4f460 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x12];
    short m12; // +0x12
};


int FUN_141a4f460(Object* apArg1)
{
    return apArg1->m10->m12;
}
}   // namespace f4m_141a4f460

// @f4 0x141a4f470
namespace f4m_141a4f470 {
struct Inner_141a4f470
{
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
};

struct Outer_141a4f470
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Inner_141a4f470* inner;   
};

void* FUN_141a4f470(Outer_141a4f470* self)
{
    return (uint8_t*)self->inner->unk58 + 0x10;
}
}   // namespace f4m_141a4f470

// @f4 0x141a4f480
namespace f4m_141a4f480 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void FUN_141a1ecf0(void*);

void FUN_141a4f480(Object* apArg1)
{
    FUN_141a1ecf0(apArg1->m10);
}
}   // namespace f4m_141a4f480

// @f4 0x141a4f490
namespace f4m_141a4f490 {
struct Holder {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
};

int* FUN_141a4f490(Holder* holder) {
    return &holder->unk14;
}
}   // namespace f4m_141a4f490

// @f4 0x141a4f4a0
namespace f4m_141a4f4a0 {
// src: PC_PDB_2019 0x141a4f4a0
namespace hkbInternal {
namespace hks {
class UserData {
public:
    void * getData();
};
}
}

void * hkbInternal::hks::UserData::getData()
{
    return reinterpret_cast<void *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x20);
}
}   // namespace f4m_141a4f4a0

// @f4 0x141a4f4b0
namespace f4m_141a4f4b0 {
// hkbInternal::hks::HksDynamicVector<BlockState, 16, 2>::getEndIterator
// src: PC_PDB_2019 0x141a4f4b0

namespace hkbInternal {

struct lua_State;

namespace hks {

class CodeGenerator {
public:
    class BlockState {
    public:
        void* m_data[2];
    };
};

template <typename T, unsigned int CHUNK_SIZE, unsigned int NUM_SPARE>
class HksDynamicVector {
public:
    struct Chunk {
        T m_data[CHUNK_SIZE];
        T* m_begin;
        Chunk* m_next;
        Chunk* m_prev;
    };

    class iterator {
    public:
        iterator(HksDynamicVector* vector, Chunk* chunk, T* ptr, unsigned int index)
            : m_vector(vector), m_chunk(chunk), m_ptr(ptr), m_index(index)
        {
        }

        T* prev()
        {
            if (m_ptr == 0) {
                return m_ptr;
            }
            if (m_ptr == m_chunk->m_begin) {
                Chunk* prevChunk = m_chunk->m_prev;
                if (prevChunk) {
                    m_chunk = prevChunk;
                    m_ptr = prevChunk->m_begin + (CHUNK_SIZE - 1);
                } else {
                    m_chunk = 0;
                    m_ptr = 0;
                    return 0;
                }
            } else {
                --m_ptr;
            }
            --m_index;
            return m_ptr;
        }

        HksDynamicVector* m_vector;
        Chunk* m_chunk;
        T* m_ptr;
        unsigned int m_index;
    };

    iterator getEndIterator()
    {
        if (m_last) {
            iterator it(this, m_current, m_top, m_size);
            it.prev();
            return it;
        }
        return iterator(this, 0, 0, 0);
    }

    lua_State* m_L;
    Chunk m_inlineChunk;
    Chunk* m_first;
    Chunk* m_current;
    T* m_last;
    T* m_top;
    unsigned int m_size;
    unsigned int m_capacity;
};

typedef CodeGenerator::BlockState ElementType;
typedef HksDynamicVector<ElementType, 16, 2> VectorType;

template VectorType::iterator VectorType::getEndIterator();

}  // namespace hks
}  // namespace hkbInternal
}   // namespace f4m_141a4f4b0

// @f4 0x141a4f550
namespace f4m_141a4f550 {
// hkbInternal::hks::HksDynamicVector<ExpDescription, 4, 2>::getEndIterator
// src: PC_PDB_2019 0x141a4f550

namespace hkbInternal {

struct lua_State;

namespace hks {

class CodeGenerator {
public:
    class ExpDescription {
    public:
        void* m_data[14];
    };
};

template <typename T, unsigned int CHUNK_SIZE, unsigned int NUM_SPARE>
class HksDynamicVector {
public:
    struct Chunk {
        T m_data[CHUNK_SIZE];
        T* m_begin;
        Chunk* m_next;
        Chunk* m_prev;
    };

    class iterator {
    public:
        iterator(HksDynamicVector* vector, Chunk* chunk, T* ptr, unsigned int index)
            : m_vector(vector), m_chunk(chunk), m_ptr(ptr), m_index(index)
        {
        }

        T* prev()
        {
            if (m_ptr == 0) {
                return m_ptr;
            }
            if (m_ptr == m_chunk->m_begin) {
                Chunk* prevChunk = m_chunk->m_prev;
                if (prevChunk) {
                    m_chunk = prevChunk;
                    m_ptr = prevChunk->m_begin + (CHUNK_SIZE - 1);
                } else {
                    m_chunk = 0;
                    m_ptr = 0;
                    return 0;
                }
            } else {
                --m_ptr;
            }
            --m_index;
            return m_ptr;
        }

        HksDynamicVector* m_vector;
        Chunk* m_chunk;
        T* m_ptr;
        unsigned int m_index;
    };

    iterator getEndIterator()
    {
        if (m_last) {
            iterator it(this, m_current, m_top, m_size);
            it.prev();
            return it;
        }
        return iterator(this, 0, 0, 0);
    }

    lua_State* m_L;
    Chunk m_inlineChunk;
    Chunk* m_first;
    Chunk* m_current;
    T* m_last;
    T* m_top;
    unsigned int m_size;
    unsigned int m_capacity;
};

typedef CodeGenerator::ExpDescription ElementType;
typedef HksDynamicVector<ElementType, 4, 2> VectorType;

template VectorType::iterator VectorType::getEndIterator();

}  // namespace hks
}  // namespace hkbInternal
}   // namespace f4m_141a4f550

// @f4 0x141a4f5f0
namespace f4m_141a4f5f0 {
// hkbInternal::hks::HksDynamicVector<FunctionGenerationState, 4, 4>::getEndIterator
// src: PC_PDB_2019 0x141a4f5f0

namespace hkbInternal {

struct lua_State;

namespace hks {

class CodeGenerator {
public:
    class FunctionGenerationState {
    public:
        void* m_data[0x1e10 / 8];
    };
};

template <typename T, unsigned int CHUNK_SIZE, unsigned int NUM_SPARE>
class HksDynamicVector {
public:
    struct Chunk {
        T m_data[CHUNK_SIZE];
        T* m_begin;
        Chunk* m_next;
        Chunk* m_prev;
    };

    class iterator {
    public:
        iterator(HksDynamicVector* vector, Chunk* chunk, T* ptr, unsigned int index)
            : m_vector(vector), m_chunk(chunk), m_ptr(ptr), m_index(index)
        {
        }

        T* prev()
        {
            if (m_ptr == 0) {
                return m_ptr;
            }
            if (m_ptr == m_chunk->m_begin) {
                Chunk* prevChunk = m_chunk->m_prev;
                if (prevChunk) {
                    m_chunk = prevChunk;
                    m_ptr = prevChunk->m_begin + (CHUNK_SIZE - 1);
                } else {
                    m_chunk = 0;
                    m_ptr = 0;
                    return 0;
                }
            } else {
                --m_ptr;
            }
            --m_index;
            return m_ptr;
        }

        HksDynamicVector* m_vector;
        Chunk* m_chunk;
        T* m_ptr;
        unsigned int m_index;
    };

    iterator getEndIterator()
    {
        if (m_last) {
            iterator it(this, m_current, m_top, m_size);
            it.prev();
            return it;
        }
        return iterator(this, 0, 0, 0);
    }

    lua_State* m_L;
    Chunk m_inlineChunk;
    Chunk* m_first;
    Chunk* m_current;
    T* m_last;
    T* m_top;
    unsigned int m_size;
    unsigned int m_capacity;
};

typedef CodeGenerator::FunctionGenerationState ElementType;
typedef HksDynamicVector<ElementType, 4, 4> VectorType;

template VectorType::iterator VectorType::getEndIterator();

}  // namespace hks
}  // namespace hkbInternal
}   // namespace f4m_141a4f5f0

// @f4 0x141a4f690
namespace f4m_141a4f690 {
// hkbInternal::hks::HksDynamicVector<TypeInfo, 4, 2>::getEndIterator
// src: PC_PDB_2019 0x141a4f690

namespace hkbInternal {

struct lua_State;

namespace hks {

class CodeGenerator {
public:
    class FunctionGenerationState {
    public:
        class TypeInfo {
        public:
            void* m_data[3];
        };
    };
};

template <typename T, unsigned int CHUNK_SIZE, unsigned int NUM_SPARE>
class HksDynamicVector {
public:
    struct Chunk {
        T m_data[CHUNK_SIZE];
        T* m_begin;
        Chunk* m_next;
        Chunk* m_prev;
    };

    class iterator {
    public:
        iterator(HksDynamicVector* vector, Chunk* chunk, T* ptr, unsigned int index)
            : m_vector(vector), m_chunk(chunk), m_ptr(ptr), m_index(index)
        {
        }

        T* prev()
        {
            if (m_ptr == 0) {
                return m_ptr;
            }
            if (m_ptr == m_chunk->m_begin) {
                Chunk* prevChunk = m_chunk->m_prev;
                if (prevChunk) {
                    m_chunk = prevChunk;
                    m_ptr = prevChunk->m_begin + (CHUNK_SIZE - 1);
                } else {
                    m_chunk = 0;
                    m_ptr = 0;
                    return 0;
                }
            } else {
                --m_ptr;
            }
            --m_index;
            return m_ptr;
        }

        HksDynamicVector* m_vector;
        Chunk* m_chunk;
        T* m_ptr;
        unsigned int m_index;
    };

    iterator getEndIterator()
    {
        if (m_last) {
            iterator it(this, m_current, m_top, m_size);
            it.prev();
            return it;
        }
        return iterator(this, 0, 0, 0);
    }

    lua_State* m_L;
    Chunk m_inlineChunk;
    Chunk* m_first;
    Chunk* m_current;
    T* m_last;
    T* m_top;
    unsigned int m_size;
    unsigned int m_capacity;
};

typedef CodeGenerator::FunctionGenerationState::TypeInfo ElementType;
typedef HksDynamicVector<ElementType, 4, 2> VectorType;

template VectorType::iterator VectorType::getEndIterator();

}  // namespace hks
}  // namespace hkbInternal
}   // namespace f4m_141a4f690

// @f4 0x141a4f8a0
namespace f4m_141a4f8a0 {
extern uint64_t FUN_141a26c70(void);

int64_t FUN_141a4f8a0(void)
{
  int64_t value1;

  value1 = FUN_141a26c70();
  return value1 + 0x1138;
}
}   // namespace f4m_141a4f8a0

// @f4 0x141a4f8c0
namespace f4m_141a4f8c0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


int FUN_141a4f8c0(Object* apArg1)
{
    return apArg1->m20->m58->m8;
}
}   // namespace f4m_141a4f8c0

// @f4 0x141a4f8d0
namespace f4m_141a4f8d0 {
// src: PC_PDB_2019 0x141a4f8d0  unsigned int hkbInternal::hks::CompilerLexer::getLastLineNumber() const
struct FUN_141a4f8d0
{
    uint8_t pad0[0x5c];   // 0x00
    int value;                // 0x5c
    int get() const;
};

int FUN_141a4f8d0::get() const
{
    return value;
}
}   // namespace f4m_141a4f8d0

// @f4 0x141a4f8e0
namespace f4m_141a4f8e0 {
// Stand-in for the object whose layout is not yet in the shared headers:
// the only known member is a pointer at offset 0x20.
class Object20
{
public:
    char unk00;
    char unk01;
    char unk02;
    char unk03;
    char unk04;
    char unk05;
    char unk06;
    char unk07;
    char unk08;
    char unk09;
    char unk0A;
    char unk0B;
    char unk0C;
    char unk0D;
    char unk0E;
    char unk0F;
    char unk10;
    char unk11;
    char unk12;
    char unk13;
    char unk14;
    char unk15;
    char unk16;
    char unk17;
    char unk18;
    char unk19;
    char unk1A;
    char unk1B;
    char unk1C;
    char unk1D;
    char unk1E;
    char unk1F;
    void * unk20;

    void * FUN_141a4f8e0();
};

// FUN_141a4f8e0: returns the pointer stored at offset 0x20 of the object.
void * Object20::FUN_141a4f8e0()
{
    return this->unk20;
}
}   // namespace f4m_141a4f8e0

// @f4 0x141a4f8f0
namespace f4m_141a4f8f0 {
// An object whose 8-byte field at offset 0x28 is read and returned.
struct Word28Holder
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
    uint64_t unk10; // 010
    uint64_t unk18; // 018
    uint64_t unk20; // 020
    uint64_t unk28; // 028
};

uint64_t FUN_141a4f8f0(Word28Holder* object)
{
    return object->unk28;
}
}   // namespace f4m_141a4f8f0

// @f4 0x141a4f900
namespace f4m_141a4f900 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal {
namespace hks {

class InternString
{
public:
    uint64_t FUN_141a4f900() const;

    unsigned char unknown000[8];
    uint64_t value;
};

uint64_t InternString::FUN_141a4f900() const
{
    return value & 0x3fffffffffffffff;
}

}
}
}   // namespace f4m_141a4f900

// @f4 0x141a4f920
namespace f4m_141a4f920 {
int64_t FUN_141a4f920(int64_t *argument1)
{
  return (argument1[2] - *argument1) / 0x18;
}
}   // namespace f4m_141a4f920

// @f4 0x141a4f950
namespace f4m_141a4f950 {
namespace hkbInternal {

struct lua_State;

namespace hks {

class CompilerLexer;
class InternString;

// Interface base providing the vtable pointer at offset 0.
class CompilerStateInterface
{
public:
    virtual ~CompilerStateInterface();
};

class SimpleCompilerState : public CompilerStateInterface
{
public:
    virtual CompilerLexer* getLexer() const;

private:
    lua_State* m_state;              // +0x08
    CompilerLexer* m_lexer;          // +0x10
    InternString* m_internedSourceName;  // +0x18
};

// Returns the active lexer for this script compilation.
CompilerLexer* SimpleCompilerState::getLexer() const
{
    return m_lexer;
}

}  // namespace hks

}  // namespace hkbInternal

// src: PC_PDB_2019 0x141a4f950
}   // namespace f4m_141a4f950

// @f4 0x141a4f960
namespace f4m_141a4f960 {
namespace hkbInternal {
namespace hks {

struct lua_State;

class Breakpoint {
public:
    char m_file[512];                       // 0
    char m_expression[512];                 // 512
    Breakpoint* m_next;                     // 1024
    Breakpoint* m_nextInChain;              // 1032
    lua_State* m_coroutine;                 // 1040
    int m_targetHitCount;                   // 1048
    int m_hitCount;                         // 1052
    int m_line;                             // 1056
    int m_refCount;                         // 1060
    int m_bpState;                          // 1064
    int m_hitCountExpression;               // 1068
};

} // namespace hks
} // namespace hkbInternal

// src: PC_PDB_2019 0x141a4f960
int FUN_141a4f960(const hkbInternal::hks::Breakpoint* pThis)
{
    return pThis->m_line;
}
}   // namespace f4m_141a4f960

// @f4 0x141a4f970
namespace f4m_141a4f970 {
extern uint64_t FUN_141a26c70(void);

int64_t FUN_141a4f970(void)
{
  int64_t value1;

  value1 = FUN_141a26c70();
  return value1 + 0x1708;
}
}   // namespace f4m_141a4f970

// @f4 0x141a4fa40
namespace f4m_141a4fa40 {
namespace hkbInternal {
struct lua_State;
struct hksInstruction { uint32_t code; };
void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);
namespace hks {
struct Method {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    unsigned m_numInstructions;    // 18
    hksInstruction* m_instructions;   // 20
};
hksInstruction* getNextInstruction(lua_State* s, const Method* method, hksInstruction* ip, int& status, size_t offset);
}}

using namespace hkbInternal;

// src: PC_PDB_2019 0x141a4fa40
hksInstruction* hks::getNextInstruction(lua_State* s, const Method* method, hksInstruction* ip, int& status, size_t offset) {
    hksInstruction* next = ip + offset;
    if (next < method->m_instructions + method->m_numInstructions)
        return next;
    hksi_lua_pushlstring(s, "Malformed bytecode stream", 25);
    status = 0;
    return 0;
}
}   // namespace f4m_141a4fa40

// @f4 0x141a4fb90
namespace f4m_141a4fb90 {
// addr: 0x141a4fb90

namespace hkbInternal
{
    typedef uint8_t hkUint8;

    union HksValue_141a4fb90
    {
        void*  ptr;
        double number;
    };

    struct HksObject_141a4fb90
    {
        unsigned int t;
        HksValue_141a4fb90     v;
    };

    namespace hks
    {
        struct ChunkHeader_141a4fb90
        {
            uint64_t m_next;
            uint64_t m_flags;
        };

        struct StructInst_141a4fb90 : public ChunkHeader_141a4fb90
        {
            HksObject_141a4fb90 getPosOffset(unsigned int offset) const;

            HksValue_141a4fb90 m_slotStorage[1];
        };

        inline HksObject_141a4fb90 makeObject(unsigned int t, HksValue_141a4fb90 v)
        {
            HksObject_141a4fb90 o;
            o.t = t;
            o.v = v;
            return o;
        }

        // The slots are stored in groups of eight with the group's type bytes in its first slot.
        // src: reasoned from the slot layout (PC_PDB_2019 0x141a4fb90)
        HksObject_141a4fb90 StructInst_141a4fb90::getPosOffset(unsigned int offset) const
        {
            return makeObject(reinterpret_cast<const hkUint8*>(&m_slotStorage[offset & ~size_t(7)])[offset & 7] & 0xF, m_slotStorage[offset]);
        }
    }
}
}   // namespace f4m_141a4fb90

// @f4 0x141a4fe50
namespace f4m_141a4fe50 {
void FUN_141a2bea0();

void FUN_141a4fe50(void)
{
    FUN_141a2bea0();
    return;
}
}   // namespace f4m_141a4fe50

// @f4 0x141a4fe60
namespace f4m_141a4fe60 {
int64_t FUN_141a4fe60(int64_t argument1,uint32_t argument2)
{
  argument2 = argument2 & 0x8000003f;
  if ((int)argument2 < 0) {
    argument2 = (argument2 - 1 | 0xffffffc0) + 1;
  }
  return argument1 + ((int64_t)(int)argument2 + 8) * 4;
}
}   // namespace f4m_141a4fe60

// @f4 0x141a4fe80
namespace f4m_141a4fe80 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_141a4fe80();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_141a4fe80()
{
    return form;
}
}   // namespace f4m_141a4fe80

// @f4 0x141a4fe90
namespace f4m_141a4fe90 {
// src: PC_PDB_2019 0x141a4fe90
namespace hkbInternal {
namespace hks {
class StructInst {
private:
    unsigned char * getStart() const;
};
}
}

unsigned char * hkbInternal::hks::StructInst::getStart() const
{
    return reinterpret_cast<unsigned char *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x10);
}
}   // namespace f4m_141a4fe90

// @f4 0x141a4fea0
namespace f4m_141a4fea0 {
// addr: 0x141a4fea0
// src: FUN_141a4fea0 game code layout

struct Middle_141a4fea0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* leaf;
};

struct Source_141a4fea0
{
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
    Middle_141a4fea0* middle;
    void* unk68;
    void* target;
};

struct Result_141a4fea0
{
    Source_141a4fea0* source;
    Middle_141a4fea0* middle;
    void* leaf;
    uint32_t unk18;
};

Result_141a4fea0* FUN_141a4fea0(Source_141a4fea0* source, Result_141a4fea0* result)
{
    if (source->target != 0)
    {
        result->source = source;
        Middle_141a4fea0* middle = source->middle;
        result->middle = middle;
        result->leaf = middle->leaf;
        result->unk18 = 0;
        return result;
    }

    result->source = source;
    result->middle = 0;
    result->leaf = 0;
    result->unk18 = 0;
    return result;
}
}   // namespace f4m_141a4fea0

// @f4 0x141a4fee0
namespace f4m_141a4fee0 {
struct Node_141a4fee0
{
    uint8_t unk00[0x600];     
    Node_141a4fee0* unk600;   
    uint8_t unk608[0x18];     
    Node_141a4fee0* unk620;   
    uint8_t unk628[8];        
    void* unk630;             
};

struct Result_141a4fee0
{
    Node_141a4fee0* unk00;    
    Node_141a4fee0* unk08;    
    Node_141a4fee0* unk10;    
    uint32_t unk18;           
};

Result_141a4fee0* FUN_141a4fee0(Node_141a4fee0* __restrict node, Result_141a4fee0* result)
{
    result->unk00 = node;

    if (node->unk630 != 0)
    {
        Node_141a4fee0* parent = node->unk620;
        result->unk08 = parent;
        result->unk10 = parent->unk600;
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
}   // namespace f4m_141a4fee0

// @f4 0x141a4ff20
namespace f4m_141a4ff20 {
struct Inner_141a4ff20
{
    uint8_t unk00[0x100];
    void* unk100;              
};

struct Owner_141a4ff20
{
    uint8_t unk00[0x120];
    Inner_141a4ff20* unk120;   
    uint8_t unk128[8];
    void* unk130;              
};

struct Result_141a4ff20
{
    Owner_141a4ff20* owner;    
    Inner_141a4ff20* inner;    
    void* unk10;               
    uint32_t unk18;            
};

Result_141a4ff20* FUN_141a4ff20(Owner_141a4ff20* owner, Result_141a4ff20* result)
{
    if (owner->unk130 != 0)
    {
        result->owner = owner;
        Inner_141a4ff20* inner = owner->unk120;
        result->inner = inner;
        result->unk10 = inner->unk100;
        result->unk18 = 0;
    }
    else
    {
        result->owner = owner;
        result->inner = 0;
        result->unk10 = 0;
        result->unk18 = 0;
    }

    return result;
}
}   // namespace f4m_141a4ff20

// @f4 0x141a4ff60
namespace f4m_141a4ff60 {
// addr: 0x141a4fea0
// src: FUN_141a4ff60 game code layout

struct Middle_141a4fea0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* leaf;
};

struct Source_141a4fea0
{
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
    Middle_141a4fea0* middle;
    void* unk68;
    void* target;
};

struct Result_141a4fea0
{
    Source_141a4fea0* source;
    Middle_141a4fea0* middle;
    void* leaf;
    uint32_t unk18;
};

Result_141a4fea0* FUN_141a4ff60(Source_141a4fea0* source, Result_141a4fea0* result)
{
    if (source->target != 0)
    {
        result->source = source;
        Middle_141a4fea0* middle = source->middle;
        result->middle = middle;
        result->leaf = middle->leaf;
        result->unk18 = 0;
        return result;
    }

    result->source = source;
    result->middle = 0;
    result->leaf = 0;
    result->unk18 = 0;
    return result;
}
}   // namespace f4m_141a4ff60

// @f4 0x141a4ffa0
namespace f4m_141a4ffa0 {
struct Node_141a4ffa0
{
    uint8_t unk00[0x1960];       
    Node_141a4ffa0* unk1960;     
    uint8_t unk1968[0x18];       
    Node_141a4ffa0* unk1980;     
    uint8_t unk1988[8];          
    void* unk1990;               
};

struct Result_141a4ffa0
{
    Node_141a4ffa0* unk00;       
    Node_141a4ffa0* unk08;       
    Node_141a4ffa0* unk10;       
    uint32_t unk18;              
};

Result_141a4ffa0* FUN_141a4ffa0(Node_141a4ffa0* node, Result_141a4ffa0* __restrict result)
{
    result->unk00 = node;

    if (node->unk1990 != 0)
    {
        Node_141a4ffa0* parent = node->unk1980;
        result->unk08 = parent;
        result->unk10 = parent->unk1960;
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
}   // namespace f4m_141a4ffa0

// @f4 0x141a4ffe0
namespace f4m_141a4ffe0 {
struct Inner_141a4ffe0
{
    uint8_t unk00[0x100];
    void* unk100;              
};

struct Owner_141a4ffe0
{
    uint8_t unk00[0x120];
    Inner_141a4ffe0* unk120;   
    uint8_t unk128[8];
    void* unk130;              
};

struct Result_141a4ffe0
{
    Owner_141a4ffe0* owner;    
    Inner_141a4ffe0* inner;    
    void* unk10;               
    uint32_t unk18;            
};

Result_141a4ffe0* FUN_141a4ffe0(Owner_141a4ffe0* owner, Result_141a4ffe0* result)
{
    if (owner->unk130 != 0)
    {
        result->owner = owner;
        Inner_141a4ffe0* inner = owner->unk120;
        result->inner = inner;
        result->unk10 = inner->unk100;
        result->unk18 = 0;
    }
    else
    {
        result->owner = owner;
        result->inner = 0;
        result->unk10 = 0;
        result->unk18 = 0;
    }

    return result;
}
}   // namespace f4m_141a4ffe0
