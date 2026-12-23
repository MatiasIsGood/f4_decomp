// src/f4staging/f4blk_141470000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x141470180
namespace f4m_141470180 {
extern const char DAT_142db5720[];
extern const char DAT_142c4bb83[];

struct StringFormatter
{
    char buffer[0x400];
    const char* result;
    uint32_t unknown408;
};

void FUN_140550b00(StringFormatter* formatter, const char* format, uint32_t first, uint32_t second, uint32_t third);

class BSFixedString
{
public:
    BSFixedString& operator=(const char* source);
    const char* data;
};

struct Params
{
    const uint32_t* first;
    const uint32_t* second;
    const uint32_t* third;
};

void FUN_141470180(Params* object, BSFixedString* output)
{
    StringFormatter formatter;
    formatter.result = nullptr;
    formatter.unknown408 = 0;

    FUN_140550b00(&formatter, DAT_142db5720, *object->first, *object->second, *object->third);

    *output = formatter.result ? formatter.result : DAT_142c4bb83;
}
}   // namespace f4m_141470180

// @f4 0x141470210
namespace f4m_141470210 {
extern const char DAT_142db5790[];
extern const char DAT_142c4bb83[];

struct StringFormatter
{
    char buffer[0x400];
    const char* result;
    uint32_t unknown408;
};

void FUN_140550b00(StringFormatter* formatter, const char* format, uint32_t first, uint32_t second, uint32_t third);

class BSFixedString
{
public:
    BSFixedString& operator=(const char* source);
    const char* data;
};

struct Params
{
    const uint32_t* first;
    const uint32_t* second;
    const uint32_t* third;
};

void FUN_141470210(Params* object, BSFixedString* output)
{
    StringFormatter formatter;
    formatter.result = nullptr;
    formatter.unknown408 = 0;

    FUN_140550b00(&formatter, DAT_142db5790, *object->first, *object->second, *object->third);

    *output = formatter.result ? formatter.result : DAT_142c4bb83;
}
}   // namespace f4m_141470210

// @f4 0x1414702a0
namespace f4m_1414702a0 {
// An interned string handle.  src: modding community (BSFixedString)
class BSFixedString {
public:
    BSFixedString& operator=(const char* string);

    const char* data;
};

extern const char DAT_142c4bb83[];

// A formatted string built in a fixed 1 KB buffer.
struct ScratchString {
    ScratchString() : data(0), length(0) {}
    const char* c_str() const;

    char buffer[0x400];
    const char* data;
    uint32_t length;
};

inline const char* ScratchString::c_str() const { return data ? data : DAT_142c4bb83; }

extern const char DAT_142db5810[];
void FUN_1426ec040(void* source, char* buffer, uint32_t size, uint32_t flags);
void FUN_140550b00(ScratchString* string, const char* format, const char* text, uint32_t first, uint32_t second);

struct LabelSource {
    void** owner;
    uint32_t* first;
    uint32_t* second;
};

// Formats the owner's text with the two numbers into label.
void FUN_1414702a0(LabelSource* source, BSFixedString* label) {
    char text[0x400];
    FUN_1426ec040(*source->owner, text, sizeof(text), 0);
    ScratchString formatted;
    FUN_140550b00(&formatted, DAT_142db5810, text, *source->first, *source->second);
    *label = formatted.c_str();
}
}   // namespace f4m_1414702a0

// @f4 0x141470360
namespace f4m_141470360 {
extern const char DAT_142db5880[];
extern const char DAT_142c4bb83[];

class BSFixedString {
public:
    BSFixedString& operator=(const char* string);

    void* data;
};

struct FormName;
void FUN_1426ec040(FormName* form, char* buffer, uint32_t size, uint32_t flags);

struct StackString {
    __forceinline StackString() : heap(0), length(0) {}

    __forceinline const char* c_str() const {
        return heap ? heap : DAT_142c4bb83;
    }

    char buffer[0x400];
    char* heap;
    uint32_t length;
};

void FUN_140550b00(StackString* out, const char* format, ...);

struct NameFormatter {
    void FUN_141470360(BSFixedString& out);

    FormName** form;
    const uint32_t* first;
    const uint32_t* second;
};

// Builds the display name into out.
void NameFormatter::FUN_141470360(BSFixedString& out) {
    char name[0x400];
    FUN_1426ec040(*form, name, 0x400, 0);
    StackString text;
    FUN_140550b00(&text, DAT_142db5880, name, *first, *second);
    out = text.c_str();
}
}   // namespace f4m_141470360

// @f4 0x141470410
namespace f4m_141470410 {
extern "C" {
    extern const char DAT_142db5900[];
    extern const char DAT_142c4bb83[];
    void FUN_140550b00(void* buf, const char* fmt, void* arg);
    void FUN_141b41e70(void* dst, const char* s);
}

struct _FmtBuf_141470410 {
    char buf[0x400];
    const char* ptr;
    uint32_t f408;
    _FmtBuf_141470410() : ptr(0), f408(0) {}
    const char* CStr() const { return ptr ? ptr : DAT_142c4bb83; }
};

// Formats the object tag string into a stack buffer and assigns the destination string.
// src: reasoned name
void FormatLabel_141470410(void*** a, void* dst) {
    _FmtBuf_141470410 b;
    FUN_140550b00(&b, DAT_142db5900, **a);
    FUN_141b41e70(dst, b.CStr());
}
}   // namespace f4m_141470410

// @f4 0x141470480
namespace f4m_141470480 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void FUN_140006840(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_141470480(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006840((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141470480

// @f4 0x141470500
namespace f4m_141470500 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141470500(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141470500

// @f4 0x141470590
namespace f4m_141470590 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_141470590(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_141470590

// @f4 0x1414705b0
namespace f4m_1414705b0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_1414705b0(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_1414705b0

// @f4 0x141470600
namespace f4m_141470600 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141470600(void* context, ManagedObject* const& object)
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
}   // namespace f4m_141470600

// @f4 0x141470650
namespace f4m_141470650 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141470650(ManagedObject* const& object)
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
}   // namespace f4m_141470650

// @f4 0x1414706e0
namespace f4m_1414706e0 {
// FUN_1414706e0: builds the description of a script timer ("<prefix><kind> <name> timer (ID n)
// with x.xx <unit> left") into a fixed string.

struct ScriptTimer
{
    unsigned char pad00[0x4];
    unsigned int expiry;
    unsigned int id;
    unsigned char pad0c[0x4];
    void* owner;
};

struct TimerFormatBuffer
{
    char inlineText[0x400];
    char* text;
    unsigned int length;
};

void FUN_1426ec040(void* a_owner, char* a_out, unsigned int a_size, int a_unk);
void FUN_140550b00(TimerFormatBuffer* a_buffer, const char* a_format, ...);
void FUN_141b41e70(void* a_out, const char* a_text);

extern float DAT_142c4b194;

struct TimerMessageCapture
{
    void FUN_1414706e0(void* a_out);

    const char* prefix;
    const char* kind;
    const char* unit;
    unsigned int* now;
    ScriptTimer* timer;
};

void TimerMessageCapture::FUN_1414706e0(void* a_out)
{
    unsigned int remaining = timer->expiry - *now;
    char ownerName[0x400];
    FUN_1426ec040(timer->owner, ownerName, 0x400, 0);
    TimerFormatBuffer buffer;
    buffer.text = 0;
    buffer.length = 0;
    FUN_140550b00(&buffer, "%s%s %s timer (ID %u) with %.2f %s left", prefix, ownerName, kind, timer->id,
                  static_cast<double>(static_cast<float>(remaining) * DAT_142c4b194), unit);
    FUN_141b41e70(a_out, buffer.text ? buffer.text : "");
}
}   // namespace f4m_1414706e0

// @f4 0x1414707f0
namespace f4m_1414707f0 {
class BSFixedString {
 const char* pData;
public:BSFixedString& operator=(const char*);
};
template<class T,int Length>class FixedLengthMemoryManagementPol {
protected:T pMemberString[Length];
};
template<class T,int Length,template<class,int>class Policy>class BSStringT:public Policy<T,Length> {
public:T* pString;unsigned short sLen,sMaxLen;
 BSStringT():pString(0),sLen(0),sMaxLen(0){}
 int SPrintF(const char*,...);
 const T* c_str()const;
};
extern const char DAT_142c4bb83[];
template<class T,int Length,template<class,int>class Policy>
const T* BSStringT<T,Length,Policy>::c_str()const{return pString?pString:DAT_142c4bb83;}
namespace BSScript {class Object {public:void CastToString(char*,unsigned int,bool)const;};}
struct TimerRecord {
 unsigned int timerState,expiryTime,timerID;
 BSScript::Object* object;
};
struct TimerDescription {
 const char* prefix;const char* kind;const char* units;
 const unsigned int& currentTime;const TimerRecord& timer;
 void operator()(BSFixedString&)const;
};
// src: PC_PDB_2019 0x1414707f0
// src: reasoned TimerDescription name for the timer-formatting closure
void TimerDescription::operator()(BSFixedString& arMessage)const {
 unsigned int remainingTicks=timer.expiryTime-currentTime;
 float remaining=static_cast<float>(remainingTicks)*0.001f;
 char objectName[1024];
 timer.object->CastToString(objectName,sizeof(objectName),false);
 BSStringT<char,1024,FixedLengthMemoryManagementPol> buffer;
 buffer.SPrintF("%s%s %s timer (ID %u) with %.2f %s left",prefix,objectName,kind,timer.timerID,static_cast<double>(remaining*24.0f),units);
 arMessage=buffer.c_str();
}
}   // namespace f4m_1414707f0

// @f4 0x141470900
namespace f4m_141470900 {
namespace GameScript {
namespace Internal {
class ScriptTimer {
public:
    volatile long uiRefCount;
    uint32_t uiTimerId;
    uint64_t uiFireTime;
    const void* pObject;
};
}
namespace TimerEventHandler {
struct ScriptTimerCompare {};
}
namespace {
struct RemoveTimerItemWithObjectFunctor {
    const void* pObject;
    bool operator()(const GameScript::Internal::ScriptTimer* apTimer) const {
        return apTimer->pObject == pObject;
    }
};
}
}

extern "C" void* FUN_141473080(GameScript::Internal::ScriptTimer* apTimer, uint32_t auiFlags);
uint32_t FUN_141473e80(void* apHeap, uint32_t auiIndex);

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* apPtr) {
        if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0) {
            FUN_141473080(apPtr, 1);
        }
    }
};

template <class T, template <class> class RM = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() {
        if (pPtr) {
            RM<T>::Release(pPtr);
        }
    }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }
    void Swap(BSTSmartPointer& arOther) {
        T* pTemp = pPtr;
        pPtr = arOther.pPtr;
        arOther.pPtr = pTemp;
    }
    T* pPtr;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(data)[auiIndex]; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(data)[auiIndex]; }
    uint32_t QSize() const { return size; }
    bool IsValidIndex(uint32_t auiIndex) const {
        if (auiIndex < size) {
            return true;
        }
        return false;
    }
    void PopBack() {
        (*this)[size - 1].~T();
        --size;
    }
};

template <class T, class Compare, class Allocator = BSTArrayHeapAllocator>
class BSTBinaryHeap : public Compare {
public:
    BSTArray<T, Allocator> HeapArray;

    template <class Functor>
    uint32_t ConditionalRemoveImpl(const Functor& arFunctor);
};

// src: PC_PDB_2019 0x141470900
template <class T, class Compare, class Allocator>
template <class Functor>
uint32_t BSTBinaryHeap<T, Compare, Allocator>::ConditionalRemoveImpl(const Functor& arFunctor)
{
    uint32_t uiRemoved = 0;
    for (uint32_t uiIndex = 0; HeapArray.IsValidIndex(uiIndex); ++uiIndex) {
        if (arFunctor(HeapArray[uiIndex])) {
            uint32_t uiLast = HeapArray.QSize() - 1;
            if (uiIndex == uiLast) {
                HeapArray.PopBack();
                ++uiRemoved;
                continue;
            }
            HeapArray[uiIndex].Swap(HeapArray[uiLast]);
            HeapArray.PopBack();
            FUN_141473e80(this, uiIndex);
            ++uiRemoved;
        }
    }
    return uiRemoved;
}

template uint32_t BSTBinaryHeap<
    BSTSmartPointer<GameScript::Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount>,
    GameScript::TimerEventHandler::ScriptTimerCompare,
    BSTArrayHeapAllocator>::ConditionalRemoveImpl<GameScript::RemoveTimerItemWithObjectFunctor>(
        const GameScript::RemoveTimerItemWithObjectFunctor& arFunctor);
}   // namespace f4m_141470900

// @f4 0x141470a60
namespace f4m_141470a60 {
extern "C" {
void FUN_141b41ca0(void*) throw();
void FUN_141b41e60(void*) throw();
uint32_t FUN_141b42170(void*) throw();
uint64_t FUN_1426ec110(void*) throw();
void FUN_14270a120(void*) throw();
void FUN_14270a140(void*) throw();
void FUN_14270a8f0(void*, void*, int) throw();
bool FUN_142710cc0(void*, void*) throw();
}

extern "C" const void* DAT_142db5a80[];

struct Object
{
    uint8_t pad0[0x10];
    void* owner;
};

struct Capture
{
    void* arg2;
    void* arg3;
    void* arg4;
    void* arg8;
    void* arg1;
};

struct Locals
{
    uint8_t message[0x10];
    uint8_t name[0x8];
    Capture capture;
};

extern "C" void FUN_141470a60(Object* arg1, void* arg2, void* arg3, void* arg4, uint64_t arg5, void* arg6, void* arg7, void* arg8)
{
    if (arg1->owner != 0 && FUN_1426ec110(arg1->owner) == arg5)
    {
        if (FUN_141b42170(arg6) == 0 || FUN_142710cc0(arg6, arg1->owner) != 0)
        {
            Locals locals;
            void* arg8Value = arg8;

            locals.capture.arg2 = arg2;
            locals.capture.arg3 = arg3;
            locals.capture.arg4 = arg4;
            locals.capture.arg1 = arg1;
            locals.capture.arg8 = arg8Value;

            FUN_14270a120(locals.message);
            *(const void**)(locals.message) = DAT_142db5a80;
            *(void**)(locals.message + 8) = &locals.capture;
            FUN_141b41ca0(locals.name);
            FUN_14270a8f0(arg7, locals.message, 0);
            FUN_141b41e60(locals.name);
            FUN_14270a140(locals.message);
        }
    }
}
}   // namespace f4m_141470a60

// @f4 0x141470b60
namespace f4m_141470b60 {
extern "C" {
void FUN_141b41ca0(void*) throw();
void FUN_141b41e60(void*) throw();
uint32_t FUN_141b42170(void*) throw();
uint64_t FUN_1426ec110(void*) throw();
void FUN_14270a120(void*) throw();
void FUN_14270a140(void*) throw();
void FUN_14270a8f0(void*, void*, int) throw();
bool FUN_142710cc0(void*, void*) throw();
}

extern "C" const void* DAT_142db5a68[];

struct Object
{
    uint8_t pad0[0x10];
    void* owner;
};

struct Capture
{
    void* arg2;
    void* arg3;
    void* arg4;
    void* arg8;
    void* arg1;
};

struct Locals
{
    uint8_t message[0x10];
    uint8_t name[0x8];
    Capture capture;
};

extern "C" void FUN_141470b60(Object* arg1, void* arg2, void* arg3, void* arg4, uint64_t arg5, void* arg6, void* arg7, void* arg8)
{
    if (arg1->owner != 0 && FUN_1426ec110(arg1->owner) == arg5)
    {
        if (FUN_141b42170(arg6) == 0 || FUN_142710cc0(arg6, arg1->owner) != 0)
        {
            Locals locals;
            void* arg8Value = arg8;

            locals.capture.arg2 = arg2;
            locals.capture.arg3 = arg3;
            locals.capture.arg4 = arg4;
            locals.capture.arg1 = arg1;
            locals.capture.arg8 = arg8Value;

            FUN_14270a120(locals.message);
            *(const void**)(locals.message) = DAT_142db5a68;
            *(void**)(locals.message + 8) = &locals.capture;
            FUN_141b41ca0(locals.name);
            FUN_14270a8f0(arg7, locals.message, 0);
            FUN_141b41e60(locals.name);
            FUN_14270a140(locals.message);
        }
    }
}
}   // namespace f4m_141470b60

// @f4 0x141470c60
namespace f4m_141470c60 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_141470c60(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141470c60

// @f4 0x141470cb0
namespace f4m_141470cb0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_141470cb0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141470cb0

// @f4 0x141470d10
namespace f4m_141470d10 {
namespace BSScript {
    struct Object;
}

extern "C" void FUN_141473080(void* pTimer, unsigned int flags);

namespace GameScript {
    namespace Internal {
        struct ScriptTimer { // src: PDB 1.10.155
            volatile long refCount;
            uint32_t uiTargetTime;
            uint32_t uiTimerID;
            const BSScript::Object* pObject;
        };
    }
}

template <class T>
struct BSTSmartPointer { // src: PDB 1.10.155
    T* pPtr;

    BSTSmartPointer& operator=(const BSTSmartPointer& other) {
        T* newPtr = other.pPtr;
        T* oldPtr = pPtr;
        if (newPtr != oldPtr) {
            if (newPtr) {
                _InterlockedIncrement(&newPtr->refCount);
            }
            pPtr = newPtr;
            if (oldPtr) {
                if (_InterlockedDecrement(&oldPtr->refCount) == 0) {
                    FUN_141473080(oldPtr, 1);
                }
            }
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
};

namespace GameScript {
    struct FindTimerItemWithObjectAndIDFunctor { // src: PDB 1.10.155
        const BSScript::Object* TargetObj;
        uint32_t uiTimerID;
        bool bFound;

        bool operator()(const BSTSmartPointer<Internal::ScriptTimer>& timer) {
            bool match = (timer->pObject == TargetObj && timer->uiTimerID == uiTimerID);
            bFound = bFound || match;
            return match;
        }
    };
}

template <class T>
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    T* entries() const { return static_cast<T*>(data); }
    T& operator[](uint32_t i) const { return entries()[i]; }
};

struct BSTBinaryHeap { // src: PDB 1.10.155
    BSTArray<BSTSmartPointer<GameScript::Internal::ScriptTimer>> HeapArray;

    bool FindImpl(
        GameScript::FindTimerItemWithObjectAndIDFunctor& arFunctor,
        BSTSmartPointer<GameScript::Internal::ScriptTimer>* arElement);
};

// BSTBinaryHeap::FindImpl // src: PDB 1.10.155
bool BSTBinaryHeap::FindImpl(
    GameScript::FindTimerItemWithObjectAndIDFunctor& arFunctor,
    BSTSmartPointer<GameScript::Internal::ScriptTimer>* arElement)
{
    uint32_t foundIndex = (uint32_t)-1;
    for (uint32_t i = 0; i < HeapArray.size && foundIndex == (uint32_t)-1; ++i) {
        if (arFunctor(HeapArray[i])) {
            foundIndex = i;
        }
    }

    bool found = (foundIndex != (uint32_t)-1);
    if (found) {
        *arElement = HeapArray[foundIndex];
    }
    return found;
}
}   // namespace f4m_141470d10

// @f4 0x141470e30
namespace f4m_141470e30 {
void FUN_14270a120(void*) throw();
void FUN_14270a140(void*) throw();
void FUN_141b41ca0(void*) throw();
void FUN_141b41e60(void*) throw();
extern uint8_t DAT_142db5980;

class ErrorLogger {
public:
    virtual void pad0();
    virtual void pad1();
    virtual void pad2();
    virtual void pad3();
    virtual void pad4();
    virtual void pad5();
    virtual void pad6();
    virtual void pad7();
    virtual void pad8();
    virtual void pad9();
    virtual void pad10();
    virtual void pad11();
    virtual void pad12();
    virtual void pad13();
    virtual void pad14();
    virtual void pad15();
    virtual void pad16();
    virtual void pad17();
    virtual void pad18();
    virtual void pad19();
    virtual void pad20();
    virtual void pad21();
    virtual void pad22();
    virtual void pad23();
    virtual void pad24();
    virtual void pad25();
    virtual void pad26();
    virtual void pad27();
    virtual void pad28();
    virtual void pad29();
    virtual void pad30();
    virtual void pad31();
    virtual void pad32();
    virtual void pad33();
    virtual void pad34();
    virtual void pad35();
    virtual void pad36();
    virtual void pad37();
    virtual void pad38();
    virtual void pad39();
    virtual void pad40();
    virtual void pad41();
    virtual void pad42();
    virtual void pad43();
    virtual void pad44();
    virtual void pad45();
    virtual void pad46();
    virtual void pad47();
    virtual void pad48();
    virtual void pad49();
    virtual void pad50();
    virtual void pad51();
    virtual void pad52();
    virtual void pad53();
    virtual void pad54();
    virtual void pad55();
    virtual void pad56();
    virtual void pad57();
    virtual void pad58();
    virtual void pad59();
    virtual void pad60();
    virtual void Log(void* msg, uint32_t sev) throw();
};

struct Holder {
    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    ErrorLogger* logger;
};

struct Param2 {
    Holder* holder;
};

class PtrArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct CachedErrorMessage {
    void* vtbl;
    void* func;
    const char* str;
};

int FUN_141470e30(PtrArray* arr, Param2* p2)
{
    for (void*& item : *arr) {
        if (item) {
            void* lam = &item;
            ErrorLogger* logger = p2->holder->logger;
            CachedErrorMessage msg;
            FUN_14270a120(&msg);
            msg.vtbl = &DAT_142db5980;
            msg.func = &lam;
            FUN_141b41ca0(&msg.str);
            logger->Log(&msg, 0);
            FUN_141b41e60(&msg.str);
            FUN_14270a140(&msg);
        }
    }
    return 1;
}
}   // namespace f4m_141470e30

// @f4 0x141470f00
namespace f4m_141470f00 {
struct Element
{
    uint8_t unknown000[0x10];
};

struct Visitor
{
    void* unknown000;
    uint32_t* unknown008;
};

uint32_t FUN_14146f490(void* context, Element* element, uint32_t value, int milliseconds);

class ElementArray
{
public:
    uint32_t FUN_141470f00(Visitor* visitor);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::FUN_141470f00(Visitor* visitor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = FUN_14146f490(visitor->unknown000, element, *visitor->unknown008, 0x5265c00);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_141470f00

// @f4 0x141470f90
namespace f4m_141470f90 {
struct Item;
struct VisitContext;

struct Visitor
{
    VisitContext* context;
    const uint32_t* mode;
};

uint32_t FUN_14146f6e0(VisitContext* context, Item* const* item, uint32_t mode, void* output);

struct ItemArray
{
    Item** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    Item** GetIterator(uint32_t index)
    {
        Item** iterator = 0;
        if (count)
            iterator = entries + index;
        return iterator;
    }

    uint32_t FUN_141470f90(Visitor* visitor);
};

uint32_t ItemArray::FUN_141470f90(Visitor* visitor)
{
    Item** current = GetIterator(0);
    Item** end = GetIterator(count);
    uint32_t result = 1;
    while (current != end)
    {
        result = FUN_14146f6e0(visitor->context, current, *visitor->mode, 0);
        if (result != 1)
            break;
        ++current;
    }
    return result;
}
}   // namespace f4m_141470f90
