// src/f4staging/f4blk_1406c0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1406ca410
namespace f4m_1406ca410 {
struct FUN_1406ca410_Sub {
    void* vtable;
};

struct FUN_1406ca410_Obj {
    uint64_t unk00;
    FUN_1406ca410_Sub* unk08;
    FUN_1406ca410_Sub* unk10;
};

extern "C" void FUN_1406ca410(FUN_1406ca410_Obj* self, void* arg)
{
    FUN_1406ca410_Sub* a = self->unk08;
    if (a != nullptr) {
        void** vt = *reinterpret_cast<void***>(a);
        reinterpret_cast<void(*)(FUN_1406ca410_Sub*)>(vt[0x1A])(a);
    }
    FUN_1406ca410_Sub* b = self->unk10;
    if (b != nullptr) {
        void** vt = *reinterpret_cast<void***>(b);
        reinterpret_cast<void(*)(FUN_1406ca410_Sub*, void*)>(vt[0x1A])(b, arg);
    }
}
}   // namespace f4m_1406ca410

// @f4 0x1406caf10
namespace f4m_1406caf10 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1406caf10(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_1406caf10

// @f4 0x1406caf40
namespace f4m_1406caf40 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1406caf40(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_1406caf40

// @f4 0x1406caf60
namespace f4m_1406caf60 {
struct BSFixedString_1406caf60 {
    const char* data;
};

struct _Obj_1406caf60 {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct _Val_1406caf60 {
    void** vtbl;
    _Obj_1406caf60* GetObj() {
        typedef _Obj_1406caf60* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct _Entry_1406caf60 {
    const char* key;
    _Val_1406caf60* val;
    _Entry_1406caf60* next;
};

extern "C" {
    extern BSFixedString_1406caf60 DAT_145a030d0;
    void FUN_141b10830(uint32_t* outHash, const char* key, uint32_t seed);
}

struct _Table_1406caf60 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    _Entry_1406caf60* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    _Entry_1406caf60* entries;

    _Entry_1406caf60* Find(uint32_t h, const BSFixedString_1406caf60& key) {
        _Entry_1406caf60* res = 0;
        if (entries) {
            _Entry_1406caf60* cur = &entries[h & (capacity - 1)];
            if (cur && cur->next) {
                do {
                    if (cur->key == key.data) {
                        res = cur;
                        break;
                    }
                    cur = cur->next;
                } while (cur && cur != sentinel);
            }
        }
        return res;
    }
};

extern "C" _Table_1406caf60* FUN_140012080();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry_1406caf60() {
    _Table_1406caf60* tbl = FUN_140012080();
    const BSFixedString_1406caf60& k = DAT_145a030d0;
    uint32_t h;
    FUN_141b10830(&h, k.data, 0);
    _Entry_1406caf60* found = tbl->Find(h, k);
    if (found && found->val) {
        _Obj_1406caf60* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace f4m_1406caf60
