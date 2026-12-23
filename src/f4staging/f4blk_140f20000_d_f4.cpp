// src/f4staging/f4blk_140f20000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140f2de20
namespace f4m_140f2de20 {

// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString destructor)
class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

void FUN_141b41ca0(BSFixedString* string);

class Unknown140f2de20Arg {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40(bool* value);
};

void FUN_14253a440(bool value, BSFixedString* string);

// A reference-counted object whose count sits at 0x08.
class Unknown140f2de20Object {
public:
    virtual ~Unknown140f2de20Object();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70(Unknown140f2de20Arg* arg);

    uint32_t refCount;
};

// Holds a reference to an Unknown140f2de20Object.
class Unknown140f2de20Ptr {
public:
    Unknown140f2de20Ptr() : object(nullptr) {}
    ~Unknown140f2de20Ptr()
    {
        Unknown140f2de20Object* held = object;
        if (held && !_InterlockedDecrement(reinterpret_cast<long*>(&held->refCount))) {
            delete held;
        }
    }
    Unknown140f2de20Ptr& operator=(Unknown140f2de20Object* other)
    {
        if (other != object) {
            Unknown140f2de20Object* old = object;
            if (other) {
                _InterlockedIncrement(reinterpret_cast<long*>(&other->refCount));
            }
            object = other;
            if (old && !_InterlockedDecrement(reinterpret_cast<long*>(&old->refCount))) {
                delete old;
            }
        }
        return *this;
    }

    Unknown140f2de20Object* object;
};

class Unknown140f2de20Value {
public:
    virtual void Unk00();
    virtual Unknown140f2de20Object* Unk08();
};

struct Unknown140f2de20Entry {
    const char* key;
    Unknown140f2de20Value* value;
    Unknown140f2de20Entry* next;
};

void FUN_141b10830(uint32_t* hash, const char* key, uint32_t seed);

// A manager holding a hash table of values keyed by name, its entries in a buffer of its own.
class Unknown140f2f950 {
public:
    Unknown140f2de20Entry* Find(const BSFixedString& key) const
    {
        Unknown140f2de20Entry* result = nullptr;
        uint32_t hash;
        FUN_141b10830(&hash, key.data, 0);
        if (entries) {
            Unknown140f2de20Entry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key.data) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t unk14;
    Unknown140f2de20Entry* sentinel;
    Unknown140f2de20Entry buffer[32];
    Unknown140f2de20Entry* entries;
};

Unknown140f2f950* FUN_140f2f950();

class Unknown1424ee570;
bool FUN_1424ee570(Unknown1424ee570* owner, BSFixedString* name, Unknown140f2de20Ptr* out);

class Unknown140f2de20 {
public:
    Unknown1424ee570* unk00;

    int FUN_140f2de20(Unknown140f2de20Arg* arg);
};

// Reads a flag from the argument and builds a name from it, then looks the object up by that name, first through the
// owner and then through the manager's table, and lets the object found read the argument.
int Unknown140f2de20::FUN_140f2de20(Unknown140f2de20Arg* arg)
{
    int result = 1;
    BSFixedString name;
    FUN_141b41ca0(&name);
    bool flag;
    arg->Unk40(&flag);
    FUN_14253a440(flag, &name);
    Unknown140f2de20Ptr object;
    if (!FUN_1424ee570(unk00, &name, &object)) {
        Unknown140f2de20Object* found = nullptr;
        Unknown140f2de20Entry* entry = FUN_140f2f950()->Find(name);
        if (entry) {
            Unknown140f2de20Value* value = entry->value;
            if (value) {
                found = value->Unk08();
            }
        }
        object = found;
    }
    if (object.object) {
        object.object->Unk70(arg);
    } else {
        result = 0;
    }
    return result;
}
}   // namespace f4m_140f2de20
