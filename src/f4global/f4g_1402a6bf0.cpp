// src: PC_PDB_2019 0x1402a6bf0
#include "f4_common.h"
#include "BSTArray.h"

class TESForm { public: uint8_t pad[0x20]; };
class BGSLocalizedString { public: void SetString(const char* str); uint8_t pad[8]; };

namespace BGSCharacterTint {
enum EntrySlot { eSlotNone = 0 };
namespace Template {
class Entry {
public:
    static Entry* Create(::BGSCharacterTint::EntrySlot slot, unsigned short id, ::TESForm* owner);
    uint8_t pad0[8];
    BGSLocalizedString Name;
    uint8_t pad1[0x16];
};

class Group {
public:
    Entry* AddEntry(::BGSCharacterTint::EntrySlot slot, unsigned short id, ::TESForm* owner, const char* name);
    uint8_t pad0[0x10];
    struct EntriesArray {
        void* data;
        uint32_t capacity;
        uint32_t size;
        BSTArrayBase base;
    } EntriesA;
};
}
}

extern const char DAT_142c4bb83[];

using namespace BGSCharacterTint;
BGSCharacterTint::Template::Entry* BGSCharacterTint::Template::Group::AddEntry(
    EntrySlot slot, unsigned short id, TESForm* owner, const char* name)
{
    Entry* e = Entry::Create(slot, id, owner);
    if (e != nullptr) {
        EntriesArray* arr = &EntriesA;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor((BSTArrayHeapAllocator*)arr);
        uint32_t idx = arr->base.AddUninitialized(functor, arr->capacity, 8);
        if (idx != 0xFFFFFFFF) {
            Entry** dst = (Entry**)arr->data + idx;
            if (dst != nullptr) *dst = e;
        }
        if (name != nullptr) e->Name.SetString(name);
        else e->Name.SetString(DAT_142c4bb83);
    }
    return e;
}
