// src/f4staging/f4blk_142bc0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142bc0000
namespace f4m_142bc0000 {
class Setting;

void FUN_140024120();
void FUN_141c91ef0(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* DAT_145edb528;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        FUN_140024120();
        DAT_145edb528->RemoveSetting(this);
        FUN_141c91ef0(this);
    }
};

// The INI setting "uMaxInteriorWaterReflections:Water".
extern SettingT<INISettingCollection> DAT_14374a828;

// Exit-time destructor of the INI setting "uMaxInteriorWaterReflections:Water".  src: STRING "uMaxInteriorWaterReflections:Water" (the setting's key)
void DestroyINISetting_uMaxInteriorWaterReflections_Water()
{
    DAT_14374a828.~SettingT();
}
}   // namespace f4m_142bc0000

// @f4 0x142bc00c0
namespace f4m_142bc00c0 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void FUN_142bc00c0()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bc00c0

// @f4 0x142bc0120
namespace f4m_142bc0120 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc0120()
{
}
}   // namespace f4m_142bc0120

// @f4 0x142bc0130
namespace f4m_142bc0130 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_142bc0130()
{
}
}   // namespace f4m_142bc0130

// @f4 0x142bc0140
namespace f4m_142bc0140 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray DAT_145a57b70;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void FUN_142bc0140() {
    if (DAT_145a57b70.allocator.data) {
        uint32_t size = DAT_145a57b70.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(DAT_145a57b70.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    FUN_141b0f2e0(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        DAT_145a57b70.allocator.Deallocate();
        DAT_145a57b70.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145a57b70.base);
    FUN_141b11250(&DAT_145a57b70.allocator);
}
}   // namespace f4m_142bc0140

// @f4 0x142bc0200
namespace f4m_142bc0200 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray DAT_145a57b50;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void FUN_142bc0200() {
    if (DAT_145a57b50.allocator.data) {
        uint32_t size = DAT_145a57b50.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(DAT_145a57b50.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    FUN_141b0f2e0(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        DAT_145a57b50.allocator.Deallocate();
        DAT_145a57b50.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145a57b50.base);
    FUN_141b11250(&DAT_145a57b50.allocator);
}
}   // namespace f4m_142bc0200

// @f4 0x142bc02c0
namespace f4m_142bc02c0 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray DAT_145a57b88;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void FUN_142bc02c0() {
    if (DAT_145a57b88.allocator.data) {
        uint32_t size = DAT_145a57b88.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(DAT_145a57b88.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    FUN_141b0f2e0(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        DAT_145a57b88.allocator.Deallocate();
        DAT_145a57b88.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145a57b88.base);
    FUN_141b11250(&DAT_145a57b88.allocator);
}
}   // namespace f4m_142bc02c0

// @f4 0x142bc0380
namespace f4m_142bc0380 {
struct HandleObject
{
    virtual void Destroy();
    virtual void DeleteThis();
    long referenceState;
};

struct HandleEntry
{
    HandleObject* object;
    uint64_t state;
};

extern HandleEntry DAT_1458cd038;

void FUN_142bc0380()
{

    int32_t remaining = 0x1fffff;
    HandleEntry* entry = &DAT_1458cd038;
    for (; remaining >= 0; --remaining)
    {
        HandleObject* object = (--entry)->object;
        if (object && ((_InterlockedDecrement(&object->referenceState) & 0x3ff) == 0))
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bc0380

// @f4 0x142bc0400
namespace f4m_142bc0400 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray DAT_145a57c40;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void FUN_142bc0400() {
    if (DAT_145a57c40.allocator.data) {
        uint32_t size = DAT_145a57c40.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(DAT_145a57c40.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    FUN_141b0f2e0(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        DAT_145a57c40.allocator.Deallocate();
        DAT_145a57c40.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145a57c40.base);
    FUN_141b11250(&DAT_145a57c40.allocator);
}
}   // namespace f4m_142bc0400

// @f4 0x142bc04c0
namespace f4m_142bc04c0 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray DAT_145a57e38;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void FUN_142bc04c0() {
    if (DAT_145a57e38.allocator.data) {
        uint32_t size = DAT_145a57e38.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(DAT_145a57e38.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    FUN_141b0f2e0(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        DAT_145a57e38.allocator.Deallocate();
        DAT_145a57e38.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145a57e38.base);
    FUN_141b11250(&DAT_145a57e38.allocator);
}
}   // namespace f4m_142bc04c0

// @f4 0x142bc0580
namespace f4m_142bc0580 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray DAT_145a57eb0;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void FUN_142bc0580() {
    if (DAT_145a57eb0.allocator.data) {
        uint32_t size = DAT_145a57eb0.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(DAT_145a57eb0.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    FUN_141b0f2e0(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        DAT_145a57eb0.allocator.Deallocate();
        DAT_145a57eb0.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145a57eb0.base);
    FUN_141b11250(&DAT_145a57eb0.allocator);
}
}   // namespace f4m_142bc0580

// @f4 0x142bc0640
namespace f4m_142bc0640 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray DAT_145a57d58;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void FUN_142bc0640() {
    if (DAT_145a57d58.allocator.data) {
        uint32_t size = DAT_145a57d58.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(DAT_145a57d58.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    FUN_141b0f2e0(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        DAT_145a57d58.allocator.Deallocate();
        DAT_145a57d58.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145a57d58.base);
    FUN_141b11250(&DAT_145a57d58.allocator);
}
}   // namespace f4m_142bc0640

// @f4 0x142bc0700
namespace f4m_142bc0700 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray DAT_145a57e50;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void FUN_142bc0700() {
    if (DAT_145a57e50.allocator.data) {
        uint32_t size = DAT_145a57e50.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(DAT_145a57e50.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    FUN_141b0f2e0(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        DAT_145a57e50.allocator.Deallocate();
        DAT_145a57e50.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145a57e50.base);
    FUN_141b11250(&DAT_145a57e50.allocator);
}
}   // namespace f4m_142bc0700

// @f4 0x142bc07c0
namespace f4m_142bc07c0 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray DAT_145a57ba8;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void FUN_142bc07c0() {
    if (DAT_145a57ba8.allocator.data) {
        uint32_t size = DAT_145a57ba8.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(DAT_145a57ba8.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    FUN_141b0f2e0(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        DAT_145a57ba8.allocator.Deallocate();
        DAT_145a57ba8.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145a57ba8.base);
    FUN_141b11250(&DAT_145a57ba8.allocator);
}
}   // namespace f4m_142bc07c0

// @f4 0x142bc0880
namespace f4m_142bc0880 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray DAT_145a57bc8;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void FUN_142bc0880() {
    if (DAT_145a57bc8.allocator.data) {
        uint32_t size = DAT_145a57bc8.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(DAT_145a57bc8.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    FUN_141b0f2e0(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        DAT_145a57bc8.allocator.Deallocate();
        DAT_145a57bc8.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145a57bc8.base);
    FUN_141b11250(&DAT_145a57bc8.allocator);
}
}   // namespace f4m_142bc0880

// @f4 0x142bc0940
namespace f4m_142bc0940 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray DAT_145a57c70;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void FUN_142bc0940() {
    if (DAT_145a57c70.allocator.data) {
        uint32_t size = DAT_145a57c70.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(DAT_145a57c70.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    FUN_141b0f2e0(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        DAT_145a57c70.allocator.Deallocate();
        DAT_145a57c70.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145a57c70.base);
    FUN_141b11250(&DAT_145a57c70.allocator);
}
}   // namespace f4m_142bc0940

// @f4 0x142bc0a00
namespace f4m_142bc0a00 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray DAT_145a57e20;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void FUN_142bc0a00() {
    if (DAT_145a57e20.allocator.data) {
        uint32_t size = DAT_145a57e20.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(DAT_145a57e20.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    FUN_141b0f2e0(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        DAT_145a57e20.allocator.Deallocate();
        DAT_145a57e20.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145a57e20.base);
    FUN_141b11250(&DAT_145a57e20.allocator);
}
}   // namespace f4m_142bc0a00

// @f4 0x142bc0ac0
namespace f4m_142bc0ac0 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray DAT_145a57cc0;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void FUN_142bc0ac0() {
    if (DAT_145a57cc0.allocator.data) {
        uint32_t size = DAT_145a57cc0.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(DAT_145a57cc0.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    FUN_141b0f2e0(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        DAT_145a57cc0.allocator.Deallocate();
        DAT_145a57cc0.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145a57cc0.base);
    FUN_141b11250(&DAT_145a57cc0.allocator);
}
}   // namespace f4m_142bc0ac0

// @f4 0x142bc0b80
namespace f4m_142bc0b80 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

inline void FreeAllocation(void* allocation)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, allocation, false);
}

struct CacheEntry
{
    uint64_t key;
    void* allocation;
    size_t length;
};

struct CacheStorage
{
    CacheEntry* entries;
    uint32_t capacity;
};

extern CacheStorage DAT_145a57bf8;
extern uint32_t DAT_145a57c08;
void FUN_141b111f0(CacheStorage* storage);
void FUN_141b10fc0(uint32_t* count);
void FUN_141b11250(CacheStorage* storage);

void FUN_142bc0b80()
{
    CacheEntry* entry = DAT_145a57bf8.entries;
    if (entry)
    {
        const uint32_t count = DAT_145a57c08;
        void* emptyAllocation = 0;
        if (count != 0)
        {
            size_t remaining = count;
            do
            {
                void* allocation = entry->allocation;
                if (allocation)
                {
                    FreeAllocation(allocation);
                    entry->allocation = emptyAllocation;
                }
                ++entry;
            } while (--remaining);
        }
        FUN_141b111f0(&DAT_145a57bf8);
        DAT_145a57c08 = 0;
    }
    FUN_141b10fc0(&DAT_145a57c08);
    FUN_141b11250(&DAT_145a57bf8);
}
}   // namespace f4m_142bc0b80

// @f4 0x142bc0c40
namespace f4m_142bc0c40 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray DAT_145a57cf0;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void FUN_142bc0c40() {
    if (DAT_145a57cf0.allocator.data) {
        uint32_t size = DAT_145a57cf0.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(DAT_145a57cf0.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    FUN_141b0f2e0(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        DAT_145a57cf0.allocator.Deallocate();
        DAT_145a57cf0.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145a57cf0.base);
    FUN_141b11250(&DAT_145a57cf0.allocator);
}
}   // namespace f4m_142bc0c40

// @f4 0x142bc0d00
namespace f4m_142bc0d00 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray DAT_145a57de8;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void FUN_142bc0d00() {
    if (DAT_145a57de8.allocator.data) {
        uint32_t size = DAT_145a57de8.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(DAT_145a57de8.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    FUN_141b0f2e0(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        DAT_145a57de8.allocator.Deallocate();
        DAT_145a57de8.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145a57de8.base);
    FUN_141b11250(&DAT_145a57de8.allocator);
}
}   // namespace f4m_142bc0d00

// @f4 0x142bc0dc0
namespace f4m_142bc0dc0 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray DAT_145a57c28;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void FUN_142bc0dc0() {
    if (DAT_145a57c28.allocator.data) {
        uint32_t size = DAT_145a57c28.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(DAT_145a57c28.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    FUN_141b0f2e0(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        DAT_145a57c28.allocator.Deallocate();
        DAT_145a57c28.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145a57c28.base);
    FUN_141b11250(&DAT_145a57c28.allocator);
}
}   // namespace f4m_142bc0dc0

// @f4 0x142bc0e80
namespace f4m_142bc0e80 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray DAT_145a57d70;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void FUN_142bc0e80() {
    if (DAT_145a57d70.allocator.data) {
        uint32_t size = DAT_145a57d70.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(DAT_145a57d70.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    FUN_141b0f2e0(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        DAT_145a57d70.allocator.Deallocate();
        DAT_145a57d70.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145a57d70.base);
    FUN_141b11250(&DAT_145a57d70.allocator);
}
}   // namespace f4m_142bc0e80

// @f4 0x142bc0f40
namespace f4m_142bc0f40 {
struct Entry {
    uint64_t field_0;
    void* resource;
    uint64_t field_10;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern EntryArray DAT_145a57ee8;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys a global array of entries, freeing the resource each one holds.
void FUN_142bc0f40() {
    if (DAT_145a57ee8.allocator.data) {
        uint32_t size = DAT_145a57ee8.base.size;
        if (size != 0) {
            Entry* entry = static_cast<Entry*>(DAT_145a57ee8.allocator.data);
            uint64_t count = size;
            do {
                void* resource = entry->resource;
                if (resource) {
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    FUN_141b0f2e0(&DAT_1438cc980, resource, 0);
                    entry->resource = 0;
                }
                ++entry;
            } while (--count != 0);
        }
        DAT_145a57ee8.allocator.Deallocate();
        DAT_145a57ee8.base.size = 0;
    }
    FUN_141b10fc0(&DAT_145a57ee8.base);
    FUN_141b11250(&DAT_145a57ee8.allocator);
}
}   // namespace f4m_142bc0f40
