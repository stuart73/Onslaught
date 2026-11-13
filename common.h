#ifndef	COMMON_H
#define COMMON_H

//#define UNICODE
//#define _UNICODE

#define DIRECTINPUT_HEADER_VERSION  0x0800
#include "dinput.h"

#ifdef EDITORBUILD2
#include	 "stdafx.h"
#else
// JCL massive hack - not quite sure why...
#define STDAFX_H
#endif

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define		PC		1
#define		XBOX	2
#define		PS2		3

#ifdef VERPC
#define TARGET PC
#define TARGETNAME "PC"
#endif

#ifdef VERXBOX
#define TARGET XBOX
#define TARGETNAME "XBox"
#endif

#ifdef VERPS2
#define TARGET PS2
#define TARGETNAME "PS2"
#endif

#ifndef TARGET
#error "Platform Target has not been specified!"
#endif

// Setting this define will compile the code to test the internal
// math libraries

//#define MATH_TEST

// Set this to force the straight C implementation of fcoords to be used
// (this is ignored in MATH_TEST mode)

//#define USE_VANILLA_FCOORDS

// *** NON-PLATFORM SPECIFIC ***

// The DEV_VERSION flag determines if extra stuff (like the model viewer) gets compiled
// in. It also enables the SASSERT macro

// GC turn dev_version on only if resbuilder
// also on for PS2 as ben isn't sure what'll happen with it off yet  

#if TARGET != XBOX
 #if TARGET == PS2
  #define DEV_VERSION
 #else
  #ifdef RESBUILDER
   #define DEV_VERSION
  #endif
 #endif
#endif

//! JCL - what the F...?
#if TARGET == XBOX
#ifdef NDEBUG
#ifdef _DEBUG
#error Check for debug multithreaded library..
#endif
#endif
#endif

    //======================================================-==--=-- --  -
   //
  //	Standard Lost Toys typedefs
 //
//======================================================-==--=-- --  -
typedef	unsigned	char	UBYTE;
typedef	signed		char	SBYTE;
typedef	unsigned	short	UWORD;
typedef	signed		short	SWORD;
typedef	unsigned	int		UINT;
typedef	signed		int		SINT;
typedef	int					BOOL;

inline SINT		iabs(SINT inValue)	{ return (inValue<0) ? -inValue : inValue; }

#include "assert.h"

#define abstract =0

// *** PLATFORM SPECIFIC ***

#if TARGET == PC

	// *** PC SPECIFIC ***

	typedef	unsigned	long	ULONG;
	typedef	signed		long	SLONG;

#pragma once

	#include <stdio.h>

	#define WIN32_LEAN_AND_MEAN		// Exclude rarely-used stuff from Windows headers

	//#include <windows.h>

	//#include <d3d.h>
	//#include <d3dx.h>
	//#include <mmsystem.h>
	//#include <stdio.h>
	#include<windows.h> 
	#include <windowsx.h>
	#include <mmsystem.h>
	#include <tchar.h>
	#include <D3D8.h>
	//#include "ms/D3DFile.h"
	#include "ms/D3DUtil.h"
	#include "ms/DXUtil.h"
	#include <d3dx8.h>
	#include <dinput.h>
	#include "Font.h"

	#ifndef EDITORBUILD2
	#include "ms/D3DApp.h"
	#else
	#include "EditorD3DApp.h"
	#endif

	#pragma warning (disable : 4800)	// Disable "forcing int to bool" warning as 
										// we are using BOOL and bool interchangably
										// :-(

	#ifndef TRACE
	#define TRACE(x) OutputDebugString(ToTCHAR(x))
	#endif

#elif TARGET == PS2
	
	// *** PS2 SPECIFIC ***
	#include <eetypes.h>
	#include <stdio.h> 
	#include <string.h> 
	typedef u_long				U64;
	typedef u_long128			U128;

	typedef	unsigned	int		ULONG;
	typedef	signed		int		SLONG;

//	#define TRUE		1
//	#define FALSE		0
	typedef ULONG		DWORD;
	typedef UWORD		WORD;
	typedef SINT		INT;
	typedef UBYTE		BYTE;

	#define MAX_PATH	512

	struct PS2RECT 
	{
	   SLONG left;
	   SLONG top;
	   SLONG right;
	   SLONG bottom;
	};

	#define RECT PS2RECT

	struct PS2SIZE 
	{
	   int cx;
	   int cy;
	};

	#define SIZE PS2SIZE

	#define __fastcall
	#define __forceinline inline

	// this is defined in dxutils.h, and used in several graphics files:
	#define SAFE_DELETE(p) { if(p) { delete (p);   (p)=NULL; } }
	#define SAFE_DELETE_ARRAY(p) { if(p) { delete[] (p);   (p)=NULL; } }

	#ifndef TRACE
	#define TRACE(x) printf(x)
	#endif
	
	#define min(x, y)	(((x) < (y))? (x): (y))
	#define max(x, y)	(((x) > (y))? (x): (y))

#elif TARGET == XBOX

	#define DEBUG_KEYBOARD

	#define D3DCOMPILE_PUREDEVICE 1

	#include <xtl.h>
	#include "stdio.h"

	// We want to capture all outputdebugstrings because they're not allowed in release Xbox
#undef OutputDebugString
#ifdef NO_DEBUG_STRING
#define OutputDebugString(a) (1)
#else
#define OutputDebugString BEOutputDebugString
#endif

	extern void BEOutputDebugString(const TCHAR *data);

	typedef	unsigned	long	ULONG;
	typedef	signed		long	SLONG;

	#define TRUE		1
	#define FALSE		0
	#define NULL		0

	#define XBOXRECT RECT 

	#ifndef TRACE
	#define TRACE(x) OutputDebugString(ToTCHAR(x))
	#endif

	// These are ignored by xbox
	#define D3DLOCK_NOSYSLOCK	0
	#define D3DLOCK_DISCARD		0
	#define D3DRS_SOFTWAREVERTEXPROCESSING	(D3DRENDERSTATETYPE)153
	
	const char * DXGetErrorString8(HRESULT hr);

#endif	// TARGET



#define RELEASE(obj) if(obj) { obj->Release(); obj = NULL; } else 0

#define SAFE_DELETE(p)       { if(p) { delete (p);     (p)=NULL; } }
#define SAFE_DELETE_ARRAY(p) { if(p) { delete[] (p);   (p)=NULL; } }
#define SAFE_RELEASE(p)      { if(p) { (p)->Release(); (p)=NULL; } }	

#define DECLARE_IRENDERTHING_CLASS(a,b) \
class a:public b {typedef b SUPERTYPE; \
public: \
virtual SINT _GetClassID() { return OID_IRENDERTHING_##a ;}; \
private:

#define DECLARE_MULTI_INTERFACE_IRENDERTHING_CLASS(a,b,c) \
class a:public b, public c {typedef b SUPERTYPE; \
public: \
virtual SINT _GetClassID() { return OID_IRENDERTHING_##a ;}; \
private:

#define	DECLARE_THING_CLASS(a,b)   \
class a: public b  { typedef b SUPERTYPE; \
public: \
virtual const char *_GetClassName() { return #a ;}; \
virtual SINT _GetClassID() { return OID_##a ;}; \
private:

#define	DECLARE_UNIT_CLASS(a,b)   \
class a: public b  { typedef b SUPERTYPE; \
public: \
	virtual const char *_GetClassName() { return #a ;}; \
private:

#define DECLARE_MULTI_INTERFACE_CLASS(a,b,c) \
	class a: public b , public c { typedef b SUPERTYPE; \
public: \
virtual const char *_GetClassName() { return #a ;}; \
virtual SINT _GetClassID() { return OID_##a ;}; \
private:

#define DECLARE_MULTI_THREE_INTERFACE_CLASS(a,b,c,d) \
	class a: public b , public c , public d { typedef b SUPERTYPE; \
public: \
	virtual const char *_GetClassName() { return #a ;}; \
	virtual SINT _GetClassID() { return OID_##a ;}; \
private:

#define	DECLARE_RENDERTHING_CLASS(a,b)   \
class a: public b  { typedef b SUPERTYPE; \
public: \
virtual SINT _GetClassID() { return RTID_##a ;}; \
private:
#define	MKID(foo) UINT( ((foo)[0]) + ((foo)[1]<<8) + ((foo)[2]<<16) + ((foo)[3]<<24))

//---------------------------------------------------------------------------
// Unicode (double-byte) stuff
//---------------------------------------------------------------------------	

#include "Unicode.h"

//---------------------------------------------------------------------------
// Memory management settings
//---------------------------------------------------------------------------
	
// Define VANILLA_MEMORYMANAGER to use the standard memory management

// #define VANILLA_MEMORYMANAGER

//---------------------------------------------------------------------------
	
// Memory Management:
#include "MemoryManager.h"

#ifndef VANILLA_MEMORYMANAGER

#ifndef EDITORBUILD2

inline void * operator new( UINT aSize )
{
	return MEM_MANAGER.Alloc( aSize );
}

inline void * operator new[]( UINT aSize )
{
	return MEM_MANAGER.Alloc( aSize );
}

//void do_cunt(void* cunt, EMemoryType aType, char*aFilename, UINT aLine) ;
//void do_cunt1(void* cunt);

inline void * operator new( UINT aSize, EMemoryType aType, char * aFilename, UINT aLine )
{
	void* cunt = MEM_MANAGER.Alloc( aSize, aType, aFilename, aLine );
//	do_cunt(cunt, aType, aFilename, aLine) ;
	return cunt;
}

inline void * operator new[]( UINT aSize, EMemoryType aType, char * aFilename, UINT aLine )
{
	return MEM_MANAGER.Alloc( aSize, aType, aFilename, aLine );
}

inline void operator delete( void * apMem )
{
//	do_cunt1(apMem) ;
	MEM_MANAGER.Free( apMem );
}

inline void operator delete[]( void * apMem )
{
	MEM_MANAGER.Free( apMem );
}

inline void operator delete( void * apMem, EMemoryType aType, char * aFilename, UINT aLine )
{
	MEM_MANAGER.Free( apMem );
}

inline void operator delete[]( void * apMem, EMemoryType aType, char * aFilename, UINT aLine )
{
	MEM_MANAGER.Free( apMem );
}

//---------------------------------------------------------------------------

#define LT_NEW( aType ) new( aType, __FILE__, __LINE__)
#define new( aType ) LT_NEW( aType )

#else
#define new( aType ) new
#endif

#else
#define new( aType ) new
#endif

//#include "DX.h"
#include "fcoords.h"
#include "f2vector.h"
#include	<stdlib.h>	// for rand

//---------------------------------------------------------------------------

// Prefetching stuff

#if TARGET==XBOX

	#define PREFETCH_L1(what) \
	{ \
		void *it = (what);\
		_asm \
		{ \
			prefetcht0 it \
		} \
	}

	#define PREFETCH_L2(what) \
	{ \
		void *it = (what);\
		_asm \
		{ \
			prefetcht1 it \
		} \
	}

#elif TARGET==PS2

	#define PREFETCH_L1(what) \
	{ \
		asm __volatile__ \
		( \
		"	pref		0,0(%0)		\n" \
		: : "r" (what)\
		); \
	}
	#define PREFETCH_L2(what) {};

#else

	#define PREFETCH_L1(what) {};
	#define PREFETCH_L2(what) {};

#endif

//#define E3BUILD

extern "C" int rand(); // Eeeep!

inline	float FRAND(float range)
{
	SINT	r = (rand() & 255) - 128;
	return float(r) / 128.f * range;
}

// Playable demo build
extern SINT PLAYABLE_DEMO;

#endif 



