// src/f4staging/f4blk_1409f0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include "TESForm.h"

// @f4 0x1409f00d0
namespace f4m_1409f00d0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A keyword.  src: RTTI
class BGSKeyword;
// The data of one instance of an object.  src: RTTI
class TBO_InstanceData;

// The keywords of a form.  src: RTTI; virtual functions src: modding community (CommonLibF4, names)
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(BGSKeyword* keyword, TBO_InstanceData* data);
};

// A hash table: a set of keywords.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class KeywordSet {
public:
    struct Entry {
        BGSKeyword* key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<BGSKeyword*,BSTScatterTableDefaultHashPolicy,BSTScatte  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_1409f00d0(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_5b65a8b54432dcb9c63fc9a0e26454bf_: stops at the first keyword the form has (its type has no name in C++).
struct FindKeyword {
    BSContainer::ForEachResult operator()(BGSKeyword* keyword) const
    {
        has = form->HasKeyword(keyword, 0);
        return has ? BSContainer::kStop : BSContainer::kContinue;
    }

    bool& has;
    IKeywordFormBase*& form;
};

// BSTSetBase<...>::SetForEachConstShimFunctor: calls a set functor and passes on what it says.  src: modding community (Buffout 4 PDB, name)
template <class F>
struct SetForEachConstShimFunctor {
    BSContainer::ForEachResult operator()(BGSKeyword* const& key)
    {
        return functor(key);
    }

    F& functor;
};

// Calls the functor on each used entry until it says to stop.
template <>
void KeywordSet::FUN_1409f00d0<SetForEachConstShimFunctor<FindKeyword>>(SetForEachConstShimFunctor<FindKeyword>& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1409f00d0

// @f4 0x1409f0190
namespace f4m_1409f0190 {
class BGSKeyword;

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1409f0190Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::InsertUninitialized.  src: f4decomp_symbols.json
bool FUN_141b10e10(BSTArrayBase& base, const Unknown1409f0190Functor& functor, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

// The keyword component.  src: RTTI (BGSKeywordForm)
class Unknown1409f0190KeywordForm {
public:
    virtual ~Unknown1409f0190KeywordForm();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, void* apData) const;
};

// The part of the object before its keyword component.
class Unknown1409f0190ObjectHead {
public:
    virtual ~Unknown1409f0190ObjectHead();

    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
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
};

// The object whose keywords are tested; its keyword component sits at 0x158.
class Unknown1409f0190Object : public Unknown1409f0190ObjectHead, public Unknown1409f0190KeywordForm {
};

// A BSScrapArray of objects.
struct Unknown1409f0190Array {
    void InsertFirst(Unknown1409f0190Object* const& item)
    {
        Unknown1409f0190Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        bool inserted = FUN_141b10e10(base, functor, allocator.data, allocator.capacity, 0, sizeof(Unknown1409f0190Object*));
        functor.vtable = DAT_142c496c8;
        if (inserted) {
            new (static_cast<Unknown1409f0190Object**>(allocator.data)) Unknown1409f0190Object*(item);
        }
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// The lambda's captures: the object, the array and the found flag, all by reference.
struct Unknown1409f0190Lambda {
    Unknown1409f0190Object** object;
    Unknown1409f0190Array* objects;
    bool* found;
};

// BSTSetBase::SetForEachConstShimFunctor: holds the lambda by reference.
struct Unknown1409f0190Func {
    Unknown1409f0190Lambda* lambda;
};

// One entry of a BSTSet<const BGSKeyword*>; a free entry has no next pointer.  src: PC_PDB_2019 (BSTScatterTableEntry)
struct Unknown1409f0190Entry {
    const BGSKeyword* key;
    Unknown1409f0190Entry* next;
};

// A position in the set: the entry and the end of the table.
struct Unknown1409f0190Iterator {
    Unknown1409f0190Iterator(Unknown1409f0190Entry* entry, Unknown1409f0190Entry* last) : entry(entry), last(last) {}

    bool SkipEntry() const { return entry < last && !entry->next; }

    Unknown1409f0190Iterator& operator++()
    {
        do {
            ++entry;
        } while (entry < last && !entry->next);
        return *this;
    }
    bool operator!=(Unknown1409f0190Entry* other) const { return entry != other; }

    Unknown1409f0190Entry* entry;
    Unknown1409f0190Entry* last;
};

// A BSTSet<const BGSKeyword*>.  src: PC_PDB_2019 (BSTScatterTableBase)
class Unknown1409f0190 {
public:
    Unknown1409f0190Iterator begin()
    {
        Unknown1409f0190Iterator it(nullptr, nullptr);
        if (table) {
            it.entry = table;
            it.last = table + capacity;
            while (it.SkipEntry()) {
                ++it.entry;
            }
        }
        return it;
    }
    Unknown1409f0190Entry* end()
    {
        Unknown1409f0190Entry* last;
        if (table) {
            last = table + capacity;
        } else {
            last = nullptr;
        }
        return last;
    }

    void FUN_1409f0190(Unknown1409f0190Func& aFunctor);

    uint32_t traits;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    Unknown1409f0190Entry* sentinel;
    uint64_t allocator;
    Unknown1409f0190Entry* table;
};

// Calls the functor on the keywords of the set until it asks to stop: the first keyword the object has puts the
// object at the front of the array.  src: PC_PDB_2019 0x1409f0190
void Unknown1409f0190::FUN_1409f0190(Unknown1409f0190Func& aFunctor)
{
    Unknown1409f0190Iterator it = begin();
    Unknown1409f0190Entry* last = end();
    uint32_t result = 1;
    for (; it != last; ++it) {
        if (result != 1) {
            break;
        }
        Unknown1409f0190Lambda* lambda = aFunctor.lambda;
        if ((*lambda->object)->HasKeyword(it.entry->key, nullptr)) {
            lambda->objects->InsertFirst(*lambda->object);
            *lambda->found = true;
        }
        result = !*lambda->found;
    }
}
}   // namespace f4m_1409f0190

// @f4 0x1409f02e0
namespace f4m_1409f02e0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A pointer that holds a reference on its object.  src: RTTI (NiPointer); layout src: reasoned
template <class T>
class NiPointer {
public:
    operator T*() const { return ptr; }
    T* operator->() const { return ptr; }

    T* ptr;
};

// An object in the scene graph.  src: RTTI
class NiAVObject {
};

// A piece of geometry.  src: RTTI
class BSGeometry : public NiAVObject {
};

namespace BSShaderUtil {
// BSShaderUtil::SetMaterialAlpha  // src: modding community (Buffout 4 PDB)
void FUN_14281a880(NiAVObject* object, float alpha, bool recurse);
}

// A hash table: a set of geometries.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class GeometrySet {
public:
    struct Entry {
        NiPointer<BSGeometry> key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<NiPointer<BSGeometry>,BSTScatterTableDefaultHashPolicy  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_1409f02e0(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// SetForEachConstShimFunctor<_lambda_d84a282d2677b08028b729488a375301_>: makes each geometry fully opaque (the lambda's type has no name in C++).
struct Opaqued84a282d {
    BSContainer::ForEachResult operator()(const NiPointer<BSGeometry>& geometry)
    {
        BSShaderUtil::FUN_14281a880(geometry, 1.0f, false);
        return BSContainer::kContinue;
    }
};

// Calls the functor on each used entry until it says to stop.
template <>
void GeometrySet::FUN_1409f02e0<Opaqued84a282d>(Opaqued84a282d& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1409f02e0

// @f4 0x1409f0380
namespace f4m_1409f0380 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1409f0380Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class TESFile;

// The files that define a form.  src: PC_PDB_2019 TESForm (field type)
class TESFileContainer {
public:
    TESFile** pArray;
};

// src: PC_PDB_2019 TESForm (layout)
class TESForm {
public:
    virtual ~TESForm();

    TESFileContainer SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

// Two form ids.
struct Unknown1409f0380Tuple {
    Unknown1409f0380Tuple(uint32_t first, uint32_t second) : first(first), second(second) {}
    Unknown1409f0380Tuple(const Unknown1409f0380Tuple& other) : first(other.first), second(other.second) {}

    uint32_t first;
    uint32_t second;
};

// A BSTArray of form id pairs on the heap allocator.
class Unknown1409f0380Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(const Unknown1409f0380Tuple& item)
    {
        Unknown1409f0380Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown1409f0380Tuple));
        functor.vtable = DAT_142c496c8;
        new (static_cast<Unknown1409f0380Tuple*>(data) + index) Unknown1409f0380Tuple(item);
    }
};

// The pairs of (original mod, replacement mod).
extern Unknown1409f0380Array DAT_145a5f940;

// A position in a BSTArray.
template <class T>
class Unknown1409f0380Iterator {
public:
    explicit Unknown1409f0380Iterator(T* item) : item(item) {}
    T& operator*() const { return *item; }
    Unknown1409f0380Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown1409f0380Iterator& other) const { return item != other.item; }

    T* item;
};

// The engine's dynamic array.  src: PC_PDB_2019 BGSListForm (field type)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    Unknown1409f0380Iterator<T> begin()
    {
        T* first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<T*>(this->data);
        }
        return Unknown1409f0380Iterator<T>(first);
    }
    Unknown1409f0380Iterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(this->data) + size;
        }
        return Unknown1409f0380Iterator<T>(last);
    }
};

// The capture of the lambda: the original mod.
struct Unknown1409f0380Lambda {
    const TESForm** original;
};

// A list of forms.  src: PC_PDB_2019 0x1409f0380
class BGSListForm : public TESForm {
public:
    // Pairs the original mod with each object mod of the list.  src: PC_PDB_2019 0x1409f0380 (BGSListForm::ForEachInList)
    void FUN_1409f0380(const Unknown1409f0380Lambda& arFunc);

    BSTArray<TESForm*, BSTArrayHeapAllocator> ArrayOfForms;
    BSTArray<uint32_t, BSTArrayHeapAllocator>* pScriptAddedTempFormA;
    uint32_t iScriptAddedFormCount;
};

void BGSListForm::FUN_1409f0380(const Unknown1409f0380Lambda& arFunc)
{
    for (auto& pForm : ArrayOfForms) {
        TESForm* pListForm = pForm;
        if (pListForm && pListForm->cFormType == 0x90) {
            DAT_145a5f940.Add(Unknown1409f0380Tuple((*arFunc.original)->iFormID, pListForm->iFormID));
        }
    }
}
}   // namespace f4m_1409f0380

// @f4 0x1409f0470
namespace f4m_1409f0470 {
class WalkVisitor;
class WalkItem;

// src: reasoned name. An object holding a BSTArray of item pointers at +0x20 (block +0x20, count +0x30).
struct ItemListOwner {
    char unk00[0x20];    // 00
    WalkItem** data;     // 20
    uint32_t capacity;   // 28
    uint32_t pad2C;      // 2C
    uint32_t size;       // 30
};

uint32_t FUN_1409eb0d0(WalkVisitor* visitor, WalkItem* item);  // visits one item; 0 stops the walk

// src: reasoned name (one instance of a walk template). Hands each item to the visitor until it answers 0.
void FUN_1409f0470(ItemListOwner* owner, WalkVisitor* visitor)
{
    WalkItem** it = owner->size == 0 ? 0 : owner->data;
    WalkItem** end = owner->size == 0 ? 0 : owner->data + owner->size;
    for (; it != end; ++it) {
        if (!FUN_1409eb0d0(visitor, *it)) {
            break;
        }
    }
}
}   // namespace f4m_1409f0470

// @f4 0x1409f04d0
namespace f4m_1409f04d0 {
class WalkVisitor;
class WalkItem;

// src: reasoned name. An object holding a BSTArray of item pointers at +0x20 (block +0x20, count +0x30).
struct ItemListOwner {
    char unk00[0x20];    // 00
    WalkItem** data;     // 20
    uint32_t capacity;   // 28
    uint32_t pad2C;      // 2C
    uint32_t size;       // 30
};

uint32_t FUN_1409eb420(WalkVisitor* visitor, WalkItem* item);  // visits one item; 0 stops the walk

// src: reasoned name (one instance of a walk template). Hands each item to the visitor until it answers 0.
void FUN_1409f04d0(ItemListOwner* owner, WalkVisitor* visitor)
{
    WalkItem** it = owner->size == 0 ? 0 : owner->data;
    WalkItem** end = owner->size == 0 ? 0 : owner->data + owner->size;
    for (; it != end; ++it) {
        if (!FUN_1409eb420(visitor, *it)) {
            break;
        }
    }
}
}   // namespace f4m_1409f04d0

// @f4 0x1409f0530
namespace f4m_1409f0530 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1409f0530Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// Two form ids.  src: PC_PDB_2019 0x1409ead80 (BSTTuple<unsigned int, unsigned int>)
struct Unknown1409f0530Tuple {
    Unknown1409f0530Tuple(uint32_t first, uint32_t second) : first(first), second(second) {}
    Unknown1409f0530Tuple(const Unknown1409f0530Tuple& other) : first(other.first), second(other.second) {}

    uint32_t first;
    uint32_t second;
};

// A BSTArray of form id pairs on the heap allocator.  src: PC_PDB_2019 0x1409ead80
class Unknown1409f0530Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(const Unknown1409f0530Tuple& item)
    {
        Unknown1409f0530Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown1409f0530Tuple));
        functor.vtable = DAT_142c496c8;
        new (static_cast<Unknown1409f0530Tuple*>(data) + index) Unknown1409f0530Tuple(item);
    }
};

// Adds (original mod, each mod of a replacement list) to the replacements.  src: PC_PDB_2019 0x1409f0530 (lambda)
struct Unknown1409f0530AddReplacement {
    Unknown1409f0530Array* replacements;
    const TESForm** original;
};

// A position in a BSTArray.
template <class T>
class Unknown1409f0530Iterator {
public:
    explicit Unknown1409f0530Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown1409f0530Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown1409f0530Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray<TESForm*> on the heap allocator.
class Unknown1409f0530FormArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown1409f0530Iterator<TESForm*> begin() const
    {
        TESForm** first = nullptr;
        if (size) {
            first = static_cast<TESForm**>(data);
        }
        return Unknown1409f0530Iterator<TESForm*>(first);
    }
    Unknown1409f0530Iterator<TESForm*> end() const
    {
        TESForm** last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<TESForm**>(data) + size;
        }
        return Unknown1409f0530Iterator<TESForm*>(last);
    }
};

// A form list.  src: f4decomp_symbols.json (BGSListForm), PC_PDB_2019 (ArrayOfForms at 0x20)
class BGSListForm : public TESForm {
public:
    // Calls arFunc for every form of the list.  src: PC_PDB_2019 0x1409f0530 (BGSListForm::ForEachInList)
    void FUN_1409f0530(Unknown1409f0530AddReplacement& arFunc) const;

    Unknown1409f0530FormArray ArrayOfForms;
};

// Pairs the original mod with every object mod of the list.
void BGSListForm::FUN_1409f0530(Unknown1409f0530AddReplacement& arFunc) const
{
    for (auto form : ArrayOfForms) {
        if (form && form->cFormType == 0x90) {
            arFunc.replacements->Add(Unknown1409f0530Tuple((*arFunc.original)->iFormID, form->iFormID));
        }
    }
}
}   // namespace f4m_1409f0530

// @f4 0x1409f0610
namespace f4m_1409f0610 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1409f0610Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class TESFile;

// The files that define a form.  src: PC_PDB_2019 TESForm (field type)
class TESFileContainer {
public:
    TESFile** pArray;
};

// src: PC_PDB_2019 TESForm (layout)
class TESForm {
public:
    virtual ~TESForm();

    TESFileContainer SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

// Two form ids.
struct Unknown1409f0610Tuple {
    Unknown1409f0610Tuple(uint32_t first, uint32_t second) : first(first), second(second) {}
    Unknown1409f0610Tuple(const Unknown1409f0610Tuple& other) : first(other.first), second(other.second) {}

    uint32_t first;
    uint32_t second;
};

// A BSTArray of form id pairs on the heap allocator.
class Unknown1409f0610Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(const Unknown1409f0610Tuple& item)
    {
        Unknown1409f0610Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown1409f0610Tuple));
        functor.vtable = DAT_142c496c8;
        new (static_cast<Unknown1409f0610Tuple*>(data) + index) Unknown1409f0610Tuple(item);
    }
};

// The pairs of (original mod, replacement mod).
extern Unknown1409f0610Array DAT_145a5f940;

// A position in a BSTArray.
template <class T>
class Unknown1409f0610Iterator {
public:
    explicit Unknown1409f0610Iterator(T* item) : item(item) {}
    T& operator*() const { return *item; }
    Unknown1409f0610Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown1409f0610Iterator& other) const { return item != other.item; }

    T* item;
};

// The engine's dynamic array.  src: PC_PDB_2019 BGSListForm (field type)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    Unknown1409f0610Iterator<T> begin()
    {
        T* first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<T*>(this->data);
        }
        return Unknown1409f0610Iterator<T>(first);
    }
    Unknown1409f0610Iterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(this->data) + size;
        }
        return Unknown1409f0610Iterator<T>(last);
    }
};

// The capture of the lambda: the original mod.
struct Unknown1409f0610Lambda {
    const TESForm** original;
};

// A list of forms.  src: PC_PDB_2019 0x1409f0610
class BGSListForm : public TESForm {
public:
    // Pairs the original mod with each object mod of the list.  src: PC_PDB_2019 0x1409f0610 (BGSListForm::ForEachInList)
    void FUN_1409f0610(const Unknown1409f0610Lambda& arFunc);

    BSTArray<TESForm*, BSTArrayHeapAllocator> ArrayOfForms;
    BSTArray<uint32_t, BSTArrayHeapAllocator>* pScriptAddedTempFormA;
    uint32_t iScriptAddedFormCount;
};

void BGSListForm::FUN_1409f0610(const Unknown1409f0610Lambda& arFunc)
{
    for (auto& pForm : ArrayOfForms) {
        TESForm* pListForm = pForm;
        if (pListForm && pListForm->cFormType == 0x90) {
            DAT_145a5f940.Add(Unknown1409f0610Tuple((*arFunc.original)->iFormID, pListForm->iFormID));
        }
    }
}
}   // namespace f4m_1409f0610

// @f4 0x1409f0700
namespace f4m_1409f0700 {
class WalkVisitor;
class WalkItem;

// src: reasoned name. An object holding a BSTArray of item pointers at +0x20 (block +0x20, count +0x30).
struct ItemListOwner {
    char unk00[0x20];    // 00
    WalkItem** data;     // 20
    uint32_t capacity;   // 28
    uint32_t pad2C;      // 2C
    uint32_t size;       // 30
};

uint32_t FUN_1409eb350(WalkVisitor* visitor, WalkItem* item);  // visits one item; 0 stops the walk

// src: reasoned name (one instance of a walk template). Hands each item to the visitor until it answers 0.
void FUN_1409f0700(ItemListOwner* owner, WalkVisitor* visitor)
{
    WalkItem** it = owner->size == 0 ? 0 : owner->data;
    WalkItem** end = owner->size == 0 ? 0 : owner->data + owner->size;
    for (; it != end; ++it) {
        if (!FUN_1409eb350(visitor, *it)) {
            break;
        }
    }
}
}   // namespace f4m_1409f0700

// @f4 0x1409f0760
namespace f4m_1409f0760 {
class WalkVisitor;
class WalkItem;

// src: reasoned name. An object holding a BSTArray of item pointers at +0x20 (block +0x20, count +0x30).
struct ItemListOwner {
    char unk00[0x20];    // 00
    WalkItem** data;     // 20
    uint32_t capacity;   // 28
    uint32_t pad2C;      // 2C
    uint32_t size;       // 30
};

uint32_t FUN_1409eaff0(WalkVisitor* visitor, WalkItem* item);  // visits one item; 0 stops the walk

// src: reasoned name (one instance of a walk template). Hands each item to the visitor until it answers 0.
void FUN_1409f0760(ItemListOwner* owner, WalkVisitor* visitor)
{
    WalkItem** it = owner->size == 0 ? 0 : owner->data;
    WalkItem** end = owner->size == 0 ? 0 : owner->data + owner->size;
    for (; it != end; ++it) {
        if (!FUN_1409eaff0(visitor, *it)) {
            break;
        }
    }
}
}   // namespace f4m_1409f0760

// @f4 0x1409f07c0
namespace f4m_1409f07c0 {
extern "C" void* FUN_140569070(uint32_t a, uint16_t b);
extern "C" void FUN_1409e8740(void* a, void* b, uint8_t c, bool d);

struct Cls_1409f07c0 {
    uint16_t* data;
    uint32_t size;
};

struct Inner_1409f07c0 {
    uint8_t unk00[0x4c];
    uint8_t unk4c;
};

struct Out_1409f07c0 {
    Inner_1409f07c0** inner;
    uint8_t* flag;
};

extern "C" void FUN_1409f07c0(Cls_1409f07c0* self, Out_1409f07c0* out)
{
    uint32_t i = 0;
    while (i < self->size) {
        uint16_t* data = self->data;
        uint16_t val = data[i];
        void* rax = FUN_140569070(2, val);
        if (rax != nullptr) {
            Inner_1409f07c0* inner = *out->inner;
            FUN_1409e8740(inner, rax, inner->unk4c, true);
            out->flag[0] = 1;
        }
        ++i;
    }
}
}   // namespace f4m_1409f07c0

// @f4 0x1409f0830
namespace f4m_1409f0830 {
extern "C" void* FUN_140569070(int type, uint16_t id);
extern "C" void FUN_1409e8740(void* a, void* b, uint8_t c, bool d);

struct Cls_1409f0830 {
    uint16_t* data;
    uint32_t count;
};

extern "C" void FUN_1409f0830(Cls_1409f0830* self, void* arg)
{
    for (uint32_t i = 0; i < self->count; ++i) {
        void* p = FUN_140569070(2, self->data[i]);
        if (p != nullptr) {
            void* owner = *static_cast<void**>(arg);
            FUN_1409e8740(owner, p, *reinterpret_cast<uint8_t*>(static_cast<uint8_t*>(owner) + 0x4c), true);
        }
    }
}
}   // namespace f4m_1409f0830

// @f4 0x1409f0890
namespace f4m_1409f0890 {
typedef uint64_t code_t(...);

int64_t FUN_140053f30(int64_t, char *a2);
uint64_t FUN_140569070(int, int);
int64_t * FUN_1409e8740(int64_t a1,int64_t a2,char a3, char a4);
uint64_t FUN_1409e9410(uint64_t a1,int64_t a2,char a3);

void FUN_1409f0890(int64_t *a1,uint64_t *a2)
{
    uint32_t ebx = 0;
    uint64_t *rdi = a2;
    int64_t *r15 = a1;
    if (*(uint32_t*)(r15 + 1) <= ebx) return;
    do {
        auto t1 = *(uint16_t*)(*r15 + (uint64_t)ebx * 2);
        uint64_t r14 = FUN_140569070(2, t1);
        uint64_t rdx = *(uint64_t*)r14;
        uint64_t rax = ((uint64_t(*)(uint64_t))(*(uint64_t*)(rdx + 0x1d0)))(r14);
        int64_t l5 = FUN_140053f30((int64_t)((char*)strrchr((char*)rax, 0x5f)), (char*)(*rdi));
        if (l5) {
            uint64_t rax2 = *(uint64_t*)(rdi + 2);
            uint8_t sil = *(uint8_t*)rax2;
            uint64_t rax3;
            rax3 = *(uint64_t*)(rdi + 1);
            uint64_t rbp = *(uint64_t*)rax3;
            if ((FUN_1409e9410(rbp, r14, sil)) == 0) {
                FUN_1409e8740(rbp, r14, sil, 1);
                *(uint8_t*)*(uint64_t*)(rdi + 3) = 1;
            }
        }
        ebx++;
    } while (ebx < *(uint32_t*)(r15 + 1));
}
}   // namespace f4m_1409f0890

// @f4 0x1409f0960
namespace f4m_1409f0960 {
void* FUN_140569070(uint32_t type, uint32_t id);
void FUN_1409e8740(void* target, void* object, uint32_t arg, bool flag);

struct IdArray_1409f0960
{
    void FUN_1409f0960(void*** context);

    uint16_t* data;     // 0x00
    uint32_t size;      // 0x08
};

void IdArray_1409f0960::FUN_1409f0960(void*** context)
{
    for (uint32_t i = 0; i < size; ++i)
    {
        void* object = FUN_140569070(2, data[i]);
        if (object)
            FUN_1409e8740(**context, object, 0, true);
    }
}
}   // namespace f4m_1409f0960

// @f4 0x1409f09d0
namespace f4m_1409f09d0 {
class ValueOwner;
class PassedValue;

void FUN_1409f0c30(ValueOwner* owner, PassedValue** value);  // works on the value through its address

// src: reasoned name (one instance of a by-value wrapper template). Passes the value on by address.
void FUN_1409f09d0(ValueOwner* owner, PassedValue* value)
{
    PassedValue* copy = value;
    FUN_1409f0c30(owner, &copy);
}
}   // namespace f4m_1409f09d0

// @f4 0x1409f09f0
namespace f4m_1409f09f0 {
class ValueOwner;
class PassedValue;

void FUN_1409f0b40(ValueOwner* owner, PassedValue** value);  // works on the value through its address

// src: reasoned name (one instance of a by-value wrapper template). Passes the value on by address.
void FUN_1409f09f0(ValueOwner* owner, PassedValue* value)
{
    PassedValue* copy = value;
    FUN_1409f0b40(owner, &copy);
}
}   // namespace f4m_1409f09f0

// @f4 0x1409f0a10
namespace f4m_1409f0a10 {
class ValueOwner;
class PassedValue;

void FUN_1409f0a50(ValueOwner* owner, PassedValue** value);  // works on the value through its address

// src: reasoned name (one instance of a by-value wrapper template). Passes the value on by address.
void FUN_1409f0a10(ValueOwner* owner, PassedValue* value)
{
    PassedValue* copy = value;
    FUN_1409f0a50(owner, &copy);
}
}   // namespace f4m_1409f0a10

// @f4 0x1409f0a30
namespace f4m_1409f0a30 {
class ValueOwner;
class PassedValue;

void FUN_1409f0d20(ValueOwner* owner, PassedValue** value);  // works on the value through its address

// src: reasoned name (one instance of a by-value wrapper template). Passes the value on by address.
void FUN_1409f0a30(ValueOwner* owner, PassedValue* value)
{
    PassedValue* copy = value;
    FUN_1409f0d20(owner, &copy);
}
}   // namespace f4m_1409f0a30

// @f4 0x1409f0a50
namespace f4m_1409f0a50 {
struct Header {
    uint32_t size : 24;
    uint32_t tag : 8;
};

struct Item {
    uint32_t id;
    uint8_t arg;
    uint8_t field_05;
    uint8_t skip;
    uint8_t field_07;
};

struct Source {
    uint8_t* data;
    uint32_t offset;
};

struct Context {
    char* flags;
    void* target;
};

struct Object {
    uint8_t pad[0x10];
    uint32_t flags;
};

struct Owner {
    uint8_t pad[0x18];
    Source* source;
};

extern Object* FUN_14003ca20(uint32_t id);
extern int FUN_1409eb780(void* target, Object* object, uint8_t arg);

// Visits each item of a packed table until a visitor stops it.
void FUN_1409f0a50(Owner* self, Context** context)
{
    Source* source = self->source;
    if (!source)
        return;
    uint8_t* data = source->data;
    Item* items;
    uint32_t count;
    bool found = false;
    if (data) {
        Header* header = reinterpret_cast<Header*>(data + source->offset);
        if (header) {
            uint32_t sum = 0;
            for (uint32_t i = 0; i < 1; i++) {
                if (header->tag == 0) {
                    items = reinterpret_cast<Item*>(data + sum);
                    count = header->size >> 3;
                    found = true;
                    break;
                }
                if (header->tag == 0xff)
                    break;
                sum += header->size;
                header++;
            }
        }
    }
    if (!found) {
        items = 0;
        count = 0;
    }
    for (uint32_t index = 0; index < count; index++) {
        Item* item = &items[index];
        Object* object = FUN_14003ca20(item->id);
        if (object) {
            Context* current = *context;
            if (!item->skip && (!*current->flags || !(static_cast<bool>(object->flags >> 7 & 1)))) {
                if (!FUN_1409eb780(current->target, object, item->arg))
                    return;
            }
        }
    }
}
}   // namespace f4m_1409f0a50

// @f4 0x1409f0b40
namespace f4m_1409f0b40 {
struct Record
{
    uint32_t id;
    uint8_t arg1;
    uint8_t arg2;
    uint8_t skip;
    uint8_t unk_07;
};

struct Header
{
    uint32_t word;
};

struct Settings
{
    uint8_t mode;
};

struct Handler
{
    Settings* settings;
    void* target;
};

struct Environment
{
    Handler* handler;
};

struct Item
{
    uint8_t unk_00[0x10];
    uint32_t flags;

    bool IsHidden() const { return ((flags >> 7) & 1) != 0; }
};

struct Stream
{
    uint8_t* data;
    uint32_t size;
};

struct Holder
{
    uint8_t unk_00[0x18];
    Stream* stream;
};

extern Item* FUN_14003ca20(uint32_t id);
extern int FUN_1409eccf0(void* target, Item* item, uint8_t arg1, uint8_t arg2);

inline void Locate(const Stream* stream, Record*& records, uint32_t& count)
{
    uint8_t* data = stream->data;
    if (data) {
        Header* header = reinterpret_cast<Header*>(data + stream->size);
        if (header) {
            uint32_t offset = 0;
            for (uint32_t index = 0; index < 1; ++index) {
                uint8_t kind = reinterpret_cast<uint8_t*>(header)[3];
                if (kind == 0) {
                    records = reinterpret_cast<Record*>(data + offset);
                    count = (header->word >> 3) & 0x1fffff;
                    return;
                }
                if (kind == 0xff) {
                    break;
                }
                offset += header->word & 0xffffff;
                ++header;
            }
        }
    }
    records = 0;
    count = 0;
}

// Walks a packed table of records and applies each one to its item until one fails.
void FUN_1409f0b40(Holder* holder, Environment* environment)
{
    Stream* stream = holder->stream;
    if (!stream) {
        return;
    }
    Record* records;
    uint32_t count;
    Locate(stream, records, count);
    for (uint32_t index = 0; index < count; ++index) {
        Item* item = FUN_14003ca20(records[index].id);
        if (!item) {
            continue;
        }
        Handler* handler = environment->handler;
        if (records[index].skip != 0) {
            continue;
        }
        if (handler->settings->mode != 0 && item->IsHidden()) {
            continue;
        }
        if (!FUN_1409eccf0(handler->target, item, records[index].arg1, records[index].arg2)) {
            break;
        }
    }
}
}   // namespace f4m_1409f0b40

// @f4 0x1409f0c30
namespace f4m_1409f0c30 {
struct Header {
    uint32_t size : 24;
    uint32_t tag : 8;
};

struct Item {
    uint32_t id;
    uint8_t arg;
    uint8_t field_05;
    uint8_t skip;
    uint8_t field_07;
};

struct Source {
    uint8_t* data;
    uint32_t offset;
};

struct Context {
    char* flags;
    void* target;
};

struct Object {
    uint8_t pad[0x10];
    uint32_t flags;
};

struct Owner {
    uint8_t pad[0x18];
    Source* source;
};

extern Object* FUN_14003ca20(uint32_t id);
extern int FUN_1409ec120(void* target, Object* object, uint8_t arg);

// Visits each item of a packed table until a visitor stops it.
void FUN_1409f0c30(Owner* self, Context** context)
{
    Source* source = self->source;
    if (!source)
        return;
    uint8_t* data = source->data;
    Item* items;
    uint32_t count;
    bool found = false;
    if (data) {
        Header* header = reinterpret_cast<Header*>(data + source->offset);
        if (header) {
            uint32_t sum = 0;
            for (uint32_t i = 0; i < 1; i++) {
                if (header->tag == 0) {
                    items = reinterpret_cast<Item*>(data + sum);
                    count = header->size >> 3;
                    found = true;
                    break;
                }
                if (header->tag == 0xff)
                    break;
                sum += header->size;
                header++;
            }
        }
    }
    if (!found) {
        items = 0;
        count = 0;
    }
    for (uint32_t index = 0; index < count; index++) {
        Item* item = &items[index];
        Object* object = FUN_14003ca20(item->id);
        if (object) {
            Context* current = *context;
            if (!item->skip && (!*current->flags || !(static_cast<bool>(object->flags >> 7 & 1)))) {
                if (!FUN_1409ec120(current->target, object, item->arg))
                    return;
            }
        }
    }
}
}   // namespace f4m_1409f0c30

// @f4 0x1409f0d20
namespace f4m_1409f0d20 {
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

// src: PC_PDB_2019 0x1409f0d20 (BGSObjectInstanceExtra::ForEachModIndexData<lambda>, Game/Interface/BuildABot.cpp)
// Walks the mod-index chunk of the instance data buffer and hands each entry to the functor until it says stop.

// src: PC_PDB_2019 (BSDataBufferHeapAllocator)
struct BSDataBufferHeapAllocator
{
    char* pBuffer;            // 00
    uint32_t uiHeaderOffset;  // 08: the chunk headers start here
};

// One chunk header of a data buffer: bits 0-23 the chunk size, byte 3 the chunk type (0xff ends the list).
union BSDataBufferChunkHeader
{
    uint32_t uiValue;
    struct
    {
        unsigned char ucSize[3];
        unsigned char ucType;
    };
};

// src: PC_PDB_2019 (BSTDataBuffer<N, Allocator>)
template <unsigned int N, class Allocator>
class BSTDataBuffer : public Allocator
{
public:
    template <class T>
    struct ChunkView
    {
        ChunkView(const T* apData, uint32_t auiCount) : pData(apData), uiCount(auiCount) {}

        const T* pData;
        uint32_t uiCount;
    };

    template <class T>
    ChunkView<T> GetChunk(unsigned char aucType) const
    {
        const BSDataBufferChunkHeader* pHeader;
        if (this->pBuffer && (pHeader = (const BSDataBufferChunkHeader*)(this->pBuffer + this->uiHeaderOffset)) != 0)
        {
            uint32_t uiOffset = 0;
            for (uint32_t i = 0; i < N; ++i, ++pHeader)
            {
                unsigned char ucType = pHeader->ucType;
                if (ucType == aucType)
                    return ChunkView<T>((const T*)(this->pBuffer + uiOffset), (pHeader->uiValue & 0xffffff) / sizeof(T));
                if (ucType == 0xff)
                    break;
                uiOffset += pHeader->uiValue & 0xffffff;
            }
        }
        return ChunkView<T>(0, 0);
    }
};

namespace BGSMod { namespace Attachment {
// Only the TESForm flags word is needed here.
class Mod
{
public:
    void* vtable;
    char pad_08[8];
    uint32_t iFormFlags;  // 10

    bool IsFormFlag7Set() const { return (iFormFlags >> 7) & 1; }
};
}}

// One attached mod of an object instance (8 bytes).
struct ModIndexData
{
    uint32_t uiModFormID;    // 00
    uint8_t ucAttachIndex;   // 04
    uint8_t ucRank;          // 05
    bool bDisabled;          // 06
};

// What the Build-a-Bot menu is looking for: one mod at one attach index.
struct BuildABotModSearch
{
    const BGSMod::Attachment::Mod* pMod;  // 00
    const uint8_t* pAttachIndex;          // 08
    bool* pFound;                         // 10

    __forceinline BSContainer::ForEachResult operator()(const BGSMod::Attachment::Mod* apMod, const ModIndexData& arData) const
    {
        if (apMod == pMod && arData.ucAttachIndex == *pAttachIndex)
            *pFound = true;
        return *pFound ? BSContainer::kStop : BSContainer::kContinue;
    }
};

struct BuildABotModFilter
{
    const bool* pSkipFlagged;          // 00
    const BuildABotModSearch* pSearch; // 08

    __forceinline BSContainer::ForEachResult operator()(const BGSMod::Attachment::Mod* apMod, const ModIndexData& arData) const
    {
        if (!arData.bDisabled && (!*pSkipFlagged || !apMod->IsFormFlag7Set()))
            return (*pSearch)(apMod, arData);
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 (BGSObjectInstanceExtra)
class BGSObjectInstanceExtra
{
public:
    static BGSMod::Attachment::Mod* GetModFromID(uint32_t auiFormID);

    template <class F>
    void ForEachModIndexData(const F& arFunctor) const;

    char unk00[0x18];
    const BSTDataBuffer<1, BSDataBufferHeapAllocator>* pValues;  // 18
    unsigned short usItemIndex;                                   // 20
};

// The Build-a-Bot lambda this instance was made for.
struct BuildABotModFunctor
{
    const BuildABotModFilter* pFilter;

    __forceinline BSContainer::ForEachResult operator()(const ModIndexData& arData) const
    {
        BGSMod::Attachment::Mod* pMod = BGSObjectInstanceExtra::GetModFromID(arData.uiModFormID);
        if (pMod)
            return (*pFilter)(pMod, arData);
        return BSContainer::kContinue;
    }
};


template <class F>
void BGSObjectInstanceExtra::ForEachModIndexData(const F& arFunctor) const
{
    if (pValues)
    {
        BSTDataBuffer<1, BSDataBufferHeapAllocator>::ChunkView<ModIndexData> mods = pValues->GetChunk<ModIndexData>(0);
        for (uint32_t i = 0; i < mods.uiCount; ++i)
        {
            if (arFunctor(mods.pData[i]) == BSContainer::kStop)
                break;
        }
    }
}

template void BGSObjectInstanceExtra::ForEachModIndexData<BuildABotModFunctor>(const BuildABotModFunctor&) const;
}   // namespace f4m_1409f0d20

// @f4 0x1409f0ee0
namespace f4m_1409f0ee0 {
extern "C" void FUN_141b0f450(void *pool, int *state);
extern "C" void FUN_141b0f2e0(void *pool, void *block, unsigned int mode);
extern "C" int DAT_1438cce00;
extern "C" unsigned char DAT_1438cc980[8];

struct NodeStub
{
    unsigned int unk00;
    unsigned int field4;
    void *field8;
};

struct OwnerStub
{
    unsigned int unk00;
    unsigned int count;
    unsigned int field8;
    unsigned int fieldC;
    void *unk10;
    void *unk18;
    NodeStub *list;

    void FUN_1409f0ee0(void (*callback)(NodeStub *, unsigned int *), unsigned char freeFlag);
};

// src: reasoned name - runs a callback over each list node, optionally frees the block, and resets the counts.
void OwnerStub::FUN_1409f0ee0(void (*callback)(NodeStub *, unsigned int *), unsigned char freeFlag)
{
    NodeStub *node = this->list;

    if (node != 0) {
        unsigned int count = this->count;
        while (count != 0) {
            --count;
            if (node->field8 != 0) {
                callback(node, &node->field4);
                node->field8 = 0;
            }
            ++node;
        }

        if (freeFlag) {
            void *block = this->list;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
            this->count = 0;
            this->list = 0;
        }
    } else {
        this->count = 0;
    }

    unsigned int c = this->count;
    this->field8 = c;
    this->fieldC = c;
}
}   // namespace f4m_1409f0ee0

// @f4 0x1409f0fa0
namespace f4m_1409f0fa0 {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void FUN_1409f0fa0(EntryTable* table, void (*callback)(Entry*, Entry*), bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    callback(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* memory = table->entries;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_1409f0fa0
