// src/f4staging/f4blk_1420e0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420e6430
namespace f4m_1420e6430 {
namespace Scaleform {

class MemoryHeap {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void Free(void* ptr);
};

}

extern Scaleform::MemoryHeap* DAT_146577eb0;
extern long DAT_146577cc8;

namespace Scaleform { namespace GFx { namespace AS3 {

class CheckResult {
public:
    CheckResult(bool r) : Result(r) {}
    CheckResult(const CheckResult& other) : Result(other.Result) {}
    ~CheckResult() {}
    operator bool() const { return Result; }
    CheckResult& operator&=(bool r) { Result = Result && r; return *this; }

    bool Result;
};

struct GlobalSlotIndex {
    explicit GlobalSlotIndex(uint32_t i) : Index(i) {}
    uint32_t Get() const { return Index; }

    uint32_t Index;
};

struct WeakProxy {
    int32_t RefCount;
};

class Object {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
};

class Value {
public:
    CheckResult Convert2Int32(long& result) const;
    void SetSInt32(long v);
    void SetUInt32(unsigned long v);

    CheckResult ToInt32Value() {
        bool converted = true;
        long v;
        if (Convert2Int32(v))
            SetSInt32(v);
        else
            converted = false;
        return converted;
    }

    long& AsInt() { return value.VInt; }
    Object* GetObject() const { return value.VObj; }

    __forceinline long& ToInt32Ref(bool& ok) {
        ok = ok && ToInt32Value();
        return ok ? AsInt() : DAT_146577cc8;
    }

    void ReleaseWeakRef() {
        WeakProxy* proxy = Bonus;
        if (--proxy->RefCount == 0) {
            DAT_146577eb0->Free(proxy);
        }
        Flags &= ~0x21fu;
        Bonus = 0;
        value.VInt64 = 0;
        value2 = 0;
    }

    void Release() {
        uint32_t f = Flags;
        if (static_cast<int>(f & 0x1f) > 9) {
            if (static_cast<uint8_t>(f >> 9) & 1) {
                ReleaseWeakRef();
            } else {
                ReleaseInternal();
            }
        }
    }

private:
    void ReleaseInternal();
public:
    uint32_t Flags;
    uint32_t Pad04;
    WeakProxy* Bonus;
    union {
        long VInt;
        Object* VObj;
        uint64_t VInt64;
    } value;
    uint64_t value2;
};

class ValueStack {
public:
    Value& Top0() { return *pCurrent; }
    Value& Top1() { return *(pCurrent - 1); }
    __forceinline void PopBack() { pCurrent->Release(); --pCurrent; }

    Value* pCurrent;
};

class VM {
public:
    virtual ~VM();
    void exec_hasnext();

    bool Initialized, InDestructor, LoadingAbcFile;
    class StringManager& StringManagerRef;
    class RefCountCollector* GC;
    class FlashUI& UI;
    int InInitializer;
    MemoryHeap* MHeap;
    class XMLSupport* XMLSupport_;
    ValueStack OpStack;
};

template<int N, class T1, class T2> struct SH2;
template<class T1, class T2> struct SH2<1, T1, T2> {
    bool Success;
    T2 _2;
    T1& _1;
    __forceinline SH2(ValueStack& s) : Success(true), _2(s.Top0().ToInt32Ref(Success)), _1(s.Top1()) { s.PopBack(); }
};

// src: PC_PDB_2019 0x1420e6430
void VM::exec_hasnext()
{
    SH2<1, Value, long> stack(OpStack);
    if (!stack.Success) return;
    stack._1.SetUInt32(stack._1.GetObject()->GetNextDynPropIndex(GlobalSlotIndex(stack._2)).Get());
}

}}}
}   // namespace f4m_1420e6430
