// src/f4staging/f4blk_140380000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140387960
namespace f4m_140387960 {
// The constructor of ConcreteObjectFormFactory<BGSLocation, 107, 71, 7>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 107 (0x6b); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSLocation;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_140387960 {
public:
    IFormFactory_140387960(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_140387960();

    const char* name;  // 08
};

void FUN_140151bd0(uint8_t a_formType, IFormFactory_140387960* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_140387960 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_140387960(a_name) { FUN_140151bd0(FORM_TYPE, this); }
    virtual ~ConcreteFormFactory();
};

// A form factory for object forms.  src: RTTI
template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE> {
public:
    ConcreteObjectFormFactory(const char* a_name);
    virtual ~ConcreteObjectFormFactory();
};

template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
ConcreteObjectFormFactory<T, FORM_TYPE, A, B>::ConcreteObjectFormFactory(const char* a_name)
    : ConcreteFormFactory<T, FORM_TYPE>(a_name)
{
}

template ConcreteObjectFormFactory<BGSLocation, 107, 71, 7>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_140387960

// @f4 0x140387ae0
namespace f4m_140387ae0 {
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

template <class T>
class BSTArray
{
public:
    BSTArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL,
    IO_TASK_PRIORITY_HIGH,
    IO_TASK_PRIORITY_MID,
    IO_TASK_PRIORITY_LOW
};

class IOTask
{
public:
    IOTask(IO_TASK_PRIORITY aePriority, bool abStart);
    virtual ~IOTask();

    char taskState[0x38];
};

class TESObjectREFR;
class BGSLocation;

class QueuedPromoteReferencesTask : public IOTask
{
public:
    QueuedPromoteReferencesTask() : IOTask(IO_TASK_PRIORITY_MID, true) {}
    virtual ~QueuedPromoteReferencesTask();

    BSTArray<TESObjectREFR*> PromotedRefsA;
    BSTArray<TESObjectREFR*> PendingRefsA;
    void* pOwner;
};

class QueuedPromoteLocationReferencesTask : public QueuedPromoteReferencesTask
{
public:
    QueuedPromoteLocationReferencesTask(BGSLocation* apLocation);
    virtual ~QueuedPromoteLocationReferencesTask();

    BGSLocation* pLocation;
};

// src: PC_PDB_2019 0x140387ae0
QueuedPromoteLocationReferencesTask::QueuedPromoteLocationReferencesTask(BGSLocation* apLocation)
{
    pOwner = apLocation;
    pLocation = apLocation;
}
}   // namespace f4m_140387ae0
