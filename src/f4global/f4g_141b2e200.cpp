#include "f4_common.h"
template<class K,class V>struct BSTScatterTableDefaultKVStorage;
template<class K>struct BSTScatterTableDefaultHashPolicy {};
template<class T>struct BSTScatterTableHeapAllocator {};
template<class K,class V,template<class,class>class Storage>struct BSTScatterTableEntry;
template<class K,class V,template<class,class>class Storage,class Hash,class Allocator,int Count>struct BSTScatterTableTraits {
    typedef K Key;typedef Allocator Alloc;typedef BSTScatterTableEntry<K,V,Storage> Entry;
};
template<class Traits>class BSTScatterTableKernel:public Traits,public BSTScatterTableDefaultHashPolicy<typename Traits::Key> {
public:
    unsigned int uiSize,uiFree,uiLastFree;typename Traits::Entry* pTerminator;
    BSTScatterTableKernel(void* sentinel):uiSize(0),uiFree(0),uiLastFree(0),pTerminator(reinterpret_cast<typename Traits::Entry*>(sentinel)){}
};
template<class Traits>class BSTScatterTableBase:public BSTScatterTableKernel<Traits>,public Traits::Alloc {
public:
    typename Traits::Entry* pTable;
    BSTScatterTableBase(void* sentinel):BSTScatterTableKernel<Traits>(sentinel),pTable(0){}
};
template<class K,class V,template<class,class>class Storage,template<class>class Hash,template<class>class Allocator,int Count>class BSTScatterTable:public BSTScatterTableBase<BSTScatterTableTraits<K,V,Storage,Hash<K>,Allocator<BSTScatterTableEntry<K,V,Storage> >,Count> > {
    typedef BSTScatterTableBase<BSTScatterTableTraits<K,V,Storage,Hash<K>,Allocator<BSTScatterTableEntry<K,V,Storage> >,Count> > Base;
public:BSTScatterTable(void* sentinel):Base(sentinel){}
};
template<class K,class V>class BSTDefaultScatterTable:public BSTScatterTable<K,V,BSTScatterTableDefaultKVStorage,::BSTScatterTableDefaultHashPolicy,::BSTScatterTableHeapAllocator,8> {
    typedef BSTScatterTable<K,V,BSTScatterTableDefaultKVStorage,::BSTScatterTableDefaultHashPolicy,::BSTScatterTableHeapAllocator,8> Base;
public:BSTDefaultScatterTable(void* sentinel):Base(sentinel){}
};
template<class K,class V,class Table>class BSTHashMapTraits {public:typedef Table TableType;};
template<class Traits>class BSTHashMapBase:public Traits,public Traits::TableType {
    typedef typename Traits::TableType TableBaseType;
public:BSTHashMapBase(void* sentinel):TableBaseType(sentinel){}
};
template<class K,class V,template<class,class>class Table>class BSTHashMap:public BSTHashMapBase<BSTHashMapTraits<K,V,Table<K,V> > > {
    typedef BSTHashMapBase<BSTHashMapTraits<K,V,Table<K,V> > > Base;
public:BSTHashMap(void* sentinel):Base(sentinel){}
};
extern unsigned int DAT_143846610,DAT_143846614;
extern float DAT_1438465e8,DAT_1438465d0;
class BSFixedStringCS;
enum INPUT_DEVICE {UnknownDevice=-1,GamepadDevice=2};
class BSInputDevice {
public:
    class InputButton;
    virtual ~BSInputDevice();
    INPUT_DEVICE eDeviceType;int _DeviceID;
    BSTHashMap<unsigned int,InputButton*,BSTDefaultScatterTable> DeviceButtons;
    BSTHashMap<BSFixedStringCS,unsigned int,BSTDefaultScatterTable> ButtonNameIDMap;
    BSInputDevice():eDeviceType(UnknownDevice),_DeviceID(0),DeviceButtons(&DAT_143846610),ButtonNameIDMap(&DAT_143846614){}
};
enum DIRECTION_VAL {NoDirection=0};
class ThumbstickDirectionHandler {
public:
    float fRepeatTimer,fLongRepeatRate,fShortRepeatRate;
    DIRECTION_VAL eLastPressedDir;unsigned int uiNumRepeats;float fHeldTime;bool bRepeat,bDebounce;
    ThumbstickDirectionHandler():fRepeatTimer(DAT_1438465e8),fLongRepeatRate(DAT_1438465e8),fShortRepeatRate(DAT_1438465d0),eLastPressedDir(NoDirection),uiNumRepeats(0),fHeldTime(0),bRepeat(true),bDebounce(false){}
};
class NiBinaryStream {public:virtual ~NiBinaryStream();unsigned __int64 m_uiAbsoluteCurrentPos;};
class NiMemStream:public NiBinaryStream {
public:char* m_pBuffer;unsigned __int64 m_uiPos,m_uiEnd,m_uiAllocSize;bool m_bUserMemory,m_bFreeze;
    NiMemStream(void*,size_t);virtual ~NiMemStream();
};
extern unsigned char DAT_142e0d9e0[];
char BSInputDevice_LoadButtonInfoFromStream(void*,void*);
class BSGamepadDevice:public BSInputDevice {
public:
    virtual ~BSGamepadDevice();
    ThumbstickDirectionHandler LTDirectionHandler,RTDirectionHandler;int iForceGamepadID;bool bConnected,bListeningForInput;
    BSGamepadDevice();
};
// src: PC_PDB_2019 0x141b2e200
BSGamepadDevice::BSGamepadDevice():iForceGamepadID(-1),bConnected(false),bListeningForInput(false) {
    eDeviceType=GamepadDevice;_DeviceID=-1;
    NiMemStream stream(DAT_142e0d9e0,0x127);
    BSInputDevice_LoadButtonInfoFromStream(this,&stream);
}
