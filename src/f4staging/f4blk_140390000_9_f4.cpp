// src/f4staging/f4blk_140390000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x1403990f0
namespace f4m_1403990f0 {
// The constructor of ConcreteObjectFormFactory<TESClimate, 58, 56, 7>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 58 (0x3a); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESClimate;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_1403990f0 {
public:
    IFormFactory_1403990f0(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_1403990f0();

    const char* name;  // 08
};

void FUN_140151bd0(uint8_t a_formType, IFormFactory_1403990f0* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_1403990f0 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_1403990f0(a_name) { FUN_140151bd0(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<TESClimate, 58, 56, 7>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_1403990f0

// @f4 0x140399180
namespace f4m_140399180 {
// The destructor of ConcreteFormFactory<TESClimate, 58>: clears the factory slot of form type 58 (0x3a), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_140399180 {
public:
    virtual ~FormFactoryBase_140399180() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESClimate;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_140399180 {
public:
    void FUN_140399180();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::FUN_140399180()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESClimate, 58>::FUN_140399180();
}   // namespace f4m_140399180

// @f4 0x140399720
namespace f4m_140399720 {
// src: PC_PDB_2019 0x140399720
class TESFile{public:void*f0;void*f8;void*f10;void*f18;void*f20;void*f28;void*f30;void*f38;void*f40;void*f48;void*f50;void*f58;void*f60;void*f68;void*f70;void*f78;void*f80;void*f88;void*f90;void*f98;void*fa0;void*fa8;void*fb0;void*fb8;void*fc0;void*fc8;void*fd0;void*fd8;void*fe0;void*fe8;void*ff0;void*ff8;void*f100;void*f108;void*f110;void*f118;void*f120;void*f128;void*f130;void*f138;void*f140;void*f148;void*f150;void*f158;void*f160;void*f168;void*f170;void*f178;void*f180;void*f188;void*f190;void*f198;void*f1a0;void*f1a8;void*f1b0;void*f1b8;void*f1c0;void*f1c8;void*f1d0;void*f1d8;void*f1e0;void*f1e8;void*f1f0;void*f1f8;void*f200;void*f208;void*f210;void*f218;void*f220;void*f228;void*f230;void*f238;void*f240;void*f248;void*f250;void*f258;void*f260;void*f268;void*f270;void*f278;void*f280;void*f288;void*f290;void*f298;void*f2a0;void*f2a8;void*f2b0;unsigned m_actualChunkSize;};
unsigned char FUN_1401312a0(TESFile*);int FUN_1401316e0(TESFile*);bool FUN_140131730(TESFile*);bool FUN_1401317f0(TESFile*,void*,unsigned);
class TESForm{public:virtual void slot0();virtual void slot1();virtual void slot2();virtual void slot3();virtual void slot4();virtual void slot5();virtual void slot6();virtual void slot7();virtual void slot8();virtual void slot9();virtual void slot10();virtual void slot11();virtual void slot12();virtual void slot13();virtual void slot14();virtual void slot15();virtual void slot16();virtual void slot17();virtual void slot18();virtual void slot19();virtual void slot20();virtual void slot21();virtual void slot22();virtual void slot23();virtual void slot24();virtual void slot25();virtual void slot26();virtual void slot27();virtual void slot28();virtual void slot29();virtual void slot30();virtual void slot31();virtual void slot32();virtual void slot33();virtual void slot34();virtual void slot35();virtual void slot36();virtual void slot37();virtual void slot38();virtual void slot39();virtual void slot40();virtual void slot41();virtual void slot42();virtual void ReadBounds(TESFile*);virtual void slot44();virtual void ReadPattern(TESFile*);virtual void slot46();virtual void slot47();virtual void slot48();virtual void slot49();virtual void slot50();virtual void slot51();virtual void slot52();virtual void slot53();virtual void slot54();virtual void slot55();virtual void slot56();virtual void slot57();virtual void slot58();virtual void SetEditorID(const char*);virtual void slot60();virtual void slot61();virtual void slot62();virtual void slot63();virtual void slot64();virtual void slot65();virtual void slot66();virtual void slot67();virtual void*GetObjectTemplate();void*f8;void*f10;void*f18;};
void FUN_140154520(TESForm*,TESFile*);void FUN_140153d70(TESForm*,bool);void FUN_140154230(TESForm*,TESFile*);void FUN_1401544d0(TESForm*,TESFile*);void FUN_140051400(void*,TESFile*);
extern __declspec(thread) int DAT_146a8c9c0;class AllocationContext{public:int previous;AllocationContext():previous(DAT_146a8c9c0){DAT_146a8c9c0=98;}~AllocationContext(){DAT_146a8c9c0=previous;}};
class MemoryManager{public:class AutoScrapBuffer{public:void*data;AutoScrapBuffer(size_t,size_t);~AutoScrapBuffer();};};
class ImageSpaceBaseData{public:float hdr[9];float cinematic[3];float tint[4];float depth[6];ImageSpaceBaseData();};class TESTexture{public:virtual ~TESTexture();const char*texture;void FUN_140169570(TESFile*);};class BSFixedString{public:const char*value;~BSFixedString();};class NiTexture;template<class T>class NiPointer{public:T*value;};namespace BSResource{enum ErrorCode{None};}class ImageSpaceManager{public:static BSResource::ErrorCode GetOrCreateLUTDataTexture(NiPointer<NiTexture>&,const BSFixedString&);};
class TESImageSpace:public TESForm{public:ImageSpaceBaseData Data;TESTexture LutTexture;NiPointer<NiTexture>spLutTexture;virtual bool Load(TESFile*);BSFixedString GetImagespaceLUTTexture()const;};
bool TESImageSpace::Load(TESFile*apFile){if(FUN_1401312a0(apFile)!=0x5c)return false;FUN_140154520(this,apFile);FUN_140153d70(this,false);ImageSpaceBaseData data;int chunk=FUN_1401316e0(apFile);while(chunk){switch(chunk){
case 0x44494445:{AllocationContext context;MemoryManager::AutoScrapBuffer buffer(apFile->m_actualChunkSize,8);char*name=(char*)buffer.data;FUN_1401317f0(apFile,name,apFile->m_actualChunkSize);SetEditorID(name);break;}
case 0x44414d56:FUN_140154230(this,apFile);break;
case 0x30305854:LutTexture.FUN_140169570(apFile);break;
case 0x444e424f:ReadBounds(apFile);break;
case 0x4d414e43:FUN_1401317f0(apFile,data.cinematic,sizeof(data.cinematic));memcpy_s(Data.cinematic,sizeof(Data.cinematic),data.cinematic,sizeof(data.cinematic));break;
case 0x4d414e44:FUN_1401317f0(apFile,data.depth,sizeof(data.depth));memcpy_s(Data.depth,sizeof(Data.depth),data.depth,sizeof(data.depth));break;
case 0x4d414e54:FUN_1401317f0(apFile,data.tint,sizeof(data.tint));memcpy_s(Data.tint,sizeof(Data.tint),data.tint,sizeof(data.tint));break;
case 0x4d414e48:FUN_1401317f0(apFile,data.hdr,sizeof(data.hdr));memcpy_s(Data.hdr,sizeof(Data.hdr),data.hdr,sizeof(data.hdr));break;
case 0x4d414e45:{float olddata[14];FUN_1401317f0(apFile,olddata,sizeof(olddata));Data.hdr[1]=olddata[1];Data.hdr[3]=olddata[3];Data.hdr[2]=olddata[2];Data.hdr[0]=olddata[0];Data.hdr[7]=olddata[6];Data.hdr[6]=olddata[5];Data.hdr[5]=olddata[4];Data.hdr[4]=olddata[4];memcpy_s(Data.cinematic,sizeof(Data.cinematic),olddata+7,sizeof(Data.cinematic));memcpy_s(Data.tint,sizeof(Data.tint),olddata+10,sizeof(Data.tint));break;}
case 0x4e525450:ReadPattern(apFile);break;
case 0x4554424f:case 0x4c4d424f:case 0x544c424f:{void*objectTemplate=GetObjectTemplate();if(objectTemplate)FUN_140051400(objectTemplate,apFile);break;}
case 0x50435453:FUN_1401544d0(this,apFile);break;
}if(!FUN_140131730(apFile))break;chunk=FUN_1401316e0(apFile);}ImageSpaceManager::GetOrCreateLUTDataTexture(spLutTexture,GetImagespaceLUTTexture());FUN_140153d70(this,true);return true;}
}   // namespace f4m_140399720

// @f4 0x140399dc0
namespace f4m_140399dc0 {
// The constructor of ConcreteObjectFormFactory<TESImageSpace, 92, 59, 6>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 92 (0x5c); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESImageSpace;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_140399dc0 {
public:
    IFormFactory_140399dc0(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_140399dc0();

    const char* name;  // 08
};

void FUN_140151bd0(uint8_t a_formType, IFormFactory_140399dc0* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_140399dc0 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_140399dc0(a_name) { FUN_140151bd0(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<TESImageSpace, 92, 59, 6>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace f4m_140399dc0

// @f4 0x140399e30
namespace f4m_140399e30 {
// The destructor of ConcreteFormFactory<TESImageSpace, 92>: clears the factory slot of form type 92 (0x5c), then
// destroys the base part.  src: RTTI (the vtable it stores)

void FUN_140151c30(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase_140399e30 {
public:
    virtual ~FormFactoryBase_140399e30() { FUN_140151af0(); }

    void FUN_140151af0();  // the base destructor's body
};

class TESImageSpace;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase_140399e30 {
public:
    void FUN_140399e30();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    FUN_140151c30(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::FUN_140399e30()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESImageSpace, 92>::FUN_140399e30();
}   // namespace f4m_140399e30
