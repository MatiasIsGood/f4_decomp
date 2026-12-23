// src/f4staging/f4blk_141250000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x141259120
namespace f4m_141259120 {
// src: PC_PDB_2019 0x141259120 (function name)
// src: PDB 1.10.155 (class, class template, member, method and parameter names and the layout of the stand-in types)

// src: PDB 1.10.155 (class template and members)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();

protected:
    BSTSingletonImplicit();
    ~BSTSingletonImplicit();
};

namespace BSResource
{
    // src: PDB 1.10.155 (class and members)
    class RemapTable : public BSTSingletonImplicit<RemapTable>
    {
    public:
        RemapTable();
        ~RemapTable();

        const char* QTable() const;
        int RemapChar(int aiChar) const { return TableA[aiChar & 0xFF]; }

    private:
        char TableA[256];
    };
}

// src: PC_PDB_2019 0x140127220
char* BSstristr(char*, const char*);

// src: PDB 1.10.155 (class and member)
class BookMenu
{
protected:
    void GetIMGTagFilename(char* astrBookText, unsigned int auiStrLength, unsigned int auiTagOffset, char* astrFilename);
};

// src: PC_PDB_2019 0x141259120
void BookMenu::GetIMGTagFilename(char* astrBookText, unsigned int auiStrLength, unsigned int auiTagOffset, char* astrFilename)
{
    unsigned int uiNameStart = auiTagOffset + 9;
    unsigned int uiNameEnd = 0;

    if (uiNameStart < auiStrLength)
    {
        for (unsigned int uiScan = uiNameStart + 1; uiNameEnd == 0 && uiScan < auiStrLength; ++uiScan)
        {
            if (astrBookText[uiScan] == '\'' || astrBookText[uiScan] == '"')
                uiNameEnd = uiScan;
        }

        if (uiNameEnd != 0)
        {
            for (unsigned int uiScan = uiNameStart + 7; uiScan <= uiNameEnd; ++uiScan)
                astrBookText[uiScan] = (char)BSTSingletonImplicit<BSResource::RemapTable>::QInstance().RemapChar(astrBookText[uiScan]);

            if (BSstristr(astrBookText + uiNameStart, "img://"))
                uiNameStart += 6;

            if (uiNameEnd > uiNameStart + 1)
                strncpy_s(astrFilename, uiNameEnd - uiNameStart - 1 + sizeof(char), astrBookText + uiNameStart + 1, uiNameEnd - uiNameStart - 1);
        }
    }
}
}   // namespace f4m_141259120

// @f4 0x141259210
namespace f4m_141259210 {
// The global mode flag.  src: reasoned name
extern "C" char DAT_145adb1a0;

// Applies the new selection to the object.  src: reasoned name
extern "C" void FUN_1412585a0(void* aSelf, int a2, int aFlag, int a4);

// Rebuilds the object's state.  src: reasoned name
extern "C" void FUN_141258a60(void* aSelf);

// Applies the selection and rebuilds the state.
// src: reasoned name
void FUN_141259210(void* self, int a2)
{
    int flag = (DAT_145adb1a0 == 0);
    FUN_1412585a0(self, a2 | -1, flag, -1);
    FUN_141258a60(self);
}
}   // namespace f4m_141259210

// @f4 0x141259710
namespace f4m_141259710 {
extern "C" uint32_t FUN_141b42170(void* self);
extern "C" bool FUN_14016cb70(void* self, uint32_t value);
extern "C" void* FUN_141b41fe0(void* self);
extern "C" void FUN_1412be320(void* self);

extern "C" int FUN_141259710(void* self, uint8_t* obj)
{
    uint32_t value = FUN_141b42170(obj + 0x10);
    if (FUN_14016cb70(obj + 8, value)) {
        void* p = FUN_141b41fe0(obj + 0x10);
        FUN_1412be320(p);
    }
    return 1;
}
}   // namespace f4m_141259710

// @f4 0x141259760
namespace f4m_141259760 {
struct Object;
struct BookMenu;
struct Object3;

struct Object
{
    Object3* m0; // +0x0
};

struct BookMenu
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x68];
    unsigned char m68; // +0x68
};

void FUN_1404338f0(void*, void*, void*);

bool FUN_141259760(BookMenu* apThis, Object* aspNewGraph)
{
    if (aspNewGraph->m0 != 0)
    {
        if (((uint8_t*)apThis - 0xe0) != 0)
        {
            FUN_1404338f0(&aspNewGraph->m0->m68, &apThis->m18, aspNewGraph->m0);
            return true;
        }
        FUN_1404338f0(&aspNewGraph->m0->m68, 0, aspNewGraph->m0);
        return true;
    }
    return false;
}
}   // namespace f4m_141259760

// @f4 0x1412597b0
namespace f4m_1412597b0 {
extern char DAT_145adb220[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_1412597b0(char* p0)
{
    char* v1 = *reinterpret_cast<char**>(p0);
    (*reinterpret_cast<void (***)(char*, char*)>(p0))[1](p0, DAT_145adb220);
}
}   // namespace f4m_1412597b0

// @f4 0x1412597d0
namespace f4m_1412597d0 {
// Reasoned: hands the object at 0x38 to FUN_14081dbb0 (with the flag set) when there is one.
struct FUN_1412597d0_Owner
{
    void FUN_14081dbb0(void* object, bool flag);
    void FUN_1412597d0();

    uint8_t unk00[0x38];
    void*   object; // 0x38
};

void FUN_1412597d0_Owner::FUN_1412597d0()
{
    if (object)
        FUN_14081dbb0(object, true);
}
}   // namespace f4m_1412597d0

// @f4 0x1412597f0
namespace f4m_1412597f0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1412597f0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1412597f0

// @f4 0x141259800
namespace f4m_141259800 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141259800(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141259800

// @f4 0x141259880
namespace f4m_141259880 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141259880(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141259880

// @f4 0x141259900
namespace f4m_141259900 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141259900(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141259900

// @f4 0x141259980
namespace f4m_141259980 {
extern unsigned char* DAT_1458cf070;
void FUN_14010ced0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141259980(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010ced0(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141259980

// @f4 0x141259a00
namespace f4m_141259a00 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141259a00(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141259a00

// @f4 0x141259a90
namespace f4m_141259a90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141259a90(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141259a90

// @f4 0x141259ae0
namespace f4m_141259ae0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141259ae0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141259ae0

// @f4 0x141259b40
namespace f4m_141259b40 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry141259b40 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager141259b40 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager141259b40* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry141259b40* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_141259b40(void* context, Entry141259b40** item)
{
    EntryManager141259b40* manager = DAT_1458cd0a0;
    Entry141259b40* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_141259b40

// @f4 0x141259b90
namespace f4m_141259b90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141259b90(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141259b90

// @f4 0x141259bf0
namespace f4m_141259bf0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_141259bf0(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_141259bf0

// @f4 0x141259c10
namespace f4m_141259c10 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* owner, void* entry);

bool FUN_141259c10(void* entry)
{
    FUN_1400ee6d0(DAT_1458d0800, entry);
    return true;
}
}   // namespace f4m_141259c10

// @f4 0x141259c40
namespace f4m_141259c40 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void FUN_140109b50(void* database, void** handle);

bool FUN_141259c40(void*, void** handle)
{
    FUN_140109b50(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_141259c40

// @f4 0x141259c60
namespace f4m_141259c60 {
extern void* DAT_1458cf070;
void FUN_140109b50(void* owner, void* entry);

bool FUN_141259c60(void* entry)
{
    FUN_140109b50(DAT_1458cf070, entry);
    return true;
}
}   // namespace f4m_141259c60

// @f4 0x141259cb0
namespace f4m_141259cb0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_141259cb0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_141259cb0

// @f4 0x141259cd0
namespace f4m_141259cd0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_141259cd0(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_141259cd0

// @f4 0x141259d20
namespace f4m_141259d20 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void FUN_141b10fd0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* FUN_141259d20(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_141259d20

// @f4 0x141259d40
namespace f4m_141259d40 {
struct BookMenuRegistration;
struct UIRegistry;
struct UIRegistryStorage;
struct MenuOpenContext;
struct Menu;

extern UIRegistry* DAT_1458d0898;
extern UIRegistryStorage DAT_145a66dd0;
UIRegistry* FUN_1420419c0(UIRegistryStorage* storage);
Menu* FUN_14125a030();
void FUN_142043cf0(UIRegistry* registry, const char* name, Menu* (*create)(), MenuOpenContext* context);

inline UIRegistry* GetMenuRegistry()
{
    UIRegistry* registry = DAT_1458d0898;
    if (!registry)
    {
        registry = FUN_1420419c0(&DAT_145a66dd0);
        DAT_1458d0898 = registry;
    }
    return registry;
}

BookMenuRegistration* FUN_141259d40(BookMenuRegistration* registration, MenuOpenContext* context)
{
    FUN_142043cf0(GetMenuRegistry(), "BookMenu", FUN_14125a030, context);
    return registration;
}
}   // namespace f4m_141259d40

// @f4 0x141259da0
namespace f4m_141259da0 {
void* FUN_141259da0(void* value)
{
    return value;
}
}   // namespace f4m_141259da0

// @f4 0x141259db0
namespace f4m_141259db0 {
extern void FUN_142114350(void* elem);
extern void FUN_141b10fc0(void* base);
extern void FUN_141b11250(void* alloc);

void FUN_141259db0(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                FUN_142114350(data);
                data += 0x18;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    FUN_141b10fc0(reinterpret_cast<uint8_t*>(self) + 0x10);
    FUN_141b11250(self);
}
}   // namespace f4m_141259db0

// @f4 0x141259e30
namespace f4m_141259e30 {
// Does nothing (an empty override or callback).
void FUN_141259e30()
{
}
}   // namespace f4m_141259e30

// @f4 0x141259e40
namespace f4m_141259e40 {
struct Entry18
{
	void* pA;
	void* pB;
	void* pC;
};

Entry18* FUN_141259e40(Entry18** apThis, unsigned int auiIndex)
{
	return &(*apThis)[auiIndex];
}
}   // namespace f4m_141259e40

// @f4 0x141259e80
namespace f4m_141259e80 {
extern "C" void FUN_141257890(void *obj);

struct AllocatorStub
{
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
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *DAT_146577eb0;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *FUN_141259e80(unsigned int flag);
};

void *ObjectStub::FUN_141259e80(unsigned int flag)
{
    FUN_141257890(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_141259e80

// @f4 0x141259f30
namespace f4m_141259f30 {
struct BSScaleformExternalTexture;  // BSScaleformExternalTexture

// BSTArray<BSScaleformExternalTexture, BSTArrayHeapAllocator>
struct BSScaleformExternalTextureArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSScaleformExternalTextureArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(BSScaleformExternalTexture) */);
}
}   // namespace f4m_141259f30

// @f4 0x141259f70
namespace f4m_141259f70 {
struct Element_141259f70
{
    void FUN_142114350() throw();
    char pad[0x18];
};

class Array_141259f70 : public BSTArrayHeapAllocator
{
public:
    void FUN_141259f70(bool freeMemory);

    BSTArrayBase base;      // 0x10
};

void Array_141259f70::FUN_141259f70(bool freeMemory)
{
    Element_141259f70* element = (Element_141259f70*)data;
    if (element)
    {
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count; ++i)
            element[i].FUN_142114350();
        if (freeMemory)
            Deallocate();
        base.size = 0;
    }
}
}   // namespace f4m_141259f70

// @f4 0x141259fe0
namespace f4m_141259fe0 {
void FUN_142114320(void* item);

struct Item_141259fe0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct ItemArray_141259fe0
{
    Item_141259fe0* items;
};

void FUN_141259fe0(ItemArray_141259fe0* array, uint32_t index, uint32_t count)
{
    Item_141259fe0* item = &array->items[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (item != 0)
            FUN_142114320(item);
        ++item;
    }
}
}   // namespace f4m_141259fe0
