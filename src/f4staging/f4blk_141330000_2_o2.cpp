// src/f4staging/f4blk_141330000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSFixedString.h"

// @f4 0x141332010
namespace f4m_141332010 {
// src: PC_PDB_2019 0x141331bb0
// GameScript::Internal::LOSDirectEventData::DumpToLogIfMatches (Game/Script/EventHandlers/BGSGameScriptLOSEventHandler.cpp):
// when the event's script object has the handle (and, if given, the script type) being dumped, posts a log line.

// src: PC_PDB_2019 (BSFixedString, reduced)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    unsigned int QLength() const;

    const char* data;
};

extern const void* DAT_142d907c0;   // vtable of CachedErrorMessageImpl<lambda> used below

namespace BSScript
{
    // src: PC_PDB_2019 (BSScript::Object, reduced)
    class Object
    {
    public:
        unsigned __int64 GetHandle() const;
    };

    struct IObjectHandlePolicy;

    class ICachedErrorMessage;
    void FUN_14270a120(ICachedErrorMessage* apMessage) throw();   // ICachedErrorMessage::ICachedErrorMessage
    void FUN_14270a140(ICachedErrorMessage* apMessage) throw();   // ICachedErrorMessage::~ICachedErrorMessage

    // src: PC_PDB_2019 (BSScript::ICachedErrorMessage; its constructor and destructor are out of line)
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage() { FUN_14270a120(this); }
        ~ICachedErrorMessage() { FUN_14270a140(this); }
    };

    namespace Internal
    {
        // src: PC_PDB_2019 (BSScript::Internal::CachedErrorMessageImpl<F> for the lambda below; its vtable is
        // DAT_142d907c0, the lambda type cannot be named)
        template <class F>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(const F& aFunctor) : vftable(&DAT_142d907c0), Functor(aFunctor) {}

            const void* vftable;        // 00
            const F& Functor;           // 08
            BSFixedString sMessage;     // 10
        };
    }

    // src: PC_PDB_2019 (BSScript::ErrorLogger, reduced)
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
        void PostError(Severity aeSeverity, const F& aFunctor)
        {
            PostCachedError(Internal::CachedErrorMessageImpl<F>(aFunctor), aeSeverity);
        }

    private:
        void PostCachedError(const ICachedErrorMessage& arMessage, Severity aeSeverity);
    };
}

// BSScript::IsTypeOrParentType (src: PC_PDB_2019; the address is bound under another name)
bool FUN_142710cc0(const BSFixedString& aTypeName, BSScript::Object* apObject);

// src: PC_PDB_2019 (BSTSmartPointer<T>, reduced)
template <class T>
class BSTSmartPointer
{
public:
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

namespace GameScript
{
    namespace Internal
    {
        // src: PC_PDB_2019 (GameScript::Internal::LOSEventData, reduced)
        class LOSEventData
        {
        public:
            virtual ~LOSEventData();
            virtual bool Unk01();
            virtual bool Unk02();
            virtual bool Unk03();
            virtual void ConvertToLogMessage(BSFixedString& arMessage, const BSScript::IObjectHandlePolicy& aHandlePolicy) const = 0;
            virtual bool Unk05();
            virtual void DumpToLogIfMatches(const char* apLinePrefix, unsigned __int64 aObject, const BSFixedString& aScriptName,
                const BSScript::IObjectHandlePolicy& aHandlePolicy, BSScript::ErrorLogger& arLogger) const = 0;

            unsigned int uiRefCount;                    // 08
            BSTSmartPointer<BSScript::Object> spObject; // 10
        };

        class LOSDirectEventData : public LOSEventData
        {
        public:
            virtual void ConvertToLogMessage(BSFixedString& arMessage, const BSScript::IObjectHandlePolicy& aHandlePolicy) const;
            virtual void DumpToLogIfMatches(const char* apLinePrefix, unsigned __int64 aObject, const BSFixedString& aScriptName,
                const BSScript::IObjectHandlePolicy& aHandlePolicy, BSScript::ErrorLogger& arLogger) const;
        };
    }
}

void GameScript::Internal::LOSDirectEventData::DumpToLogIfMatches(const char* apLinePrefix, unsigned __int64 aObject,
    const BSFixedString& aScriptName, const BSScript::IObjectHandlePolicy& aHandlePolicy, BSScript::ErrorLogger& arLogger) const throw()
{
    const BSTSmartPointer<BSScript::Object>& rspObject = spObject;
    if (rspObject && rspObject->GetHandle() == aObject && (!aScriptName.QLength() || FUN_142710cc0(aScriptName, rspObject))) {
        arLogger.PostError(BSScript::ErrorLogger::kInfo, [apLinePrefix, &rspObject, &aHandlePolicy, this](BSFixedString& arMessage) {
            ConvertToLogMessage(arMessage, aHandlePolicy);
        });
    }
}
}   // namespace f4m_141332010

// @f4 0x141332100
namespace f4m_141332100 {
// Serialization context that hands out the underlying storage interface.  src: reasoned name
class StackFrameSaveContext {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void* GetStorage();
};

// Object that saves two handles after its base class data.  src: reasoned name
struct TwoHandleSavedObject {
    char base[0x30];
    uint64_t first;
    uint64_t second;
};

bool FUN_141331780(TwoHandleSavedObject* object, void* stream, StackFrameSaveContext* context, void* extra,
    uint16_t version, void* owner);
bool FUN_14270e130(void* storage, void* stream, uint64_t* value);

// Saves the base class data, then both handles; fails as soon as one write fails.  src: reasoned name
bool FUN_141332100(TwoHandleSavedObject* object, void* stream, StackFrameSaveContext* context, void* extra,
    uint16_t version, void* owner)
{
    return FUN_141331780(object, stream, context, extra, version, owner)
        && FUN_14270e130(context->GetStorage(), stream, &object->first)
        && FUN_14270e130(context->GetStorage(), stream, &object->second);
}
}   // namespace f4m_141332100

// @f4 0x1413321b0
namespace f4m_1413321b0 {
extern uint8_t DAT_142d90558[];
void FUN_1400431d0(uint64_t, uint64_t, uint64_t, uint64_t);
void FUN_141b41e70(uint64_t, uint64_t);

void FUN_1413321b0(uint64_t *argument1,uint64_t argument2)

{
  uint8_t value1 [1024];
  
  FUN_1400431d0((uint64_t)(value1),(uint64_t)(0x400),(uint64_t)(DAT_142d90558),(uint64_t)(*(uint8_t *)*argument1));
  FUN_141b41e70((uint64_t)(argument2),(uint64_t)(value1));
  return;
}
}   // namespace f4m_1413321b0

// @f4 0x141332210
namespace f4m_141332210 {
extern char DAT_142d90580[];
int __stdcall FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
void FUN_141b41e70(void*, const char*);

void FUN_141332210(void* apArg1, void* apArg2)
{
    void* v1 = *(void**)apArg1;
    void* v2 = *(void**)v1;
    char buffer[1024];
    FormatTextBuffer(buffer, sizeof(buffer), DAT_142d90580, v2);
    FUN_141b41e70(apArg2, buffer);
}
}   // namespace f4m_141332210

// @f4 0x1413322d0
namespace f4m_1413322d0 {
// Formats a cached line-of-sight detection error message.  // src: PDB 1.10.155
// <lambda_30da130d6d128b27909b9e97e0c6bf55>::operator()

// Inline 1024-byte character buffer followed by its string header.  // src: PDB 1.10.155
struct BSStringBuffer
{
    char text[1024];
    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

// A script-side argument holder; the object at +0x18 supplies the string arguments.  // src: PDB 1.10.155
struct MessageEntry
{
    char reserved[0x18];
    void* viewerValue;
    void* targetValue;
    unsigned int detectionFlags;
};

// Script object whose virtual slot 15 takes a string argument.  // src: PDB 1.10.155
struct ScriptObject
{
    virtual void unused00() = 0;
    virtual void unused01() = 0;
    virtual void unused02() = 0;
    virtual void unused03() = 0;
    virtual void unused04() = 0;
    virtual void unused05() = 0;
    virtual void unused06() = 0;
    virtual void unused07() = 0;
    virtual void unused08() = 0;
    virtual void unused09() = 0;
    virtual void unused10() = 0;
    virtual void unused11() = 0;
    virtual void unused12() = 0;
    virtual void unused13() = 0;
    virtual void unused14() = 0;
    virtual void SetStringArgument(void* value, BSFixedString* text) = 0;
};

struct ObjectHolder
{
    void* object;
};

// Captured script arguments of the message handler.  // src: PDB 1.10.155
struct MessageArgs
{
    const char* firstName;
    ObjectHolder* castHolder;
    ScriptObject* scriptObject;
    MessageEntry* targetEntry;
};

extern const char DAT_142c4bb83[];
extern const char DAT_142d905dc[];  // "gained"
extern const char DAT_142d905e4[];  // "lost"
extern const char DAT_142d90620[];  // format string

void FUN_1426ec040(void* scriptObject, char* buffer, unsigned int size, bool flag);
void FUN_141b41ca0(BSFixedString* self);
void FUN_141b41e60(BSFixedString* self);
const char* FUN_141b41fe0(BSFixedString* self);
void FUN_141b41e70(BSFixedString* self, const char* text);
void FUN_140550b00(BSStringBuffer* buffer, const char* format, const char* arg1,
                   const char* arg2, const char* arg3, const char* arg4, const char* arg5);

// The lambda that builds a cached line-of-sight detection error message.  // src: PDB 1.10.155
void FormatLOSDetectionMessage(MessageArgs* args, BSFixedString* out)
{
    BSStringBuffer buffer;
    char objectName[1024];
    BSFixedString targetString;
    BSFixedString viewerString;

    FUN_1426ec040(args->castHolder->object, objectName, 0x400, false);
    FUN_141b41ca0(&viewerString);
    FUN_141b41ca0(&targetString);

    args->scriptObject->SetStringArgument(args->targetEntry->viewerValue, &viewerString);
    args->scriptObject->SetStringArgument(args->targetEntry->targetValue, &targetString);

    buffer.pString = nullptr;
    buffer.sLen = 0;
    buffer.sMaxLen = 0;

    const char* targetText = FUN_141b41fe0(&targetString);
    const char* viewerText = FUN_141b41fe0(&viewerString);

    const char* detection = args->targetEntry->detectionFlags == 0 ? DAT_142d905dc : DAT_142d905e4;

    FUN_140550b00(&buffer, DAT_142d90620, args->firstName, objectName, detection, viewerText, targetText);

    const char* text = DAT_142c4bb83;
    if (buffer.pString != nullptr)
        text = buffer.pString;
    FUN_141b41e70(out, text);

    buffer.pString = nullptr;
    FUN_141b41e60(&targetString);
    FUN_141b41e60(&viewerString);
}
}   // namespace f4m_1413322d0

// @f4 0x141332450
namespace f4m_141332450 {
class BSFixedString {
public:
    const char* data;
    __declspec(nothrow) BSFixedString();
    __declspec(nothrow) ~BSFixedString();
    __declspec(nothrow) BSFixedString& operator=(const char* str);
    __declspec(nothrow) const char* QString() const;
};

template <typename T, unsigned N, typename P>
struct BSStringT {
    char buffer[N];
    char* heapData;
    unsigned short length;
    unsigned short maxLength;
    BSStringT() : heapData(nullptr), length(0), maxLength(0) {}
    ~BSStringT() { heapData = nullptr; }
    __declspec(nothrow) int SPrintF(const char* fmt, ...);
};
class FixedLengthMemoryManagementPol {};

namespace BSScript {
struct Object {
    __declspec(nothrow) void CastToString(char* out, unsigned size, bool flag) const;
};
}

struct VMVirtual {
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
    virtual void v12();
    virtual void v13();
    virtual void v14();
    __declspec(nothrow) virtual void GetName(void* handle, BSFixedString* out);
};

struct LOSHandle {
    char pad0[1];
};

struct LOSEvent {
    void* pad0;
    void* pad1;
    void* pad2;
    void* handleA;
    void* handleB;
    int lost;
    BSFixedString targetString;
    BSFixedString viewerString;
};

struct LOSMessageLambda {
    const char* formatArg;
    BSScript::Object** object;
    VMVirtual* vm;
    LOSEvent* event;
    void operator()(BSFixedString& arMessage) const throw();
};

extern const char DAT_142d906b0[];
extern const char DAT_142c4bb83[];
extern const char DAT_142d905e4[];  // "lost"
extern const char DAT_142d905dc[];  // "gained"

// src: PC_PDB_2019 0x141332450
void LOSMessageLambda::operator()(BSFixedString& arMessage) const throw()
{
    char objectName[0x400];
    (*object)->CastToString(objectName, 0x400, false);
    BSFixedString viewerString;
    BSFixedString targetString;
    vm->GetName(event->handleA, &viewerString);
    vm->GetName(event->handleB, &targetString);
    BSStringT<char, 1024, FixedLengthMemoryManagementPol> buffer;
    buffer.SPrintF(DAT_142d906b0, formatArg, objectName, event->lost == 0 ? DAT_142d905dc : DAT_142d905e4,
                 viewerString.QString(), event->targetString.QString(), targetString.QString(),
                 event->viewerString.QString());
    const char* result = buffer.heapData;
    arMessage = result ? result : DAT_142c4bb83;
}
}   // namespace f4m_141332450

// @f4 0x141332940
namespace f4m_141332940 {
class Result;

class ObjectA
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual Result* unknown198();
};

class ObjectB
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual Result* unknown028(void* source, Result* result);
};

struct SubA
{
    uint8_t unknown000[0x10];
    ObjectA* unknown010;
};

struct SubB
{
    ObjectB* unknown000;
};

struct Wrapper
{
    SubB* unknown000;
    SubA* unknown008;
};

Result* FUN_141332940(Wrapper* object, void* source)
{
    ObjectA* objectA = object->unknown008->unknown010;
    ObjectB* objectB = object->unknown000->unknown000;
    return objectB->unknown028(source, objectA->unknown198());
}
}   // namespace f4m_141332940

// @f4 0x1413329b0
namespace f4m_1413329b0 {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* a_string);
};

// Fixed 1 KB text buffer filled by a printf-style formatter.
struct FormatBuffer
{
    char        text[0x400];
    const char* result;
    int         length;

    FormatBuffer() : result(0), length(0) {}
};

void FUN_140550b00(FormatBuffer* a_buffer, const char* a_format, ...);

// Builds the "Animation Events:" header line, prefixed by the owner's indent string.
void FUN_1413329b0(const char** a_prefix, BSFixedString* a_out)
{
    FormatBuffer buffer;
    FUN_140550b00(&buffer, "%sLOS Events:", *a_prefix);
    *a_out = buffer.result ? buffer.result : "";
}
}   // namespace f4m_1413329b0

// @f4 0x141332a40
namespace f4m_141332a40 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_141332a40(char* arg0, char* arg1, char* arg2)
{
    *reinterpret_cast<uint8_t*>(arg2) = 0;
    char* value1 = *reinterpret_cast<char**>(arg1);
    char* value2 = *reinterpret_cast<char**>(arg0);
    char* value3 = *reinterpret_cast<char**>(value2);
    char* value4 = *reinterpret_cast<char**>((value1 + 0x10));
    if (value4 == value3) {
        char* value5 = *reinterpret_cast<char**>((arg0 + 0x8));
        char* value6 = *reinterpret_cast<char**>(value5);
        char* value7 = *reinterpret_cast<char**>((value1 + 0x18));
        if (value7 == value6) {
            char* value8 = *reinterpret_cast<char**>((arg0 + 0x10));
            char* value9 = *reinterpret_cast<char**>(value8);
            char* value10 = *reinterpret_cast<char**>((value1 + 0x20));
            if (value10 == value9) {
                char* value11 = *reinterpret_cast<char**>(value1);
                uint32_t result12 = (*reinterpret_cast<uint32_t (***)(char*, char*, char*, char*)>(value1))[2](value1, value9, arg2, value6);
                if (result12 == 0) {
                    char* value13 = *reinterpret_cast<char**>((arg0 + 0x18));
                    uint8_t value14 = *reinterpret_cast<uint8_t*>(value13);
                    char* value15 = *reinterpret_cast<char**>(arg1);
                    *reinterpret_cast<uint32_t*>((value15 + 0x28)) = value14;
                    char* value16 = *reinterpret_cast<char**>((arg0 + 0x20));
                    *reinterpret_cast<uint8_t*>(value16) = 1;
                    return 0;
                }
                *reinterpret_cast<uint8_t*>(arg2) = 1;
                return 0;
            }
            return 1;
        }
    }
    return 1;
}
}   // namespace f4m_141332a40

// @f4 0x141332b30
namespace f4m_141332b30 {
class DispatchInterface141332b30_48 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke(uint64_t, uint64_t, uint64_t) = 0;
};
uint64_t FUN_141b41ed0(uint64_t, uint64_t);

uint32_t FUN_141332b30(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value1 + 0x10);
    if (!(value4 != value3)) {
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5);
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value1 + 0x18);
        if (!(value7 != value6)) {
            const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
            const uint64_t value9 = *reinterpret_cast<const uint64_t*>(value8);
            const uint64_t value10 = *reinterpret_cast<const uint64_t*>(value1 + 0x20);
            if (!(value10 != value9)) {
                const uint64_t value11 = *reinterpret_cast<const uint64_t*>(value1);
                const uint64_t callResult1 = reinterpret_cast<DispatchInterface141332b30_48*>(value1)->Invoke(value9, arg3, value6);
                if (!(static_cast<uint32_t>(callResult1) != 1)) {
                    const uint64_t value13 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
                    const uint8_t value14 = *reinterpret_cast<const uint8_t*>(value13);
                    const uint64_t value15 = *reinterpret_cast<const uint64_t*>(arg2);
                    *reinterpret_cast<uint32_t*>(value15 + 0x28) = static_cast<uint32_t>(value14);
                    const uint64_t value17 = *reinterpret_cast<const uint64_t*>(arg2);
                    const uint64_t value18 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
                    const uint64_t value19 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
                    FUN_141b41ed0(value17 + 0x30, value18);
                    FUN_141b41ed0(value17 + 0x38, value19);
                    const uint64_t value22 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
                    *reinterpret_cast<uint8_t*>(value22) = 1;
                    return 0;
                }
                *reinterpret_cast<uint8_t*>(arg3) = 1;
                return 0;
            }
            return 1;
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_141332b30

// @f4 0x141332c10
namespace f4m_141332c10 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void FUN_140006a20(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_141332c10(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006a20((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141332c10

// @f4 0x141332c90
namespace f4m_141332c90 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141332c90(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141332c90

// @f4 0x141332f50
namespace f4m_141332f50 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry141332f50 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager141332f50 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager141332f50* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry141332f50* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_141332f50(void* context, Entry141332f50** item)
{
    EntryManager141332f50* manager = DAT_1438ccfd0;
    Entry141332f50* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_141332f50

// @f4 0x141332fa0
namespace f4m_141332fa0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141332fa0(ManagedObject* const& object)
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
}   // namespace f4m_141332fa0
