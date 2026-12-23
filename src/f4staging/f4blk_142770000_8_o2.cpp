// src/f4staging/f4blk_142770000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <utility>
#include <new>

// @f4 0x142778d10
namespace f4m_142778d10 {
struct FixedString { const char* text; };
struct Argument { int kind; unsigned payload; };
struct TypeInfo {
    union { uintptr_t raw; unsigned type; };
    TypeInfo() {}
    explicit TypeInfo(unsigned value) : raw(0) { type=value; }
};
struct Variable {
    TypeInfo type;
    uintptr_t data;
    explicit Variable(const TypeInfo& kind) : data(0) { type=kind; }
    void exchange(Variable& other) {
        std::swap(type.raw,other.type.raw);
        std::swap(other.data,data);
    }
};
struct Instance { void* type; void* owner; FixedString state; char scriptData[0x18]; Variable fields[1]; };
struct Frame { void* stack; char activation[0x20]; Variable self; };
struct Resolver { char context[0x10]; void* trace; void* owner; void* logger; void* script; Frame* frame; unsigned page; };
extern Variable* FUN_140c04000();
extern void FUN_141b41ca0(FixedString*);
extern void FUN_141b41e60(FixedString*);
extern const char* FUN_141b41fe0(FixedString*);
extern void FUN_142788e00(Argument*,FixedString*);
extern void FUN_142788e70(Argument*,FixedString*);
extern void FUN_142788f50(Argument*,int*);
extern void FUN_142788f70(Argument*,float*);
extern void FUN_142788f90(Argument*,bool*);
extern void FUN_142788fb0(Argument*,unsigned*);
extern void FUN_142788fd0(Argument*,unsigned*);
extern void FUN_1426ef070(Variable*,FixedString*);
extern Instance** FUN_1426ef0f0(Variable*);
extern void FUN_1426f0960(Variable*);
extern void FUN_1426f0fb0(Variable*,Variable*);
extern unsigned FUN_1404de1a0(Variable*);
extern bool FUN_14276e160(Variable*,void*);
extern bool FUN_1413e3730(Variable*);
extern Variable* FUN_142704060(void*,Frame*,unsigned,unsigned);
extern int FormatTextBuffer(char*,size_t,const char*,...);
extern void FUN_14270ac20(void*,const char*,unsigned,char*,unsigned);
extern void FUN_14270a120(void*);
extern void FUN_14270a140(void*);
extern void FUN_14270a8f0(void*,void*,unsigned);
namespace BSScript { namespace Internal {
template<class T> class CachedErrorMessageImpl {
public:
    virtual const char* GetText();
    T text;
    FixedString cache;
};
}}
static inline void report(Resolver* resolver,const char* detail,char* trace) {
    FUN_14270ac20(resolver->trace,detail,2,trace,1024);
    void* logger=resolver->logger;
    typedef BSScript::Internal::CachedErrorMessageImpl<char*> Error;
    union { void* alignment; char bytes[sizeof(Error)]; } storage;
    FUN_14270a120(&storage);
    Error* error=new(storage.bytes) Error;
    error->text=trace;
    FUN_141b41ca0(&error->cache);
    FUN_14270a8f0(logger,error,2);
    FUN_141b41e60(&error->cache);
    FUN_14270a140(error);
}
static inline Variable asValue(FixedString* text) {
    TypeInfo kind(2);
    Variable result(kind);
    FUN_1426ef070(&result,text);
    return result;
}
static inline Variable asValue(int number) {
    TypeInfo kind(3);
    Variable result(kind);
    if(FUN_1404de1a0(&result)==3) result.data=static_cast<unsigned>(number);
    return result;
}
static inline Variable asValue(float number) {
    TypeInfo kind(4);
    Variable result(kind);
    union { unsigned bits; float number; } payload;
    payload.number=number;
    if(FUN_1404de1a0(&result)==4) result.data=payload.bits;
    return result;
}
static inline Variable asValue(bool flag) {
    TypeInfo kind(5);
    Variable result(kind);
    if(FUN_1404de1a0(&result)==5) result.data=flag?1:0;
    return result;
}
static inline void assign(Variable* destination,Variable&& source) {
    destination->exchange(source);
    FUN_1426f0960(&source);
}
bool FUN_142778d10(Resolver* resolver,Argument* argument,Variable* result) {
    bool success=true;
    // Resolve literal operands and references in the current script frame.
    switch(argument->kind) {
    case 0: FUN_1426f0fb0(result,FUN_140c04000()); break;
    case 1: {
        FixedString name;
        FUN_141b41ca0(&name);
        FUN_142788e00(argument,&name);
        char message[1024],trace[1024];
        FormatTextBuffer(message,sizeof(message),"Argument variable \"%s\" was not successfully looked up",FUN_141b41fe0(&name));
        report(resolver,message,trace);
        success=false;
        FUN_141b41e60(&name);
        break;
    }
    case 2: {
        FixedString name;
        FUN_141b41ca0(&name);
        FUN_142788e70(argument,&name);
        assign(result,asValue(&name));
        FUN_141b41e60(&name);
        break;
    }
    case 3: {
        int number;
        FUN_142788f50(argument,&number);
        assign(result,asValue(number));
        break;
    }
    case 4: {
        float number;
        FUN_142788f70(argument,&number);
        assign(result,asValue(number));
        break;
    }
    case 5: {
        bool flag;
        FUN_142788f90(argument,&flag);
        assign(result,asValue(flag));
        break;
    }
    case 6: {
        unsigned index=0;
        FUN_142788fb0(argument,&index);
        Frame* frame=resolver->frame;
        FUN_1426f0fb0(result,FUN_142704060(frame->stack,frame,index,resolver->page));
        break;
    }
    case 7: {
        unsigned index=0;
        FUN_142788fd0(argument,&index);
        switch(index) {
        case 0: FUN_1426f0fb0(result,&resolver->frame->self); break;
        case 1: {
            Instance* object=*FUN_1426ef0f0(&resolver->frame->self);
            if(object) assign(result,asValue(&object->state));
            else {
                char trace[1024];
                report(resolver,"Static functions cannot retrieve object state",trace);
                success=false;
            }
            break;
        }
        default: {
            Variable* receiver=&resolver->frame->self;
            if(FUN_14276e160(receiver,resolver->owner) && !FUN_1413e3730(receiver)) {
                Instance* instance=*FUN_1426ef0f0(receiver);
                FUN_1426f0fb0(result,&instance->fields[index-2]);
            } else success=false;
            break;
        }
        }
        break;
    }
    }
    return success;
}
}   // namespace f4m_142778d10
