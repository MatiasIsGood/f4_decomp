// src/f4staging/f4blk_142610000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14261d280
namespace f4m_14261d280 {
// src: reasoned name
struct Part {
    char unknown000[1];
};

struct Object {
    char unknown000[0x2f0];
    Part part;

    uint64_t FUN_14261d280();
};

int FUN_142699350(Part* part);

// The flag mask when the part reports set.
uint64_t Object::FUN_14261d280()
{
    return FUN_142699350(&part) ? 0x15000000000000ULL : 0;
}
}   // namespace f4m_14261d280

// @f4 0x14261d2f0
namespace f4m_14261d2f0 {
// A node whose link field sits at offset 0x28.
struct LinkedNodeA {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
};

// Returns the node's link field.
void* FUN_14261d2f0(LinkedNodeA* self)
{
    return self->unk28;
}
}   // namespace f4m_14261d2f0

// @f4 0x14261d300
namespace f4m_14261d300 {
// A node whose link field sits at offset 0x28.
struct LinkedNodeB {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
};

// Returns the node's link field.
void* FUN_14261d300(LinkedNodeB* self)
{
    return self->unk28;
}
}   // namespace f4m_14261d300

// @f4 0x14261d310
namespace f4m_14261d310 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t unk40;
};

void* FUN_14261d310(UnkObject* self) {
    return &self->unk40;
}
}   // namespace f4m_14261d310

// @f4 0x14261d320
namespace f4m_14261d320 {
void* FUN_14261d320(void* value)
{
    return value;
}
}   // namespace f4m_14261d320

// @f4 0x14261d330
namespace f4m_14261d330 {
// src: reasoned name

extern unsigned char DAT_1430520a0[];

void* FUN_14261d330()
{
    return DAT_1430520a0;
}
}   // namespace f4m_14261d330

// @f4 0x14261d340
namespace f4m_14261d340 {
extern "C" {
    void FUN_1425ddfd0(void*);
    void FUN_1425ddfe0(void*);
    size_t FUN_14261c8a0(void*, void*, size_t);
    void FUN_14261ce40(void*);
    void FUN_14261dfa0(void*);
    void FUN_14261e1c0(void*);
}

namespace bnet {

struct LockObj {
    char pad00[0x10];
    char cs[0x28];
};

struct AutoLock {
    LockObj* lock;
    AutoLock(LockObj* l) : lock(l) {
        if (lock) {
            FUN_1425ddfd0(lock->cs);
        }
    }
    ~AutoLock() {
        if (lock) {
            FUN_1425ddfe0(lock->cs);
        }
    }
};

struct IDownloader {
    virtual uint64_t Slot0(void* dst, size_t size) = 0;
};

struct DownloadFlowBase {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void f20(uint64_t);
    char pad008[0x198];
};

struct DownloadFlow : public DownloadFlowBase, public IDownloader {
    char pad1a8[0xe8];
    void* m_dst;
    size_t m_requested;
    size_t m_copied;
    char pad2a8[0x18];
    uint32_t m_state;
    char pad2c4[0x123c];
    void** m_handlePtr;
    char pad1508[0x18];
    size_t m_totalSize;
    char pad1528[0x100400];
    size_t m_offset;
    LockObj* m_lock;
    virtual uint64_t Slot0(void* dst, size_t size);
};

// src: RTTI (bnet::DownloadFlow, IDownloader virtual slot 0)
uint64_t DownloadFlow::Slot0(void* dst, size_t size) {
    if ((m_state & 0xFFFFFFFD) != 0) {
        uint64_t err = 0x17000000000002ULL;
        f20(err);
        return err;
    }
    DownloadFlow* self = static_cast<DownloadFlow*>(static_cast<DownloadFlowBase*>(this));
    {
        AutoLock guard(self->m_lock);
        if (self->m_handlePtr) {
            *self->m_handlePtr = 0;
            self->m_handlePtr = 0;
        }
    }
    m_dst = dst;
    m_requested = size;
    size_t copied = FUN_14261c8a0(self, dst, size);
    m_copied = copied;
    if (copied != size && m_state != 2) {
        m_state = 1;
        FUN_14261ce40(self);
        return 0;
    }
    if ((self->m_totalSize - self->m_offset) == 0 && m_state == 2) {
        FUN_14261e1c0(self);
    }
    FUN_14261dfa0(self);
    return 0;
}

}
}   // namespace f4m_14261d340

// @f4 0x14261d4c0
namespace f4m_14261d4c0 {
namespace bnet {

// The object reached through DownloadFlow's transfer field.  src: reasoned name
struct DownloadProgress {
    uint64_t field_0;
    uint64_t total;
};

// bnet::DownloadFlow, virtual function slot 1.  src: RTTI (??_7DownloadFlow@bnet@@6B@)
struct DownloadFlow {
    uint64_t field_000;
    uint64_t field_008;
    uint64_t field_010;
    uint64_t field_018;
    uint64_t field_020;
    uint64_t field_028;
    uint64_t field_030;
    uint64_t field_038;
    uint64_t field_040;
    uint64_t field_048;
    uint64_t field_050;
    uint64_t field_058;
    uint64_t field_060;
    uint64_t field_068;
    uint64_t field_070;
    uint64_t field_078;
    uint64_t field_080;
    uint64_t field_088;
    uint64_t field_090;
    uint64_t field_098;
    uint64_t field_0a0;
    uint64_t field_0a8;
    uint64_t field_0b0;
    uint64_t field_0b8;
    uint64_t field_0c0;
    uint64_t field_0c8;
    uint64_t field_0d0;
    uint64_t field_0d8;
    uint64_t field_0e0;
    uint64_t field_0e8;
    uint64_t field_0f0;
    uint64_t field_0f8;
    uint64_t field_100;
    uint64_t field_108;
    uint64_t field_110;
    uint64_t field_118;
    uint64_t field_120;
    uint64_t field_128;
    uint64_t field_130;
    uint64_t field_138;
    uint64_t field_140;
    uint32_t state;
    uint32_t field_14c;
    DownloadProgress* progress;
    uint64_t field_158;
    uint64_t field_160;

    float GetProgress();
};

float DownloadFlow::GetProgress() {
    if (state - 2u > 1u) {
        DownloadProgress* p = progress;
        if (!p)
            return 0.0f;

        uint64_t total = p->total;
        if (!total)
            return 1.0f;

        uint64_t done = field_128 - field_160 + total;
        float ratio = (float)done / (float)total;
        if (ratio > 0.95f)
            return 0.95f;
        return ratio;
    }
    return 1.0f;
}

}  // namespace bnet
}   // namespace f4m_14261d4c0

// @f4 0x14261d550
namespace f4m_14261d550 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* FUN_14261d550(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_14261d550

// @f4 0x14261d560
namespace f4m_14261d560 {
void* FUN_14261d560(void* value)
{
    return value;
}
}   // namespace f4m_14261d560

// @f4 0x14261d570
namespace f4m_14261d570 {
// Returns its argument unchanged.
void* FUN_14261d570(void* object)
{
    return object;
}
}   // namespace f4m_14261d570

// @f4 0x14261d580
namespace f4m_14261d580 {
void* FUN_14261d580(void* value)
{
    return value;
}
}   // namespace f4m_14261d580

// @f4 0x14261d590
namespace f4m_14261d590 {
void* FUN_14261d590(void* value)
{
    return value;
}
}   // namespace f4m_14261d590

// @f4 0x14261d5a0
namespace f4m_14261d5a0 {
void* FUN_14261d5a0(void* value)
{
    return value;
}
}   // namespace f4m_14261d5a0

// @f4 0x14261d5b0
namespace f4m_14261d5b0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* FUN_14261d5b0(UnkObject* self) {
    return &self->unk18;
}
}   // namespace f4m_14261d5b0

// @f4 0x14261d5c0
namespace f4m_14261d5c0 {
// src: reasoned name
struct Item {
    char unknown000[1];
};

// Two item pointers and inline storage.  src: reasoned name
struct Slots {
    char unknown000[0x10];
    Item* first;
    char unknown018[0x8];
    Item* other;
    char unknown028[0x8];
    Item storage;

    Item* FUN_14261d5c0();
};

// The first item, or the inline storage when both pointers agree.
Item* Slots::FUN_14261d5c0()
{
    return other != first ? first : &storage;
}
}   // namespace f4m_14261d5c0

// @f4 0x14261d5d0
namespace f4m_14261d5d0 {
struct Object_14261d5d0
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t FUN_14261d5d0(const Object_14261d5d0* object)
{
    return object->value;
}
}   // namespace f4m_14261d5d0

// @f4 0x14261d5e0
namespace f4m_14261d5e0 {
// Answers the block's secondary link.
void* FUN_14261d5e0(void** block)
{
    return block[1];
}
}   // namespace f4m_14261d5e0

// @f4 0x14261d5f0
namespace f4m_14261d5f0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* FUN_14261d5f0(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_14261d5f0

// @f4 0x14261d600
namespace f4m_14261d600 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* FUN_14261d600(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_14261d600

// @f4 0x14261d610
namespace f4m_14261d610 {
// src: reasoned name
struct Item {
    char unknown000[1];
};

// Two item pointers and inline storage.  src: reasoned name
struct Slots {
    char unknown000[0x90];
    Item* first;
    char unknown098[0x8];
    Item* other;
    char unknown0a8[0x8];
    Item storage;

    Item* FUN_14261d610();
};

// The first item, or the inline storage when both pointers agree.
Item* Slots::FUN_14261d610()
{
    return other != first ? first : &storage;
}
}   // namespace f4m_14261d610

// @f4 0x14261d630
namespace f4m_14261d630 {
extern "C" {
    bool FUN_14261d630(void* param_rcx);
}

struct InnerStruct {
    uint8_t unk00[0x1a8];
    uint64_t field_1a8;
};

struct OuterStruct {
    uint8_t unk00[0x14a8];
    uint64_t field_14a8;
};

extern "C" bool FUN_14261d630(void* param_rcx) {
    OuterStruct* self = (OuterStruct*)param_rcx;
    InnerStruct* inner = *(InnerStruct**)(self->unk00 + 0x2c8);
    uint64_t rdx = inner->field_1a8;
    rdx -= 1;

    bool result = (self->field_14a8 == rdx);
    return result;
}
}   // namespace f4m_14261d630

// @f4 0x14261d650
namespace f4m_14261d650 {
// Reasoned: whether the read position (0x1520) has caught up with the write position (0x101928).
struct FUN_14261d650_Queue
{
    bool FUN_14261d650() const;

    uint8_t  unk000000[0x1520];
    volatile uint64_t readPosition; // 0x1520, advanced by the consumer thread
    uint8_t  unk001528[0x100400];
    uint64_t writePosition; // 0x101928
};

bool FUN_14261d650_Queue::FUN_14261d650() const
{
    return readPosition == writePosition ? true : false;
}
}   // namespace f4m_14261d650

// @f4 0x14261d670
namespace f4m_14261d670 {
// Always true (a trivial override).
bool FUN_14261d670()
{
    return true;
}
}   // namespace f4m_14261d670

// @f4 0x14261d680
namespace f4m_14261d680 {
class TESForm {
public:
    bool FUN_14261d680();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_14261d680()
{
    return vtable != unk08;
}
}   // namespace f4m_14261d680

// @f4 0x14261d690
namespace f4m_14261d690 {
class TESForm {
public:
    bool FUN_14261d690();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_14261d690()
{
    return vtable != unk08;
}
}   // namespace f4m_14261d690

// @f4 0x14261d6a0
namespace f4m_14261d6a0 {
class TESForm {
public:
    bool FUN_14261d6a0();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_14261d6a0()
{
    return vtable != unk08;
}
}   // namespace f4m_14261d6a0

// @f4 0x14261d6b0
namespace f4m_14261d6b0 {
// A 16-byte result returned through memory.
struct Result_14261d6b0
{
    uint64_t unk00;
    uint64_t unk08;
};

struct Object_14261d6b0
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual Result_14261d6b0 Query(uint64_t a, uint64_t b, uint32_t flags); // slot 4

    Result_14261d6b0 FUN_14261d6b0(uint64_t a, uint64_t b);
};

// Queries with no flags.
Result_14261d6b0 Object_14261d6b0::FUN_14261d6b0(uint64_t a, uint64_t b)
{
    return Query(a, b, 0);
}
}   // namespace f4m_14261d6b0

// @f4 0x14261d6d0
namespace f4m_14261d6d0 {
// FUN_14261d6d0: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result_14261d6d0 {
    Result_14261d6d0();
    Result_14261d6d0(const Result_14261d6d0& a_other);

    uint64_t unk00;  // 00
};

class Object_14261d6d0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result_14261d6d0 Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result_14261d6d0 FUN_14261d6d0(void* a_arg1, void* a_arg2);
};

Result_14261d6d0 Object_14261d6d0::FUN_14261d6d0(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace f4m_14261d6d0

// @f4 0x14261d6f0
namespace f4m_14261d6f0 {
class CallbackBind_14261d6f0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142590ef0
{
public:
    ~FUN_142590ef0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14261d6f0Ptr
{
public:
    ~CallbackBind_14261d6f0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14261d6f0* m_ptr;
    void (*m_deleter)(CallbackBind_14261d6f0*);
};

CallbackBind_14261d6f0Ptr FUN_142618ee0(CallbackBind_14261d6f0& source);
FUN_142590ef0 FUN_142619e60(CallbackBind_14261d6f0Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14261d6f0.
class CallbackBind_14261d6f0
{
public:
    virtual FUN_142590ef0 MakePtr();
};

// src: PDB 1.10.155 0x14261d6f0
FUN_142590ef0 CallbackBind_14261d6f0::MakePtr()
{
    return FUN_142619e60(FUN_142618ee0(*this));
}
}   // namespace f4m_14261d6f0

// @f4 0x14261d750
namespace f4m_14261d750 {
class CallbackBind_14261d750;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_14261b7b0
{
public:
    ~FUN_14261b7b0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14261d750Ptr
{
public:
    ~CallbackBind_14261d750Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14261d750* m_ptr;
    void (*m_deleter)(CallbackBind_14261d750*);
};

CallbackBind_14261d750Ptr FUN_142618f70(CallbackBind_14261d750& source);
FUN_14261b7b0 FUN_142619ec0(CallbackBind_14261d750Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14261d750.
class CallbackBind_14261d750
{
public:
    virtual FUN_14261b7b0 MakePtr();
};

// src: PDB 1.10.155 0x14261d750
FUN_14261b7b0 CallbackBind_14261d750::MakePtr()
{
    return FUN_142619ec0(FUN_142618f70(*this));
}
}   // namespace f4m_14261d750

// @f4 0x14261d7b0
namespace f4m_14261d7b0 {
class CallbackBind;

// bnet::UniquePtr<bnet::Callback<...>>, named after its destructor.
class FUN_14261b7f0
{
public:
    ~FUN_14261b7f0();

    void* ptr;
    void (*deleter)(void*);
};
typedef FUN_14261b7f0 CallbackPtr;

// bnet::UniquePtr of the concrete callback.
class BindPtr
{
public:
    ~BindPtr()
    {
        if (deleter)
            deleter(ptr);
    }

    CallbackBind* ptr;
    void (*deleter)(CallbackBind*);
};

BindPtr FUN_142619000(CallbackBind& source);
CallbackPtr FUN_142619f20(BindPtr&& source);

// bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::CdpKeyResult>, bnet::HttpResponseInfo>, bnet::DownloadFlow>
class CallbackBind
{
public:
    virtual CallbackPtr MakePtr();
};

// src: PDB 1.10.155 0x14261d7b0
CallbackPtr CallbackBind::MakePtr()
{
    return FUN_142619f20(FUN_142619000(*this));
}
}   // namespace f4m_14261d7b0

// @f4 0x14261d810
namespace f4m_14261d810 {
class CallbackBind_14261d810;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142590fb0
{
public:
    ~FUN_142590fb0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14261d810Ptr
{
public:
    ~CallbackBind_14261d810Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14261d810* m_ptr;
    void (*m_deleter)(CallbackBind_14261d810*);
};

CallbackBind_14261d810Ptr FUN_142619090(CallbackBind_14261d810& source);
FUN_142590fb0 FUN_142619f80(CallbackBind_14261d810Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14261d810.
class CallbackBind_14261d810
{
public:
    virtual FUN_142590fb0 MakePtr();
};

// src: PDB 1.10.155 0x14261d810
FUN_142590fb0 CallbackBind_14261d810::MakePtr()
{
    return FUN_142619f80(FUN_142619090(*this));
}
}   // namespace f4m_14261d810

// @f4 0x14261d870
namespace f4m_14261d870 {
typedef void (*CallbackFn)(void*);

struct Callback_14261d870 {
	void*      data;
	CallbackFn fn;
	Callback_14261d870() : data(0), fn(0) {}
	__forceinline void Take(Callback_14261d870& o)
	{
		auto takenDeleter = o.fn;
		o.fn = 0;
		fn = takenDeleter;
		auto takenPtr = o.data;
		o.data = 0;
		data = takenPtr;
	}
	~Callback_14261d870() { if (fn) fn(0); }
};

struct Owner_14261d870 {
	char              pad[0x10];
	bool              done;
	char              pad2[7];
	Callback_14261d870 cb;
};

Callback_14261d870* FUN_14261d870(Owner_14261d870* self)
{
	if (!self->done) {
		Callback_14261d870 moved;
		moved.Take(self->cb);
		if (moved.fn)
			moved.fn(moved.data);
	}
	return &self->cb;
}
}   // namespace f4m_14261d870

// @f4 0x14261d8d0
namespace f4m_14261d8d0 {
// src: placeholder name FUN_14261d8d0 (no PDB entry for this address)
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

DeleterPtrStub *FUN_14261d8d0(CallbackStub *self)
{
	if (!self->dataSet) {
		DeleterPtrStub local;
		local.deleter = Take(self->owned.deleter);
		local.ptr = Take(self->owned.ptr);
		local.reset();
	}
	return &self->owned;
}
}   // namespace f4m_14261d8d0

// @f4 0x14261d930
namespace f4m_14261d930 {
extern void* DAT_143049710;

struct Node_14261d930
{
    uint8_t unk000[0x18];       
    void* cell;                 
    void* type;                 
};

struct CountSource_14261d930
{
    uint8_t unk000[0x1a8];      
    uint64_t count;             
};

typedef void (*Callback_14261d930)(void*);

struct Record_14261d930
{
    void* first;                   
    Callback_14261d930 second;     
};

struct Block_14261d930
{
    void* node;                    
    Callback_14261d930 callback;   
};

struct Object_14261d930
{
    uint8_t unk000[0x1b0];                  
    void* manager;                          
    uint8_t unk1b8[0xe0];                   
    uint64_t threshold;                     
    uint64_t position;                      
    uint8_t unk2a8[0x18];                   
    uint32_t mode;                          
    uint8_t unk2c4[4];                      
    CountSource_14261d930* countSource;     
    uint8_t unk2d0[0x20];                   
    uint8_t workState[0x11b8];              
    uint64_t counter;                       
    Record_14261d930 pending;                 
    uint8_t cleanup[0x60];                  
    uint64_t flag1520;                      
};

void FUN_14261c780(Object_14261d930* object, uint64_t code, void* argument);
uint32_t FUN_1426995a0(void* manager, void* cell, uint8_t* workState);
uint64_t FUN_14261ca70(Object_14261d930* object, void* manager, void* cell);
uint32_t FUN_142699350(uint8_t* workState);
void FUN_14264b670(uint8_t* cleanup);
void FUN_14259aec0(Record_14261d930* pending);
void FUN_14261e1c0(Object_14261d930* object);
void FUN_14261dfa0(Object_14261d930* object);
void FUN_14261ce40(Object_14261d930* object);
void FUN_1425de0f0(Node_14261d930* node, void* manager, uint32_t flags);

void FUN_14261d930(Object_14261d930* object, void* unused, Block_14261d930* entry, uint64_t code, void* argument)
{
    if (code)
        return FUN_14261c780(object, code, argument);

    Record_14261d930* pending = &object->pending;
    Callback_14261d930 saved = pending->second;
    pending->second = entry->callback;
    entry->callback = saved;
    void* previous = pending->first;
    pending->first = entry->node;
    entry->node = previous;
    if (entry->callback)
        entry->callback(previous);
    entry->node = 0;

    Node_14261d930* firstNode = static_cast<Node_14261d930*>(pending->first);
    void* cell = firstNode->cell;
    uint64_t result = FUN_1426995a0(object->manager, cell, object->workState)
        ? 0x15000000000000ull : 0ull;
    if (result)
        return FUN_14261c780(object, result, argument);

    void* sharedCell = static_cast<Node_14261d930*>(pending->first)->cell;
    uint64_t check = FUN_14261ca70(object, object->manager, sharedCell);
    if (check)
        return FUN_14261c780(object, check, argument);

    Node_14261d930* checkNode = static_cast<Node_14261d930*>(pending->first);
    bool empty = (checkNode->type == DAT_143049710)
        ? (checkNode->cell == 0) : (checkNode->type == 0);
    if (empty)
    {
        uint64_t result2 = FUN_142699350(object->workState)
            ? 0x15000000000000ull : 0ull;
        if (result2)
            return FUN_14261c780(object, result2, argument);

        FUN_14264b670(object->cleanup);
        if (object->counter == object->countSource->count - 1)
        {
            if (!object->flag1520)
                FUN_14261e1c0(object);
            object->mode = 2;
            FUN_14261dfa0(object);
        }
        else
        {
            if (object->position >= object->threshold)
            {
                FUN_14259aec0(pending);
                ++object->counter;
                object->mode = 0;
                FUN_14261dfa0(object);
            }
            else
            {
                FUN_14259aec0(pending);
                ++object->counter;
                FUN_14261ce40(object);
            }
        }
    }
    else
    {
        if (object->position >= object->threshold)
        {
            object->mode = 0;
            FUN_14261dfa0(object);
        }
        else
        {
            FUN_1425de0f0(checkNode, object->manager, 0x100400);
        }
    }
}
}   // namespace f4m_14261d930

// @f4 0x14261db30
namespace f4m_14261db30 {
struct StateObject_14261db30
{
    uint8_t unk00[0x120];              
    uint32_t state;                    
    uint8_t unk124[0x1360 - 0x124];    
    void* activeHandle;                
    uint8_t unk1368[0x101798 - 0x1368]; 
    uint8_t flag;                      
};

void FUN_14261db30(StateObject_14261db30* object, void* handle)
{
    if (handle != object->activeHandle)
        return;

    uint32_t state = object->state;
    object->activeHandle = 0;

    uint32_t adjusted = state - 2;
    if (adjusted <= 1)
        return;

    object->state = 3;
    object->flag = 1;
}
}   // namespace f4m_14261db30

// @f4 0x14261db70
namespace f4m_14261db70 {
extern unsigned char DAT_1430522e0[];
extern unsigned char DAT_1438b09d4[];
extern unsigned char DAT_1438b09d8[];
extern bool DAT_1465a22c8[];
void FUN_1426194a0(int, __int64, __int64, __int64) throw();
__forceinline void Help_1(__int64& v1002, unsigned int& v1003, __int64& v1004, __int64 v1001)
{
    v1002 = (__int64)((__int64)DAT_1430522e0);
    v1003 = (unsigned int)((int)1);
    v1004 = (__int64)(v1001 + (__int64)552);
}

static __forceinline void Help_2(unsigned int& v1003, __int64& v1002, __int64& v1005, __int64& v1004)
{
    FUN_1426194a0((int)((int)(v1003)), (__int64)(v1002), (__int64)(v1005), (__int64)(v1004));
}

static __forceinline void Help_3(__int64& v1001, __int64& a4, __int64& v1002, unsigned int& v1003, __int64& v1004)
{
    v1001 = (__int64)((__int64)(a4));
    Help_1(v1002, v1003, v1004, v1001);
}

void FUN_14261db70(__int64 a0, __int64 a1, __int64 a2, __int64 a3, __int64 a4)
{
    
    {
      
      unsigned int v1003;
    
      __int64 v1002;
      {
        
      
        
        *(int*)((char*)((__int64)(a0)) + 704) = (int)((int)3);
        __int64 v1001;
        if ((__int64)(a3) != (__int64)0) {
            __int64 v1005;
            __int64 v1004;
            if ((__int64)(*(__int64*)DAT_1465a22c8) != (__int64)0) {
                if ((int)(*(int*)DAT_1438b09d4) <= (int)1) {
                    if ((int)(*(int*)DAT_1438b09d8) >= (int)0) {
                        Help_3(v1001, a4, v1002, v1003, v1004);
                        v1005 = (__int64)(v1001 + (__int64)24);
                        {
                            unsigned int& v1003_in1 = v1003;
                            __int64& v1002_in1 = v1002;
                            __int64& v1005_in1 = v1005;
                            __int64& v1004_in1 = v1004;
                            FUN_1426194a0((int)((int)(v1003_in1)), (__int64)(v1002_in1), (__int64)(v1005_in1), (__int64)(v1004_in1));
                        }
                        return;
                    }
                }
            }
        }
      }
    }
    return;
}
}   // namespace f4m_14261db70

// @f4 0x14261df40
namespace f4m_14261df40 {
struct Range1508_14261df40 {
    uint64_t begin;  
    uint64_t end;    
    uint64_t unk10;  
    uint64_t length; 
};

struct Owner14261df40_14261df40 {
    uint8_t unk0000[0x1508];          
    Range1508_14261df40 range;        
    uint8_t unk1528[0x101928 - 0x1528]; 
    uint64_t counter;                 
};

void FUN_14261eea0(Range1508_14261df40* range, int flags);

void FUN_14261df40(Owner14261df40_14261df40* owner)
{
    Range1508_14261df40* range = &owner->range;

    if (range->begin != range->end)
    {
        FUN_14261eea0(range, 0);
        range->length = range->end - range->begin;
        owner->counter = 0;
        return;
    }

    range->length = 0;
    owner->counter = 0;
}
}   // namespace f4m_14261df40
