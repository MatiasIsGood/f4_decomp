// src/f4staging/f4blk_140b90000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <type_traits>

// @f4 0x140b907d0
namespace f4m_140b907d0 {
enum MEM_CONTEXT
{
    MEM_CONTEXT_PIPBOY = 0x42
};

extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

// src: PC_PDB_2019 constructor and the thread memory context it preserves
class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previous(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~AutoMemContext()
    {
        DAT_146a8c9c0 = previous;
    }

private:
    MEM_CONTEXT previous;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& crc, uint64_t value, unsigned int seed) throw();

    inline unsigned int HashKey(uint64_t key)
    {
        unsigned int crc;
        GenerateCRC(crc, key, 0);
        return crc;
    }
}

// src: PC_PDB_2019 symbols for the inventory menu
class PipboyInventoryMenu
{
public:
    static void UseItem(unsigned int itemId, unsigned int stackId, bool& bupdate, bool& bsuccess) throw();

private:
    static int UseSelectedStack(unsigned int itemId, unsigned int stackId)
    {
        bool bupdate = false;
        bool bsuccess;
        UseItem(itemId, stackId, bupdate, bsuccess);
        return bupdate;
    }

    int DoSelectItem(int aiSelectedIndex);
};

// src: RTTI and member access in the inventory selection routine
class PipboyValue
{
public:
    virtual ~PipboyValue();


    PipboyValue* parent;
    uint64_t id;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    T value;
};

class PipboyArray : public PipboyValue
{
public:
    BSTArrayHeapAllocator elements;
};

struct InventoryMember
{
    uint64_t key;
    PipboyValue* value;
    InventoryMember* next;
};

class PipboyObject : public PipboyValue
{
public:
    template <class T>
    T* GetMember(const uint64_t& key) const
    {
        T* value = 0;
        InventoryMember* entry = FindMember(key, BSCRC32::HashKey(key));
        if (entry)
            value = static_cast<T*>(entry->value);
        return value;
    }

private:
    InventoryMember* FindMember(const uint64_t& key, unsigned int crc) const
    {
        if (!entries)
            return 0;

        InventoryMember* entry = &entries[static_cast<size_t>(capacity - 1) & static_cast<size_t>(crc)];
        if (!entry || !entry->next)
            return 0;

        InventoryMember* found = 0;
        do
        {
            if (entry->key == key)
            {
                found = entry;
                break;
            }
            entry = entry->next;
        } while (entry && entry != sentinel);
        return found;
    }

    uint64_t memberStorage;
    uint32_t memberFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    InventoryMember* sentinel;
    void* allocator;
    InventoryMember* entries;
};

class InventoryObjectArray : private BSTArrayHeapAllocator, private BSTArrayBase
{
public:
    const PipboyObject* At(int selectedIndex) const
    {
        int index = 0;
        for (Iterator it = GetIterator(0); it != GetIterator(size); ++it)
        {
            if (index == selectedIndex)
                return *it;
            ++index;
        }
        return 0;
    }

private:
    class Iterator
    {
    public:
        explicit Iterator(PipboyObject* const* entry = 0) : entry(entry) {}

        bool operator!=(const Iterator& rhs) const { return entry != rhs.entry; }
        PipboyObject* operator*() const { return *entry; }
        void operator++() { ++entry; }

    private:
        PipboyObject* const* entry;
    };

    Iterator GetIterator(unsigned int index) const
    {
        if (size == 0)
            return Iterator();
        return Iterator(static_cast<PipboyObject* const*>(data) + index);
    }
};

class PipboyDataManager
{
public:
    std::aligned_storage<0x4a8, 8>::type dataGroups;
    InventoryObjectArray sortedItems;
};

extern PipboyDataManager* DAT_1458d0af0;
extern uint64_t DAT_145a69378;
extern uint64_t DAT_145a69380;

// src: PC_PDB_2019 0x140b907d0
int PipboyInventoryMenu::DoSelectItem(int aiSelectedIndex)
{
    AutoMemContext memoryContext(MEM_CONTEXT_PIPBOY);
    const PipboyObject* item = DAT_1458d0af0->sortedItems.At(aiSelectedIndex);

    unsigned int itemId = item->GetMember<PipboyPrimitiveValue<unsigned int> >(DAT_145a69378)->value;
    const PipboyArray* stacks = item->GetMember<PipboyArray>(DAT_145a69380);
    const PipboyPrimitiveValue<unsigned int>* stack =
        static_cast<PipboyPrimitiveValue<unsigned int>* const*>(stacks->elements.data)[0];

    return UseSelectedStack(itemId, stack->value);
}
}   // namespace f4m_140b907d0

// @f4 0x140b90b60
namespace f4m_140b90b60 {
struct GlobalState_140b959f0;

extern void* DAT_145aa4388;
extern GlobalState_140b959f0* DAT_1459d9dd0;

bool FUN_140eb99d0(void* manager, int arg);
void FUN_140eb9b50(void* manager, int arg);
void FUN_140eb9cd0(void* manager, int arg);
void FUN_140eb9d90(void* manager, int arg);
void FUN_140c1f0f0(void* manager, void* object, bool flag);

struct Manager_140b90b60 {
    uint8_t unk000[0xa40];
    void* current;    
};

void FUN_140b90b60(void* object)
{
    Manager_140b90b60* manager = (Manager_140b90b60*)DAT_145aa4388;
    void* current = manager->current;

    if (current == object) {
        if (FUN_140eb99d0(manager, 0)) {
            manager = (Manager_140b90b60*)DAT_145aa4388;
            if (object == manager->current) {
                FUN_140eb9b50(manager, 0);
                return;
            }
            FUN_140eb9cd0(manager, 0);
            ((Manager_140b90b60*)DAT_145aa4388)->current = 0;
            return;
        }
        FUN_140c1f0f0(DAT_1459d9dd0, object, true);
        return;
    }

    if (current) {
        FUN_140eb9d90(manager, 0);
        FUN_140eb9cd0(DAT_145aa4388, 0);
    }
    FUN_140c1f0f0(DAT_1459d9dd0, object, false);
    ((Manager_140b90b60*)DAT_145aa4388)->current = object;
}
}   // namespace f4m_140b90b60

// @f4 0x140b90c20
namespace f4m_140b90c20 {
class BSFixedString;
template<class T> class PipboyPrimitiveValue {
public:
    const T& GetValue() const { return *reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + 0x18); }
};
class PipboyObject {
public:
    template<class T> const PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString&) const;
};
class TESBoundObject {
public:
    unsigned char FormType() const { return *(reinterpret_cast<const unsigned char*>(this) + 0x1a); }
};
class BGSInventoryItem {
public:
    TESBoundObject* object;
};
class BGSInventoryInterface {
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned&) const;
};
extern "C" BSFixedString DAT_145a69378;
extern "C" BGSInventoryInterface* DAT_1458d4980;
class PipboyInventoryMenu {
    bool ShouldLoadItem3D(const PipboyObject* item);
};

// src: PC_PDB_2019 0x140b90c20
bool PipboyInventoryMenu::ShouldLoadItem3D(const PipboyObject* item)
{
    if (item) {
        const unsigned handle = item->GetPrimitiveMember<unsigned>(DAT_145a69378)->GetValue();
        const BGSInventoryItem* entry = DAT_1458d4980->RequestInventoryItem(handle);
        return entry && entry->object->FormType() != 0x1d;
    }
    return false;
}
}   // namespace f4m_140b90c20

// @f4 0x140b90c80
namespace f4m_140b90c80 {
class BSFixedString {
public:
    const char* data() const { return pData; }
    bool operator==(const BSFixedString& other) const { return pData == other.pData; }

private:
    const char* pData;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, uint64_t key, unsigned int seed);
}

class PipboyValue {
public:
    virtual ~PipboyValue();

private:
    unsigned int uiId;
    bool IsDirtyToGame;
    bool IsDirtyToCompanion;
    PipboyValue* pParentValue;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    T Value;
};

class PipboyArray : public PipboyValue {
public:
    const PipboyValue* operator[](unsigned int index) const { return pValues[index]; }

private:
    PipboyValue** pValues;
};

class PipboyMemberTable {
    struct Entry {
        BSFixedString Key;
        PipboyValue* Value;
        Entry* pNext;
    };

    const Entry* Find(const BSFixedString& key) const {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(key.data()), 0);
        const Entry* match = nullptr;
        if (pEntries) {
            const Entry* entry = &pEntries[crc & (Capacity - 1)];
            if (entry && entry->pNext) {
                do {
                    if (entry->Key == key) {
                        match = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pSentinel);
            }
        }
        return match;
    }

    unsigned char TableState[0xc];
    unsigned int Capacity;
    unsigned char AllocatorState[8];
    const Entry* pSentinel;
    unsigned char PoolState[8];
    Entry* pEntries;

public:
    template <class T>
    bool GetAt(const BSFixedString& key, const T*& value) const {
        if (const Entry* entry = Find(key)) {
            value = static_cast<const T*>(entry->Value);
            return true;
        }
        return false;
    }
};

class PipboyObject : public PipboyValue {
public:
    template <class T>
    const T* GetMember(const BSFixedString& name) const {
        const T* value = nullptr;
        MemberMap.GetAt(name, value);
        return value;
    }

    template <class T>
    const PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& name) const {
        return GetMember<PipboyPrimitiveValue<T>>(name);
    }

private:
    PipboyMemberTable MemberMap;
};

class TESForm;
class ExtraDataList;

class BGSInventoryItem {
public:
    const ExtraDataList* GetExtraDataAt(unsigned int index) const;
    TESForm* pObject;
};

class BGSInventoryInterface {
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& handle) const;
};

class Inventory3DManager {
public:
    void StoreModelXRotation();
    void EnableRendering(const BSFixedString& menu);
    void DisableRendering(const BSFixedString& menu);
    void LoadInventoryItem(TESForm* form, const ExtraDataList* extra, unsigned int count);
};

class PipboyManager {
    unsigned char MenuState[0x40];

public:
    Inventory3DManager Inventory3D;
};

namespace InterfaceStrings {
const BSFixedString& QInventoryMenu();
}

extern "C" BGSInventoryInterface* DAT_1458d4980;
extern "C" PipboyManager* DAT_1459d9dd0;
extern "C" const BSFixedString DAT_145a69378;
extern "C" const BSFixedString DAT_145a69380;
extern "C" const BSFixedString DAT_145a69348;

class PipboyInventoryMenu {
    void LoadCurrentItem3D(const PipboyObject* apItemDataEntry);
};

// src: PC_PDB_2019 0x140b90c80
void PipboyInventoryMenu::LoadCurrentItem3D(const PipboyObject* apItemDataEntry) {
    const unsigned int handleID = apItemDataEntry->GetPrimitiveMember<unsigned int>(DAT_145a69378)->Value;
    const PipboyArray* stacks = apItemDataEntry->GetMember<PipboyArray>(DAT_145a69380);
    const unsigned int stackIndex = static_cast<const PipboyPrimitiveValue<unsigned int>*>((*stacks)[0])->Value;
    const BGSInventoryItem* item = DAT_1458d4980->RequestInventoryItem(handleID);
    const PipboyPrimitiveValue<unsigned int>* count = apItemDataEntry->GetPrimitiveMember<unsigned int>(DAT_145a69348);
    if (item && item->GetExtraDataAt(stackIndex)) {
        DAT_1459d9dd0->Inventory3D.StoreModelXRotation();
        PipboyManager* manager = DAT_1459d9dd0;
        manager->Inventory3D.EnableRendering(InterfaceStrings::QInventoryMenu());
        const unsigned int itemCount = count->Value;
        TESForm* form = item->pObject;
        manager = DAT_1459d9dd0;
        const ExtraDataList* extra = item->GetExtraDataAt(stackIndex);
        manager->Inventory3D.LoadInventoryItem(form, extra, itemCount);
    } else {
        Inventory3DManager& preview = DAT_1459d9dd0->Inventory3D;
        preview.DisableRendering(InterfaceStrings::QInventoryMenu());
    }
}
}   // namespace f4m_140b90c80

// @f4 0x140b90ea0
namespace f4m_140b90ea0 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140b90ea0(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140b90ea0

// @f4 0x140b90ed0
namespace f4m_140b90ed0 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140b90ed0(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140b90ed0

// @f4 0x140b90f10
namespace f4m_140b90f10 {
struct FixedString
{
    const char* data;
};

struct MovieInterface;

struct MovieValue
{
    enum Type
    {
        UnsignedInteger = 4,
        String = 6,
        DisplayObject = 10,
        Managed = 0x40,
        TypeMask = 0x8f
    };

    MovieInterface* objectInterface;
    uint32_t type;
    union
    {
        void* object;
        const char* string;
        uint32_t integer;
        bool boolean;
        double number;
    } data;
    void* binding;

    bool IsDisplayObject() const
    {
        return (type & TypeMask) == DisplayObject;
    }
};

struct ArgumentValue
{
    unsigned char valueHeader[0x18];
    union
    {
        int32_t integer;
        bool boolean;
        float number;
        FixedString string;
        struct ArgumentTable** children;
    } data;
};

struct ArgumentEntry
{
    const char* key;
    ArgumentValue* value;
    ArgumentEntry* next;
};

struct ArgumentTable
{
    unsigned char tableHeader[0x20];
    uint32_t size;
    uint32_t capacity;
    uint32_t freeEntries;
    uint32_t freeHint;
    ArgumentEntry* sentinel;
    void* allocator;
    ArgumentEntry* entries;

    ArgumentValue* Find(const char* const& key, uint32_t& hash) const;
    ArgumentEntry* FindEntry(const char* key, uint32_t hash) const;
};

void FUN_141b10830(uint32_t* hash, const char* key, bool ignoreCase);

inline ArgumentValue* ArgumentTable::Find(const char* const& key, uint32_t& hash) const
{
    ArgumentValue* result=0;
    FUN_141b10830(&hash,key,false);
    ArgumentEntry* entry=FindEntry(key,hash);
    if(entry) result=entry->value;
    return result;
}

inline ArgumentEntry* ArgumentTable::FindEntry(const char* key, uint32_t hash) const
{
    ArgumentEntry* found=0;
    if(entries) {
        ArgumentEntry* entry=entries+(static_cast<size_t>(capacity-1)&hash);
        if(entry && entry->next) {
            do {
                if(entry->key==key) { found=entry; break; }
                entry=entry->next;
            } while(entry && entry!=sentinel);
        }
    }
    return found;
}

struct Movie;
struct MovieOwner
{
    Movie* movie;
};

struct ResponseTransport;
struct ResponseState
{
    ResponseTransport* transport;
    void* binding;
    void* handler;
};

struct BindingRequest
{
    MovieOwner* owner;
    ResponseState* response;

    int* insertIndex;
    MovieValue* items;

    uint32_t FUN_140b90f10(ArgumentTable* arguments);
};

extern FixedString DAT_145a69358;
extern FixedString DAT_145a69338;
extern FixedString DAT_145a69348;
extern FixedString DAT_145a69480;
extern FixedString DAT_145a680e8;
extern FixedString DAT_145a68100;
extern FixedString DAT_145a68208;
extern FixedString DAT_145a693c8;
extern FixedString DAT_145a69388;
extern FixedString DAT_145a693c0;
extern FixedString DAT_145a68228;
extern FixedString DAT_145a69460;
extern FixedString DAT_145a693a8;
extern FixedString DAT_145a68230;

void FUN_1420ff480(Movie* movie, MovieValue* result, const char* className,
                   const MovieValue* arguments, uint32_t argumentCount);
FixedString* FUN_141b42770(FixedString* destination, const FixedString* source);
FixedString* FUN_141b427c0(FixedString* destination, FixedString* source);
void FUN_141b427e0(FixedString* string);
const char* FUN_141b42900(const FixedString* string);
bool FUN_1420d05e0(MovieInterface* objectInterface, void* object, const char* name,
                   MovieValue* value, bool displayObject);
void FUN_1420b9c80(MovieInterface* objectInterface, MovieValue* value, void* object);
ArgumentValue* FUN_140b926e0(ArgumentTable* table, const FixedString* key);
ArgumentValue* FUN_140b85640(ArgumentTable* table, const FixedString* key);
uint32_t FUN_140c04260(ArgumentValue* list);
void FUN_140b92cf0(ArgumentTable* table, const FixedString* source, const FixedString* destination,
                   MovieValue* value);
void FUN_1420cfb60(ResponseTransport* transport, void* handler, int32_t requestID, MovieValue* value);

inline void SetMember(const MovieValue& object, const FixedString& member, MovieValue& result)
{
    const char* name = FUN_141b42900(&member);
    FUN_1420d05e0(object.objectInterface, object.data.object, name, &result, object.IsDisplayObject());
}

inline void ReleaseManaged(MovieValue& value)
{
    if (static_cast<uint8_t>(value.type >> 6) & 1)
        FUN_1420b9c80(value.objectInterface, &value, value.data.object);
}


void FUN_140b92dd0(ArgumentTable*,const FixedString*,const FixedString*,MovieValue*);
unsigned FUN_140c47b10(ArgumentTable*);
void FUN_1420b9c30(MovieInterface*,MovieValue*,void*);
bool FUN_1420b1d20(MovieInterface*,void*,MovieValue*,const char*,MovieValue*,size_t,bool);
extern FixedString DAT_145a69340;
extern FixedString DAT_145a69350;
extern FixedString DAT_145a69368;
extern FixedString DAT_145a69488;
extern FixedString DAT_145a69360;
extern FixedString DAT_145a680f0;
extern FixedString DAT_145a68108;
extern FixedString DAT_145a68150;
extern FixedString DAT_145a68210;
extern FixedString DAT_145a68218;
extern FixedString DAT_145a68118;
extern FixedString DAT_145a680f8;
extern FixedString DAT_145a68110;

uint32_t BindingRequest::FUN_140b90f10(ArgumentTable* arguments)
{
    MovieValue value;
    MovieValue item;
    item.objectInterface=0;
    item.type=0;
    FUN_1420ff480(owner->movie,&item,0,0,0);
    uint32_t hash;
    {
        ArgumentValue* argument=arguments->Find(DAT_145a69340.data, hash);
        uint32_t field=argument->data.integer;
        value.objectInterface=0;
        value.data.integer=field;
        value.type=3;
        SetMember(item,DAT_145a680f0,value);
        ReleaseManaged(value);
    }
    {
        ArgumentValue* argument=arguments->Find(DAT_145a69348.data, hash);
        uint32_t field=argument->data.integer;
        value.objectInterface=0;
        value.data.integer=field;
        value.type=4;
        SetMember(item,DAT_145a68100,value);
        ReleaseManaged(value);
    }
    {
        ArgumentValue* argument=arguments->Find(DAT_145a69350.data, hash);
        uint32_t field=argument->data.integer;
        value.objectInterface=0;
        value.data.integer=field;
        value.type=4;
        SetMember(item,DAT_145a68108,value);
        ReleaseManaged(value);
    }
    {
        ArgumentValue* argument=arguments->Find(DAT_145a693c8.data, hash);
        uint32_t field=argument->data.integer;
        value.objectInterface=0;
        value.data.integer=field;
        value.type=4;
        SetMember(item,DAT_145a68150,value);
        ReleaseManaged(value);
    }
    {
        ArgumentValue* argument=arguments->Find(DAT_145a69368.data, hash);
        bool field=argument->data.boolean;
        value.objectInterface=0;
        value.data.boolean=field;
        value.type=2;
        SetMember(item,DAT_145a68210,value);
        ReleaseManaged(value);
    }
    {
        ArgumentValue* argument=arguments->Find(DAT_145a69488.data, hash);
        bool field=argument->data.boolean;
        value.objectInterface=0;
        value.data.boolean=field;
        value.type=2;
        SetMember(item,DAT_145a68218,value);
        ReleaseManaged(value);
    }
    {
        ArgumentValue* argument=arguments->Find(DAT_145a69360.data, hash);
        bool field=argument->data.boolean;
        value.objectInterface=0;
        value.data.boolean=field;
        value.type=2;
        SetMember(item,DAT_145a68118,value);
        ReleaseManaged(value);
    }
    {
        ArgumentValue* nameArgument = arguments->Find(DAT_145a69338.data, hash);
        FixedString nameCopy;
        FixedString name;
        FUN_141b42770(&nameCopy, &nameArgument->data.string);
        FixedString* nameSource = FUN_141b427c0(&name, &nameCopy);
        MovieValue nameValue;
        {
            const char* text = FUN_141b42900(nameSource);
            nameValue.objectInterface = 0;
            nameValue.data.string = text;
            nameValue.type = MovieValue::String;
            SetMember(item, DAT_145a680e8, nameValue);
            if (static_cast<uint8_t>(nameValue.type >> 6) & 1)
            {
                FUN_1420b9c80(nameValue.objectInterface, &nameValue, nameValue.data.object);
                nameValue.objectInterface = 0;
            }
            nameValue.type = 0;
        }
        FUN_141b427e0(&name);
        FUN_141b427e0(&nameCopy);

    }
    {
        uint32_t count=FUN_140c47b10(arguments);
        value.objectInterface=0;
        value.data.integer=count;
        value.type=4;
        SetMember(item,DAT_145a680f8,value);
        ReleaseManaged(value);
    }
    ArgumentValue* request=arguments->Find(DAT_145a69358.data,hash);
    if(request) {
        int requestID=request->data.integer;
        {
            value.objectInterface=0;
            value.data.boolean=requestID!=-2;
            value.type=2;
            SetMember(item,DAT_145a68110,value);
            ReleaseManaged(value);
        }
        if(requestID>=0) {
            MovieValue result;
            result.objectInterface = 0;
            result.type = 0;
            FUN_1420ff480(owner->movie, &result, 0, 0, 0);

            {
                ArgumentValue* nameArgument = arguments->Find(DAT_145a69338.data, hash);
                FixedString nameCopy;
                FixedString name;
                FUN_141b42770(&nameCopy, &nameArgument->data.string);
                FixedString* nameSource = FUN_141b427c0(&name, &nameCopy);
    
                {
                    const char* text = FUN_141b42900(nameSource);
                    value.objectInterface = 0;
                    value.data.string = text;
                    value.type = MovieValue::String;
                    SetMember(result, DAT_145a680e8, value);
                    if (static_cast<uint8_t>(value.type >> 6) & 1)
                    {
                        FUN_1420b9c80(value.objectInterface, &value, value.data.object);
                        value.objectInterface = 0;
                    }
                    value.type = 0;
                }
                FUN_141b427e0(&name);
                FUN_141b427e0(&nameCopy);
            }

            {
                ArgumentValue* argument = arguments->Find(DAT_145a69348.data, hash);
                uint32_t field = argument->data.integer;
                value.objectInterface = 0;
                value.data.integer = field;
                value.type = MovieValue::UnsignedInteger;
                SetMember(result, DAT_145a68100, value);
                ReleaseManaged(value);
            }
            {
                ArgumentValue* argument = arguments->Find(DAT_145a69480.data, hash);
                uint32_t field = argument->data.integer;
                value.objectInterface = 0;
                value.data.integer = field;
                value.type = MovieValue::UnsignedInteger;
                SetMember(result, DAT_145a68208, value);
                ReleaseManaged(value);
            }

            if (FUN_140b926e0(arguments, &DAT_145a693c8)->data.integer & 2)
            {
                ArgumentValue* children = FUN_140b85640(arguments, &DAT_145a69388);
                uint32_t index = 0;
                bool found = false;
                do
                {
                    if (index >= FUN_140c04260(children))
                        break;

                    ArgumentTable* child = children->data.children[index];
                    ArgumentValue* kind = FUN_140b926e0(child, &DAT_145a693c0);
                    if (kind && kind->data.integer == 10)
                    {
                        FUN_140b92cf0(child, &DAT_145a69338, &DAT_145a68228, &result);
                        ArgumentValue* format=child->Find(DAT_145a69460.data,hash);
                        switch(format->data.integer) {
                        case 0: {
                            uint32_t intHash;
                            int32_t number=child->Find(DAT_145a693a8.data,intHash)->data.integer;
                            value.type=3;
                            value.data.integer=number;
                            value.objectInterface=0;
                            SetMember(result,DAT_145a68230,value);
                            ReleaseManaged(value);
                            break;
                        }
                        case 1:
                            FUN_140b92dd0(child,&DAT_145a693a8,&DAT_145a68230,&result);
                            break;
                        case 2: {
                            uint32_t floatHash;
                            float number=child->Find(DAT_145a693a8.data,floatHash)->data.number;
                            value.type=5;
                            value.data.number=number;
                            value.objectInterface=0;
                            SetMember(result,DAT_145a68230,value);
                            ReleaseManaged(value);
                            break;
                        }
                        }
                        found = true;
                    }
                    ++index;
                } while (!found);
            }

            FUN_1420cfb60(response->transport, response->handler, requestID, &result);
            ReleaseManaged(result);
        }
    }

    MovieValue args[3];
    int position=*insertIndex;
    args[0].objectInterface=0;
    args[0].data.integer=position;
    args[0].type=3;
    args[1].objectInterface=0;
    args[1].type=4;
    args[1].data.integer=0;
    args[2].objectInterface=0;
    args[2].type=item.type;
    args[2].data=item.data;
    args[2].binding=item.binding;
    if(static_cast<uint8_t>(item.type>>6)&1) {
        args[2].objectInterface=item.objectInterface;
        FUN_1420b9c30(item.objectInterface,&args[2],args[2].data.object);
    }
    FUN_1420b1d20(items->objectInterface,items->data.object,0,"splice",args,3,items->IsDisplayObject());
    ++*insertIndex;
    MovieValue* end=args+3;
    int remaining=2;
    do {
        MovieValue* value=--end;
        if(static_cast<uint8_t>(value->type>>6)&1) {
            FUN_1420b9c80(value->objectInterface,value,value->data.object);
            value->objectInterface=0;
        }
        value->type=0;
    } while(--remaining>=0);
    ReleaseManaged(item);
    return 1;
}
}   // namespace f4m_140b90f10
