// src/f4staging/f4blk_142790000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <functional>

// @f4 0x14279e010
namespace f4m_14279e010 {
// src: PC_PDB_2019 0x14279e010
// BSScript linker lambda (BSScript/BSScriptLinkerProcessor.cpp): for each property name, a name the type knows is
// moved from the pending set into the resolved list; an unknown one is reported as a warning.

// src: modding community (BSFixedString)
class BSFixedString
{
public:
    BSFixedString() throw();
    ~BSFixedString() throw();

    const char* data;
};

void FUN_14270a120(void* apMessage) throw();   // BSScript::ICachedErrorMessage::ICachedErrorMessage
void FUN_14270a140(void* apMessage) throw();   // BSScript::ICachedErrorMessage::~ICachedErrorMessage

// BSTScatterTableBase<...BSFixedString, BSScript::PropertyTypeInfo...>::QContainsKeyImpl
bool FUN_1427aa710(const void* apTable, const BSFixedString& arKey) throw();
// BSTBTreePolicy<BSFixedString, ..., BSTScrapSet<BSFixedString>::Entry, ...>::RemoveImpl
bool FUN_1427aadd0(void* apSet, const BSFixedString& arKey) throw();

// src: modding community (BSTArray<T, Allocator>, reduced)
template <class T, class Allocator>
class BSTArray
{
public:
    unsigned int Add(const T& arItem) throw();
};

class BSTArrayHeapAllocator;

namespace BSScript
{
    // src: RTTI (BSScript::ICachedErrorMessage, modelled with its vtable pointer as a field)
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage(const void* apVftable)
        {
            FUN_14270a120(this);
            vftable = apVftable;
        }
        ~ICachedErrorMessage() { FUN_14270a140(this); }

        const void* vftable;   // 00
    };

    namespace Internal
    {
        // src: RTTI (BSScript::Internal::CachedErrorMessageImpl<lambda> vtable)
        extern const void* const DAT_1430833b8[];

        // src: RTTI (BSScript::Internal::CachedErrorMessageImpl<F>: formats the message lazily through F)
        template <class F>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(const F& arFunctor) : ICachedErrorMessage(DAT_1430833b8), rFunctor(arFunctor) {}

            const F& rFunctor;          // 08
            BSFixedString kMessage;     // 10
        };
    }

    // src: PC_PDB_2019 (BSScript::ErrorLogger)
    class ErrorLogger
    {
    public:
        enum Severity
        {
            kInfo = 0,
            kWarning = 1,
            kError = 2,
            kFatal = 3
        };

        template <class F>
        void PostError(const F& arFunctor, Severity aeSeverity)
        {
            PostCachedError(Internal::CachedErrorMessageImpl<F>(arFunctor), aeSeverity);
        }

    private:
        void PostCachedError(const ICachedErrorMessage& arMessage, Severity aeSeverity) throw();
    };
}

// Reasoned: the object type being linked (its property table at +0x110).
struct LinkerTypeInfo
{
    char unk000[0x110];
    char kPropertyTable[0x30];   // 110 (BSTHashMap<BSFixedString, PropertyTypeInfo>)
};

// Reasoned: the owner of the resolved-name list (+0x20).
struct LinkerNameList
{
    char unk00[0x20];
    BSTArray<BSFixedString, BSTArrayHeapAllocator> kNames;   // 20
};

// Reasoned: the linker's error-log holder (+0x10).
struct LinkerLog
{
    char unk00[0x10];
    BSScript::ErrorLogger* pErrorLogger;   // 10
};

// Reasoned: the inner lambda that formats the warning (name and two outer values, all by reference).
struct UnknownPropertyMessage
{
    const BSFixedString& rName;
    const void* const& rObjectName;
    const void* const& rScriptName;
};

// Reasoned: the lambda's captures (all by reference).
struct LinkPropertyCaptures
{
    LinkerTypeInfo& rTypeInfo;
    LinkerNameList*& rpResolved;
    void* rPending;
    LinkerLog*& rpLog;
    const void* const& rObjectName;
    const void* const& rScriptName;
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 0x14279e010 (<lambda>::operator())
BSContainer::ForEachResult FUN_14279e010(const LinkPropertyCaptures* apCaptures, const BSFixedString& arName)
{
    if (FUN_1427aa710(apCaptures->rTypeInfo.kPropertyTable, arName)) {
        apCaptures->rpResolved->kNames.Add(arName);
        FUN_1427aadd0(apCaptures->rPending, arName);
    } else {
        UnknownPropertyMessage kMessage = { arName, apCaptures->rObjectName, apCaptures->rScriptName };
        apCaptures->rpLog->pErrorLogger->PostError(kMessage, BSScript::ErrorLogger::kWarning);
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_14279e010

// @f4 0x14279e110
namespace f4m_14279e110 {
extern uint8_t DAT_143082cf8[];
uint64_t FUN_141b41fe0(uint64_t);
void FUN_1400431d0(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
void FUN_141b41e70(uint64_t, uint64_t);

void FUN_14279e110(uint64_t *argument1,uint64_t argument2)

{
  uint64_t value1;
  uint64_t value2;
  uint8_t value3 [1024];
  
  value1 = FUN_141b41fe0((uint64_t)(argument1[1] + 0xc0));
  value2 = FUN_141b41fe0((uint64_t)(*(int64_t *)*argument1 + 8));
  FUN_1400431d0((uint64_t)(value3),(uint64_t)(0x400),(uint64_t)(DAT_143082cf8),(uint64_t)(value2),(uint64_t)(value1));
  FUN_141b41e70((uint64_t)(argument2),(uint64_t)(value3));
  return;
}
}   // namespace f4m_14279e110

// @f4 0x14279e1b0
namespace f4m_14279e1b0 {
extern char DAT_143082d30[];
struct Owner_14279e1b0 {
    char pad00[0xc0];
    char name[8];  // C0
};
struct Context_14279e1b0 {
    void* name;            // 00
    Owner_14279e1b0* owner;       // 08
};
void* FUN_141b41fe0(void* name);
void FUN_1400431d0(char* buffer, uint32_t size, const char* format, ...);
void FUN_141b41e70(void* message, const char* text);

// Builds the message (format at 0x143082d30) for the context's name and its owner's name.
void FUN_14279e1b0(Context_14279e1b0* context, void* message)
{
    char text[0x400];
    FUN_1400431d0(text, 0x400, DAT_143082d30, FUN_141b41fe0(context->name), FUN_141b41fe0(context->owner->name));
    FUN_141b41e70(message, text);
}
}   // namespace f4m_14279e1b0

// @f4 0x14279e250
namespace f4m_14279e250 {
extern uint8_t DAT_143082d80[];
uint64_t FUN_141b41fe0(uint64_t);
void FUN_1400431d0(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
void FUN_141b41e70(uint64_t, uint64_t);

void FUN_14279e250(uint64_t *argument1,uint64_t argument2)

{
  uint64_t value1;
  uint64_t value2;
  uint64_t value3;
  uint8_t value4 [1024];
  
  value1 = FUN_141b41fe0((uint64_t)(argument1[2] + 0xc0));
  value2 = FUN_141b41fe0((uint64_t)(*(int64_t *)argument1[1] + 8));
  value3 = FUN_141b41fe0((uint64_t)(*argument1));
  FUN_1400431d0((uint64_t)(value4),(uint64_t)(0x400),(uint64_t)(DAT_143082d80),(uint64_t)(value3),(uint64_t)(value2),(uint64_t)(value1));
  FUN_141b41e70((uint64_t)(argument2),(uint64_t)(value4));
  return;
}
}   // namespace f4m_14279e250

// @f4 0x14279ebe0
namespace f4m_14279ebe0 {
struct Error_142796a40;
struct RefSlot;
struct String_142796a40;

struct Object_14279ebe0 {
    void* data;
};

struct Slot_14279ebe0;

struct HashTable_14279ebe0 {
    uint64_t unk00;                    
    uint32_t unk08;                    
    uint32_t size;                     
    uint64_t unk10;                    
    Slot_14279ebe0* end;               
    uint64_t unk20;                    
    Slot_14279ebe0* slots;             
};

struct Slot_14279ebe0 {
    uint64_t key;                      
    Object_14279ebe0 name;      
    uint32_t data;                     
    uint8_t flag;                      
    uint8_t unk15[3];                  
    Slot_14279ebe0* next;              
};

struct Value_14279ebe0 {
    Object_14279ebe0 name;      
    uint32_t data;                     
    uint8_t flag;                      
};

struct Key_14279ebe0 {
    uint64_t key;                      
};

struct LoggerHolder_14279ebe0 {
    uint64_t unk00;                    
    uint64_t unk08;                    
    void* logger;                      
};

struct LoggerOwner_14279ebe0 {
    LoggerHolder_14279ebe0* holder;    
};

struct Context_14279ebe0 {
    HashTable_14279ebe0** tableHolder; 
    void* target;                      
    void* set;                         
    LoggerOwner_14279ebe0* loggerOwner;
    void* errorText;                   
};

struct ErrorMessage_14279ebe0 {
    void* vtable;                      
    void** args;                       
    Object_14279ebe0 text;      
};

extern void* DAT_1430833d0;
void FUN_141b41e60(RefSlot*);
extern "C" void FUN_141b41ca0(String_142796a40*);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_141b41ed0(Object_14279ebe0* dest, const Object_14279ebe0* src);
void FUN_14279e940(void* target, Key_14279ebe0* key, const Value_14279ebe0* value);
bool FUN_142701850(void* set, const Key_14279ebe0* key, const Key_14279ebe0* value);
extern "C" void FUN_14270a120(Error_142796a40*);
extern "C" void FUN_14270a8f0(void*,Error_142796a40*,int);
extern "C" void FUN_14270a140(Error_142796a40*);

static inline bool Find_14279ebe0(HashTable_14279ebe0* table, Key_14279ebe0* key, uint32_t hash, Slot_14279ebe0** result)
{
    Slot_14279ebe0* found = 0;
    if (table->slots) {
        Slot_14279ebe0* slot = &table->slots[hash & (table->size - 1)];
        if (slot && slot->next) {
            do {
                if (slot->key == key->key) {
                    found = slot;
                    break;
                }
                slot = slot->next;
                if (!slot)
                    break;
            } while (slot != table->end);
        }
    }
    bool any = found != 0;
    if (any)
        *result = found;
    return any;
}

int FUN_14279ebe0(Context_14279ebe0* context, Key_14279ebe0* key)
{
    Value_14279ebe0 value;
    FUN_141b41ca0((String_142796a40*)&value.name);

    HashTable_14279ebe0** holder = context->tableHolder;
    Slot_14279ebe0* found;
    value.data = 0;
    value.flag = 0;
    HashTable_14279ebe0* table = holder[0];

    uint32_t hash;
    FUN_141b10830(&hash, key->key, 0);

    if (Find_14279ebe0(table, key, hash, &found)) {
        FUN_141b41ed0(&value.name, &found->name);
        value.data = found->data;
        value.flag = found->flag;
        FUN_14279e940(context->target, key, &value);
        FUN_142701850(context->set, key, key);
    } else {
        void* args[2];
        args[0] = key;
        args[1] = context->errorText;

        LoggerHolder_14279ebe0* loggerHolder = context->loggerOwner->holder;
        void* logger = loggerHolder->logger;

        ErrorMessage_14279ebe0 message;
        FUN_14270a120((Error_142796a40*)&message);
        message.vtable = &DAT_1430833d0;
        message.args = args;
        FUN_141b41ca0((String_142796a40*)&message.text);
        FUN_14270a8f0(logger, (Error_142796a40*)&message, 1);
        FUN_141b41e60((RefSlot*)&message.text);
        FUN_14270a140((Error_142796a40*)&message);
    }

    FUN_141b41e60((RefSlot*)&value.name);
    return 1;
}
}   // namespace f4m_14279ebe0

// @f4 0x14279ed70
namespace f4m_14279ed70 {
struct LookupTable;

struct ContainerNode {
    void* unused0;
    void* unused8;
    LookupTable* lookupTable;
};

struct Owner {
    ContainerNode* node;
    void* handler;
};

bool FUN_142727610(LookupTable* table, const void* key, void* outValue);
void FUN_14279e940(void* handler, const void* key, void* data);

int FUN_14279ed70(Owner* owner, const void* key, void* data)
{
    if (owner->node->lookupTable) {
        void* foundValue;
        if (FUN_142727610(owner->node->lookupTable, key, &foundValue))
            return 1;
    }
    FUN_14279e940(owner->handler, key, data);
    return 1;
}
}   // namespace f4m_14279ed70

// @f4 0x14279edf0
namespace f4m_14279edf0 {
struct FixedString
{
    const char* text;
};

struct StructMemberName
{
    const char* memberName;
    const char* structName;
};

const char* FUN_141b41fe0(const char* name);
int FUN_1400431d0(char* buffer, size_t capacity, const char* format, ...);
void FUN_141b41d40(FixedString* result, const char* text);

FixedString* FUN_14279edf0(const StructMemberName* name, FixedString* result)
{
    char description[1024];
    const char* owner = FUN_141b41fe0(name->structName);
    const char* member = FUN_141b41fe0(name->memberName);
    FUN_1400431d0(description, sizeof(description), "\"%s\" on struct \"%s\"", member, owner);
    FUN_141b41d40(result, description);
    return result;
}
}   // namespace f4m_14279edf0

// @f4 0x14279ee90
namespace f4m_14279ee90 {
extern char DAT_143082de0[];
struct Context_14279ee90 {
    void* name;   // 00
    void* other;  // 08
};
void* FUN_141b41fe0(void* name);
void FUN_1400431d0(char* buffer, uint32_t size, const char* format, ...);
void FUN_141b41e70(void* message, const char* text);

// Builds the message (format at 0x143082de0) for the context's two names.
void FUN_14279ee90(Context_14279ee90* context, void* message)
{
    char text[0x400];
    FUN_1400431d0(text, 0x400, DAT_143082de0, FUN_141b41fe0(context->name), FUN_141b41fe0(context->other));
    FUN_141b41e70(message, text);
}
}   // namespace f4m_14279ee90

// @f4 0x14279ef20
namespace f4m_14279ef20 {
class BSFixedString
{
public:
    ~BSFixedString();
    BSFixedString& operator=(const char* text);

    void* data;
};

extern const char DAT_143082e20[];
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
const char* FUN_141b41fe0(BSFixedString* s);

struct CallImpl {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Call(BSFixedString* result);
};

struct Callback {
    CallImpl* impl;
};

struct Source {
    uint8_t pad[0x18];
    Callback getName;
};

struct Formatter {
    Source* source;

    void FUN_14279ef20(BSFixedString* out);
};

void Formatter::FUN_14279ef20(BSFixedString* out)
{
    char buffer[0x400];
    void* storage[1];
    BSFixedString* name = (BSFixedString*)storage;
    CallImpl* impl = source->getName.impl;
    if (!impl)
        std::_Xbad_function_call();
    impl->Call(name);
    FormatTextBuffer(buffer, 0x400, DAT_143082e20, FUN_141b41fe0(name));
    name->~BSFixedString();
    *out = buffer;
}
}   // namespace f4m_14279ef20

// @f4 0x14279efb0
namespace f4m_14279efb0 {
class BSFixedString
{
public:
    ~BSFixedString();
    BSFixedString& operator=(const char* text);

    void* data;
};

extern const char DAT_143082e50[];
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
const char* FUN_141b41fe0(BSFixedString* s);

struct CallImpl {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Call(BSFixedString* result);
};

struct Callback {
    CallImpl* impl;
};

struct Source {
    uint8_t pad[0x18];
    Callback getName;
};

struct Formatter {
    Source* source;

    void FUN_14279efb0(BSFixedString* out);
};

void Formatter::FUN_14279efb0(BSFixedString* out)
{
    char buffer[0x400];
    void* storage[1];
    BSFixedString* name = (BSFixedString*)storage;
    CallImpl* impl = source->getName.impl;
    if (!impl)
        std::_Xbad_function_call();
    impl->Call(name);
    FormatTextBuffer(buffer, 0x400, DAT_143082e50, FUN_141b41fe0(name));
    name->~BSFixedString();
    *out = buffer;
}
}   // namespace f4m_14279efb0
