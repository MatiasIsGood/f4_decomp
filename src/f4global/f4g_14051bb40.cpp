#include "f4_common.h"
#include <memory>
#include "BSSpinLock.h"
#include <string.h>
#define BSTARRAY_SPECIAL_MEMBERS
#include "BSTArray_inst.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include "SCRIPT_PARAMETER.h"
#include "ScriptLocals.h"

__forceinline void* operator new(size_t size)
{
    return MemoryManager::Instance().Allocate(size, 0, false);
}

struct FORM_ENUM_STRING {
    void* pad;
    const char* formString;
    unsigned sortOrder;
};
extern FORM_ENUM_STRING DAT_1436d67d0[];

struct FormSortFunc {
    int operator()(const TESForm* ap1, const TESForm* ap2) const
    {
        int result = 0;
        if (ap1) {
            if (ap2) {
                unsigned a = DAT_1436d67d0[ap1->cFormType].sortOrder;
                unsigned b = DAT_1436d67d0[ap2->cFormType].sortOrder;
                if (a == b) {
                    result = _stricmp(ap1->GetFormEditorID(), ap2->GetFormEditorID());
                    if (result == 0) {
                        a = ap1->iFormID;
                        b = ap2->iFormID;
                        if (a != b) {
                            if (a > b)
                                result = 1;
                            else
                                result = -1;
                        }
                    }
                } else if (a > b)
                    result = 1;
                else
                    result = -1;
            } else
                result = 1;
        } else if (ap2)
            result = -1;
        return result;
    }
};

class TESObjectCELL : public TESForm {
public:
    char fullName[0x10];
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
};

class Script : public TESForm {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER*, const char*, unsigned&, TESObjectREFR*, TESObjectREFR*,
                                Script*, ScriptLocals*, ...);
    static bool HelpFunction(const SCRIPT_PARAMETER*, const char*, TESObjectREFR*, TESObjectREFR*,
                             Script*, ScriptLocals*, float&, unsigned&);
};
class ConsoleLog {
public:
    void PrintLine(const char* apFormat, ...);
};
class TESDataHandler;

struct SCRIPT_FUNCTION {
    const char* pFunctionName;
    const char* pShortName;
    void* pad10;
    const char* pHelpString;
    char pad20[0x30];
};

extern SCRIPT_FUNCTION DAT_143706dc0[];
extern SCRIPT_FUNCTION DAT_1436f6dd0[];
extern ConsoleLog* DAT_1458e0ae0;
extern TESDataHandler* DAT_1458cf080;
extern const char DAT_142c57b00[], DAT_142c9dd10[], DAT_142c9dd60[];

extern const char* BSstristr(const char* apString1, const char* apString2);
extern ENUM_FORM_ID FUN_140153840(const char* apFormTypeString);
extern const char* FUN_1401599b0(const TESForm* apObj);

// The callable passed to the cell lookup: a search string and a "header shown" flag, both by reference.
struct CellHelpLambda {
    const char* pSearch;
    bool* pHeaderShown;
    CellHelpLambda() {}
    CellHelpLambda(const char* apSearch, bool* apHeaderShown) : pSearch(apSearch), pHeaderShown(apHeaderShown) {}
};
struct CellLookupImplBase {
    virtual void Copy();
    virtual void Move();
    virtual void Call();
    virtual void Target();
    virtual void DeleteThis(bool abDeallocate);
};
extern const void* DAT_142ca2308[];
struct CellLookupImpl {
    const void* const* vtable;
    CellHelpLambda callee;
    std::allocator<CellHelpLambda> alloc;
};
// Stand-in for the standard function object: small buffer, then the implementation pointer.
struct CellLookupFunction {
    void* space[3];
    CellLookupImplBase* impl;

    CellLookupFunction(CellHelpLambda aCallee)
    {
        std::allocator<CellLookupImpl> allocator;
        CellLookupImpl* ptr = allocator.allocate(1);
        new (ptr) CellLookupImpl;
        ptr->vtable = DAT_142ca2308;
        CellHelpLambda* fn = &ptr->callee;
        *fn = aCallee;
        impl = reinterpret_cast<CellLookupImplBase*>(ptr);
    }
    bool IsLocal() const { return static_cast<const void*>(impl) == static_cast<const void*>(space); }
    ~CellLookupFunction()
    {
        if (impl)
            impl->DeleteThis(!IsLocal());
    }
};
// The lookup takes the closure by reference and calls its implementation through the stored table.
extern void FUN_140113520(TESDataHandler* self, CellLookupFunction& arFunc, bool abComplete);
struct ShowGlobalHelp {
    const char* pSearch;
    ShowGlobalHelp(const char* apSearch) : pSearch(apSearch) {}
};
extern void FUN_14053f800(TESDataHandler* self, ENUM_FORM_ID aeType, ShowGlobalHelp& arFunc);

struct FormArrayFunctor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

template <class T, class A>
class FormMatchArray : public BSTArray<T, A> {
public:
    ~FormMatchArray()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned index) { return QBuffer()[index]; }
    unsigned QSize() const { return size; }
    void Add(const T& arItem)
    {
        FormArrayFunctor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        unsigned index = AddUninitialized(reinterpret_cast<const BSTArrayBase::IAllocatorFunctor&>(functor), this->capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xFFFFFFFF)
            new (&QBuffer()[index]) T(arItem);
    }
};

typedef FormMatchArray<TESForm*, BSTArrayHeapAllocator> FormArray;

// The recursive call receives the same array base and stateless comparison object as the inline partition.
extern void FUN_14053cb30(FormArray& arArray, const FormSortFunc& arFunctor, unsigned aiLowIndex, unsigned aiHighIndex);

template <class T, class F, class A>
inline unsigned ArrayPartitionRecursive(FormMatchArray<T, A>& arArray, const F& arFunctor, unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const T& pivot = arArray[aiLowIndex];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot) > 0)
            --last;
        while (left < last && arFunctor(arArray[left], pivot) <= 0)
            ++left;
        if (left < last) {
            T* buffer = arArray.QBuffer();
            T* lower = buffer + left;
            T* upper = buffer + last;
            T temp = *lower;
            *lower = *upper;
            *upper = temp;
        }
    }
    T& first = arArray[aiLowIndex];
    T& end = arArray[last];
    T temp = first;
    first = end;
    end = temp;
    return last;
}

inline void ArrayQuickSortRecursive(FormArray& arArray, const FormSortFunc& arFunctor, unsigned aiLowIndex, unsigned aiHighIndex)
{
    if (aiLowIndex < aiHighIndex) {
        unsigned pivot = ArrayPartitionRecursive(arArray, arFunctor, aiLowIndex, aiHighIndex);
        if (pivot != 0)
            FUN_14053cb30(arArray, arFunctor, aiLowIndex, pivot - 1);
        if (pivot < arArray.QSize() - 1)
            FUN_14053cb30(arArray, arFunctor, pivot + 1, aiHighIndex);
    }
}

inline void ArrayQuickSort(FormArray& arArray, const FormSortFunc& arFunctor)
{
    if (arArray.QSize() > 1)
        ArrayQuickSortRecursive(arArray, arFunctor, 0, arArray.QSize() - 1);
}

struct FormMapEntry {
    unsigned __int64 key;
    TESForm* value;
    FormMapEntry* next;
};
struct FormMap {
    char pad[12];
    unsigned capacity;
    unsigned free;
    unsigned good;
    const void* sentinel;
    void* allocator;
    FormMapEntry* entries;

    struct iterator {
        FormMapEntry* entry;
        FormMapEntry* end;
        iterator(FormMapEntry* apEntry, FormMapEntry* apEnd) : entry(apEntry), end(apEnd)
        {
            while (IsEmpty())
                ++entry;
        }
        bool IsEmpty() const { return entry < end && !entry->next; }
        iterator() : entry(0), end(0) {}
        bool operator!=(const iterator& arOther) const { return entry != arOther.entry; }
        iterator& operator++()
        {
            do {
                ++entry;
            } while (entry < end && !entry->next);
            return *this;
        }
    };
    iterator begin()
    {
        FormMapEntry* const& first = entries;
        iterator it;
        if (first) {
            it.entry = first;
            it.end = first + capacity;
            while (it.IsEmpty())
                ++it.entry;
        }
        return it;
    }
    iterator end()
    {
        FormMapEntry* const& first = entries;
        iterator it;
        it.entry = first ? first + capacity : 0;
        return it;
    }
};
extern FormMap* DAT_1458d36c8;

// src: PC_PDB_2019 0x14051bb40
bool Script::HelpFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
                   TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue,
                   unsigned& auiOffset)
{
    char formTypeString[512];
    unsigned ifilter;
    char helpSearchString[512];

    helpSearchString[0] = 0;
    formTypeString[0] = 0;
    ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals,
                  helpSearchString, &ifilter, formTypeString);
    if (ifilter <= 1) {
        DAT_1458e0ae0->PrintLine("----CONSOLE COMMANDS--------------------");
        for (unsigned i = 0; i < 0x209; ++i) {
            const SCRIPT_FUNCTION* func = &DAT_143706dc0[i];
            if (!helpSearchString[0] || BSstristr(func->pHelpString, helpSearchString) ||
                BSstristr(func->pFunctionName, helpSearchString) || BSstristr(func->pShortName, helpSearchString)) {
                const char* help = func->pHelpString;
                if (help && strlen(help)) {
                    const char* shortName = func->pShortName;
                    if (shortName && strlen(shortName))
                        DAT_1458e0ae0->PrintLine("%s (%s) -> %s", func->pFunctionName, shortName, help);
                    else
                        DAT_1458e0ae0->PrintLine("%s -> %s", func->pFunctionName, help);
                } else {
                    const char* shortName = func->pShortName;
                    if (shortName && strlen(shortName))
                        DAT_1458e0ae0->PrintLine("%s (%s)", func->pFunctionName, shortName);
                    else
                        DAT_1458e0ae0->PrintLine(DAT_142c57b00, func->pFunctionName);
                }
            }
        }
        DAT_1458e0ae0->PrintLine("----SCRIPT FUNCTIONS--------------------");
        for (unsigned i = 0; i < 0x332; ++i) {
            const SCRIPT_FUNCTION* func = &DAT_1436f6dd0[i];
            if (!helpSearchString[0] || BSstristr(func->pHelpString, helpSearchString) ||
                BSstristr(func->pFunctionName, helpSearchString) || BSstristr(func->pShortName, helpSearchString)) {
                const char* help = func->pHelpString;
                if (help && strlen(help)) {
                    const char* shortName = func->pShortName;
                    if (shortName && strlen(shortName))
                        DAT_1458e0ae0->PrintLine("%s (%s) -> %s", func->pFunctionName, shortName, help);
                    else
                        DAT_1458e0ae0->PrintLine("%s -> %s", func->pFunctionName, help);
                } else {
                    const char* shortName = func->pShortName;
                    if (shortName && strlen(shortName))
                        DAT_1458e0ae0->PrintLine("%s (%s)", func->pFunctionName, shortName);
                    else
                        DAT_1458e0ae0->PrintLine(DAT_142c57b00, func->pFunctionName);
                }
            }
        }
    }
    if (helpSearchString[0]) {
        DAT_1458e0ae0->PrintLine("----VIEWER STRINGS NOT AVAILABLE--------");
        if (ifilter == 0 || ifilter == 3) {
            DAT_1458e0ae0->PrintLine("----GLOBAL VARIABLES--------------------");
            ShowGlobalHelp fn(helpSearchString);
            FUN_14053f800(DAT_1458cf080, static_cast<ENUM_FORM_ID>(0xb), fn);
        }
        if (ifilter == 0 || ifilter == 4) {
            DAT_1458e0ae0->PrintLine("----OTHER FORMS--------------------");
            FormMap* forms = DAT_1458d36c8;
            FormMap::iterator it = forms->begin();
            FormMap::iterator itEnd = forms->end();
            int formType = 0;
            TESForm* form = 0;
            if (formTypeString[0])
                formType = FUN_140153840(formTypeString);
            FormArray matchesA;
            while (it != itEnd) {
                if (it.entry)
                    form = it.entry->value;
                ++it;
                if (form && form->cFormType != 0xb &&
                    (form->cFormType != 0x3f || (static_cast<TESObjectCELL*>(form)->sCellFlags & 1)) &&
                    (!formType || formType == form->cFormType)) {
                    const char* name = form->GetFormEditorID();
                    if (!name || !name[0])
                        name = FUN_1401599b0(form);
                    if (name && name[0] && BSstristr(name, helpSearchString))
                        matchesA.Add(form);
                }
            }
            ArrayQuickSort(matchesA, FormSortFunc());
            for (unsigned i = 0; i < matchesA.QSize(); ++i) {
                TESForm* match = matchesA[i];
                unsigned formID = match->iFormID;
                const char* formString = DAT_1436d67d0[match->cFormType].formString;
                ConsoleLog* log = DAT_1458e0ae0;
                log->PrintLine("%s: %s (%08X) '%s'", formString, match->GetFormEditorID(), formID, FUN_1401599b0(match));
            }
            bool bheaderShown = false;
            if (formType == 0 || formType == 0x3f) {
                CellLookupFunction fn(CellHelpLambda(helpSearchString, &bheaderShown));
                FUN_140113520(DAT_1458cf080, fn, helpSearchString[0] != 0);
            }
        }
        DAT_1458e0ae0->PrintLine("usage: help <matchstring> <filter> <form type>");
        DAT_1458e0ae0->PrintLine(DAT_142c9dd10);
        DAT_1458e0ae0->PrintLine(DAT_142c9dd60);
    }
    return true;
}
