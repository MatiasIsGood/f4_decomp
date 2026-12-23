// src/f4staging/f4blk_140f90000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x140f9a0f0
namespace f4m_140f9a0f0 {
class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};

struct StringArray {
    uint32_t capacity;   // 00, top bit set: items stored inline
    uint32_t unk04;
    BSFixedString* data; // 08
    uint32_t size;       // 10
    uint32_t IsInline() const { return capacity >> 31; }
    BSFixedString* Data() { return IsInline() ? (BSFixedString*)&data : data; }
};

bool FUN_141b119a0(StringArray* array, uint32_t newSize, uint32_t itemSize, uint32_t alignment);
bool FUN_141b11a60(StringArray* array, uint32_t newSize, uint32_t oldSize, uint32_t front, uint32_t shift, uint32_t back, uint32_t itemSize);
void FUN_140f98b70(StringArray* array, uint32_t first, uint32_t count);
void FUN_14002e9c0(StringArray* array, uint32_t first, uint32_t count);

bool FUN_140f9a0f0(StringArray* array, uint32_t newSize)
{
    bool ok = true;
    if (newSize == 0) {
        if (array->Data()) {
            uint32_t count = array->size;
            BSFixedString* p = array->Data();
            if (count) {
                size_t n = count;
                do {
                    p->~BSFixedString();
                    ++p;
                    --n;
                } while (n);
            }
            array->size = 0;
        }
    } else {
        uint32_t size = array->size;
        if (newSize == size) {
            ok = true;
        } else {
            uint32_t capacity = array->capacity & 0x7fffffff;
            if (newSize > capacity) {
                if (capacity == 0)
                    ok = FUN_141b119a0(array, newSize, 8, 8);
                else
                    ok = FUN_141b11a60(array, newSize, size, 0, 0, 8, 8);
                if (ok)
                    FUN_140f98b70(array, array->size, newSize - array->size);
            } else if (newSize < size) {
                FUN_14002e9c0(array, newSize, size - newSize);
            } else {
                FUN_140f98b70(array, array->size, newSize - array->size);
            }
        }
    }
    if (ok)
        array->size = newSize;
    return ok;
}
}   // namespace f4m_140f9a0f0

// @f4 0x140f9a200
namespace f4m_140f9a200 {
void FUN_140f93170(void* first, void* second, uint32_t third);

// Forwards to FUN_140f93170 without the object pointer.
void FUN_140f9a200(void* self, void* first, void* second, uint32_t third)
{
    FUN_140f93170(first, second, third);
}
}   // namespace f4m_140f9a200

// @f4 0x140f9a220
namespace f4m_140f9a220 {
void FUN_140f92d10(unsigned __int64, unsigned __int64, unsigned int);

void FUN_140f9a220(void*, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned int auiArg3)
{
	FUN_140f92d10(auiArg1, auiArg2, (unsigned int)auiArg3);
}
}   // namespace f4m_140f9a220

// @f4 0x140f9a240
namespace f4m_140f9a240 {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* value;
    uint32_t unknown010;
};

uint64_t* FUN_140f9a240(Object* object, uint64_t* result)
{
    if (object->unknown010 == 0)
    {
        *result = 0;
        return result;
    }
    if ((object->flags & 0x80000000u) != 0)
        *result = (uint64_t)&object->value;
    else
        *result = (uint64_t)object->value;
    return result;
}
}   // namespace f4m_140f9a240

// @f4 0x140f9a270
namespace f4m_140f9a270 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary300_140f9a270(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x300) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x300);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace f4m_140f9a270

// @f4 0x140f9a690
namespace f4m_140f9a690 {
class BGShkMatFadeController;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class BShkNonTransformController;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_140667bb0(BSFixedString& key, IBSTCreator<BShkNonTransformController>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140667840();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController >, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32 > > : public BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<BShkNonTransformController>* creator = this;
        FUN_140667840()->creators.FUN_140667bb0(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<BGShkMatFadeController, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32 > > : public AutoRegisterFactory<BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController >, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BGShkMatFadeController, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController >, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32 > >(key)
{
}
}   // namespace f4m_140f9a690

// @f4 0x140f9a6e0
namespace f4m_140f9a6e0 {
class BGShkMatFadeController;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class BShkNonTransformController;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_140667bb0(BSFixedString& key, IBSTCreator<BShkNonTransformController>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140667840();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController >, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<BShkNonTransformController>* creator = this;
    FUN_140667840()->creators.FUN_140667bb0(key, creator);
}
}   // namespace f4m_140f9a6e0

// @f4 0x140f9a7c0
namespace f4m_140f9a7c0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BGShkMatFadeController;

class BSFixedString;

class BShkNonTransformController;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBShkNonTransformController@@@@)
template <>
struct IBSTCreator<BShkNonTransformController> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VBGShkMatFadeController@@VBShkNonTransformController@@@@)
template <>
struct BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController> : public IBSTCreator<BShkNonTransformController> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VBGShkMatFadeController@@VBShkNonTransformController@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VBShkNonTransformController@@$0CA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController>, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>> : public BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VBGShkMatFadeController@@V?$BSTCreateFactoryManager@VBSFixedString@@VBShkNonTransformController@@$0CA@@@@@)
template <>
struct AutoRegisterCreator<BGShkMatFadeController, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>> : public AutoRegisterFactory<BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController>, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<BGShkMatFadeController, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<BGShkMatFadeController, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<BGShkMatFadeController, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f9a7c0

// @f4 0x140f9a810
namespace f4m_140f9a810 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BGShkMatFadeController;

class BSFixedString;

class BShkNonTransformController;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBShkNonTransformController@@@@)
template <>
struct IBSTCreator<BShkNonTransformController> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VBGShkMatFadeController@@VBShkNonTransformController@@@@)
template <>
struct BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController> : public IBSTCreator<BShkNonTransformController> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VBGShkMatFadeController@@VBShkNonTransformController@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VBShkNonTransformController@@$0CA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController>, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>> : public BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController>, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController>, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController>, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f9a810

// @f4 0x140f9a860
namespace f4m_140f9a860 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BGShkMatFadeController;

class BShkNonTransformController;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBShkNonTransformController@@@@)
template <>
struct IBSTCreator<BShkNonTransformController> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VBGShkMatFadeController@@VBShkNonTransformController@@@@)
template <>
struct BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController> : public IBSTCreator<BShkNonTransformController> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController>* object, unsigned int flags)
{
    object->BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f9a860

// @f4 0x140f9a8b0
namespace f4m_140f9a8b0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	NiRefObject* p10;
};
extern void* DAT_142ce9a18[];

Object* FUN_140f9a8b0(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142ce9a18;
	if (NiRefObject* p10 = apThis->p10)
	{
		if (_InterlockedDecrement(&p10->m_uiRefCount) == 0)
			p10->DeleteThis();
	}
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140f9a8b0

// @f4 0x140f9a920
namespace f4m_140f9a920 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* initState);

inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2) FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: reasoned (stand-in layouts)
class BShkNonTransformController {
public:
    virtual ~BShkNonTransformController();
    uint32_t uiSource;
    void* spTarget;
    BShkNonTransformController() : uiSource(0), spTarget(0) {}
};

class BGShkMatFadeController : public BShkNonTransformController {
public:
    float fFade;
    BGShkMatFadeController() : fFade(3.402820018375656e+38f) {}
    virtual ~BGShkMatFadeController();
    static void* operator new(size_t size) { return GetMemoryManager().Allocate(size, 0, false); }
};

template <class T, class B>
struct BSTDerivedCreator {
    virtual B* Create() const;
};

// src: PC_PDB_2019 0x140f9a920
template <class T, class B>
B* BSTDerivedCreator<T, B>::Create() const {
    return new T();
}

template BShkNonTransformController* BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController>::Create() const;
}   // namespace f4m_140f9a920

// @f4 0x140f9a990
namespace f4m_140f9a990 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BGShkMatFadeController;

template <class TDerived, class TBase> struct BSTDerivedCreator;

// src: RTTI (.?AVBShkNonTransformController@@)
class BShkNonTransformController {
public:
    virtual ~BShkNonTransformController() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController>* creator, BShkNonTransformController* object)
{
    delete object;
}
}   // namespace f4m_140f9a990

// @f4 0x140f9a9b0
namespace f4m_140f9a9b0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* FUN_140f9a9b0(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_140f9a9b0

// @f4 0x140f9a9c0
namespace f4m_140f9a9c0 {
// FUN_140f9a9c0: stores a constant dword at offset 0x18.
// src: reasoned â€” immediate dword store shape.
struct Self140f9a9c0 { void* f00; void* f08; void* f10; int value; };
void FUN_140f9a9c0(Self140f9a9c0* self) { self->value = 0x7f7fffee; }
}   // namespace f4m_140f9a9c0

// @f4 0x140f9ab30
namespace f4m_140f9ab30 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f9ab30(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f9ab30

// @f4 0x140f9ab80
namespace f4m_140f9ab80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f9ab80(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140f9ab80

// @f4 0x140f9abd0
namespace f4m_140f9abd0 {
extern "C" void FUN_141739870(void* self);
extern "C" void* DAT_142d51998;
extern "C" void* DAT_145ad6900;

struct BSDirectAtModifierInterface_140f9abd0 {
    void* vtable;
    uint64_t unk08;
};

extern "C" BSDirectAtModifierInterface_140f9abd0* FUN_140f9abd0(BSDirectAtModifierInterface_140f9abd0* self)
{
    FUN_141739870(self);
    void* p = &self->unk08;
    if (p != nullptr) {
        DAT_145ad6900 = static_cast<uint8_t*>(p) - 8;
    } else {
        DAT_145ad6900 = nullptr;
    }
    self->vtable = &DAT_142d51998;
    return self;
}
}   // namespace f4m_140f9abd0
