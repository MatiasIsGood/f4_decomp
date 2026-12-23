#pragma once
// Havok 2014.1 hkMultiMap and hkPointerMultiMap (hk2014_1_0_r1 SDK text, allowed since 21 Nov 2026), the layout and the
// operations the game's units use. Include hkPlanarPrelude.h first (hkUlong, hkUint64, hkBool32, hkContainerHeapAllocator).
// Requested by DovaSin (kit 2026-11-27.1). removeAll and hkPointerMultiMap's Storage/Iterator/getNext added from the SDK
// lines punishedredking sent (team kylechoidev asked), kit 2026-11-28.1. Define the members you match out of line.

template <typename KEY>
struct hkMultiMapOperations
{
	inline static unsigned hash( KEY key, unsigned mod )
	{
		return unsigned((hkUlong(key) >> 4) * 2654435761U) & mod;
	}
	inline static void invalidate( KEY& key ) { key = KEY(-1); }
	inline static hkBool32 isValid( KEY key ) { return key != KEY(-1); }
	inline static hkBool32 equal( KEY key0, KEY key1 ) { return key0 == key1; }
};

struct hkMultiMapIntegralOperations
{
	inline static unsigned hash( hkUlong key, unsigned mod ) { return (unsigned(key) * 2654435761U) & mod; }
	inline static void invalidate( hkUlong& key ) { key = hkUlong(-1); }
	inline static hkBool32 isValid( hkUlong key ) { return key != hkUlong(-1); }
	inline static hkBool32 equal( hkUlong key0, hkUlong key1 ) { return key0 == key1; }
};

#ifndef HK_MULTI_MAP_INDEX_TO_ITERATOR
#define HK_MULTI_MAP_INDEX_TO_ITERATOR(i) reinterpret_cast<Iterator>( hkUlong(i) )
#define HK_MULTI_MAP_ITERATOR_TO_INDEX(it) static_cast<int>( reinterpret_cast<hkUlong>(it) )
#endif

template <typename KEY, typename VAL=KEY, typename OPS=hkMultiMapOperations<KEY>, typename ALLOC=hkContainerHeapAllocator >
class hkMultiMap
{
	public:
		typedef class Dummy* Iterator;

		Iterator getNext( Iterator it, KEY key ) const;
		int removeAll( KEY key );
		void remove( Iterator it );
		// 2 Dec 2026 (DovaSin, hk2014_1_0_r1 PointerMultiMap): findKey's body is in hkMultiMap.cxx (define it out of line);
		// getValue and isValid are the SDK's inline bodies (their HK_ASSERTs compile to nothing in the game's build)
		Iterator findKey( KEY key ) const;
		inline VAL getValue( Iterator it ) const { int i = HK_MULTI_MAP_ITERATOR_TO_INDEX(it); return m_elem[i].val; }
		inline hkBool isValid( Iterator it ) const { int i = HK_MULTI_MAP_ITERATOR_TO_INDEX(it); return i <= m_hashMod; }

	protected:
		struct Pair
		{
			KEY key;
			VAL val;
		};

		Pair* m_elem;
		int m_numElems;
		int m_hashMod;
};

template <int N>
struct hkPointerMultiMapStorage { typedef hkUlong Type; };

template<>
struct hkPointerMultiMapStorage<8> { typedef hkUint64 Type; };

template <typename T>
struct hkPointerMultiMapSelectOperations { typedef hkMultiMapOperations<T> Operations; };

template <>
struct hkPointerMultiMapSelectOperations<int> { typedef hkMultiMapIntegralOperations Operations; };

template <typename K, typename V>
class hkPointerMultiMap
{
	public:
		typedef typename hkPointerMultiMapStorage<sizeof(K) >= sizeof(V) ? sizeof(K) : sizeof(V)>::Type Storage;
		typedef typename hkMultiMap< Storage, Storage >::Iterator Iterator;

		Iterator getNext( Iterator it, K key ) const;

	protected:
		hkMultiMap< Storage, Storage > m_map;
};
