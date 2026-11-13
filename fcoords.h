#ifndef	_FCOORDS_H
#define	_FCOORDS_H

#include	<math.h>

//#define	PI	3.1415926535897932384626433832795
#define	PI		3.141592653f
#define PI_D2	1.570796327f
#define	PI_M2	6.283185307f
	
#ifdef _DIRECTX
#define CMEMBUFFER CDXMemBuffer
#elif TARGET == PSX
#define CMEMBUFFER CPSXMemBuffer
#elif TARGET == PS2
#define CMEMBUFFER CPS2MemBuffer
#endif

class CMEMBUFFER;

//****************************************************************************************************
class	FVector
{
public:
	// Public data
#if TARGET == PS2
	union {
		U128 lVec;
		struct{
			float X, Y, Z, W;
		};
	};
#else
	float X, Y, Z, W;
#endif
public:
	// Construction
	inline FVector();
#if TARGET == PS2
	inline FVector( float x, float y, float z, float w = 0.f );
#else
	inline FVector( float x , float y , float z );
#endif

//	inline const FVector& operator=( const FVector& a );

	// Set
	inline void	Set( float x , float y , float z );

	// Arithmetic
	inline FVector	operator+( const FVector& a ) const;
	inline FVector	operator-( const FVector& a ) const;
	inline FVector	operator*( float a ) const;
	inline FVector	operator/( float a ) const;
	inline void	operator+=( const FVector& a );
	inline void	operator-=( const FVector& a );
	inline void	operator*=( float a );
	inline void	operator/=( float a );

	// Unary minus
	inline FVector operator-() const;

	// Scalar (dot) product
	inline float	operator*( const FVector& a ) const;

	// Vector (cross) product - NB: Careful of operator precedence!
	inline FVector	operator^( const FVector& a ) const;

	// (JCL) Magnitude
	inline	float	Magnitude() const;
	inline	float	MagnitudeXY() const;
	inline	float	OneOverMagnitude() const;
	inline	float	OneOverMagnitudeXY() const;
	

	void Load(CMEMBUFFER& mem);

	// (JCL) 
	inline	float	MagnitudeSq() const;
	inline	float	MagnitudeSqXY() const;
	// (JCL)
	inline	float	Manhattan() const;
	inline	float	ManhattanXY() const;
	
	// Normalisation
	inline void	Normalise();
	inline void	AproxNormalise();
	inline FVector	NormaliseAndScale(float scale);
	
	inline void	MakeLook( SINT yaw , SINT pitch );
	inline void	MakeLook( SINT yaw );
	inline void	MakeStrafe( SINT yaw , SINT pitch , SINT roll );
	inline void	MakeStrafe( SINT yaw );
	inline void	MakeUp( SINT yaw , SINT pitch , SINT roll );

	// (JCL) bizarre combination function that adds the force to the vector such that
	// the vector is not larger than the force in that direction if you see what I mean.
	inline void	PushAndClip(FVector &force);

	inline void	Clip(const FVector &v);
	inline void	Clip(float mag);
	inline void	ClipXY(float mag);

	inline FVector	SlideInNormal(FVector normal);
	inline void	ReflectInNormal(FVector n);
	inline void	ReflectInNormal(FVector n, float damp);
	inline FVector Reflect(FVector n);

	// Comparison
	inline BOOL	operator==( const FVector& a ) const;
	inline BOOL	operator!=( const FVector& a ) const;


	inline float Azimuth();		// in radians
	inline float Elevation();	// in radians

	// Trace
	inline void	Trace() const;

	friend class FMatrix;
	friend class FVector3;
#if TARGET == PS2
} __attribute__ ((aligned(16)));
#else
};
#endif

//****************************************************************************************************
//****************************************************************************************************
class	FMatrix
{
public:
	// Public data
	FVector	Row[3];

	// Construction
	inline FMatrix();
	inline FMatrix( const FVector& row0 , const FVector& row1 , const FVector& row2 );
	inline FMatrix( SINT yaw , SINT pitch , SINT roll );
	inline FMatrix( float yaw, float pitch, float roll );

	// Copy constructor

#ifndef _DIRECTX
	// vc6 gets confused by this and refuses to do some obvious optimisations.
	inline FMatrix(const FMatrix& v);
#endif

	// Comparison
	inline BOOL	operator==( const FMatrix& a ) const;
	inline BOOL	operator!=( const FMatrix& a ) const;

	// Basic arithmetic and scalar multiples
	inline FMatrix	operator+( const FMatrix& a ) const;
	inline FMatrix	operator-( const FMatrix& a ) const;
	inline FMatrix	operator*( float a ) const;
	inline FMatrix operator/( float a ) const;
	inline void	operator+=( const FMatrix& a );
	inline void	operator-=( const FMatrix& a );
	inline void	operator*=( float a );
	inline void	operator/=( float a );

	// Column extraction
	inline FVector	Column0() const;
	inline FVector	Column1() const;
	inline FVector	Column2() const;

	void	Load(CMEMBUFFER& mem) ;

	// and similar ones for the rows, for tidiness
	inline const FVector &Row0() const;
	inline const FVector &Row1() const;
	inline const FVector &Row2() const;

	// Multiplication with vector
	inline FVector	operator*( const FVector& a ) const;
	//FVector	operator*( const FVector& a ) const
	//	{ return FVector(Row[0]*a,Row[1]*a,Row[2]*a); };

	// Multiplication of transpose with vector
	inline FVector	operator|( const FVector& a ) const;

	// Transpose
	inline FMatrix	Transpose() const;
	inline void	TransposeInPlace();

	// Matrix multiply
	inline FMatrix	operator*( const FMatrix& a ) const;

	// Determinant
	inline float	Determinant() const;

	// Adjoint
	inline FMatrix	Adjoint() const;

	// Inverse
	inline FMatrix	Inverse() const;

	inline void	MakeRotationYaw(SINT yaw);

	inline void	MakeRotationYawF(float yaw);

	inline void	MakeRotationRollF(float roll);

	inline void	MakeRotationPitchF(float pitch); //##GC

	inline void	MakeRotation( SINT yaw , SINT pitch , SINT roll );

	inline void	MakeRotationF( float yaw , float pitch , float roll );

	inline void	MakeInvertRotation( SINT yaw , SINT pitch , SINT roll );

	// (JCL 20/6) Shamelessly nicked off Ian
	inline void	MakeGeneralAxisRotation(FVector u, SINT theta);

	inline void	MakeGeneralAxisRotationF(FVector u, float theta);


	// SRG	the above function does not seem to work correctly.
	// If this happens to you try the new version below !!!!

	// Note: axis must be a unit vector !!!!!
	//       angle is in radians

	inline void	NewMakeGeneralAxisRotationF(FVector axis, float angle);

	inline void	MakeGeneralAxisRotationSC(FVector u, float s, float c);
	
	// when linearly interpolating matrixes, this is all you have to do to make the result orthonormal
	inline void NormaliseVectorLengthsOnly();

	// JCL 20/6 - fix up matrix errors by normalising each row.
	// (This is, of course, complete bollocks.)
	inline void	Normalise();

	inline void	Normalise2();

	inline void	Normalise3();
	
	// Some useful matrices
	inline void	MakeNull();
	inline void	MakeID();

	// Trace
	inline void	Trace() const;

	// look matrix
	//!! Optimise this
	inline void	BuildLookMatrix(FVector v);
/*	void	BuildLookMatrix(FVector v)
	{
		v.Normalise();

		Row[0] = v;

		Row[1].X =  v.Y;
		Row[1].Y = -v.X;
		Row[1].Z = -v.Z;

		Row[2].X = -v.X;
		Row[2].Y =  v.Z;
		Row[2].Z = -v.Y;

	}*/

	inline void	BuildLookMatrix(FVector lookat, FVector upv) ;
	inline void	ScaleByVector(FVector v);
#if TARGET == PS2
} __attribute__ ((aligned(16)));
#else
};
#endif

//****************************************************************************************************

const	FVector	ZERO_FVECTOR(0.0f,0.0f,0.0f);
const	FMatrix	ID_FMATRIX(FVector(1.0f,0.0f,0.0f),FVector(0.0f,1.0f,0.0f),FVector(0.0f,0.0f,1.0f));
//#define ID_FMATRIX (FMatrix(FVector(1.0f,0.0f,0.0f),FVector(0.0f,1.0f,0.0f),FVector(0.0f,0.0f,1.0f)))

//****************************************************************************************************

#ifdef MATH_TEST

// Math test mode

// Include "vanilla" fcoords unless this is the test module itself
// this is mainly to avoid the entire project recompiling when the 
// platform-specific fcoords.h is changed

	#ifndef MATH_TEST_MODULE
		#include "Vanillafcoords.h"
	#else
		#ifdef _DIRECTX
			#include "DXfcoords.h"
		#elif TARGET == PS2
			#include "PS2fcoords.h"
		#endif
	#endif

#else

	#ifdef USE_VANILLA_FCOORDS
		#include "Vanillafcoords.h"
	#else
		#ifdef _DIRECTX
			#include "DXfcoords.h"
		#elif TARGET == PS2
			#if _DEBUG
				#include "Vanillafcoords.h"
			#else
				#include "PS2fcoords.h"
			#endif
		#endif
	#endif
#endif

class FVector3
{
public:
	// Public data
	float X, Y, Z ;
	FVector3() {};
	FVector3( float x , float y , float z ) : X(x),Y(y),Z(z) {};

	// make a FVector3 out of a FVector (ignore w component)
	FVector3& operator = (const FVector& v) { X = v.X; Y = v.Y; Z = v.Z; return *this; };


	inline FVector3	operator+( const FVector3& a ) const { return FVector3(X+a.X,Y+a.Y,Z+a.Z); };
	inline FVector3	operator-( const FVector3& a ) const { return FVector3(X-a.X,Y-a.Y,Z-a.Z); };
	inline FVector3	operator*( float a ) const { return FVector3(X*a,Y*a,Z*a); };
	inline FVector3	operator/( float a ) const { return FVector3(X/a,Y/a,Z/a); };
	inline void	operator+=( const FVector3& a ) { X+=a.X; Y+=a.Y; Z+=a.Z; };
	inline void	operator-=( const FVector3& a ) { X-=a.X; Y-=a.Y; Z-=a.Z; };
	inline void	operator*=( float a ) { X*=a; Y*=a; Z*=a; };
	inline void	operator/=( float a ) { X/=a; Y/=a; Z/=a; };
	
	inline void	Normalise()
	{
		float	scale = sqrtf((X*X)+(Y*Y)+(Z*Z));
		if ( scale != 0.0f )
		{
			scale = 1.f / scale;
			X *= scale;
			Y *= scale;
			Z *= scale;
		}
	};
} ;



#endif

//#endif
