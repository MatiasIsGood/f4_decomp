// src/f4staging/f4blk_142710000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <functional>

// @f4 0x142718000
namespace f4m_142718000 {
struct Object_142718000 {
    char pad00[8];
    char member[8];  // 08
};
void FUN_142708740(void* member);
void FUN_141b14580(void* heap, void* block);

// Replaces the held object, deleting the old one (FUN_142708740, then its block 8 bytes before it).
void FUN_142718000(Object_142718000** holder, Object_142718000* object)
{
    Object_142718000* old = *holder;
    if (object != old) {
        if (old) {
            FUN_142708740(old->member);
            char* block = reinterpret_cast<char*>(old) - 8;
            FUN_141b14580(*reinterpret_cast<void**>(block), block);
        }
        *holder = object;
    }
}
}   // namespace f4m_142718000

// @f4 0x142718050
namespace f4m_142718050 {
// One stored element; the array stores them 0x10 bytes apart.  src: reasoned name
struct StoredElement
{
    char pad0[0x10];
};

// The array of stored elements.  src: reasoned name
struct StoredArray
{
    BSTArrayHeapAllocator m_allocator;  // +0x00
    BSTArrayBase m_base;                // +0x10
};

// The owner of the array.  src: reasoned name
struct ArrayOwner
{
    char pad0[0x18];
    StoredArray m_array;  // +0x18
};

// Destroys one stored element.  src: reasoned name
void FUN_1426f0960(StoredElement* aElement);

// The array base's destructor.  src: reasoned name
void FUN_141b10fc0(BSTArrayBase* aBase);

// The allocator's destructor.  src: reasoned name
void FUN_141b11250(BSTArrayHeapAllocator* aAllocator);

// Destroys the array and its elements.  src: reasoned name
void FUN_142718050(ArrayOwner* self)
{
    StoredArray* array = &self->m_array;
    if (array->m_allocator.data)
    {
        if (array->m_base.size)
        {
            size_t count = array->m_base.size;
            StoredElement* element = (StoredElement*)array->m_allocator.data;
            do
            {
                FUN_1426f0960(element);
                element = (StoredElement*)((char*)element + 0x10);
            } while (--count);
        }
        array->m_allocator.Deallocate();
        array->m_base.size = 0;
    }
    FUN_141b10fc0(&array->m_base);
    FUN_141b11250(&array->m_allocator);
}
}   // namespace f4m_142718050

// @f4 0x142718290
namespace f4m_142718290 {
class SaveVisitor {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void* GetWriter();
};

void FUN_14270e710(void* writer, void* data);

struct Child {
    void FUN_1426ef530(SaveVisitor* visitor);

    uint8_t unk00[0x10];
};

struct Item {
    uint8_t unk00[0x10];
    uint8_t data[8];
};

struct Header {
    int32_t FUN_1404de1a0();
    Item* FUN_1426fcc40();
    Item* FUN_1426fcca0();
};

struct ChildIterator {
    __forceinline ChildIterator() : position(0) {}
    __forceinline bool operator!=(const ChildIterator& other) const {
        return position != other.position;
    }
    __forceinline ChildIterator& operator++() {
        ++position;
        return *this;
    }
    __forceinline Child& operator*() const {
        return *position;
    }

    Child* position;
};

struct Node {
    __forceinline ChildIterator begin() {
        ChildIterator it;
        if (childCount) {
            it.position = children;
        }
        return it;
    }
    __forceinline ChildIterator end() {
        ChildIterator it;
        if (childCount) {
            it.position = children + childCount;
        }
        return it;
    }

    void FUN_142718290(SaveVisitor* visitor);

    uint64_t unk00;
    Header header;
    uint8_t pad09[0xf];
    Child* children;
    uint64_t childCapacity;
    uint32_t childCount;
};

// Saves the node and its children.
void Node::FUN_142718290(SaveVisitor* visitor) {
    int32_t type = header.FUN_1404de1a0();
    Item* item = 0;
    if (type == 1) {
        item = header.FUN_1426fcc40();
    } else if (type == 7) {
        item = header.FUN_1426fcca0();
    }
    if (item) {
        FUN_14270e710(visitor->GetWriter(), item->data);
    }
    for (Child& child : *this) {
        child.FUN_1426ef530(visitor);
    }
}
}   // namespace f4m_142718290

// @f4 0x142718340
namespace f4m_142718340 {
typedef void (*Callback)(__int64, __int64, int);
extern unsigned char DAT_14307bec8[];
void FUN_141b41ca0(__int64);
void FUN_141b41e60(__int64);
unsigned char FUN_1426ef6f0(__int64, __int64, __int64);
void FUN_14270a120(__int64);
void FUN_14270a140(__int64);

int FUN_142718340(__int64 obj, __int64 value, __int64 value2, __int64 obj2)
{
    struct Locals {
        int first;
        int second;
        __int64 third;
        __int64 fourth;
        __int64 fifth;
        __int64 sixth;
        __int64 seventh;
        __int64 eighth;
    } locals;
    unsigned int value3;
    unsigned char flag;
    __int64 value4;
    __int64 value5;
    __int64 value6;
    __int64 value7;
    value3 = 0;
    flag = 1;
    locals.first = value3;
    again:
    if (value3 < (unsigned int)*(int*)((char*)obj + 0x28)) {
        if (flag != 0) {
            if (FUN_1426ef6f0(((__int64)value3 << 4) + *(__int64*)((char*)obj + 0x18), value, value2) != 0) {
                flag = 1;
                goto done;
            }
        }
        value4 = (__int64)&locals;
        value5 = (__int64)&locals.third;
        flag = 0;
        locals.sixth = value2;
        locals.seventh = obj;
        locals.eighth = value4;
        FUN_14270a120(value5);
        value6 = (__int64)&locals.sixth;
        value7 = (__int64)&locals.fifth;
        locals.fourth = value6;
        locals.third = (__int64)DAT_14307bec8;
        FUN_141b41ca0(value7);
        ((Callback)*(__int64*)((char*)*(__int64*)obj2 + 0x1e8))(obj2, (__int64)&locals.third, 2);
        FUN_141b41e60((__int64)&locals.fifth);
        FUN_14270a140((__int64)&locals.third);
        done:
        value3 = (unsigned int)locals.first + 1;
        locals.first = value3;
        if (flag != 0) goto again;
    }
    return (unsigned int)flag;
}
}   // namespace f4m_142718340

// @f4 0x142718440
namespace f4m_142718440 {
// Always true (a trivial override).
bool FUN_142718440()
{
    return true;
}
}   // namespace f4m_142718440

// @f4 0x142718790
namespace f4m_142718790 {
// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};


namespace BSScript
{
    // src: PC_PDB_2019 (BSScript::IComplexType: its raw type in vtable slot 1)
    class IComplexType
    {
    public:
        virtual ~IComplexType();
        virtual int GetRawType() const;
    };

    // src: PC_PDB_2019 (BSScript::TypeInfo: one word, a raw type below kTypeCount or a complex type pointer whose low bit
    // marks an array of it)
    class TypeInfo
    {
    public:
        enum RawType : unsigned int
        {
            kNone = 0,
            kObject = 1,
            kString = 2,
            kInt = 3,
            kFloat = 4,
            kBool = 5,
            kVar = 6,
            kStruct = 7,
            kArrayObject = 11,
            kArrayString = 12,
            kArrayInt = 13,
            kArrayFloat = 14,
            kArrayBool = 15,
            kArrayVar = 16,
            kArrayStruct = 17,
            kTypeCount = 18,
        };

        enum
        {
            kArrayOffset = kArrayObject - kObject,
        };

        bool IsArray() const
        {
            return (eRawType >= kArrayObject && eRawType <= kArrayStruct) || (eRawType >= kTypeCount && (uiData & 1) != 0);
        }

        IComplexType* GetComplexType() const
        {
            return reinterpret_cast<IComplexType*>(IsArray() ? uiData & ~(uintptr_t)1 : uiData);
        }

        RawType GetRawType() const
        {
            if (eRawType < kTypeCount)
                return eRawType;
            return (RawType)(GetComplexType()->GetRawType() + (IsArray() ? kArrayOffset : 0));
        }

        union
        {
            RawType eRawType;
            uintptr_t uiData;
        };
    };

    // src: PC_PDB_2019 (BSScript::Variable: its type, then its value at 0x08)
    class Variable
    {
    public:
        // Whether the variable's value can hold references to other script data (objects, arrays, variants, structs).
        bool QHoldsReferences(TypeInfo::RawType aeRawType) const
        {
            return kVarType.IsArray() || aeRawType == TypeInfo::kObject || aeRawType == TypeInfo::kVar || aeRawType == TypeInfo::kStruct;
        }

    private:
        friend class Array;

        void ClearRefVariables();

    public:
        TypeInfo kVarType;   // 0x00
        void* pValue;        // 0x08
    };

    // src: PC_PDB_2019 (BSScript::Array, 48 bytes: the element type, its lock, the elements at 0x18)
    class Array
    {
    private:
        void ClearRefVariables();

        unsigned int uiRefCount;                 // 0x00
        TypeInfo ElementType;                    // 0x08
        BSSpinLock ElementsLock;                 // 0x10
        BSTArray<Variable> ElementsA;            // 0x18
    };

    // Clears the references the array's elements hold.
    // src: PC_PDB_2019 0x142718790
    void Array::ClearRefVariables()
    {
        for (BSTArray<Variable>::iterator it = ElementsA.begin(), itEnd = ElementsA.end(); it != itEnd; ++it)
        {
            Variable& rVariable = *it;
            const TypeInfo::RawType eRawType = rVariable.kVarType.GetRawType();
            if (eRawType != TypeInfo::kNone && (!rVariable.QHoldsReferences(eRawType) || rVariable.pValue))
                rVariable.ClearRefVariables();
        }
    }
}
}   // namespace f4m_142718790

// @f4 0x142718880
namespace f4m_142718880 {
// src: PC_PDB_2019 0x142718880

namespace BSScript {

class Variable {
public:
    uint8_t value[16];   // 16-byte element
};

class TypeInfo {
public:
    uint8_t value[8];
};

class Array {
public:
    // Elements of ElementsA, laid out as the game's BSTArray<Variable>.
    struct ElementArray {
        Variable* data;           // +0x00
        uint8_t reserved[8];      // +0x08
        uint32_t count;           // +0x10

    };

private:
    void ClearCircularRefsToSelf();

    uint8_t refCount[8];         // +0x00 BSIntrusiveRefCounted
    TypeInfo ElementType;        // +0x08
    BSSpinLock ElementsLock;     // +0x10
    ElementArray ElementsA;      // +0x18
};

}   // namespace BSScript

extern "C" void FUN_1426f0ad0(BSScript::Variable* variable, uint64_t self);

void BSScript::Array::ClearCircularRefsToSelf()
{
    Variable* last = nullptr;
    Variable* first = last;
    if (ElementsA.count) {
        first = ElementsA.data;
        last = first + ElementsA.count;
    }
    for (Variable* element = first; element != last; ++element)
        FUN_1426f0ad0(element, reinterpret_cast<uint64_t>(this));
}
}   // namespace f4m_142718880

// @f4 0x1427188e0
namespace f4m_1427188e0 {
// src: PC_PDB_2019 0x1427188e0
// BSScript::Array::CountRefsToRef

template<class T> class BSTScrapSet {};
extern "C" {
    unsigned int FUN_1426f0cc0(void* self, unsigned __int64 auiRef, BSTScrapSet<unsigned __int64>& arCountedObjects, unsigned int auiRecursionLeft) throw();
}
namespace BSScript {
struct Variable { char m_pad[16]; };
class Array {
private:
    unsigned int CountRefsToRef(unsigned __int64 auiRef, BSTScrapSet<unsigned __int64>& arCountedObjects, unsigned int auiRecursionLeft) const;
    char m_pad00[8];
    char m_pad08[8];
    mutable BSSpinLock ElementsLock;
    void* m_data;
    char m_pad20[8];
    unsigned int m_size;
    unsigned int m_capacity;
};
}

unsigned int BSScript::Array::CountRefsToRef(unsigned __int64 auiRef, BSTScrapSet<unsigned __int64>& arCountedObjects, unsigned int auiRecursionLeft) const
{
    unsigned int result = 0;
    if (auiRecursionLeft) {
    BSAutoLock<BSSpinLock> lock(ElementsLock);
    Variable* begin = 0;
    Variable* end = 0;
    unsigned int count = m_size;
    if (count) { begin = static_cast<Variable*>(m_data); end = begin + count; }
    struct ItRef { Variable* p; } it = { begin };
    for (; it.p != end; ++it.p)
        result += FUN_1426f0cc0(it.p, auiRef, arCountedObjects, auiRecursionLeft - 1);
    }
    return result;
}
}   // namespace f4m_1427188e0

// @f4 0x142718b60
namespace f4m_142718b60 {
int FormatTextBuffer(char* buffer, unsigned __int64 size, const char* format, ...);

// A string handle owned by the engine, assigned from a C string.
class BSFixedString {
public:
    BSFixedString& operator=(const char* rhs);

private:
    const char* text;
};

struct ElementSource;

// The virtual table shared by element sources. Only the entry used here is modelled;
// the rest keep its offsets.
struct ElementSourceVtbl {
    void* reserved[15];
    unsigned __int64 (*getElementId)(ElementSource* source, unsigned __int64 formId);
};

struct ElementSource {
    const ElementSourceVtbl* vtbl;
};

// One array held by the record being written to the save game.
struct ArrayRecord {
    ElementSource* source;
    unsigned __int64 formId;
    BSTArrayBase* array;
};

// Builds the message reported when one element of an array cannot be written to
// the save game: the element index on the array's address.
void FUN_142718b60(ArrayRecord* record, BSFixedString* message)
{
    unsigned __int64 elementId = record->source->vtbl->getElementId(record->source, record->formId);
    char text[0x400];
    FormatTextBuffer(text, sizeof(text), "Failed to write element %u on array 0x%016llX to save game",
                     record->array->size, elementId);
    *message = text;
}
}   // namespace f4m_142718b60

// @f4 0x142718bf0
namespace f4m_142718bf0 {
// The object a formatted message is built from.  src: reasoned name
class MessageSource {
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual const char* GetText(void* argument);  // vtable slot 0x78

    uint8_t m_pad08[8];
};

// The string class the result is assigned to.  src: reasoned name
class BSFixedString {
public:
    BSFixedString& operator=(const char* text);

    void* m_data;
};

// The owner of the source object and of the array that failed.  src: reasoned name
struct MessageOwner {
    MessageSource* m_source;  // +0x00
    void** m_argument;        // +0x08
    int32_t* m_index;         // +0x10
};

// The format of the failure message.  src: reasoned name
extern "C" char DAT_14307be70[];

// Writes a formatted message into the caller's buffer.  src: reasoned name
extern "C" int FUN_1400431d0(char* buffer, size_t size, const char* format, ...);
// Assigns the failure message to the caller's string.  src: reasoned name
extern "C" BSFixedString* FUN_141b41e70(BSFixedString* self, const char* text);

// Builds the "failed to read element data" message and stores it in the
// caller's string.  src: reasoned name
BSFixedString& FormatElementError(MessageOwner* self, BSFixedString* out)
{
    char buffer[0x400];

    FUN_1400431d0(buffer, 0x400, DAT_14307be70, *self->m_index,
                  self->m_source->GetText(*self->m_argument));

    return *out = buffer;
}
}   // namespace f4m_142718bf0

// @f4 0x142718c80
namespace f4m_142718c80 {
// Fixed-capacity string of BSStaticStringT<1024>: inline characters, then the
// length fields.  src: PDB 1.10.155
struct BSStringBuffer1024
{
    char memberString[1024];
    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

// What the captured element supplies: its position, printed as "%u".
struct ArrayElementInfo  // src: reasoned
{
    unsigned int index;
};

// Capture of the element dumper: the element and the callback run per name.
struct ElementDumpCapture
{
    ArrayElementInfo* element;                  // +0
    std::function<void(BSFixedString&)>* sink;  // +8
};

void FUN_141b41ca0(BSFixedString* string);
void FUN_141b41e60(BSFixedString* string);
void FUN_141b41e70(BSFixedString* string, const char* text);
const char* FUN_141b41fe0(BSFixedString* string);
void FUN_140550b00(BSStringBuffer1024* buffer, const char* format, const char* text, unsigned int index);

extern const unsigned char DAT_142c4bb83[];
extern const char DAT_14307beb8[];  // "%s[%u]"

// Formats one array element name as "<name>[<index>]" and hands it to the sink.
// src: PC_PDB_2019 0x142718c80
void FUN_142718c80(ElementDumpCapture* capture, BSFixedString* result)
{
    BSFixedString namePrefix;
    FUN_141b41ca0(&namePrefix);

    (*capture->sink)(namePrefix);

    BSStringBuffer1024 buffer;
    buffer.pString = nullptr;
    buffer.sLen = 0;
    buffer.sMaxLen = 0;

    const char* name = FUN_141b41fe0(&namePrefix);
    FUN_140550b00(&buffer, DAT_14307beb8, name, capture->element->index);

    const char* text = reinterpret_cast<const char*>(DAT_142c4bb83);
    if (buffer.pString != nullptr)
        text = buffer.pString;
    FUN_141b41e70(result, text);

    buffer.pString = nullptr;
    FUN_141b41e60(&namePrefix);
}
}   // namespace f4m_142718c80

// @f4 0x142718fe0
namespace f4m_142718fe0 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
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
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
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
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_14307bee0;
void FUN_14270a120(MessageObject* object);
void FUN_141b41ca0(StringHandle* handle);
void FUN_141b41e60(StringHandle* handle);
void FUN_14270a140(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void FUN_142718fe0(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    FUN_14270a120(&message);
    message.vtable = &DAT_14307bee0;
    message.text = text;
    FUN_141b41ca0(&message.name);
    target->Report(&message, flags);
    FUN_141b41e60(&message.name);
    FUN_14270a140(&message);
}
}   // namespace f4m_142718fe0
