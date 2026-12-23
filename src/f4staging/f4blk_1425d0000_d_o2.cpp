// src/f4staging/f4blk_1425d0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <utility>
#include "MemoryManager.h"
#include <xmemory>

// @f4 0x1425dd070
namespace f4m_1425dd070 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143049658[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1425dd070(void** self, uint32_t flags) {
    *self = DAT_143049658;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425dd070

// @f4 0x1425dd0c0
namespace f4m_1425dd0c0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14303b8f8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1425dd0c0(void** self, uint32_t flags) {
    *self = DAT_14303b8f8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425dd0c0

// @f4 0x1425dd110
namespace f4m_1425dd110 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143049658[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1425dd110(void** self, uint32_t flags) {
    *self = DAT_143049658;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425dd110

// @f4 0x1425dd160
namespace f4m_1425dd160 {
// src: PC_PDB_2019 0x1425dd160

namespace bnet
{
    template <typename T>
    class UniquePtr
    {
    public:
        T* ptr;
        void (*deleter)(void*);

        template <typename U>
        UniquePtr(UniquePtr<U>&& o) : ptr(o.ptr), deleter(o.deleter)
        {
            o.ptr = nullptr;
            o.deleter = nullptr;
        }

        ~UniquePtr()
        {
            if (deleter) {
                deleter(ptr);
            }
        }
    };

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
        virtual void V1();
        virtual void V2();
        virtual UniquePtr<BaseCallback> BaseClone() const;
    };
}

class Callback_1425dd160 : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback_1425dd160> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback_1425dd160::BaseClone() const
{
    return Clone();
}
}   // namespace f4m_1425dd160

// @f4 0x1425dd1d0
namespace f4m_1425dd1d0 {
// src: PC_PDB_2019 0x1425dd1d0

namespace bnet
{
    template <typename T>
    class UniquePtr
    {
    public:
        T* ptr;
        void (*deleter)(void*);

        template <typename U>
        UniquePtr(UniquePtr<U>&& o) : ptr(o.ptr), deleter(o.deleter)
        {
            o.ptr = nullptr;
            o.deleter = nullptr;
        }

        ~UniquePtr()
        {
            if (deleter) {
                deleter(ptr);
            }
        }
    };

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
        virtual void V1();
        virtual void V2();
        virtual UniquePtr<BaseCallback> BaseClone() const;
    };
}

class Callback_1425dd1d0 : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback_1425dd1d0> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback_1425dd1d0::BaseClone() const
{
    return Clone();
}
}   // namespace f4m_1425dd1d0

// @f4 0x1425dd240
namespace f4m_1425dd240 {
extern "C" {
    extern const char DAT_143038710[];
    extern const char DAT_143038768[];
    extern const char DAT_143038780[];
    bool FUN_14259b540(const char* cond, const char* file, const char* func, int line);
}

struct CallbackMove_1425dd240 {
    void* m_ctx;
    void (*m_fn)(void*);

    CallbackMove_1425dd240() : m_ctx(0), m_fn(0) {}
    void Take(void*& ctx, void (*&fn)(void*)) {
        void (*tmp_fn)(void*) = fn;
        fn = 0;
        m_fn = tmp_fn;
        void* tmp_ctx = ctx;
        ctx = 0;
        m_ctx = tmp_ctx;
    }
    ~CallbackMove_1425dd240() {
        if (m_fn) {
            m_fn(0);
        }
    }
};

struct CallbackBind_1425dd240 {
    void* vftable;
    long long m_id;
    unsigned char m_called;
    char unk11[7];
    void* m_ctx;
    void (*m_fn)(void*);
    void* m_arg28;
    char m_arg30[0x428];
    void* m_target;
    void (*m_invoke)(void* target, long long id, void* cb, void* arg28, void* arg30);

    void Call();
};

// src: PC_PDB_2019 0x1425dd240
void CallbackBind_1425dd240::Call() {
    bool valid = (m_id != -1);
    if (!valid && FUN_14259b540(DAT_143038780, DAT_143038768, DAT_143038710, 0x3c)) {
        __debugbreak();
    }
    void* a28 = m_arg28;
    if (!m_called) {
        CallbackMove_1425dd240 tmp;
        tmp.Take(m_ctx, m_fn);
        if (tmp.m_fn) {
            tmp.m_fn(tmp.m_ctx);
        }
    }
    m_invoke(m_target, m_id, &m_ctx, a28, m_arg30);
}
}   // namespace f4m_1425dd240

// @f4 0x1425dd300
namespace f4m_1425dd300 {
extern "C" {
    extern const char DAT_143038710[];
    extern const char DAT_143038768[];
    extern const char DAT_143038780[];
    bool FUN_14259b540(const char* cond, const char* file, const char* func, int line);
}

struct CallbackMove_1425dd300 {
    void* m_ctx;
    void (*m_fn)(void*);

    CallbackMove_1425dd300() : m_ctx(0), m_fn(0) {}
    void Take(void*& ctx, void (*&fn)(void*)) {
        void (*tmp_fn)(void*) = fn;
        fn = 0;
        m_fn = tmp_fn;
        void* tmp_ctx = ctx;
        ctx = 0;
        m_ctx = tmp_ctx;
    }
    ~CallbackMove_1425dd300() {
        if (m_fn) {
            m_fn(0);
        }
    }
};

struct CallbackBind_1425dd300 {
    void* vftable;
    long long m_id;
    unsigned char m_called;
    char unk11[7];
    void* m_ctx;
    void (*m_fn)(void*);
    void* m_arg28;
    char m_arg30[0x428];
    void* m_target;
    void (*m_invoke)(void* target, long long id, void* cb, void* arg28, void* arg30);

    void Call();
};

// src: PC_PDB_2019 0x1425dd300
void CallbackBind_1425dd300::Call() {
    bool valid = (m_id != -1);
    if (!valid && FUN_14259b540(DAT_143038780, DAT_143038768, DAT_143038710, 0x3c)) {
        __debugbreak();
    }
    void* a28 = m_arg28;
    if (!m_called) {
        CallbackMove_1425dd300 tmp;
        tmp.Take(m_ctx, m_fn);
        if (tmp.m_fn) {
            tmp.m_fn(tmp.m_ctx);
        }
    }
    m_invoke(m_target, m_id, &m_ctx, a28, m_arg30);
}
}   // namespace f4m_1425dd300

// @f4 0x1425dd3c0
namespace f4m_1425dd3c0 {
class CallbackBind_1425dd3c0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425dca40
{
public:
    ~FUN_1425dca40();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1425dd3c0Ptr
{
public:
    ~CallbackBind_1425dd3c0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1425dd3c0* m_ptr;
    void (*m_deleter)(CallbackBind_1425dd3c0*);
};

CallbackBind_1425dd3c0Ptr FUN_1425daf80(const CallbackBind_1425dd3c0& source);
FUN_1425dca40 FUN_1425db690(CallbackBind_1425dd3c0Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1425dd3c0.
class CallbackBind_1425dd3c0
{
public:
    virtual FUN_1425dca40 Clone() const;
};

// src: PC_PDB_2019 0x1425dd3c0
FUN_1425dca40 CallbackBind_1425dd3c0::Clone() const
{
    return FUN_1425db690(FUN_1425daf80(*this));
}
}   // namespace f4m_1425dd3c0

// @f4 0x1425dd420
namespace f4m_1425dd420 {
class CallbackBind_1425dd420;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425dca80
{
public:
    ~FUN_1425dca80();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1425dd420Ptr
{
public:
    ~CallbackBind_1425dd420Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1425dd420* m_ptr;
    void (*m_deleter)(CallbackBind_1425dd420*);
};

CallbackBind_1425dd420Ptr FUN_1425db0b0(const CallbackBind_1425dd420& source);
FUN_1425dca80 FUN_1425db6f0(CallbackBind_1425dd420Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1425dd420.
class CallbackBind_1425dd420
{
public:
    virtual FUN_1425dca80 Clone() const;
};

// src: PC_PDB_2019 0x1425dd420
FUN_1425dca80 CallbackBind_1425dd420::Clone() const
{
    return FUN_1425db6f0(FUN_1425db0b0(*this));
}
}   // namespace f4m_1425dd420

// @f4 0x1425dd4a0
namespace f4m_1425dd4a0 {
// The block whose pointer field at offset 0x28 this accessor reads.
struct OwnedBlockP {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
};

// Returns the pointer stored at offset 0x28 of the block.
void* FUN_1425dd4a0(OwnedBlockP* self)
{
    return self->unk28;
}
}   // namespace f4m_1425dd4a0

// @f4 0x1425dd4b0
namespace f4m_1425dd4b0 {
struct ObjectWithPointer28 {
  void *unk00;
  void *unk08;
  void *unk10;
  void *unk18;
  void *unk20;
  void *pointer28;
};

void *FUN_1425dd4b0(ObjectWithPointer28 *object) { return object->pointer28; }
}   // namespace f4m_1425dd4b0

// @f4 0x1425dd4c0
namespace f4m_1425dd4c0 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* FUN_1425dd4c0(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace f4m_1425dd4c0

// @f4 0x1425dd4d0
namespace f4m_1425dd4d0 {
// Answers the block's secondary link.
void* FUN_1425dd4d0(void** block)
{
    return block[1];
}
}   // namespace f4m_1425dd4d0

// @f4 0x1425dd4e0
namespace f4m_1425dd4e0 {
// Answers the block's secondary link.
void* FUN_1425dd4e0(void** block)
{
    return block[1];
}
}   // namespace f4m_1425dd4e0

// @f4 0x1425dd4f0
namespace f4m_1425dd4f0 {
void* FUN_1425dd4f0(void* value)
{
    return value;
}
}   // namespace f4m_1425dd4f0

// @f4 0x1425dd500
namespace f4m_1425dd500 {
void* FUN_1425dd500(void* value)
{
    return value;
}
}   // namespace f4m_1425dd500

// @f4 0x1425dd510
namespace f4m_1425dd510 {
// Returns its argument unchanged.
void* FUN_1425dd510(void* object)
{
    return object;
}
}   // namespace f4m_1425dd510

// @f4 0x1425dd520
namespace f4m_1425dd520 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* FUN_1425dd520(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_1425dd520

// @f4 0x1425dd530
namespace f4m_1425dd530 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* FUN_1425dd530(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_1425dd530

// @f4 0x1425dd540
namespace f4m_1425dd540 {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint8_t unknown010[8];
    uint64_t unknown018;
    uint8_t unknown020;
};

struct Result
{
    uint64_t unknown000;
    uint64_t unknown008;
};

Result* FUN_1425dd540(Object* object, Result* result)
{
    uint64_t first = object->unknown000;
    uint64_t third = object->unknown018;
    Result value = { first, third };
    if (first == object->unknown008)
        value.unknown000 = (uint64_t)&object->unknown020;
    *result = value;
    return result;
}
}   // namespace f4m_1425dd540

// @f4 0x1425dd560
namespace f4m_1425dd560 {
struct Record_1425dd560
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
};
int FUN_1425dd560(const Record_1425dd560* record)
{
    return record->unk58;
}
}   // namespace f4m_1425dd560

// @f4 0x1425dd570
namespace f4m_1425dd570 {
// Two cursor positions.  src: reasoned name
struct Cursor {
    char* start;
    char unknown008[0x8];
    char* current;

    bool FUN_1425dd570() const;
};

// True once the cursor has moved from where it started.
bool Cursor::FUN_1425dd570() const
{
    return current - start != 0;
}
}   // namespace f4m_1425dd570

// @f4 0x1425dd580
namespace f4m_1425dd580 {
class TESForm {
public:
    bool FUN_1425dd580();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_1425dd580()
{
    return vtable != unk08;
}
}   // namespace f4m_1425dd580

// @f4 0x1425dd590
namespace f4m_1425dd590 {
class TESForm {
public:
    bool FUN_1425dd590();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_1425dd590()
{
    return vtable != unk08;
}
}   // namespace f4m_1425dd590

// @f4 0x1425dd5a0
namespace f4m_1425dd5a0 {
// FUN_1425dd5a0: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result_1425dd5a0 {
    Result_1425dd5a0();
    Result_1425dd5a0(const Result_1425dd5a0& a_other);

    uint64_t unk00;  // 00
};

class Object_1425dd5a0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result_1425dd5a0 Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result_1425dd5a0 FUN_1425dd5a0(void* a_arg1, void* a_arg2);
};

Result_1425dd5a0 Object_1425dd5a0::FUN_1425dd5a0(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace f4m_1425dd5a0

// @f4 0x1425dd5c0
namespace f4m_1425dd5c0 {
// FUN_1425dd5c0: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result_1425dd5c0 {
    Result_1425dd5c0();
    Result_1425dd5c0(const Result_1425dd5c0& a_other);

    uint64_t unk00;  // 00
};

class Object_1425dd5c0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result_1425dd5c0 Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result_1425dd5c0 FUN_1425dd5c0(void* a_arg1, void* a_arg2);
};

Result_1425dd5c0 Object_1425dd5c0::FUN_1425dd5c0(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace f4m_1425dd5c0

// @f4 0x1425dd5e0
namespace f4m_1425dd5e0 {
class CallbackBind_1425dd5e0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425dca40
{
public:
    ~FUN_1425dca40();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1425dd5e0Ptr
{
public:
    ~CallbackBind_1425dd5e0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1425dd5e0* m_ptr;
    void (*m_deleter)(CallbackBind_1425dd5e0*);
};

CallbackBind_1425dd5e0Ptr FUN_1425db020(CallbackBind_1425dd5e0& source);
FUN_1425dca40 FUN_1425db690(CallbackBind_1425dd5e0Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x1425dd5e0.
class CallbackBind_1425dd5e0
{
public:
    virtual FUN_1425dca40 MakePtr();
};

// src: PC_PDB_2019 0x1425dd5e0
FUN_1425dca40 CallbackBind_1425dd5e0::MakePtr()
{
    return FUN_1425db690(FUN_1425db020(*this));
}
}   // namespace f4m_1425dd5e0

// @f4 0x1425dd640
namespace f4m_1425dd640 {
class CallbackBind_1425dd640;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425dca80
{
public:
    ~FUN_1425dca80();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1425dd640Ptr
{
public:
    ~CallbackBind_1425dd640Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1425dd640* m_ptr;
    void (*m_deleter)(CallbackBind_1425dd640*);
};

CallbackBind_1425dd640Ptr FUN_1425db150(CallbackBind_1425dd640& source);
FUN_1425dca80 FUN_1425db6f0(CallbackBind_1425dd640Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x1425dd640.
class CallbackBind_1425dd640
{
public:
    virtual FUN_1425dca80 MakePtr();
};

// src: PC_PDB_2019 0x1425dd640
FUN_1425dca80 CallbackBind_1425dd640::MakePtr()
{
    return FUN_1425db6f0(FUN_1425db150(*this));
}
}   // namespace f4m_1425dd640

// @f4 0x1425dd6a0
namespace f4m_1425dd6a0 {
// src: PC_PDB_2019 0x1425dd6a0
// A Bethesda.net callback object's data accessor: when no data has been set it first clears the owning pointer
// (pointer and custom deleter moved into a local, released through the deleter, destructor runs it once more on
// null), then returns a reference to the owned pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x10];
	bool dataSet;
	char pad2[7];
	DeleterPtrStub owned;
};

DeleterPtrStub *FUN_1425dd6a0(CallbackStub *self)
{
	if (!self->dataSet) {
		DeleterPtrStub local;
		local.deleter = Take(self->owned.deleter);
		local.ptr = Take(self->owned.ptr);
		local.reset();
	}
	return &self->owned;
}
}   // namespace f4m_1425dd6a0

// @f4 0x1425dd700
namespace f4m_1425dd700 {
namespace bnet {
class HttpResponseInfo {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
};
template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);
    UniquePtr() : m_ptr(0), m_deleter(0) {}
    __forceinline void Take(UniquePtr& o)
    {
        auto takenDeleter = o.m_deleter;
        o.m_deleter = 0;
        m_deleter = takenDeleter;
        auto takenPtr = o.m_ptr;
        o.m_ptr = 0;
        m_ptr = takenPtr;
    }
    ~UniquePtr() {
        if (m_deleter)
            m_deleter(m_ptr);
        m_ptr = 0;
    }
    T* m_ptr;          // 00
    Deleter m_deleter; // 08
};
class BaseCallback {
public:
    virtual ~BaseCallback() {}
    uint64_t m_operationId;   // 08
};
template <class T, class S>
class Callback : public BaseCallback {
public:
    virtual ~Callback() {}
    T&& MoveData();
    bool m_dataSet;     // 10
    T m_data;           // 18
    uint64_t m_error;   // 28
    S m_status;         // 30
};
}

namespace bnet { namespace Status { class ExtServerStatusResult; } }

typedef bnet::UniquePtr<bnet::Status::ExtServerStatusResult> StatusPtr;

// src: PC_PDB_2019 0x1425dd700
template <>
StatusPtr&& bnet::Callback<StatusPtr, bnet::HttpResponseInfo>::MoveData() {
    if (!m_dataSet) {
        StatusPtr kTemp;
        kTemp.Take(m_data);
        if (kTemp.m_deleter)
            kTemp.m_deleter(kTemp.m_ptr);
        kTemp.m_ptr = 0;
    }
    return std::move(m_data);
}
}   // namespace f4m_1425dd700

// @f4 0x1425dd780
namespace f4m_1425dd780 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_143049698;
extern void FUN_141b0f450(char* scratch, int* flag);
extern void* FUN_141b0efd0(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* FUN_1425dd780(FuncImpl* dest);
};

FuncImpl* FuncImpl::FUN_1425dd780(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_143049698;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_1425dd780

// @f4 0x1425dd800
namespace f4m_1425dd800 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_1430496d8;
extern void FUN_141b0f450(char* scratch, int* flag);
extern void* FUN_141b0efd0(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* FUN_1425dd800(FuncImpl* dest);
};

FuncImpl* FuncImpl::FUN_1425dd800(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_1430496d8;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_1425dd800

// @f4 0x1425dd880
namespace f4m_1425dd880 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_b868380e...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }
};

struct Lambdab868380eFuncImpl
{
    virtual Lambdab868380eFuncImpl* _Copy(void* where) = 0;
    virtual Lambdab868380eFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdab868380eFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdab868380eFuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1425dd880

// @f4 0x1425dd8e0
namespace f4m_1425dd8e0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_d63480f7...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }
};

struct Lambdad63480f7FuncImpl
{
    virtual Lambdad63480f7FuncImpl* _Copy(void* where) = 0;
    virtual Lambdad63480f7FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdad63480f7FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdad63480f7FuncImpl::_Delete_this(bool deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1425dd8e0

// @f4 0x1425dd940
namespace f4m_1425dd940 {
struct BSFixedString
{
	void FUN_140044040(const char* a_text, void* a_unk);

	BSFixedString& operator=(const char* a_text)
	{
		FUN_140044040(a_text, 0);
		return *this;
	}

	const char* data;  // 00
};

struct NameResult
{
	void FUN_1425dd940(const uint32_t& a_id, void* a_unused, const char* const& a_name);

	uint64_t       unk00;   // 00
	uint32_t*      idOut;   // 08
	BSFixedString* nameOut; // 10
};

void NameResult::FUN_1425dd940(const uint32_t& a_id, void*, const char* const& a_name)
{
	const char* name = a_name;
	uint32_t id = a_id;
	*idOut = id;
	if (id == 0 && name && name[0] != 0)
		*nameOut = name;
}
}   // namespace f4m_1425dd940

// @f4 0x1425dd970
namespace f4m_1425dd970 {
struct Captures_1425dd970 {
    void* vtable;
    int* result;
    void** value;
};

// Stores the result code; on success (0) also stores the value it is given.
void FUN_1425dd970(Captures_1425dd970* captures, const int* code, void* unused, void* const* value)
{
    int result = *code;
    *captures->result = result;
    if (result == 0) {
        *captures->value = *value;
    }
}
}   // namespace f4m_1425dd970

// @f4 0x1425dd990
namespace f4m_1425dd990 {
class NiRefObject {
public:
    bool FUN_1425dd990();

    void* vtable;
    uint8_t pad8[0x10];
    void* reference;
};

bool NiRefObject::FUN_1425dd990()
{
    return reference == 0;
}
}   // namespace f4m_1425dd990

// @f4 0x1425dd9a0
namespace f4m_1425dd9a0 {
void* FUN_1425dd9a0(void* value)
{
    return value;
}
}   // namespace f4m_1425dd9a0

// @f4 0x1425dd9b0
namespace f4m_1425dd9b0 {
void* FUN_1425dd9b0(void* value)
{
    return value;
}
}   // namespace f4m_1425dd9b0

// @f4 0x1425dd9c0
namespace f4m_1425dd9c0 {
// Returns its argument unchanged.
void* FUN_1425dd9c0(void* object)
{
    return object;
}
}   // namespace f4m_1425dd9c0

// @f4 0x1425dd9d0
namespace f4m_1425dd9d0 {
void* FUN_1425dd9d0(void* value)
{
    return value;
}
}   // namespace f4m_1425dd9d0

// @f4 0x1425dd9e0
namespace f4m_1425dd9e0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1425dd9e0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1425dd9e0

// @f4 0x1425dd9f0
namespace f4m_1425dd9f0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1425dd9f0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1425dd9f0

// @f4 0x1425dda00
namespace f4m_1425dda00 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_143049698;
extern void FUN_141b0f450(char* scratch, int* flag);
extern void* FUN_141b0efd0(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* FUN_1425dda00(FuncImpl* dest);
};

FuncImpl* FuncImpl::FUN_1425dda00(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_143049698;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_1425dda00

// @f4 0x1425dda80
namespace f4m_1425dda80 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_1430496d8;
extern void FUN_141b0f450(char* scratch, int* flag);
extern void* FUN_141b0efd0(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* FUN_1425dda80(FuncImpl* dest);
};

FuncImpl* FuncImpl::FUN_1425dda80(FuncImpl* dest)
{
	if (dest == 0)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

		dest = (FuncImpl*)FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, 0);
		if (dest == 0)
			std::_Xbad_alloc();
	}

	dest->vftable = &DAT_1430496d8;
	dest->field08 = this->field08;
	dest->field10 = this->field10;
	return dest;
}
}   // namespace f4m_1425dda80

// @f4 0x1425ddb00
namespace f4m_1425ddb00 {
struct Obj_1412d4400;

typedef Obj_1412d4400* (*VFunc_8)(Obj_1412d4400*, Obj_1412d4400*);
typedef void (*VFunc_20)(Obj_1412d4400*, bool);

struct Obj_1412d4400 {
    void** vtable;
    uint64_t unk08;
    uint64_t unk10;
    Obj_1412d4400* unk18;
};

extern "C" void FUN_1425ddb00(Obj_1412d4400* self, Obj_1412d4400* other)
{
    Obj_1412d4400* src = other->unk18;
    if (src == nullptr) {
        self->unk18 = src;
        return;
    }
    if (src == other) {
        Obj_1412d4400* result = reinterpret_cast<VFunc_8>(src->vtable[1])(src, self);
        self->unk18 = result;
        Obj_1412d4400* p = other->unk18;
        if (p != nullptr) {
            bool flag = (p != other);
            reinterpret_cast<VFunc_20>(p->vtable[4])(p, flag);
            other->unk18 = nullptr;
        }
        return;
    }
    self->unk18 = src;
    other->unk18 = nullptr;
}
}   // namespace f4m_1425ddb00

// @f4 0x1425ddb80
namespace f4m_1425ddb80 {
// src: reasoned name

extern unsigned char DAT_1438b56e0[];

void* FUN_1425ddb80()
{
    return DAT_1438b56e0;
}
}   // namespace f4m_1425ddb80

// @f4 0x1425ddb90
namespace f4m_1425ddb90 {
// src: reasoned name

extern unsigned char DAT_1438b5720[];

void* FUN_1425ddb90()
{
    return DAT_1438b5720;
}
}   // namespace f4m_1425ddb90

// @f4 0x1425ddba0
namespace f4m_1425ddba0 {
extern "C" int DAT_1438cce00;
extern "C" MemoryManager DAT_1438cc980;
extern "C" void FUN_141b0f450(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(n * 32, 0, false);
}
void* FUN_1425ddba0(void* self, size_t count) {
    void* ptr = 0;
    if (count) {
        if (count > 0x7ffffffffffffffULL || (ptr = Alloc32(count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace f4m_1425ddba0

// @f4 0x1425ddc10
namespace f4m_1425ddc10 {
extern "C" int DAT_1438cce00;
extern "C" MemoryManager DAT_1438cc980;
extern "C" void FUN_141b0f450(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(n * 32, 0, false);
}
void* FUN_1425ddc10(void* self, size_t count) {
    void* ptr = 0;
    if (count) {
        if (count > 0x7ffffffffffffffULL || (ptr = Alloc32(count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace f4m_1425ddc10

// @f4 0x1425ddce0
namespace f4m_1425ddce0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1425ddce0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1425ddce0

// @f4 0x1425ddd20
namespace f4m_1425ddd20 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1425ddd20(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1425ddd20

// @f4 0x1425dddc0
namespace f4m_1425dddc0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1425dddc0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1425dddc0

// @f4 0x1425dde00
namespace f4m_1425dde00 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1425dde00(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1425dde00

// @f4 0x1425dde40
namespace f4m_1425dde40 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1425dde40(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1425dde40

// @f4 0x1425dde80
namespace f4m_1425dde80 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1425dde80(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1425dde80

// @f4 0x1425ddec0
namespace f4m_1425ddec0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1425ddec0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1425ddec0

// @f4 0x1425ddf00
namespace f4m_1425ddf00 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1425ddf00(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1425ddf00

// @f4 0x1425ddfa0
namespace f4m_1425ddfa0 {
extern "C" __declspec(dllimport) int __stdcall InitializeCriticalSectionAndSpinCount(void* section, unsigned long spinCount);

// Initialises the critical section with a spin count of 100 and returns it.
void* FUN_1425ddfa0(void* section)
{
    InitializeCriticalSectionAndSpinCount(section, 100);
    return section;
}
}   // namespace f4m_1425ddfa0

// @f4 0x1425ddfc0
namespace f4m_1425ddfc0 {
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* criticalSection);

// src: reasoned tail-call wrapper for DeleteCriticalSection
void __cdecl DeleteCriticalSectionThunk(void* criticalSection)
{
    DeleteCriticalSection(criticalSection);
}
}   // namespace f4m_1425ddfc0

// @f4 0x1425ddfd0
namespace f4m_1425ddfd0 {
extern void (*DAT_142c17538)(void);

void FUN_1425ddfd0(void)
{
    DAT_142c17538();
    return;
}
}   // namespace f4m_1425ddfd0

// @f4 0x1425ddfe0
namespace f4m_1425ddfe0 {
extern void (*DAT_142c17530)(void);

void FUN_1425ddfe0(void)
{
    DAT_142c17530();
    return;
}
}   // namespace f4m_1425ddfe0

// @f4 0x1425ddff0
namespace f4m_1425ddff0 {
// mov eax, 3. // src: reasoned name

int FUN_1425ddff0(void)
{
    return 3;
}
}   // namespace f4m_1425ddff0
