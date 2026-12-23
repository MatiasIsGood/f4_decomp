// src/f4staging/f4blk_141400000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141400270
namespace f4m_141400270 {
struct SaveWriter;

struct SaveWriterDispatch
{
    const void* inheritedSlots[5];
    int (*write)(SaveWriter* writer, uint32_t count, const void* bytes);
};

struct SaveBuffer
{
    uint8_t* begin;
    uint8_t* end;
    uint8_t* cursor;
};

struct SaveWriter
{
    const SaveWriterDispatch* dispatch;
    void* stream;
    SaveBuffer* buffer;
    bool useBuffer;
};

int FUN_140466520(SaveWriter* writer, uint32_t count);

struct ObjectHandle
{
    uint32_t value;
};

bool FUN_14135b960(SaveWriter* writer, const ObjectHandle& target);

struct EnableFunctor
{
    uint8_t functorState[0x20];
    ObjectHandle target;
    bool fade;

    bool FUN_141400270(SaveWriter* writer) const;
};

bool EnableFunctor::FUN_141400270(SaveWriter* writer) const
{
    if (FUN_14135b960(writer, target))
    {
        const uint8_t fadeValue = fade;
        if (writer->useBuffer && writer->buffer)
        {
            if (FUN_140466520(writer, sizeof(fadeValue)) != 0)
                return false;
            SaveBuffer* buffer = writer->buffer;
            *buffer->cursor++ = fadeValue;
        }
        else if (writer->dispatch->write(writer, sizeof(fadeValue), &fadeValue) != 0)
        {
            return false;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_141400270

// @f4 0x141400310
namespace f4m_141400310 {
struct RefObj { virtual void Delete(unsigned int); long refs; };
struct Ptr {
    RefObj* p;
    void Set(RefObj* n) {
        RefObj* old = p;
        if (n != old) {
            if (n) _InterlockedIncrement(&n->refs);
            p = n;
            if (old && _InterlockedDecrement(&old->refs) == 0) old->Delete(1);
        }
    }
};
struct Holder { char pad[0xb0]; RefObj* current; };
extern Holder* DAT_1458d3308;
extern void* DAT_145b5b6d8;
struct VM {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual int GetResult(int index, bool* out);
    bool FUN_14135ba10(void* stack, void* arg);
};
struct EnableFunctor {
    void* vt; char pad[8]; Ptr ref; void* time; char stack[4]; unsigned char result;
    bool FUN_141400310(VM* vm, void* unused, void* arg);
};
bool EnableFunctor::FUN_141400310(VM* vm, void* unused, void* arg) {
    unsigned char value = 0;
    bool ok;
    bool out;
    if (vm->FUN_14135ba10(stack, arg) && vm->GetResult(1, &out) == 0) {
        value = out;
        ok = true;
    } else {
        ok = false;
    }
    result = value;
    ref.Set(DAT_1458d3308->current);
    time = DAT_145b5b6d8;
    return ok;
}
}   // namespace f4m_141400310

// @f4 0x141400590
namespace f4m_141400590 {
class TESObjectREFR;
template <int N, int M> class BSUntypedPointerHandle { public: unsigned int uiHandle; };
template <class T, class U> class BSPointerHandle { public: U kHandle; };
namespace BSStorageDefs
{
enum ErrorCode { kNone = 0, kError = 1 };
class StreamBuffer
{
public:
    char unk00[0x10];
    unsigned char* pCurr;
};
}
class BSIntrusiveRefCounted
{
public:
    volatile long uiRefCount;
};
class BSStorage : public BSIntrusiveRefCounted
{
public:
    virtual ~BSStorage();
    virtual void sv01();
    virtual void sv02();
    virtual void sv03();
    virtual void sv04();
    virtual BSStorageDefs::ErrorCode WriteImpl(unsigned __int64 auiSize, const void* apData);
    BSStorageDefs::StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;
protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiSize);
public:
    BSStorageDefs::ErrorCode WriteBool(const bool& abValue)
    {
        if (UseStreamBuffer && upStreamBuffer)
        {
            BSStorageDefs::ErrorCode eErr = PrepareStreamBuffer(1);
            if (eErr)
                return eErr;
            BSStorageDefs::StreamBuffer* pBuf = upStreamBuffer;
            *pBuf->pCurr = abValue;
            ++pBuf->pCurr;
            return BSStorageDefs::kNone;
        }
        return WriteImpl(1, &abValue);
    }
};
namespace GameScript
{
bool SaveObjectReferenceHandle(BSStorage& arStorage, const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle);
namespace
{
class DisableFunctor
{
public:
    virtual ~DisableFunctor();
    virtual void dv01();
    virtual void dv02();
    virtual bool SaveImpl(BSStorage& arStorage) const;
    char unk08[0x10];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > kTarget;
    bool bDisable;
};
// src: PC_PDB_2019 0x141400590
bool DisableFunctor::SaveImpl(BSStorage& arStorage) const
{
    if (SaveObjectReferenceHandle(arStorage, kTarget))
    {
        bool bValue = bDisable;
        if (!arStorage.WriteBool(bValue))
            return true;
    }
    return false;
}
}
}
}   // namespace f4m_141400590

// @f4 0x141400630
namespace f4m_141400630 {
class NiRefObject {
public:
    virtual void DeleteThis(uint32_t flags);

    volatile long refCount;
};

// A counted pointer.  src: modding community (NiPointer)
class NiObjectPointer {
public:
    NiObjectPointer& operator=(NiRefObject* incoming) {
        NiRefObject* old = object;
        if (incoming != old) {
            if (incoming) {
                _InterlockedIncrement(&incoming->refCount);
            }
            object = incoming;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis(1);
            }
        }
        return *this;
    }

    NiRefObject* object;
};

class ValueReader {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual int32_t ReadByte(uint32_t count, uint8_t* value);
};

struct GameManager {
    uint8_t unk00[0xb0];
    NiRefObject* defaultObject;
};

extern GameManager* DAT_1458d3308;
extern void* DAT_145b5b6d8;
bool FUN_14135ba10(ValueReader* reader, void* id, void* context);

struct ByteSetting {
    bool FUN_141400630(ValueReader* reader, void* unused, void* context);

    uint8_t unk00[0x10];
    void* defaults;
    uint32_t id;
    uint8_t value;
    uint8_t unk1d[3];
    NiObjectPointer object;
};

// Loads the byte value (0 when it cannot be read) and resets the object and defaults; true when loaded.
bool ByteSetting::FUN_141400630(ValueReader* reader, void* unused, void* context) {
    uint8_t loadedValue = 0;
    bool loaded;
    uint8_t read;
    if (FUN_14135ba10(reader, &id, context) && reader->ReadByte(1, &read) == 0) {
        loadedValue = read;
        loaded = true;
    } else {
        loaded = false;
    }
    value = loadedValue;
    object = DAT_1458d3308->defaultObject;
    defaults = DAT_145b5b6d8;
    return loaded;
}
}   // namespace f4m_141400630

// @f4 0x141400860
namespace f4m_141400860 {
// FUN_141400860: GameScript DeleteFunctor, virtual function slot 5: hands the functor's
// target list to the given object.

struct FunctorTargets
{
    void* data;
};

struct FunctorReceiver
{
    void FUN_14135b960(FunctorTargets* a_targets);
};

struct DeleteFunctorBody
{
    void FUN_141400860(FunctorReceiver* a_receiver);

    unsigned char pad00[0x10];
    FunctorTargets targets;
};

void DeleteFunctorBody::FUN_141400860(FunctorReceiver* a_receiver)
{
    a_receiver->FUN_14135b960(&targets);
}
}   // namespace f4m_141400860

// @f4 0x141400880
namespace f4m_141400880 {
// src: PC_PDB_2019 0x141400880

class BSStorage;
class TESObjectREFR;

template <int A, int B>
class BSUntypedPointerHandle;

template <class T, class U = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    unsigned int m_handle;
};

namespace GameScript {
    bool LoadObjectReferenceHandle(
        const BSStorage& aStorage,
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& handle,
        bool& arDataValid
    );
}

class IVirtualMachine
{
public:
    volatile long m_refCount;
    virtual ~IVirtualMachine();
};

template <class T>
class BSTSmartPointer
{
public:
    T* m_ptr;

    BSTSmartPointer() : m_ptr(0) {}

    BSTSmartPointer& operator=(const BSTSmartPointer& a_rhs)
    {
        T* old = m_ptr;
        T* new_ptr = a_rhs.m_ptr;
        if (new_ptr != old)
        {
            if (new_ptr)
            {
                _InterlockedIncrement(&new_ptr->m_refCount);
            }
            m_ptr = new_ptr;
            if (old)
            {
                if (_InterlockedDecrement(&old->m_refCount) == 0)
                {
                    delete old;
                }
            }
        }
        return *this;
    }
};

struct GameVM
{
    char pad[0xb0];
    BSTSmartPointer<IVirtualMachine> m_virtualMachine;
};

extern GameVM* DAT_1458d3308;

namespace GameScript {
    namespace {
        class DeleteFunctor
        {
        public:
            virtual ~DeleteFunctor();
            char pad_08[8];
            BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > m_refHandle;
            BSTSmartPointer<IVirtualMachine> m_virtualMachine;

            virtual bool LoadImpl(const BSStorage& aStorage, unsigned int, bool& arDataValid);
        };
    }
}

bool GameScript::DeleteFunctor::LoadImpl(const BSStorage& aStorage, unsigned int, bool& arDataValid)
{
    bool ret = GameScript::LoadObjectReferenceHandle(aStorage, m_refHandle, arDataValid);
    m_virtualMachine = DAT_1458d3308->m_virtualMachine;
    return ret;
}
}   // namespace f4m_141400880

// @f4 0x141400900
namespace f4m_141400900 {
// FUN_141400900 — GameScript::`anonymous namespace'::SetPositionFunctor, virtual slot 7 (src: RTTI).

extern "C" {
    void* FUN_14040f290(void* a1);
    void FUN_1413fe7e0(void* a1, uint32_t* a2, void* a3, void* a4, void* a5, void* a6);
    void FUN_142936bcc(void* a1);
    void FUN_1426f0fb0(void* a1, void* a2);

    extern uint32_t DAT_1438cce04;
    extern char DAT_142bd23c0;
}

union WordPair {
    uint64_t q;
    uint32_t d[2];
};

struct GlobalState {
    WordPair field0;
    uint64_t field8;
    uint32_t flags;
};
extern "C" GlobalState DAT_145a69250;

struct PositionInput {
    uint8_t pad[0xb8];
    void* fieldB8;
    uint8_t fieldC0[16];
};

struct FunctorState {
    uint8_t pad[0x20];
    uint8_t field20[16];
};

struct Result {
    WordPair field0;
    uint64_t field8;
};

Result* FUN_141400900(FunctorState* self, Result* out, PositionInput* input)
{
    uint32_t v = DAT_1438cce04;
    void* b8 = input->fieldB8;
    FUN_1413fe7e0(input, &v, b8, FUN_14040f290(input), &self->field20, &input->fieldC0);

    uint32_t flags = DAT_145a69250.flags;
    if ((flags & 1) == 0) {
        DAT_145a69250.field0.q = 0;
        DAT_145a69250.field0.d[0] = 0;
        DAT_145a69250.field8 = 0;
        DAT_145a69250.flags = flags | 1;
        FUN_142936bcc(&DAT_142bd23c0);
    }

    out->field0.q = 0;
    out->field0.d[0] = 0;
    out->field8 = 0;
    FUN_1426f0fb0(out, &DAT_145a69250);
    return out;
}
}   // namespace f4m_141400900

// @f4 0x1414009d0
namespace f4m_1414009d0 {
namespace BSStorageDefs
{
enum ErrorCode
{
    kSuccess = 0
};

// src: PC_PDB_2019 (BSStorageDefs::StreamBuffer)
struct StreamBuffer
{
    char* pStart;
    char* pEnd;
    char* pCurrent;
};
} // namespace BSStorageDefs

// src: PC_PDB_2019 (BSStorage)
class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiNumBytes, const void* apData);

    template <class T> BSStorageDefs::ErrorCode Write(const T& arValue)
    {
        if (UseStreamBuffer && upStreamBuffer)
        {
            BSStorageDefs::ErrorCode eResult = PrepareStreamBuffer(sizeof(T));
            if (eResult != BSStorageDefs::kSuccess)
                return eResult;
            BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer;
            const T kValue = arValue;
            char* pNext = pBuffer->pCurrent + sizeof(T);
            pBuffer->pCurrent = pNext;
            *reinterpret_cast<T*>(pNext - sizeof(T)) = kValue;
            return BSStorageDefs::kSuccess;
        }
        return Write(sizeof(T), &arValue);
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiNumBytes);

public:
    void* pUnknown08;
    BSStorageDefs::StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;
};

namespace GameScript
{
// Saves the target position of a scripted SetPosition.  src: PC_PDB_2019 (`anonymous namespace'::SetPositionFunctor)
class SetPositionFunctor
{
public:
    virtual ~SetPositionFunctor();
    virtual bool SaveImpl(BSStorage& arStorage) const;
    bool FUN_1413fede0(BSStorage& arStorage) const;

    unsigned __int64 uiTargetHandle;
    unsigned __int64 uiBaseHandle;
    unsigned __int64 uiBaseFlags;
    float fPositionX;
    float fPositionY;
    float fPositionZ;
};

// src: PC_PDB_2019 0x1414009d0
bool SetPositionFunctor::SaveImpl(BSStorage& arStorage) const
{
    bool bResult = false;
    if (FUN_1413fede0(arStorage))
    {
        float fValue = fPositionX;
        if (arStorage.Write(fValue) == BSStorageDefs::kSuccess)
        {
            fValue = fPositionY;
            if (arStorage.Write(fValue) == BSStorageDefs::kSuccess)
            {
                fValue = fPositionZ;
                if (arStorage.Write(fValue) == BSStorageDefs::kSuccess)
                    bResult = true;
            }
        }
    }
    return bResult;
}
} // namespace GameScript
}   // namespace f4m_1414009d0

// @f4 0x141400b40
namespace f4m_141400b40 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x10];
    Object4* m10;
    int m18;
    unsigned short m1c;
    unsigned char m1e;
    uint8_t pad1f[0x1];
    float m20;
    float m24;
    float m28;
};

struct Object2
{
    uint8_t pad0[0xb0];
    Object3* mb0;
};

struct Object3
{
    uint8_t pad0[0x8];
    int m8;
};

struct Object4
{
    virtual void* vf0(int);
    int m8;
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual int vf4(int, void*);
};

extern "C" Object2* DAT_1458d3308;
extern "C" unsigned char FUN_1413594c0(void*, void*, int);
extern "C" unsigned char FUN_1413fee80(void*, void*, int);

bool FUN_141400b40(Object* apArg1, Object5* apArg2, int apArg3)
{
    int tmp;
    float tmp2[4];
    unsigned char value9;
    if ((unsigned int)apArg3 >= 7)
    {
        value9 = FUN_1413fee80(apArg1, apArg2, apArg3);
    }
    else
    {
        tmp = 0;
        value9 = FUN_1413594c0(apArg2, &tmp, apArg3);
        apArg1->m1c = 0;
        (&apArg1->m18)[0] = tmp;
        Object3* newRef = DAT_1458d3308->mb0;
        Object4* oldRef = apArg1->m10;
        if (newRef != (Object3*)oldRef)
        {
            if (newRef != 0)
            {
                _InterlockedIncrement((long*)&newRef->m8);
            }
            apArg1->m10 = (Object4*)newRef;
            if (oldRef != 0)
            {
                long result3 = _InterlockedExchangeAdd((long*)&oldRef->m8, -1);
                if ((result3 - 1) == 0)
                {
                    oldRef->vf0(1);
                }
            }
        }
        apArg1->m1e = 0;
    }
    if (value9 != 0)
    {
        int result5 = apArg2->vf4(4, &tmp2[0]);
        if (result5 == 0)
        {
            apArg1->m20 = tmp2[0];
            int result6 = apArg2->vf4(4, &tmp2[2]);
            if (result6 == 0)
            {
                apArg1->m24 = tmp2[2];
                int result7 = apArg2->vf4(4, &tmp2[4]);
                if (result7 == 0)
                {
                    apArg1->m28 = tmp2[4];
                    return true;
                }
            }
        }
    }
    return false;
}
}   // namespace f4m_141400b40

// @f4 0x141400c70
namespace f4m_141400c70 {
extern unsigned char DAT_142bd23c0[];
extern int DAT_1438cce04;
extern unsigned char DAT_145a69250[];
extern __int64 DAT_145a69258;
extern int DAT_145a69260;
__int64 FUN_14040f290(__int64);
void FUN_1413fe7e0(__int64, __int64, __int64, __int64, __int64, __int64);
void FUN_1426f0fb0(__int64, __int64);
void FUN_142936bcc(__int64);

__int64 FUN_141400c70(__int64 value, __int64 obj, __int64 obj2)
{
    unsigned int value7;
    unsigned int value2 = DAT_1438cce04;
    __int64 value3 = *(__int64*)((char*)obj2 + 0xb8);
    __int64 value4 = value + 32;
    int value5 = value2;
    FUN_1413fe7e0(obj2, (__int64)&value5, value3, FUN_14040f290(obj2), obj2 + 208, value4);
    unsigned int value6 = DAT_145a69260;
    if (((unsigned char)value6 & 1) == 0) {
        value7 = value6 | 1;
        *(__int64*)DAT_145a69250 = 0;
        *(int*)DAT_145a69250 = 0;
        DAT_145a69258 = 0;
        DAT_145a69260 = value7;
        FUN_142936bcc((__int64)DAT_142bd23c0);
    }
    *(__int64*)obj = 0;
    *(int*)obj = 0;
    (&*(__int64*)((char*)obj + 8))[0] = 0;
    FUN_1426f0fb0(obj, (__int64)DAT_145a69250);
    return obj;
}
}   // namespace f4m_141400c70

// @f4 0x141400d40
namespace f4m_141400d40 {
namespace BSStorageDefs
{
enum ErrorCode
{
    kSuccess = 0
};

// src: PC_PDB_2019 (BSStorageDefs::StreamBuffer)
struct StreamBuffer
{
    char* pStart;
    char* pEnd;
    char* pCurrent;
};
} // namespace BSStorageDefs

// src: PC_PDB_2019 (BSStorage)
class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiNumBytes, const void* apData);

    template <class T> BSStorageDefs::ErrorCode Write(const T& arValue)
    {
        if (UseStreamBuffer && upStreamBuffer)
        {
            BSStorageDefs::ErrorCode eResult = PrepareStreamBuffer(sizeof(T));
            if (eResult != BSStorageDefs::kSuccess)
                return eResult;
            BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer;
            const T kValue = arValue;
            char* pNext = pBuffer->pCurrent + sizeof(T);
            pBuffer->pCurrent = pNext;
            *reinterpret_cast<T*>(pNext - sizeof(T)) = kValue;
            return BSStorageDefs::kSuccess;
        }
        return Write(sizeof(T), &arValue);
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiNumBytes);

public:
    void* pUnknown08;
    BSStorageDefs::StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;
};

namespace GameScript
{
// Saves the target angle of a scripted SetAngle.  src: PC_PDB_2019 (`anonymous namespace'::SetAngleFunctor)
class SetAngleFunctor
{
public:
    virtual ~SetAngleFunctor();
    virtual bool SaveImpl(BSStorage& arStorage) const;
    bool FUN_1413fede0(BSStorage& arStorage) const;

    unsigned __int64 uiTargetHandle;
    unsigned __int64 uiBaseHandle;
    unsigned __int64 uiBaseFlags;
    float fAngleX;
    float fAngleY;
    float fAngleZ;
};

// src: PC_PDB_2019 0x141400d40
bool SetAngleFunctor::SaveImpl(BSStorage& arStorage) const
{
    bool bResult = false;
    if (FUN_1413fede0(arStorage))
    {
        float fValue = fAngleX;
        if (arStorage.Write(fValue) == BSStorageDefs::kSuccess)
        {
            fValue = fAngleY;
            if (arStorage.Write(fValue) == BSStorageDefs::kSuccess)
            {
                fValue = fAngleZ;
                if (arStorage.Write(fValue) == BSStorageDefs::kSuccess)
                    bResult = true;
            }
        }
    }
    return bResult;
}
} // namespace GameScript
}   // namespace f4m_141400d40

// @f4 0x141400eb0
namespace f4m_141400eb0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x10];
    Object4* m10;
    int m18;
    unsigned short m1c;
    unsigned char m1e;
    uint8_t pad1f[0x1];
    float m20;
    float m24;
    float m28;
};

struct Object2
{
    uint8_t pad0[0xb0];
    Object3* mb0;
};

struct Object3
{
    uint8_t pad0[0x8];
    int m8;
};

struct Object4
{
    virtual void* vf0(int);
    int m8;
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual int vf4(int, void*);
};

extern "C" Object2* DAT_1458d3308;
extern "C" unsigned char FUN_1413594c0(void*, void*, int);
extern "C" unsigned char FUN_1413fee80(void*, void*, int);

bool FUN_141400eb0(Object* apArg1, Object5* apArg2, int apArg3)
{
    int tmp;
    float tmp2[4];
    unsigned char value9;
    if ((unsigned int)apArg3 >= 7)
    {
        value9 = FUN_1413fee80(apArg1, apArg2, apArg3);
    }
    else
    {
        tmp = 0;
        value9 = FUN_1413594c0(apArg2, &tmp, apArg3);
        apArg1->m1c = 0;
        (&apArg1->m18)[0] = tmp;
        Object3* newRef = DAT_1458d3308->mb0;
        Object4* oldRef = apArg1->m10;
        if (newRef != (Object3*)oldRef)
        {
            if (newRef != 0)
            {
                _InterlockedIncrement((long*)&newRef->m8);
            }
            apArg1->m10 = (Object4*)newRef;
            if (oldRef != 0)
            {
                long result3 = _InterlockedExchangeAdd((long*)&oldRef->m8, -1);
                if ((result3 - 1) == 0)
                {
                    oldRef->vf0(1);
                }
            }
        }
        apArg1->m1e = 0;
    }
    if (value9 != 0)
    {
        int result5 = apArg2->vf4(4, &tmp2[0]);
        if (result5 == 0)
        {
            apArg1->m20 = tmp2[0];
            int result6 = apArg2->vf4(4, &tmp2[2]);
            if (result6 == 0)
            {
                apArg1->m24 = tmp2[2];
                int result7 = apArg2->vf4(4, &tmp2[4]);
                if (result7 == 0)
                {
                    apArg1->m28 = tmp2[4];
                    return true;
                }
            }
        }
    }
    return false;
}
}   // namespace f4m_141400eb0
