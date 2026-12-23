// src/f4staging/f4blk_141350000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include <memory>

// @f4 0x1413580b0
namespace f4m_1413580b0 {
extern "C" void FUN_1413582e0(void* self);
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b58ea0(void* self);
extern "C" void* DAT_142d91318;
extern "C" void* DAT_142d912a8;

struct Cls_1413580b0 {
    void* vtable;
    uint8_t unk08[0x20];
    void* unk28;
    uint8_t unk30[0x10];
};

struct RefCounted_1413580b0 {
    uint8_t unk00[0xc];
    volatile long refCount;
};

extern "C" void FUN_1413580b0(Cls_1413580b0* self)
{
    self->vtable = &DAT_142d91318;
    FUN_1413582e0(self);
    FUN_141b41e60(&self->unk30);
    RefCounted_1413580b0* rc = static_cast<RefCounted_1413580b0*>(self->unk28);
    if (rc != nullptr) {
        long eax = rc->refCount;
        long edx;
        long r8d;
        do {
            edx = eax;
            r8d = eax - 0x1000;
            long prev = _InterlockedCompareExchange(&rc->refCount, r8d, eax);
            eax = prev;
        } while (eax != edx);
        if ((r8d & 0xfffff000) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rc, 1);
        }
    }
    self->vtable = &DAT_142d912a8;
    FUN_141b58ea0(self);
}
}   // namespace f4m_1413580b0

// @f4 0x1413583f0
namespace f4m_1413583f0 {
struct Info_1413583f0
{
    uint8_t  unk00[8];
    uint32_t count; // 0x08
};

struct Object_1413583f0
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual bool IsLoaded(); // slot 9
    virtual bool IsReady();  // slot 10

    bool FUN_1413583f0();

    uint8_t         pad08[0x18];
    uint64_t        count; // 0x20
    Info_1413583f0* info;  // 0x28
};

bool Object_1413583f0::FUN_1413583f0()
{
    return !IsLoaded() || !IsReady() || count == info->count;
}
}   // namespace f4m_1413583f0

// @f4 0x141358440
namespace f4m_141358440 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_141358440(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    uint8_t result2 = (*reinterpret_cast<uint8_t (***)(char*)>(arg0))[9](arg0);
    if (result2 != 0) {
        char* value3 = *reinterpret_cast<char**>(arg0);
        uint8_t result4 = (*reinterpret_cast<uint8_t (***)(char*)>(arg0))[10](arg0);
        if (result4 != 0) {
            char* value5 = *reinterpret_cast<char**>((arg0 + 0x28));
            uint32_t value6 = *reinterpret_cast<uint32_t*>((value5 + 0x8));
            return value6;
        }
        return 0;
    }
    return 0;
}
}   // namespace f4m_141358440

// @f4 0x141358480
namespace f4m_141358480 {
class DispatchInterface141358480_c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface141358480_19 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_141358480(uint64_t arg1)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface141358480_c*>(arg1)->Invoke();
    if (!(static_cast<uint8_t>(callResult1) == 0)) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t callResult2 = reinterpret_cast<DispatchInterface141358480_19*>(arg1)->Invoke();
        if (!(static_cast<uint8_t>(callResult2) == 0)) {
            const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
            return value5;
        }
        return (callResult2 | 0xffffffffffffffffULL);
    }
    return (callResult1 | 0xffffffffffffffffULL);
}
}   // namespace f4m_141358480

// @f4 0x1413584c0
namespace f4m_1413584c0 {
namespace BSStorageDefs {
    enum ErrorCode {
        kErrorCode_None = 0,
        kErrorCode_InvalidState = 1
    };

    enum SeekMode {
        kSeekMode_Set = 0,
        kSeekMode_Cur = 1,
        kSeekMode_End = 2
    };
}

namespace BSResource {
    enum ErrorCode {
        kNone = 0
    };

    enum SeekMode {
        kSeekSet = 0,
        kSeekCur = 1,
        kSeekEnd = 2
    };

    class Stream {
    public:
        virtual ~Stream();
        virtual void vfunc1();
        virtual void vfunc2();
        virtual void vfunc3();
        virtual void vfunc4();
        virtual void vfunc5();
        virtual void vfunc6();
        virtual void vfunc7();
        virtual void vfunc8();
        virtual ErrorCode DoSeek(__int64 aiOffset, SeekMode aeMode, unsigned __int64& arNewPos) const;
    };
}

namespace BSScript {
    class IStore {
    public:
        virtual ~IStore();
        virtual void vfunc1();
        virtual void vfunc2();
        virtual BSStorageDefs::ErrorCode Seek(__int64 aiOffset, BSStorageDefs::SeekMode aeSeekMode) const = 0;
        virtual void vfunc4();
        virtual void vfunc5();
        virtual void vfunc6();
        virtual void vfunc7();
        virtual void vfunc8();
        virtual bool IsOpen() const;
        virtual bool IsGood() const;
        virtual bool HasError() const;

        uint8_t pad08[0x18];
    };
}

namespace GameScript {
    class Store : public BSScript::IStore {
    public:
        virtual BSStorageDefs::ErrorCode Seek(__int64 aiOffset, BSStorageDefs::SeekMode aeSeekMode) const;

        mutable unsigned __int64 ulCurPos;
        BSResource::Stream* spStream;
        const char* sResourceName;
        bool bOpen;
        bool bGood;
    };
}

// src: PC_PDB_2019 0x1413584c0
BSStorageDefs::ErrorCode GameScript::Store::Seek(__int64 aiOffset, BSStorageDefs::SeekMode aeSeekMode) const {
    BSStorageDefs::ErrorCode eResult = BSStorageDefs::kErrorCode_InvalidState;
    if (IsOpen() && IsGood() && !HasError()) {
        BSResource::SeekMode eMode = BSResource::kSeekCur;
        switch (aeSeekMode) {
        case BSStorageDefs::kSeekMode_Set:
            eMode = BSResource::kSeekSet;
            break;
        case BSStorageDefs::kSeekMode_End:
            eMode = BSResource::kSeekEnd;
            break;
        default:
            break;
        }
        if (spStream->DoSeek(aiOffset, eMode, ulCurPos) == BSResource::kNone) {
            eResult = BSStorageDefs::kErrorCode_None;
        }
    }
    return eResult;
}
}   // namespace f4m_1413584c0

// @f4 0x141358560
namespace f4m_141358560 {
// src: PDB 1.10.155 GameScript::Store::Read
// FUN_141358560: GameScript::Store::Read (virtual function slot 4)

void FUN_142936d38(void* dst, int val, size_t count);

namespace BSStorageDefs {
    enum ErrorCode : int {
        NONE = 0,
        PARAM_ERROR = 1,
        NOTSUPPORTED = 2
    };
    enum SeekMode : int {
        BEGIN = 0,
        CUR = 1,
        END = 2
    };
}

namespace BSResource {
    struct Stream {
        virtual ~Stream() = 0;
        virtual int DoOpen() = 0;
        virtual void DoClose() = 0;
        virtual uint64_t DoGetKey() = 0;
        virtual int DoGetInfo(void*) = 0;
        virtual void DoClone(void*) = 0;
        virtual int DoRead(void* pBuffer, uint64_t uiNumBytes, uint64_t* puiBytesRead) = 0;

        uint32_t uiTotalSize; // +0x08
        uint32_t uiFlags;     // +0x0C
    };
}

namespace GameScript {
    struct Store {
        virtual ~Store() = 0;                                                               // slot 0
        virtual size_t GetSize() = 0;                                                       // slot 1
        virtual size_t GetPosition() = 0;                                                   // slot 2
        virtual BSStorageDefs::ErrorCode Seek(int64_t, BSStorageDefs::SeekMode) = 0;        // slot 3
        virtual BSStorageDefs::ErrorCode FUN_141358560(size_t auiNumBytes, uint8_t *aucBytes); // slot 4 // src: PDB 1.10.155
        virtual BSStorageDefs::ErrorCode Write(size_t, const uint8_t *) = 0;                // slot 5
        virtual bool Open(const char *) = 0;                                                // slot 6
        virtual void Close() = 0;                                                           // slot 7
        virtual const void* StoreName() = 0;                                                // slot 8
        virtual bool GetIsOpen() = 0;                                                       // slot 9
        virtual bool GetIsGood() = 0;                                                       // slot 10
        virtual bool GetIsEOS() = 0;                                                        // slot 11

        char pad08[0x18];                  // +0x08 (BSStorage)
        uint64_t ulCurPos;                 // +0x20
        BSResource::Stream* spStream;      // +0x28
        void* sResourceName;               // +0x30
        bool bOpen;                        // +0x38
        bool bGood;                        // +0x39
    };
}

BSStorageDefs::ErrorCode GameScript::Store::FUN_141358560(size_t auiNumBytes, uint8_t *aucBytes) {
    if (auiNumBytes != 0) {
        FUN_142936d38(aucBytes, 0, auiNumBytes);
        BSStorageDefs::ErrorCode error = (BSStorageDefs::ErrorCode)(this->GetIsEOS() != 0);
        if (error == BSStorageDefs::NONE) {
            size_t bytesReadTotal = 0;
            do {
                BSResource::Stream* stream = this->spStream;
                uint64_t bytesRead = 0;
                if ((stream->uiFlags & 1) != 0 || stream->DoRead(&aucBytes[bytesReadTotal], auiNumBytes, &bytesRead) != 0) {
                    this->bGood = false;
                }
                this->ulCurPos += bytesRead;
                bytesReadTotal += bytesRead;
                auiNumBytes -= bytesRead;
            } while (auiNumBytes != 0 && !this->GetIsEOS());

            if (!this->GetIsGood() || auiNumBytes != 0) {
                return (BSStorageDefs::ErrorCode)1;
            }
            return BSStorageDefs::NONE;
        }
        return error;
    }
    return BSStorageDefs::NONE;
}
}   // namespace f4m_141358560

// @f4 0x141358650
namespace f4m_141358650 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class ScrapHeap {
public:
    void* Allocate(size_t a_size, size_t a_alignment);
    void Deallocate(void* a_mem);
};

class MemoryManager {
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);

public:
    static MemoryManager& GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    ScrapHeap* GetThreadScrapHeap();
};

class BSFixedString {
public:
    BSFixedString& operator=(const char* apString);
    void* pData;
};

namespace BSResource {
    unsigned int QPathSeparator();
}

namespace GameScript {
    namespace {
        // src: PC_PDB_2019 0x141358650
        void ConvertObjNameToPath(const char* asObjName, BSFixedString& arsObjPath) {
            const char* colon = strchr(asObjName, ':');
            if (colon) {
                const uint32_t len = static_cast<uint32_t>(strlen(asObjName));
                char* buf = static_cast<char*>(MemoryManager::GetSingleton().GetThreadScrapHeap()->Allocate(len + 1, 8));
                strcpy_s(buf, len + 1, asObjName);
                for (char* p = buf + (colon - asObjName); p; p = strchr(p, ':')) {
                    *p = static_cast<char>(BSResource::QPathSeparator());
                }
                arsObjPath = buf;
                MemoryManager::GetSingleton().GetThreadScrapHeap()->Deallocate(buf);
            } else {
                arsObjPath = asObjName;
            }
        }
    }
}
}   // namespace f4m_141358650

// @f4 0x141358990
namespace f4m_141358990 {
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char*, const char*);

void FUN_141b41ca0(void*);
void FUN_141358790(void*, void*);
const char* FUN_141b41fe0(void*);
void FUN_141b41e60(void*);

struct RefObject {
    void** vtbl;
    uint32_t pad;
};

void FUN_141358990(void* self, void* other)
{
    uint64_t name;
    RefObject* out;
    FUN_141b41ca0(&name);
    FUN_141358790(self, &name);
    if (_stricmp(FUN_141b41fe0(&name), "ScriptArchiveOrder") != 0)
    {
        out = 0;
        (*(void(***)(void*, void*, RefObject**))other)[8](other, &name, &out);
        RefObject* obj = out;
        if (obj)
        {
            if (_InterlockedDecrement((long*)((uint8_t*)obj + 8)) == 0)
            {
                ((void(*)(RefObject*, int))obj->vtbl[0])(obj, 1);
            }
        }
    }
    FUN_141b41e60(&name);
}
}   // namespace f4m_141358990

// @f4 0x141358a20
namespace f4m_141358a20 {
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

extern char DAT_142d8dce0;
void FUN_14270a120(MessageObject* object);
void FUN_141b41ca0(StringHandle* handle);
void FUN_141b41e60(StringHandle* handle);
void FUN_14270a140(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void FUN_141358a20(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142d8dce0;
    message.text = text;
    FUN_141b41ca0(&message.name);
    target->Report(&message, flags);
    FUN_141b41e60(&message.name);
    FUN_14270a140(&message);
}
}   // namespace f4m_141358a20

// @f4 0x141358ab0
namespace f4m_141358ab0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_141b58ea0(void* object);

namespace BSScript
{
// src: RTTI (BSScript::IStore, vtable slot 0 is its scalar deleting destructor)
	class IStore
	{
	public:
		virtual ~IStore() { FUN_141b58ea0(this); }

		void* FUN_141358ab0(unsigned int flags);
	};

	void* IStore::FUN_141358ab0(unsigned int flags)
	{
		this->IStore::~IStore();
		if (flags & 1) {
			if (DAT_1438cce00 != 2)
				FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
			FUN_141b0f2e0(&DAT_1438cc980, this, false);
		}
		return this;
	}
}
}   // namespace f4m_141358ab0

// @f4 0x141358b10
namespace f4m_141358b10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1413580b0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141358b10(void* apArg1, int apArg2)
{
    FUN_1413580b0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141358b10

// @f4 0x141358b70
namespace f4m_141358b70 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t unk38;
    uint8_t unk39;
};

unsigned int FUN_141358b70(UnkObject* self) {
    return self->unk39;
}
}   // namespace f4m_141358b70

// @f4 0x141358b80
namespace f4m_141358b80 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t unk38;
};

unsigned int FUN_141358b80(UnkObject* self) {
    return self->unk38;
}
}   // namespace f4m_141358b80

// @f4 0x141358b90
namespace f4m_141358b90 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* FUN_141358b90(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_141358b90

// @f4 0x141358ba0
namespace f4m_141358ba0 {
// Returns the fixed value 0x2; what the value means is not known yet.
int FUN_141358ba0()
{
    return 0x2;
}
}   // namespace f4m_141358ba0

// @f4 0x141358bb0
namespace f4m_141358bb0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_141358bb0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_141358bb0

// @f4 0x141358bd0
namespace f4m_141358bd0 {
void FUN_141b45660();

typedef void (*BoolType)();

static inline BoolType ToBool(void* const* handle)
{
    return *handle == 0 ? 0 : &FUN_141b45660;
}

bool FUN_141358bd0(void*** self, void** other)
{
    if (ToBool(other) == ToBool(self[0])) {
        *self[1] = other;
    }
    return *self[1] == 0;
}
}   // namespace f4m_141358bd0

// @f4 0x141358c10
namespace f4m_141358c10 {
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 FUN_141358c10(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace f4m_141358c10

// @f4 0x141358c30
namespace f4m_141358c30 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_141358c30(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_141358c30

// @f4 0x141358c40
namespace f4m_141358c40 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141358c40(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141358c40

// @f4 0x141358c90
namespace f4m_141358c90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141358c90(void* context, ManagedObject* const& object)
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
}   // namespace f4m_141358c90

// @f4 0x141358ce0
namespace f4m_141358ce0 {
// An object visited by FUN_141358ce0; slot 6 is the action applied to it.
struct VisitedObject141358ce0 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Apply();
};

// Visitor callback: apply slot 6 to `object` when there is one; always continue (returns 1).
int32_t FUN_141358ce0(void* context, VisitedObject141358ce0* object)
{
    if (object != NULL)
    {
        object->Apply();
    }
    return 1;
}
}   // namespace f4m_141358ce0

// @f4 0x141358d10
namespace f4m_141358d10 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_141358d10(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_141358d10

// @f4 0x141358d40
namespace f4m_141358d40 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }
inline long AtomicIncrement(volatile long* v) { long count = _InterlockedIncrement(v); return count; }

namespace BSStorageDefs {
enum ErrorCode { kNone = 0 };
}

struct StreamBuffer_141358d40
{
    uint64_t base;              // 0x00
    uint64_t start;             // 0x08
    uint32_t* cursor;           // 0x10
};

class BSStorage
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual BSStorageDefs::ErrorCode Write(uint64_t size, const void* data);   // 0x28

    template <class T>
    BSStorageDefs::ErrorCode Write(T akValue)
    {
        BSStorageDefs::ErrorCode error;
        if (UseStreamBuffer && upStreamBuffer)
        {
            error = PrepareStreamBuffer(sizeof(T));
            if (error == BSStorageDefs::kNone)
            {
                StreamBuffer_141358d40* b = upStreamBuffer;
                *b->cursor = akValue;
                b->cursor += 1;
            }
        }
        else
        {
            error = Write(sizeof(T), &akValue);
        }
        return error;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(uint64_t size);

    char pad08[8];
    StreamBuffer_141358d40* upStreamBuffer;     // 0x10
    bool UseStreamBuffer;                       // 0x18
};

namespace BSScript {
class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
    volatile long uiRefCount;       // 0x08
};
}

class GameVM
{
public:
    char pad00[0xb0];
    BSScript::IVirtualMachine* pVM;     // 0xb0
};
extern GameVM* DAT_1458d3308;

namespace GameScript {

struct SuspendedScript
{
    bool Save(BSStorage& arkStorage) const;

    unsigned int uiStackID;                 // 0x00
    BSScript::IVirtualMachine* pVM;         // 0x08
};

// src: PC_PDB_2019 0x141358d40
bool SuspendedScript::Save(BSStorage& arkStorage) const
{
    BSScript::IVirtualMachine* vm = 0;
    BSScript::IVirtualMachine* src = DAT_1458d3308->pVM;
    if (src)
    {
        vm = src;
        AtomicIncrement(&vm->uiRefCount);
    }
    bool result;
    if (vm == pVM)
    {
        if (arkStorage.Write(uiStackID) == BSStorageDefs::kNone)
            result = true;
        else
            result = false;
    }
    else
    {
        result = false;
    }
    if (vm && AtomicDecrement(&vm->uiRefCount) == 0)
        delete vm;
    return result;
}

}
}   // namespace f4m_141358d40

// @f4 0x141358e00
namespace f4m_141358e00 {
extern "C" void* DAT_1458d3308;

struct RefCounted_141358e00 {
    void** vtable;
    volatile long refCount;
};

struct Cls_141358e00 {
    uint32_t unk00;
    RefCounted_141358e00* unk08;
};

struct Vtbl_141358e00 {
    void* unk00[4];
    int (*unk20)(void* self, int a, void* out);
};

extern "C" bool FUN_141358e00(Cls_141358e00* self, void* arg)
{
    void* rax = DAT_1458d3308;
    RefCounted_141358e00* rcx = self->unk08;
    RefCounted_141358e00* r8 = *reinterpret_cast<RefCounted_141358e00**>(
        reinterpret_cast<uint8_t*>(rax) + 0xb0);
    if (r8 != rcx) {
        if (r8 != nullptr) {
            _InterlockedIncrement(&r8->refCount);
        }
        self->unk08 = r8;
        if (rcx != nullptr) {
            if (_InterlockedDecrement(&rcx->refCount) == 0) {
                reinterpret_cast<void(*)(void*, int)>(rcx->vtable[0])(rcx, 1);
            }
        }
    }
    Vtbl_141358e00* vtbl = *reinterpret_cast<Vtbl_141358e00**>(arg);
    uint32_t out;
    int edx = vtbl->unk20(arg, 4, &out);
    if (edx == 0) {
        self->unk00 = out;
    }
    return edx == 0;
}
}   // namespace f4m_141358e00

// @f4 0x141358e80
namespace f4m_141358e80 {
namespace BSStorageDefs
{
	enum ErrorCode
	{
		kSuccess = 0
	};

	struct StreamBuffer
	{
		char* pBegin;
		char* pEnd;
		char* pCurrent;
	};
}

class BSStorage
{
public:
	virtual ~BSStorage();
	virtual void V01();
	virtual void V02();
	virtual void V03();
	virtual void V04();
	virtual BSStorageDefs::ErrorCode Write(size_t aNumBytes, const void* apData);

	template <class T> __forceinline bool WriteData(T aData)
	{
		BSStorageDefs::ErrorCode e;
		if (UseStreamBuffer && upStreamBuffer)
		{
			e = PrepareStreamBuffer(sizeof(T));
			if (e == BSStorageDefs::kSuccess)
			{
				BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer.get();
				*(T*)pBuffer->pCurrent = aData;
				pBuffer->pCurrent += sizeof(T);
			}
		}
		else
			e = Write(sizeof(T), &aData);
		return e == BSStorageDefs::kSuccess;
	}

protected:
	BSStorageDefs::ErrorCode PrepareStreamBuffer(size_t aNumBytes);

	unsigned int uiRefCount;
	std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;
	bool UseStreamBuffer;
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase
{
public:
	unsigned int size() const { return BSTArrayBase::size; }
	T* data() const { return (T*)A::data; }
};

namespace GameScript
{
	struct SuspendedScript
	{
		bool Save(BSStorage& arStorage) const;
		char pad[0x10];
	};

	struct It
	{
		const SuspendedScript* p;
		It(const SuspendedScript* a) : p(a) {}
		bool operator!=(const It& o) const { return p != o.p; }
		void operator++() { ++p; }
		const SuspendedScript& operator*() const { return *p; }
	};

	// src: PC_PDB_2019 0x141358e80
	bool SaveSuspendedScriptArray(BSStorage& arkStorage, BSTArray<GameScript::SuspendedScript,BSTArrayHeapAllocator> const& akSuspendedScripts)
	{
		bool bResult = arkStorage.WriteData(akSuspendedScripts.size());
		if (bResult)
		{
			bool bOk = true;
			unsigned int n = akSuspendedScripts.size();
			const SuspendedScript* b = !n ? 0 : akSuspendedScripts.data();
			const SuspendedScript* e = !n ? 0 : akSuspendedScripts.data() + n;
			if (b != e)
			{
				bOk = true;
				do
				{
					if (!b->Save(arkStorage))
					{
						bOk = false;
						break;
					}
					++b;
				} while (b != e);
			}
			bResult = bOk;
		}
		return bResult;
	}
}
}   // namespace f4m_141358e80
