// src/f4staging/f4blk_141310000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <atomic>
#include <stdint.h>
#include <string.h>

// @f4 0x1413150e0
namespace f4m_1413150e0 {
namespace BSScript {

struct Object {};
struct ObjectTypeInfo {};
struct IVirtualMachine {};

template <class T>
struct SmartPtr {
    T* ptr;
};

struct Variable {
    union {
        uint64_t all;
        uint32_t type;
    };
    uint64_t value;

    Variable() { all = 0; type = 0; value = 0; }
};

} // namespace BSScript

struct ScrapVarArray {
    uint64_t unk0;
    BSScript::Variable* data;
    uint32_t capacity;
    uint32_t size;
};

struct LambdaCtx {
    BSScript::SmartPtr<BSScript::Object>* sourceObj;
    BSScript::SmartPtr<BSScript::ObjectTypeInfo>* typeInfo;
    ScrapVarArray* array;
    BSScript::IVirtualMachine* vm;
};

bool FUN_140551440(ScrapVarArray* array, unsigned int newSize);
void FUN_1426ef1b0(BSScript::Variable* var, const BSScript::SmartPtr<BSScript::Object>* obj,
                   const BSScript::SmartPtr<BSScript::ObjectTypeInfo>* ti);
void FUN_141317920(BSScript::Variable* var, const ScrapVarArray* array, BSScript::IVirtualMachine* vm);
void FUN_1426f0fb0(BSScript::Variable* var, const BSScript::Variable* src);
void FUN_1426f0960(BSScript::Variable* var);

// src: PC_PDB_2019 0x1413150e0
bool FUN_1413150e0(LambdaCtx* ctx, ScrapVarArray* arArgs)
{
    bool b = ctx->sourceObj->ptr != nullptr;
    if (b) {
        FUN_140551440(arArgs, 2);

        BSScript::Variable v1;
        FUN_1426ef1b0(&v1, ctx->sourceObj, ctx->typeInfo);
        FUN_1426f0fb0(&arArgs->data[0], &v1);

        BSScript::Variable v2;
        FUN_141317920(&v2, ctx->array, ctx->vm);

        BSScript::Variable v3;
        FUN_1426f0fb0(&v3, &v2);
        FUN_1426f0960(&v2);

        BSScript::Variable* elems = arArgs->data;
        union { uint64_t u; } t;
        t.u = v3.all;
        v3.all = elems[1].all;
        elems[1].all = t.u;
        uint64_t* qa = &v3.value;
        uint64_t* qb = &elems[1].value;
        uint64_t u = *qa;
        *qa = *qb;
        *qb = u;
        FUN_1426f0960(&v3);
        FUN_1426f0960(&v1);
    }
    return b;
}
}   // namespace f4m_1413150e0

// @f4 0x141315200
namespace f4m_141315200 {
void FUN_14270e710(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_141315200(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* value2 = *reinterpret_cast<char**>(value1);
    char* result3 = (*reinterpret_cast<char* (***)(char*)>(value1))[20](value1);
    FUN_14270e710(result3, arg1);
    return 1;
}
}   // namespace f4m_141315200

// @f4 0x141315260
namespace f4m_141315260 {
class BSFixedString;

namespace BSContainer
{
enum ForEachResult
{
    kForEachStop = 0,
    kForEachContinue = 1,
};
}

namespace BSStorageDefs
{
enum ErrorCode
{
    kSuccess = 0,
    kFailure = 1,
};

struct StreamBuffer
{
    unsigned __int64 Capacity;   // 0x00
    void* pBuffer;               // 0x08
    unsigned __int8* pHead;      // 0x10
};
}

class BSStorage
{
public:
    virtual ~BSStorage();                                                                             // 0x00
    virtual unsigned __int64 GetSize();                                                               // 0x08
    virtual unsigned __int64 GetPosition();                                                           // 0x10
    virtual BSStorageDefs::ErrorCode Seek();                                                          // 0x18
    virtual BSStorageDefs::ErrorCode Read();                                                          // 0x20
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 a_size, const unsigned __int8* ap_data);  // 0x28

    template <class T>
    BSStorageDefs::ErrorCode Write(T a_value)
    {
        if (UseStreamBuffer && upStreamBuffer)
        {
            BSStorageDefs::ErrorCode eResult = PrepareStreamBuffer(sizeof(T));
            if (eResult == BSStorageDefs::kSuccess)
            {
                BSStorageDefs::StreamBuffer* pStreamBuffer = upStreamBuffer;
                *reinterpret_cast<T*>(pStreamBuffer->pHead) = a_value;
                pStreamBuffer->pHead += sizeof(T);
                return BSStorageDefs::kSuccess;
            }
            return eResult;
        }
        return Write(sizeof(T), reinterpret_cast<const unsigned __int8*>(&a_value));
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 a_size);

public:
    unsigned int uiRefCount;                      // 0x08
    unsigned int uiUnk0C;                         // 0x0C
    BSStorageDefs::StreamBuffer* upStreamBuffer;  // 0x10
    bool UseStreamBuffer;                         // 0x18
};

// The unit's out-of-line instantiation of the write template.
template <>
BSStorageDefs::ErrorCode BSStorage::Write<unsigned int>(unsigned int a_value);

namespace BSScript
{
namespace Internal
{
class WritableStringTable
{
public:
    bool WriteString(BSStorage& arStorage, const BSFixedString& arName) const;
};
}
}

// src: PDB 1.10.155
class IVMSaveLoadInterface
{
public:
    virtual void Dtor();                                      // 0x00
    virtual bool SaveGame();                                  // 0x08
    virtual bool LoadGame();                                  // 0x10
    virtual void MarkSaveInvalid();                           // 0x18
    virtual unsigned __int16 GetSaveGameVersion();            // 0x20
    virtual void CleanupSave();                               // 0x28
    virtual void CleanupLoad();                               // 0x30
    virtual void DropAllRunningData();                        // 0x38
    virtual unsigned __int64 GetSaveHandleForObject();        // 0x40
    virtual void SetSaveHandleForObject();                    // 0x48
    virtual bool GetObjectBySaveHandle();                     // 0x50
    virtual bool GetObjectBySaveHandle_2();                   // 0x58
    virtual unsigned __int64 GetSaveHandleForStruct();        // 0x60
    virtual void SetSaveHandleForStruct();                    // 0x68
    virtual bool GetStructBySaveHandle();                     // 0x70
    virtual unsigned __int64 GetSaveHandleForArray();         // 0x78
    virtual void SetSaveHandleForArray();                     // 0x80
    virtual bool GetArrayBySaveHandle();                      // 0x88
    virtual bool GetStackByID();                              // 0x90
    virtual const BSScript::Internal::WritableStringTable* GetWritableStringTable();  // 0x98
};

struct TargetEntry_141315260
{
    void* pValue;                            // 0x00
    TargetEntry_141315260* pNext;            // 0x08
};

struct TargetIterator_141315260
{
    TargetEntry_141315260* pCurr;
    TargetEntry_141315260* pEnd;

    TargetEntry_141315260* operator*() const { return pCurr; }

    TargetIterator_141315260& operator++()
    {
        do
            ++pCurr;
        while (pCurr < pEnd && !pCurr->pNext);
        return *this;
    }

    bool operator!=(const TargetIterator_141315260& arOther) const { return pCurr != arOther.pCurr; }
};

struct SaveTargetFunctor_141315260
{
    bool* pbResult;                                   // 0x00
    BSStorage* pStorage;                              // 0x08
    IVMSaveLoadInterface* pSaveLoadInterface;         // 0x10

    BSContainer::ForEachResult operator()(TargetEntry_141315260* apEntry) const;
};

BSContainer::ForEachResult FUN_141315440(const SaveTargetFunctor_141315260* apFunctor, TargetEntry_141315260* apEntry);

inline BSContainer::ForEachResult SaveTargetFunctor_141315260::operator()(TargetEntry_141315260* apEntry) const
{
    return FUN_141315440(this, apEntry);
}

// src: PDB 1.10.155 (CustomEventTargets, field layout of its target set)
struct EventTargets_141315260
{
    unsigned __int64 unk00;                  // 0x00
    unsigned __int64 unk08;                  // 0x08
    unsigned int unk10;                      // 0x10
    unsigned int uiSize;                     // 0x14
    unsigned int uiFree;                     // 0x18
    unsigned int unk1c;                      // 0x1C
    unsigned __int64 unk20;                  // 0x20
    unsigned __int64 unk28;                  // 0x28
    TargetEntry_141315260* pTable;           // 0x30

    TargetIterator_141315260 begin() const
    {
        TargetIterator_141315260 it;
        it.pCurr = 0;
        it.pEnd = 0;
        if (pTable)
        {
            it.pCurr = pTable;
            it.pEnd = it.pCurr + uiSize;
            bool bOccupied = false;
            while (!bOccupied && it.pCurr < it.pEnd)
            {
                if (it.pCurr->pNext)
                    bOccupied = true;
                else
                    ++it.pCurr;
            }
        }
        return it;
    }

    TargetIterator_141315260 end() const
    {
        TargetIterator_141315260 it;
        it.pCurr = pTable ? pTable + uiSize : 0;
        it.pEnd = 0;
        return it;
    }
};

struct EventTargetsPtr_141315260
{
    EventTargets_141315260* pPtr;
};

// src: PC_PDB_2019 0x141315260
class SaveEventFunctor_141315260
{
public:
    BSContainer::ForEachResult operator()(const BSFixedString& asEventName, const EventTargetsPtr_141315260& apTargetList) const;

    bool* pbResult;                            // 0x00
    IVMSaveLoadInterface* pSaveLoadInterface;  // 0x08
    BSStorage* pStorage;                       // 0x10
};

BSContainer::ForEachResult SaveEventFunctor_141315260::operator()(const BSFixedString& asEventName, const EventTargetsPtr_141315260& apTargetList) const
{
    *pbResult = *pbResult &&
        pSaveLoadInterface->GetWritableStringTable()->WriteString(*pStorage, asEventName);

    if (apTargetList.pPtr)
    {
        *pbResult = *pbResult &&
            pStorage->Write<unsigned int>(apTargetList.pPtr->uiSize - apTargetList.pPtr->uiFree) == BSStorageDefs::kSuccess;

        SaveTargetFunctor_141315260 saveTargetFunctor;
        saveTargetFunctor.pbResult = pbResult;
        saveTargetFunctor.pStorage = pStorage;
        saveTargetFunctor.pSaveLoadInterface = pSaveLoadInterface;

        BSContainer::ForEachResult eResult = BSContainer::kForEachContinue;
        for (TargetIterator_141315260 it = apTargetList.pPtr->begin(), itEnd = apTargetList.pPtr->end();
            it != itEnd; ++it)
        {
            if (eResult != BSContainer::kForEachContinue)
                break;
            eResult = saveTargetFunctor(*it);
        }
    }
    else
    {
        *pbResult = *pbResult && (pStorage->Write(0) == BSStorageDefs::kSuccess);
    }

    return *pbResult ? BSContainer::kForEachContinue : BSContainer::kForEachStop;
}
}   // namespace f4m_141315260

// @f4 0x141315440
namespace f4m_141315440 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual __int64 s8(__int64);
};

int FUN_140466520(__int64, int);

int FUN_141315440(__int64 a0, __int64 a1)
{
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1014;
    __int64 v1023;
    __int64 v_lh0;
    unsigned int v1024;
    __int64 v1025;
    unsigned int v1030;
    __int64 v1039;
    __int64 v1040;
    __int64 v1041;
    unsigned int v1042;
    __int64 v1043;
    __int64 v1044;
    unsigned int v1045;
    __int64 v1046;
    unsigned int v1051;
    __int64 v1060;
    __int64 v1062;
    unsigned int v1063;
    unsigned int v1064;
    v1004 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
    v1005 = (unsigned int)((unsigned int)0);
    v1006 = (__int64)((__int64)(a0));
    if ((unsigned char)*(unsigned char*)((char*)(v1004)) != (unsigned char)(v1005)) {
        v1007 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 16));
        v1008 = (__int64)(*(__int64*)((char*)((__int64)(a1))));
        v1009 = (__int64)(*(__int64*)((char*)(v1007)));
        v1014 = (__int64)((vc0*)(v1007))->s8((__int64)(v1008));
        v1023 = (__int64)(*(__int64*)((char*)(v1006) + 8));
        v_lh0 = (__int64)(v1014);
        if ((unsigned char)*(unsigned char*)((char*)(v1023) + 24) != (unsigned char)(v1005)) {
            if ((__int64)*(__int64*)((char*)(v1023) + 16) != v1005) {
                v1024 = (unsigned int)((unsigned int)(v1005) + (unsigned int)8);
                v1025 = (__int64)(v1023);
                v1030 = (int)FUN_140466520((__int64)(v1025), (int)((int)(v1024)));
                if (v1030 != (unsigned int)0) goto L1413154c5;
                v1039 = (__int64)(*(__int64*)((char*)(v1023) + 16));
                v1040 = (__int64)(v_lh0);
                v1041 = (__int64)(*(__int64*)((char*)(v1039) + 16));
                *(__int64*)((char*)(v1041)) = (__int64)(v1040);
                *(__int64*)((char*)(v1039) + 16) += (__int64)8;
                v1042 = (unsigned int)((unsigned int)(v1005) + (unsigned int)1);
                goto L1413154c7;
            }
        }
        v1043 = (__int64)(*(__int64*)((char*)(v1023)));
        v1044 = (__int64)((__int64)&v_lh0);
        v1045 = (unsigned int)((int)8);
        v1046 = (__int64)(v1023);
        v1051 = (int)((int (*)(__int64, int, __int64))(*(__int64*)((char*)(v1043) + 40)))((__int64)(v1046), (int)((int)(v1045)), (__int64)(v1044));
        if (v1051 == (unsigned int)0) {
            std::atomic_signal_fence(std::memory_order_seq_cst); v1042 = (unsigned int)((int)1);
            goto L1413154c7;
        }
    }
    L1413154c5:;
    v1042 = (unsigned int)((unsigned int)(v1005));
    L1413154c7:;
    v1060 = (__int64)(*(__int64*)((char*)(v1006)));
    *(unsigned char*)((char*)(v1060)) = (unsigned char)((unsigned char)(v1042));
    v1062 = (__int64)(*(__int64*)((char*)(v1006)));
    v1063 = (unsigned int)((unsigned char)*(unsigned char*)((char*)(v1062)) != (unsigned char)(v1005));
    v1064 = (unsigned int)(v1063);
    return (int)((int)(v1064));
}
}   // namespace f4m_141315440

// @f4 0x141315500
namespace f4m_141315500 {
extern "C" {
    extern const char DAT_142d8f570[];
    extern const char DAT_142c4bb83[];
    void FUN_140550b00(void* buf, const char* fmt, void* arg);
    void FUN_141b41e70(void* dst, const char* s);
}

struct _FmtBuf_141315500 {
    char buf[0x400];
    const char* ptr;
    uint32_t f408;
    _FmtBuf_141315500() : ptr(0), f408(0) {}
    const char* CStr() const { return ptr ? ptr : DAT_142c4bb83; }
};

// Formats the object tag string into a stack buffer and assigns the destination string.
// src: reasoned name
void FormatLabel_141315500(void*** a, void* dst) {
    _FmtBuf_141315500 b;
    FUN_140550b00(&b, DAT_142d8f570, **a);
    FUN_141b41e70(dst, b.CStr());
}
}   // namespace f4m_141315500

// @f4 0x141315580
namespace f4m_141315580 {
uint64_t FUN_141317110(uint64_t, uint64_t, uint64_t, uint64_t);

uint32_t FUN_141315580(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
        uint64_t value3;
    };
    LocalHelperState1 localState1;
    uint64_t localState2;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg3);
    if (value1 == 0) {
        return 1;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    localState1.value3 = arg2;
    localState1.value1 = value2;
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    localState1.value2 = value5;
    localState2 = reinterpret_cast<uintptr_t>(&localState1);
    FUN_141317110((value1 + 16), reinterpret_cast<uintptr_t>(&localState2), arg3, arg1);
    return 1;
}
}   // namespace f4m_141315580

// @f4 0x1413155f0
namespace f4m_1413155f0 {
// src: RTTI / symbols in the executable
extern "C" void FUN_14270a120(void* self);
extern "C" void FUN_141b41ca0(void* self);
extern "C" void FUN_14270a8f0(void* logger, const void* error, uint32_t severity);
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_14270a140(void* self);
extern uint8_t DAT_142d8f6c8[];

struct Copy
{
    uint64_t a, b, c;
};
struct CachedError
{
    void*    vptr;
    void*    data;
    uint64_t str;
};

int FUN_1413155f0(const void* src, const void* info)
{
    if (!*(const void**)info)
        return 1;
    void* logger = *(void**)((const char*)src + 8);
    Copy payload;
    payload.a = *(const uint64_t*)src;
    payload.b = *(const uint64_t*)((const char*)src + 0x10);
    payload.c = (uint64_t)info;
    CachedError err;
    FUN_14270a120(&err);
    err.vptr = (void*)DAT_142d8f6c8;
    err.data = &payload;
    FUN_141b41ca0(&err.str);
    FUN_14270a8f0(logger, &err, 0);
    FUN_141b41e60(&err.str);
    FUN_14270a140(&err);
    return 1;
}
}   // namespace f4m_1413155f0

// @f4 0x1413156a0
namespace f4m_1413156a0 {
class FixedLengthMemoryManagementPol {};

template <typename T, int N, typename P>
class BSStringT {
public:
    BSStringT() : pBuffer(nullptr), uiLength(0) {}
    int SPrintF(const char* fmt, ...);
    const char* c_str() const { return pBuffer ? pBuffer : ""; }

    T data[N];
    T* pBuffer;
    uint32_t uiLength;
};

class BSFixedString {
public:
    const char* QString() const;
    BSFixedString& operator=(const char* str);
};

namespace BSScript {
class Object {
public:
    void CastToString(char* buffer, uint32_t size, bool flag) const;
};
}

struct EventLambda {
    const char* handlerName;
    BSFixedString* eventName;
    BSScript::Object** target;
};

// src: PC_PDB_2019 0x1413156a0
void FUN_1413156a0(EventLambda* self, BSFixedString* arMessage)
{
    char buffer[0x400];
    (*self->target)->CastToString(buffer, 0x400, false);
    BSStringT<char, 1024, FixedLengthMemoryManagementPol> targetName;
    targetName.SPrintF("%s%s listening for event %s", self->handlerName, buffer, self->eventName->QString());
    *arMessage = targetName.c_str();
}
}   // namespace f4m_1413156a0

// @f4 0x141315770
namespace f4m_141315770 {
enum ForEachResult {
    kAbort = 0,
    kContinue = 1
};

struct ScatterEntry {
    uint64_t value;
    ScatterEntry* next;
};

struct TargetScatterTable {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t capacity;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    ScatterEntry* entries;

    struct iterator {
        ScatterEntry* cur;
        ScatterEntry* end;

        iterator() : cur(0), end(0) {}

        void Start(ScatterEntry* apFirst, ScatterEntry* apLast) {
            cur = apFirst;
            end = apLast;
            bool bFound = false;
            while (!bFound && cur < end) {
                if (cur->next) {
                    bFound = true;
                } else {
                    ++cur;
                }
            }
        }

        iterator& operator++() {
            do {
                ++cur;
            } while (cur < end && !cur->next);
            return *this;
        }

        ScatterEntry& operator*() const {
            return *cur;
        }

        bool operator!=(const iterator& arOther) const {
            return cur != arOther.cur;
        }
    };

    iterator begin() {
        iterator it;
        if (entries) {
            it.Start(entries, entries + capacity);
        }
        return it;
    }

    iterator end() {
        iterator it;
        if (entries) {
            it.cur = entries + capacity;
            it.end = it.cur;
        }
        return it;
    }
};

struct InnerEventFunctor {
    void* capture00;
    void* capture08;
    void* capture10;
    void* capture18;
    void* capture20;
    void* eventName;

    InnerEventFunctor(void* ap00, void* ap08, void* ap10, void* ap18, void* ap20, void* apEventName)
        : capture00(ap00), capture08(ap08), capture10(ap10), capture18(ap18), capture20(ap20), eventName(apEventName) {}

    ForEachResult operator()(ScatterEntry& arEntry) const;
};

extern "C" ForEachResult FUN_1413158a0(const InnerEventFunctor* apFunctor, ScatterEntry* apEntry);

inline ForEachResult InnerEventFunctor::operator()(ScatterEntry& arEntry) const {
    return FUN_1413158a0(this, &arEntry);
}

struct lambda_c1605bc3cec6599c0d8359859eef75f5 {
    void* capture00;
    void* capture08;
    void* capture10;
    void* capture18;
    void* capture20;

    ForEachResult operator()(void* aEventName, TargetScatterTable** aspTargets) const;
};

// src: PC_PDB_2019 0x141315770
ForEachResult lambda_c1605bc3cec6599c0d8359859eef75f5::operator()(void* aEventName, TargetScatterTable** aspTargets) const {
    TargetScatterTable* pTargets = *aspTargets;
    if (pTargets) {
        InnerEventFunctor functor(capture00, capture08, capture10, capture18, capture20, aEventName);
        TargetScatterTable::iterator it = pTargets->begin();
        TargetScatterTable::iterator last = pTargets->end();
        ForEachResult eResult = kContinue;
        for (; it != last && eResult == kContinue; ++it) {
            eResult = functor(*it);
        }
    }
    return kContinue;
}
}   // namespace f4m_141315770

// @f4 0x1413158a0
namespace f4m_1413158a0 {
extern "C" const void* const DAT_142d8f6e0[];

extern "C" void* FUN_1426ec110(void* value);
extern "C" int FUN_141b42170(void* target);
extern "C" bool FUN_142710cc0(void* target, void* value);
extern "C" void FUN_14270a120(void* report);
extern "C" void FUN_141b41ca0(void* string);
extern "C" void FUN_14270a8f0(void* target, void* report, void* reserved);
extern "C" void FUN_141b41e60(void* string);
extern "C" void FUN_14270a140(void* report);

struct Argument_1413158a0 {
    void* unk00;  
};

struct Context_1413158a0 {
    void* unk00;  
    void* unk08;  
    void* unk10;  
    void* unk18;  
    void* unk20;  
    void* unk28;  
};

struct ErrorReport_1413158a0 {
    const void* const* vtable;     
    void* captured;                
    void* stringData;              
    void* first;                   
    void* second;                  
    void* third;                   
    void* fourth;                  
};

int FUN_1413158a0(Context_1413158a0* context, Argument_1413158a0* argument)
{
    void* value = argument->unk00;
    if (value == 0)
        return 1;

    if (FUN_1426ec110(value) != context->unk10)
        return 1;

    if (FUN_141b42170(context->unk18) != 0) {
        if (!FUN_142710cc0(context->unk18, argument->unk00))
            return 1;
    }

    ErrorReport_1413158a0 report;
    report.fourth = argument;
    report.first = context->unk00;
    report.second = context->unk28;
    report.third = context->unk08;
    void* target = context->unk20;

    FUN_14270a120(&report);
    report.vtable = DAT_142d8f6e0;
    report.captured = &report.first;
    FUN_141b41ca0(&report.stringData);

    FUN_14270a8f0(target, &report, 0);

    FUN_141b41e60(&report.stringData);
    FUN_14270a140(&report);

    return 1;
}
}   // namespace f4m_1413158a0

// @f4 0x1413159a0
namespace f4m_1413159a0 {
// Builds the description "%s%s listening for event %s from %s" of an event registration in stack buffers and stores
// the resulting string in a_result.  src: string in the executable

class BSFixedString  // src: RTTI
{
public:
	BSFixedString& operator=(const char* a_string);

	const char* data;  // 00
};

struct FormattedString
{
	void FUN_140550b00(const char* a_format, ...);

	char inlineBuffer[0x400];  // 000
	const char* heap;          // 400
	uint32_t length;           // 408
};

void FUN_1426ec040(void* a_source, char* a_buffer, uint32_t a_size, uint32_t a_flags);
const char* FUN_141b41fe0(void* a_source);

extern const char DAT_142c4bb83[];

struct Registration
{
	void FUN_1413159a0(BSFixedString* a_result);

	const char* unk00;  // 00
	void* source;       // 08
	void** object;      // 10
	void** owner;       // 18
};

void Registration::FUN_1413159a0(BSFixedString* a_result)
{
	char ownerName[0x400];
	char objectName[0x400];
	FUN_1426ec040(*owner, ownerName, 0x400, 0);
	if (*object)
		FUN_1426ec040(*object, objectName, 0x400, 0);
	else
		strcpy_s(objectName, 0x400, "<unknown>");
	FormattedString text;
	text.heap = 0;
	text.length = 0;
	text.FUN_140550b00("%s%s listening for event %s from %s", unk00, ownerName, FUN_141b41fe0(source), objectName);
	*a_result = text.heap ? text.heap : DAT_142c4bb83;
}
}   // namespace f4m_1413159a0

// @f4 0x141315aa0
namespace f4m_141315aa0 {
void FUN_141314120(void *first, void *second);

int FUN_141315aa0(void *object, void *, void *const *source) {
  void *first = *reinterpret_cast<void **>(object);
  void *second = *source;
  FUN_141314120(second, first);
  return 1;
}
}   // namespace f4m_141315aa0

// @f4 0x141315ae0
namespace f4m_141315ae0 {
// src: PC_PDB_2019 0x141315ae0
// <lambda_a4d89a26f962cac32b5596663deeb125>::operator()(apObject, apRelay) in
// Game/Script/EventHandlers/BGSGameScriptCustomEventHandler.cpp: the per-entry save step of the custom event relay
// map; writes the object's save handle, then the relay (or an empty-relay marker), and stops at the first failure.
// The lambda's closure (captures by reference) is modelled as RelaySaveCaptures.

namespace BSStorageDefs
{
    // src: PC_PDB_2019
    enum ErrorCode
    {
        kSuccess = 0
    };

    enum SeekMode
    {
    };
}

namespace BSContainer
{
    // src: PC_PDB_2019
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (BSStorage, reduced to the stream buffer used by the inline writers)
class BSStorage
{
public:
    struct StreamBuffer
    {
        char* pStart;      // 00
        char* pEnd;        // 08
        char* pCurrent;    // 10
    };

    virtual ~BSStorage();
    virtual size_t GetSize() const;
    virtual size_t GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(size_t auiOffset, BSStorageDefs::SeekMode aeMode) const;
    virtual BSStorageDefs::ErrorCode Read(size_t auiBytes, char* apBuffer) const;
    virtual BSStorageDefs::ErrorCode Write(size_t auiBytes, const char* apBuffer);

    template <class T>
    __forceinline bool SaveData(T aData)
    {
        if (bUseStreamBuffer && pStreamBuffer)
        {
            if (PrepareStreamBuffer(sizeof(T)) != BSStorageDefs::kSuccess)
                return false;
            StreamBuffer* pBuffer = pStreamBuffer;
            *(T*)pBuffer->pCurrent = aData;
            pBuffer->pCurrent += sizeof(T);
            return true;
        }
        return Write(sizeof(T), (const char*)&aData) == BSStorageDefs::kSuccess;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(size_t auiBytes);

public:
    uint32_t uiRefCount;            // 08
    StreamBuffer* pStreamBuffer;    // 10
    bool bUseStreamBuffer;          // 18
};

namespace BSScript
{
    class Object;

    // src: PC_PDB_2019 (BSScript::IVMSaveLoadInterface); virtual names from the modding community
    class IVMSaveLoadInterface
    {
    public:
        virtual ~IVMSaveLoadInterface();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual uint64_t GetSaveHandleForObject(const Object* apObject) const;   // 08
    };
}

namespace GameScript
{
    namespace Internal
    {
        // src: PC_PDB_2019 (GameScript::Internal::CustomEventRelay)
        class CustomEventRelay
        {
        public:
            bool Save(BSStorage& arStorage, const BSScript::IVMSaveLoadInterface& arSaveLoad) const;
            static bool SaveEmpty(BSStorage& arStorage);
        };
    }
}

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>, reduced)
template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

// The lambda's closure: everything captured by reference.
struct RelaySaveCaptures
{
    bool* pbSuccess;                                 // 00
    BSStorage* pStorage;                               // 08
    const BSScript::IVMSaveLoadInterface* pSaveLoad;   // 10
};

// src: PC_PDB_2019 0x141315ae0
BSContainer::ForEachResult FUN_141315ae0(const RelaySaveCaptures* apCaptures, BSScript::Object* const& apObject,
                                         const BSTSmartPointer<GameScript::Internal::CustomEventRelay>& apRelay)
{
    *apCaptures->pbSuccess = *apCaptures->pbSuccess && apCaptures->pStorage->SaveData(apCaptures->pSaveLoad->GetSaveHandleForObject(apObject));
    if (apRelay)
        *apCaptures->pbSuccess = *apCaptures->pbSuccess && apRelay->Save(*apCaptures->pStorage, *apCaptures->pSaveLoad);
    else
        *apCaptures->pbSuccess = *apCaptures->pbSuccess && GameScript::Internal::CustomEventRelay::SaveEmpty(*apCaptures->pStorage);
    return *apCaptures->pbSuccess ? BSContainer::kContinue : BSContainer::kStop;
}
}   // namespace f4m_141315ae0

// @f4 0x141315bf0
namespace f4m_141315bf0 {
extern "C" {
    extern const char DAT_142d8f610[];
    extern const char DAT_142c4bb83[];
    void FUN_140550b00(void* buf, const char* fmt, void* arg);
    void FUN_141b41e70(void* dst, const char* s);
}

struct _FmtBuf_141315bf0 {
    char buf[0x400];
    const char* ptr;
    uint32_t f408;
    _FmtBuf_141315bf0() : ptr(0), f408(0) {}
    const char* CStr() const { return ptr ? ptr : DAT_142c4bb83; }
};

// Formats the object tag string into a stack buffer and assigns the destination string.
// src: reasoned name
void FormatLabel_141315bf0(void*** a, void* dst) {
    _FmtBuf_141315bf0 b;
    FUN_140550b00(&b, DAT_142d8f610, **a);
    FUN_141b41e70(dst, b.CStr());
}
}   // namespace f4m_141315bf0

// @f4 0x141315c60
namespace f4m_141315c60 {
struct RemoveTargetFunctor_141315c60
{
    void* hTarget;
};

struct TargetTable_141315c60
{
    uint32_t QSize() const { return uiCapacity - uiFree; }
    bool empty() const { return QSize() == 0; }

    uint32_t uiPad00;
    uint32_t uiCapacity;    // 0x04
    uint32_t uiFree;        // 0x08
};

void FUN_141316640(TargetTable_141315c60* table, RemoveTargetFunctor_141315c60* functor);

struct CustomEventTargets_141315c60
{
    char pad00[0x10];
    TargetTable_141315c60 Targets;  // 0x10
};

struct Lambda_141315c60
{
    void* hTarget;
};

// src: PC_PDB_2019 0x141315c60 (lambda operator() in BGSGameScriptCustomEventHandler.cpp)
int FUN_141315c60(Lambda_141315c60* self, const void* __formal, CustomEventTargets_141315c60* const& apRelay, bool& arbRemove)
{
    arbRemove = apRelay == 0;
    if (!arbRemove)
    {
        RemoveTargetFunctor_141315c60 functor = { self->hTarget };
        FUN_141316640(&apRelay->Targets, &functor);
        arbRemove = apRelay->Targets.empty();
    }
    return 1;
}
}   // namespace f4m_141315c60

// @f4 0x141315cd0
namespace f4m_141315cd0 {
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
void FUN_141315cd0(const char** a_prefix, BSFixedString* a_out)
{
    FormatBuffer buffer;
    FUN_140550b00(&buffer, "%sCustom Events:", *a_prefix);
    *a_out = buffer.result ? buffer.result : "";
}
}   // namespace f4m_141315cd0

// @f4 0x141315d60
namespace f4m_141315d60 {
class BSFixedString {
public:
    BSFixedString() throw();
    ~BSFixedString() throw();
    static const BSFixedString& QEmptyString() throw();

    const char* pData;
};

class FixedLengthMemoryManagementPol {};

template <class T, uint32_t N, class AllocPolicy>
class BSStringT {
public:
    BSStringT() throw() : pData(0), uiLenAndMax(0) {}

    int SPrintF(const char* apFormat, ...) throw();
    const char* Get() const throw() { return pData; }

    char buffer[N];
    char* pData;
    uint32_t uiLenAndMax;
};

struct Table_141316e60;
struct Visitor_141316e60 {
    const char* pIndent;
    void* pLogger;
};
void Traverse_141316e60(Table_141316e60* apTable, Visitor_141316e60* apVisitor) throw();

extern "C" {
    extern const char DAT_142c4bb83[];
    extern const char DAT_142d8e0e0[];
    extern void* DAT_142d8f728[];
}

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pObject;
};

struct CustomEventLogFunctor;

namespace BSScript {
class Object {
public:
    uint64_t GetHandle() const throw();
};

class ICachedErrorMessage {
public:
    ICachedErrorMessage() throw();
    virtual ~ICachedErrorMessage() throw();
};

class ErrorLogger {
public:
    enum Severity {
        kSeverity_Info = 0
    };

    template <class T>
    void PostError(const T& arData, Severity aeSeverity) throw();

private:
    void PostCachedError(const ICachedErrorMessage& arMessage, Severity aeSeverity) throw();
};

namespace Internal {
struct CachedErrorMessageBase {
    CachedErrorMessageBase() throw() {
        *reinterpret_cast<void**>(&inner) = DAT_142d8f728;
    }

    ICachedErrorMessage inner;
};

template <class T>
struct CachedErrorMessageLambda {
    explicit CachedErrorMessageLambda(const T& arData) throw() : base(), m_data(arData) {}

    CachedErrorMessageBase base;
    const T& m_data;
    BSFixedString m_cachedMsg;
};
}

template <class T>
void ErrorLogger::PostError(const T& arData, Severity aeSeverity) throw() {
    Internal::CachedErrorMessageLambda<T> msg(arData);
    PostCachedError(msg.base.inner, aeSeverity);
}
}

namespace GameScript {
namespace Internal {

struct CustomEventInfo {
    uint8_t pad00[0x40];
    const char* pName;
};

class CustomEventRelay {
public:
    void DumpEventInformationToLog(
        const char* apEventName,
        const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& aspSender,
        uint64_t auiHandle,
        const BSFixedString& arStateName,
        BSScript::ErrorLogger& arLogger) const throw();

    uint8_t pad00[0x10];
    uint8_t targets[8];
};

}
}

struct SenderErrorCapture {
    const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>* ppSender;
    const GameScript::Internal::CustomEventInfo* pEventInfo;
};

struct CustomEventLogFunctor {
    bool bCheckSender;                                          // 0x00
    uint64_t uiSenderHandle;                                    // 0x08
    const BSFixedString* pEventName;                            // 0x10
    BSScript::ErrorLogger* pLogger;                             // 0x18
    const GameScript::Internal::CustomEventInfo* pEventInfo;    // 0x20

    int operator()(
        const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& aspSender,
        const BSTSmartPointer<GameScript::Internal::CustomEventRelay, BSTSmartPointerIntrusiveRefCount>& aspReceivers) const throw();
};

// src: PC_PDB_2019 0x141315d60
int CustomEventLogFunctor::operator()(
    const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& aspSender,
    const BSTSmartPointer<GameScript::Internal::CustomEventRelay, BSTSmartPointerIntrusiveRefCount>& aspReceivers) const throw() {
    if (bCheckSender && aspSender.pObject && aspSender.pObject->GetHandle() == uiSenderHandle) {
        {
            SenderErrorCapture errCapture = { &aspSender, pEventInfo };
            pLogger->PostError(errCapture, BSScript::ErrorLogger::kSeverity_Info);
        }

        if (aspReceivers.pObject) {
            BSStringT<char, 64, FixedLengthMemoryManagementPol> receiverIndent;
            receiverIndent.SPrintF(DAT_142d8e0e0, pEventInfo->pName ? pEventInfo->pName : DAT_142c4bb83);
            Visitor_141316e60 visitor = {
                receiverIndent.Get() ? receiverIndent.Get() : DAT_142c4bb83,
                pLogger
            };
            Traverse_141316e60(reinterpret_cast<Table_141316e60*>(aspReceivers.pObject->targets), &visitor);
        }
    }

    if (aspReceivers.pObject) {
        aspReceivers.pObject->DumpEventInformationToLog(
            pEventInfo->pName ? pEventInfo->pName : DAT_142c4bb83,
            aspSender,
            uiSenderHandle,
            bCheckSender ? BSFixedString::QEmptyString() : *pEventName,
            *pLogger);
    }

    return 1;
}
}   // namespace f4m_141315d60

// @f4 0x141315f20
namespace f4m_141315f20 {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* text);
    const char* data;
};

struct NamedThing
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    const char* name;
};

struct EventSource
{
    void** target;
    NamedThing* owner;
};

// Text built by the engine's formatter: inline characters, then the heap pointer and length.
struct FormatText
{
    char inlineChars[0x400];
    char* data;
    uint32_t size;
};

extern "C" const char DAT_142c4bb83[];
extern "C" const char DAT_142d8f678[];
void FUN_1426ec040(void* object, char* buffer, uint32_t size, uint32_t flags);
void FUN_140550b00(FormatText* text, const char* format, ...);

void FUN_141315f20(EventSource* source, BSFixedString* result)
{
    char scratch[0x400];
    FUN_1426ec040(*source->target, scratch, 0x400, 0);
    FormatText text;
    text.data = 0;
    text.size = 0;
    const char* name = source->owner->name;
    FUN_140550b00(&text, DAT_142d8f678, name ? name : DAT_142c4bb83, scratch);
    *result = text.data ? text.data : DAT_142c4bb83;
}
}   // namespace f4m_141315f20
