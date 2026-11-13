#ifndef DXFCOORDS_H
#define DXFCOORDS_H

//****************************************************************************************************

inline	float	FSIN(SINT th) {return (sinf(float(th) / 2048 * PI));};
inline	float	FCOS(SINT th) {return (cosf(float(th) / 2048 * PI));};

inline	float	FABS(float v) {return (v > 0) ? v : -v;};

inline float	FSQRT(const float f)
{
	return sqrtf( f );
}
/*
{
	float r;
	
	_asm
	{
		sqrtss	xmm0,f
		movss	r,xmm0
	}

	return(r);
}*/
inline float  RSQRT( const float f)
{
#if TARGET == XBOX
	float r;
	_asm
	{
		RSQRTSS xmm0,f
		movss	r,xmm0
	}
	
	return(r);
#else
	return 1.0f/sqrtf(f);
#endif
}

//****************************************************************************************************

	// Construction
inline FVector::FVector() {};
inline FVector::FVector( float x , float y , float z ) : X(x),Y(y),Z(z) {}

// Set
inline void	FVector::Set( float x , float y , float z ) { X = x; Y = y; Z = z; }

// Arithmetic
inline FVector	FVector::operator+( const FVector& a ) const { return FVector(X+a.X,Y+a.Y,Z+a.Z); }
inline FVector	FVector::operator-( const FVector& a ) const { return FVector(X-a.X,Y-a.Y,Z-a.Z); }
inline FVector	FVector::operator*( float a ) const { return FVector(X*a,Y*a,Z*a); }
inline FVector	FVector::operator/( float a ) const { return FVector(X/a,Y/a,Z/a); }
inline void	FVector::operator+=( const FVector& a ) { X+=a.X; Y+=a.Y; Z+=a.Z; }
inline void	FVector::operator-=( const FVector& a ) { X-=a.X; Y-=a.Y; Z-=a.Z; }
inline void	FVector::operator*=( float a ) { X*=a; Y*=a; Z*=a; }
inline void	FVector::operator/=( float a ) { X/=a; Y/=a; Z/=a; }

// Unary minus
inline FVector FVector::operator-() const { return FVector(-X,-Y,-Z); }

// Scalar (dot) product
inline float	FVector::operator*( const FVector &a ) const
{ return ((X*a.X)+(Y*a.Y)+(Z*a.Z)); }
/*
{
	float o;
	_asm
	{
		mov		eax, this
			movaps	xmm0, this
			mov		eax, a
			movaps	xmm1, a
			
			; OK - now we have the first vector in xmm0, and the second in xmm1
			
			mulps	xmm0, xmm1			
			
			; (x1*x2)+(y1*y2)+(z1*z2)
			
			movaps  xmm1, xmm0					; Duplicate result to xmm1
			shufps  xmm1, xmm1, 01001110b		; Shuffle xmm1 to [y,x,0,z] 
			addps   xmm0, xmm1					; Gets [y+0,x+z,y+0,x+z]
			shufps	xmm1, xmm1, 00000011b		; Shuffle to [z,z,z,y]
			addps   xmm0, xmm1         			; Adds to get [y+z,x+z+z,y+z,x+y+z]
			
			movss	o,xmm0					; Move result to out
	}
	
	return(o);
};*/

// Vector (cross) product - NB: Careful of operator precedence!
inline FVector	FVector::operator^( const FVector& a ) const
	{ return FVector( Y*a.Z-Z*a.Y , Z*a.X-X*a.Z , X*a.Y-Y*a.X ); }

// (JCL) Magnitude
inline	float	FVector::Magnitude() const
{
	return FSQRT((X*X)+(Y*Y)+(Z*Z));
}
inline	float	FVector::OneOverMagnitude() const
{
	return RSQRT((X*X)+(Y*Y)+(Z*Z));
}
/*
{
	float o;
	_asm
	{
		mov		eax, this
			movlps	xmm0, [eax]					; Get x and y into xmm0
			movss	xmm1, [eax+8]				; Get z into xmm1
			shufps	xmm0, xmm1, 01000100b		; Push [0,z,y,x] into xmm0
			
			mulps	xmm0, xmm0					; [0,x*x,y*y,z*z]
			movaps	xmm1, xmm0
			shufps	xmm1, xmm1, 11010010b		; [0,y*y,z*z,x*x]
			
			addps	xmm0, xmm1					; [0,x*x+y*y,y*y+z*z,x*x+z*z]
			shufps	xmm1, xmm1, 00000010b		; [c,c,c,y*y]
			addps	xmm0, xmm1					; [c,c,c,x*x+y*y+z*z]
			
			sqrtss	xmm1, xmm0
			
			movss	[o],xmm1				
	}
	return(o);
}
*/
inline	float	FVector::MagnitudeXY() const
{
	return FSQRT((X*X)+(Y*Y));
}
inline	float	FVector::OneOverMagnitudeXY() const
{
	return RSQRT((X*X)+(Y*Y));
}

// (JCL) 
inline	float	FVector::MagnitudeSq() const
{
	return float((X*X)+(Y*Y)+(Z*Z));
}
inline	float	FVector::MagnitudeSqXY() const
{
	return float((X*X)+(Y*Y));
}
// (JCL)
inline	float	FVector::Manhattan() const
{
	return fabsf(X)+fabsf(Y)+fabsf(Z);
}
inline	float	FVector::ManhattanXY() const
{
	return fabsf(X)+fabsf(Y);
}

// Normalisation
inline void	FVector::Normalise()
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
inline void	FVector::AproxNormalise()
{
	float	ds = (X*X)+(Y*Y)+(Z*Z);
	if(ds>0)
	{
		float scale = RSQRT(ds);
		X *= scale;
		Y *= scale;
		Z *= scale;
	}
}

inline FVector FVector::NormaliseAndScale(float scale)
{
	Normalise();
	(*this) *= scale;
	return *this;
}

inline void	FVector::MakeLook( SINT yaw , SINT pitch )
{
	X = FSIN(yaw)*FCOS(pitch);
	Y = -FCOS(yaw)*FCOS(pitch);
	Z = FSIN(pitch);
};

inline void	FVector::MakeLook( SINT yaw )
{
	X = FSIN(yaw);
	Y = -FCOS(yaw);
	Z = 0.0f;
};

inline void	FVector::MakeStrafe( SINT yaw , SINT pitch , SINT roll )
{
	X = FCOS(roll)*FCOS(yaw) - FSIN(roll)*FSIN(pitch)*FSIN(yaw);
	Y = FSIN(roll)*FSIN(pitch)*FCOS(yaw) + FCOS(roll)*FSIN(yaw);
	Z = FSIN(roll)*FCOS(pitch);
};

inline void	FVector::MakeStrafe( SINT yaw )
{
	X = FCOS(yaw);
	Y = FSIN(yaw);
	Z = 0.0f;
};

inline void	FVector::MakeUp( SINT yaw , SINT pitch , SINT roll )
{
	X = FSIN(roll)*FCOS(yaw) - FCOS(roll)*FSIN(pitch)*FSIN(yaw);
	Y = FCOS(roll)*FSIN(pitch)*FCOS(yaw) + FSIN(roll)*FSIN(yaw);
	Z = FCOS(roll)*FCOS(pitch);
};

// (JCL) bizarre combination function that adds the force to the vector such that
// the vector is not larger than the force in that direction if you see what I mean.
inline void	FVector::PushAndClip(FVector &force)
{

	float	prop=1 - ((*this*force) / force.MagnitudeSq() );
	if (prop<=0) return;
	*this+=force*prop;
};

// Sort of backwards version of the above. "this" is the force this time, and is clipped
// such that when added to "vel", it won't cause the projection to be greater than clipval
// this one also clips prop to <=1

// I'm pretty sure this doesn't work.  oh well
/*	void	InverseClip(FVector &vel, float clipval)
{

	float	prop=1 - ((*this*vel) / clipval );
	if (prop<=0  ) return;
	if (prop>=1.f) prop=1.f;
	*this*=prop;
};*/

inline void	FVector::Clip(const FVector &v)
{
	float p = (*this * v) / v.MagnitudeSq();
	if (p > 1.f)
	{
		*this -= v * (p - 1.f);
	}
}

inline void	FVector::Clip(float mag)
{
	float m=MagnitudeSq();
	float n=mag*mag;

	if (m>n)
	{
		*this*=sqrtf(n/m);
	};
};

inline void	FVector::ClipXY(float mag)
{
	float m=MagnitudeSqXY();
	float n=mag*mag;

	if (m>n)
	{
		float v = sqrtf(n/m);
		this->X *= v;
		this->Y *= v;
	};
};

inline FVector	FVector::SlideInNormal(FVector normal)
{
	return *this - (normal * (normal * (*this)) );
}

inline void	FVector::ReflectInNormal(FVector n)
{
	// Assumes n is normalised

	FVector m = - n * (*this * n);
	FVector r = *this + m;

	*this = r + r - *this;
};

inline void	FVector::ReflectInNormal(FVector n, float damp)
{
	// Assumes n is normalised
	// damp is percentage of velocity || to normal reflected.

	FVector m = - n * (*this * n);
	FVector r = *this + m;

	*this = r + r - *this - m * (1.f - damp);
};

inline FVector FVector::Reflect(FVector n)
{
	// Assumes n is normalised

	FVector m = - n * (*this * n);
	FVector r = *this + m;

	return r + r - *this;
};

// Comparison
inline BOOL	FVector::operator==( const FVector& a ) const { return ((X==a.X)&&(Y==a.Y)&&(Z==a.Z)); }
inline BOOL	FVector::operator!=( const FVector& a ) const { return ((X!=a.X)||(Y!=a.Y)||(Z!=a.Z)); }


inline float FVector::Azimuth() { return -atan2f(X,Y); } // in radians
inline float FVector::Elevation() { float m = Magnitude() ; if (m>0.0f) return asinf(Z/m); else return 0.0f; } // in radians

// Trace
inline void FVector::Trace() const {}

//****************************************************************************************************

// Construction
inline FMatrix::FMatrix() {};

inline FMatrix::FMatrix( const FVector& row0 , const FVector& row1 , const FVector& row2 )
{
	Row[0] = row0; Row[1] = row1; Row[2] = row2;
};

inline FMatrix::FMatrix( SINT yaw , SINT pitch , SINT roll )
{
	MakeRotation(yaw,pitch,roll);
};

inline FMatrix::FMatrix( float yaw, float pitch, float roll )
{
	MakeRotationF(yaw,pitch,roll);
};

// The existence of the copy constructor confuses the compiler and it can't do some optimisations.
//inline FMatrix::FMatrix(const FMatrix& v) { Row[0]=v.Row[0]; Row[1]=v.Row[1]; Row[2]=v.Row[2]; };

// Comparison
inline BOOL	FMatrix::operator==( const FMatrix& a ) const 
{
	return ((Row[0]==a.Row[0]) && (Row[1]==a.Row[1]) && (Row[2]==a.Row[2]));
};
inline BOOL	FMatrix::operator!=( const FMatrix& a ) const 
{
	return ((Row[0]!=a.Row[0]) || (Row[1]!=a.Row[1]) || (Row[2]!=a.Row[2]));
};

// Basic arithmetic and scalar multiples
inline FMatrix	FMatrix::operator+( const FMatrix& a ) const
	{ return FMatrix(Row[0]+a.Row[0],Row[1]+a.Row[1],Row[2]+a.Row[2]); };
inline FMatrix	FMatrix::operator-( const FMatrix& a ) const
	{ return FMatrix(Row[0]-a.Row[0],Row[1]-a.Row[1],Row[2]-a.Row[2]); };
inline FMatrix	FMatrix::operator*( float a ) const
	{ return FMatrix(Row[0]*a,Row[1]*a,Row[2]*a); };
inline FMatrix FMatrix::operator/( float a ) const
	{ return FMatrix(Row[0]/a,Row[1]/a,Row[2]/a); };
inline void	FMatrix::operator+=( const FMatrix& a )
	{ Row[0]+=a.Row[0]; Row[1]+=a.Row[1]; Row[2]+=a.Row[2]; };
inline void	FMatrix::operator-=( const FMatrix& a )
	{ Row[0]-=a.Row[0]; Row[1]-=a.Row[1]; Row[2]-=a.Row[2]; };
inline void	FMatrix::operator*=( float a )
	{ Row[0]*=a; Row[1]*=a; Row[2]*=a; };
inline void	FMatrix::operator/=( float a )
	{ Row[0]/=a; Row[1]/=a; Row[2]/=a; };

// Column extraction
inline FVector	FMatrix::Column0() const { return FVector(Row[0].X,Row[1].X,Row[2].X); };
inline FVector	FMatrix::Column1() const { return FVector(Row[0].Y,Row[1].Y,Row[2].Y); };
inline FVector	FMatrix::Column2() const { return FVector(Row[0].Z,Row[1].Z,Row[2].Z); };

// and similar ones for the rows, for tidiness
inline const FVector &FMatrix::Row0() const { return Row[0]; }
inline const FVector &FMatrix::Row1() const { return Row[1]; }
inline const FVector &FMatrix::Row2() const { return Row[2]; }

// Multiplication with vector
inline FVector	FMatrix::operator*( const FVector& a ) const
{
	return	FVector( (Row[0].X*a.X) + (Row[0].Y*a.Y) + (Row[0].Z*a.Z) ,
		(Row[1].X*a.X) + (Row[1].Y*a.Y) + (Row[1].Z*a.Z) ,
		(Row[2].X*a.X) + (Row[2].Y*a.Y) + (Row[2].Z*a.Z) );
}

/*
{
	FVector o;
	FVector *oa=&o;

	_asm
	{
		; Load matrix

		mov		eax, this
		movups	xmm3, [eax]					; [x2,z1,y1,x1]
		movups	xmm4, [eax+3]				; [x3,z2,y2,x2]
		movups	xmm5, [eax+6]				; [c ,z3,y3,x3]

		; Load vector

		mov		eax, a
		movlps	xmm0, [eax]					; Get x and y into xmm0
		movss	xmm1, [eax+8]				; Get z into xmm1
		shufps	xmm0, xmm1, 01000100b		; Push [0,z,y,x] into xmm0

		; x1 y1 z1 [x]
		; x2 y2 z2 [y] 
		; x3 y3 z3 [z]

		; x=x1*x+y1*y+z1*z
		; y=x2*x+y2*y+z2*z
		; z=x3*x+y3*y+z3*z

		mulps	xmm3,xmm0					; [0,z1*z,y1*y,x1*x]
		mulps	xmm4,xmm0					; [0,z2*z,y2*y,x2*x]
		mulps	xmm5,xmm0					; [0,z3*z,y3*y,x3*x]

		; Now accumulate

		movaps	xmm0,xmm3
		shufps	xmm0,xmm4, 00010001b		; [x2*x,y2*y,x1*x,y1*y]
		movaps	xmm6,xmm0
		addps	xmm6,xmm3					; [c,c,y1*y+x1*x,y1*y+x1*x]
		addps	xmm0,xmm4					; [c,y2*y+z2*z,c,c]
		shufps	xmm6,xmm6, 00000000b		; [y1*y+x1*x,y1*y+x1*x,y1*y+x1*x,y1*y+x1*x]
		addps	xmm6,xmm3					; [c,x1*x+y1*y+z1*z,c,c] +
		shufps	xmm0,xmm0, 10101010b		; [y2*y+z2*z,y2*y+z2*z,y2*y+z2*z,y2*y+z2*z]
		addps	xmm0,xmm4					; [c,c,c,x2*x+y2*y+z2*z] +
		movaps	xmm1,xmm5
		shufps	xmm1,xmm1, 00000000b		; [x3*x,x3*x,x3*x,x3*x]
		addps	xmm1,xmm5					; [c,z3*z+x3*x,y3*y+x3*x,c]
		shufps	xmm1,xmm1, 01010101b		; [y3*y+x3*x,y3*y+x3*x,y3*y+x3*x,y3*y+x3*x]
		addps	xmm1,xmm5					; [c,x3*x+y3*y+z3*z,c,c] +

		; And write to output

		shufps	xmm1,xmm1, 10101010b		; [z,z,z,z]
		shufps	xmm6,xmm6, 10101010b		; [x,x,x,x]

		mov		eax,oa

		movss	[eax],xmm6
		movss	[eax+4],xmm0
		movss	[eax+8],xmm1
	}

	return(o);
}*/

// Multiplication of transpose with vector
inline FVector	FMatrix::operator|( const FVector& a ) const
{
	return FVector(  Row[0].X*a.X+Row[1].X*a.Y+Row[2].X*a.Z,
					 Row[0].Y*a.X+Row[1].Y*a.Y+Row[2].Y*a.Z,
					 Row[0].Z*a.X+Row[1].Z*a.Y+Row[2].Z*a.Z);
};

// Transpose
inline FMatrix	FMatrix::Transpose() const { return FMatrix(Column0(),Column1(),Column2()); };
void	FMatrix::TransposeInPlace()
{
	float	t;
	t = Row[0].Y; Row[0].Y = Row[1].X; Row[1].X = t;
	t = Row[0].Z; Row[0].Z = Row[2].X; Row[2].X = t;
	t = Row[1].Z; Row[1].Z = Row[2].Y; Row[2].Y = t;
};

// Matrix multiply
inline FMatrix	FMatrix::operator*( const FMatrix& a ) const
{
	return FMatrix( FVector( Row[0].X*a.Row[0].X+Row[0].Y*a.Row[1].X+Row[0].Z*a.Row[2].X,
						     Row[0].X*a.Row[0].Y+Row[0].Y*a.Row[1].Y+Row[0].Z*a.Row[2].Y,
							 Row[0].X*a.Row[0].Z+Row[0].Y*a.Row[1].Z+Row[0].Z*a.Row[2].Z),
					FVector( Row[1].X*a.Row[0].X+Row[1].Y*a.Row[1].X+Row[1].Z*a.Row[2].X,
						     Row[1].X*a.Row[0].Y+Row[1].Y*a.Row[1].Y+Row[1].Z*a.Row[2].Y,
							 Row[1].X*a.Row[0].Z+Row[1].Y*a.Row[1].Z+Row[1].Z*a.Row[2].Z),
					FVector( Row[2].X*a.Row[0].X+Row[2].Y*a.Row[1].X+Row[2].Z*a.Row[2].X,
						     Row[2].X*a.Row[0].Y+Row[2].Y*a.Row[1].Y+Row[2].Z*a.Row[2].Y,
							 Row[2].X*a.Row[0].Z+Row[2].Y*a.Row[1].Z+Row[2].Z*a.Row[2].Z) );
};

// Determinant
inline float	FMatrix::Determinant() const
{
	float	result;

	result =  Row[0].X * ((Row[1].Y * Row[2].Z) - (Row[1].Z * Row[2].Y));
	result -= Row[0].Y * ((Row[1].X * Row[2].Z) - (Row[1].Z * Row[2].X));
	result += Row[0].Z * ((Row[1].X * Row[2].Y) - (Row[1].Y * Row[2].X));

	return result;
};

// Adjoint
inline FMatrix	FMatrix::Adjoint() const
{
	FMatrix result;

	result.Row[0].X =  ((Row[1].Y * Row[2].Z) - (Row[1].Z * Row[2].Y));
	result.Row[0].Y = -((Row[1].X * Row[2].Z) - (Row[1].Z * Row[2].X));
	result.Row[0].Z =  ((Row[1].X * Row[2].Y) - (Row[1].Y * Row[2].X));

	result.Row[1].X = -((Row[0].Y * Row[2].Z) - (Row[0].Z * Row[2].Y));
	result.Row[1].Y =  ((Row[0].X * Row[2].Z) - (Row[0].Z * Row[2].X));
	result.Row[1].Z = -((Row[0].X * Row[2].Y) - (Row[0].Y * Row[2].X));

	result.Row[2].X =  ((Row[0].Y * Row[1].Z) - (Row[0].Z * Row[1].Y));
	result.Row[2].Y = -((Row[0].X * Row[1].Z) - (Row[0].Z * Row[1].X));
	result.Row[2].Z =  ((Row[0].X * Row[1].Y) - (Row[0].Y * Row[1].X));

	return result;
};

// Inverse
inline FMatrix	FMatrix::Inverse() const
{
	FMatrix result = Adjoint();
	result.TransposeInPlace();
	result /= Determinant();

	return result;
};

inline void	FMatrix::MakeRotationYaw(SINT yaw)
{
	Row[0] = FVector( FCOS(yaw) , -FSIN(yaw) , 0.0f );
	Row[1] = FVector( FSIN(yaw) , FCOS(yaw) , 0.0f );
	Row[2] = FVector( 0.0f , 0.0f , 1.0f );
};

inline void	FMatrix::MakeRotationYawF(float yaw)
{
	Row[0] = FVector( cosf(yaw) , -sinf(yaw) , 0.0f );
	Row[1] = FVector( sinf(yaw) , cosf(yaw) , 0.0f );
	Row[2] = FVector( 0.0f , 0.0f , 1.0f );
};

inline void	FMatrix::MakeRotationRollF(float roll)
{
	Row[0] = FVector( cosf(roll) , 0.0f , sinf(roll) );
	Row[1] = FVector( 0.0f , 1.0f , 0.0f );
	Row[2] = FVector( -sinf(roll) , 0.0f , cosf(roll) );
};

inline void	FMatrix::MakeRotationPitchF(float pitch) //##GC
{
	Row[0] = FVector( 1.0f , 0.0f , 0.0f );
	Row[1] = FVector( 0.0f, cosf(pitch) ,-sinf(pitch) );
	Row[2] = FVector( 0.0f, sinf(pitch), cosf(pitch) );
};

inline void	FMatrix::MakeRotation( SINT yaw , SINT pitch , SINT roll )
{
	Row[0] = FVector( FCOS(roll) , 0.0f , FSIN(roll) );
	Row[1] = FVector( 0.0f , 1.0f , 0.0f );
	Row[2] = FVector( -FSIN(roll) , 0.0f , FCOS(roll) );

	FMatrix	temp;
	temp.Row[0] = FVector( 1.0f , 0.0f , 0.0f );
	temp.Row[1] = FVector( 0.0f , FCOS(pitch) , -FSIN(pitch) );
	temp.Row[2] = FVector( 0.0f , FSIN(pitch) , FCOS(pitch) );

	*this = temp*(*this);

	temp.Row[0] = FVector( FCOS(yaw) , -FSIN(yaw) , 0.0f );
	temp.Row[1] = FVector( FSIN(yaw) , FCOS(yaw) , 0.0f );
	temp.Row[2] = FVector( 0.0f , 0.0f , 1.0f );

	*this = temp*(*this);
};

inline void	FMatrix::MakeRotationF( float yaw , float pitch , float roll )
{
	float cy=cosf(yaw);
	float sy=sinf(yaw);
	float cr=cosf(roll);
	float sr=sinf(roll);
	float cp=cosf(pitch);
	float sp=sinf(pitch);

	Row[0].X = ((cy * cr) - (sy * sp * sr));
	Row[0].Y = -(sy * cp),
	Row[0].Z = ((cy * sr) + (sy * sp * cr));
	Row[1].X = ((sy * cr) + (cy * sp * sr));
	Row[1].Y =  (cy * cp),
	Row[1].Z = ((sy * sr) - (cy * sp * cr));
	Row[2].X = -(cp * sr);
	Row[2].Y =   sp;
	Row[2].Z =  (cp * cr);

/*
	Row[0] = FVector( (float)cos(roll) , 0.0f , (float)sin(roll) );
	Row[1] = FVector( 0.0f , 1.0f , 0.0f );
	Row[2] = FVector( -(float)sin(roll) , 0.0f , (float)cos(roll) );

	FMatrix	temp;
	temp.Row[0] = FVector( 1.0f , 0.0f , 0.0f );
	temp.Row[1] = FVector( 0.0f , (float)cos(pitch) , -(float)sin(pitch) );
	temp.Row[2] = FVector( 0.0f , (float)sin(pitch) , (float)cos(pitch) );

	*this = temp*(*this);

	temp.Row[0] = FVector( (float)cos(yaw) , -(float)sin(yaw) , 0.0f );
	temp.Row[1] = FVector( (float)sin(yaw) , (float)cos(yaw) , 0.0f );
	temp.Row[2] = FVector( 0.0f , 0.0f , 1.0f );

	*this = temp*(*this);
	*/
};

inline void	FMatrix::MakeInvertRotation( SINT yaw , SINT pitch , SINT roll )
{
	yaw = -yaw; pitch = -pitch; roll = -roll;

	Row[0] = FVector( FCOS(yaw) , -FSIN(yaw) , 0.0f );
	Row[1] = FVector( FSIN(yaw) , FCOS(yaw) , 0.0f );
	Row[2] = FVector( 0.0f , 0.0f , 1.0f );

	FMatrix temp;
	temp.Row[0] = FVector( 1.0f , 0.0f , 0.0f );
	temp.Row[1] = FVector( 0.0f , FCOS(pitch) , FSIN(pitch) );
	temp.Row[2] = FVector( 0.0f , -FSIN(pitch) , FCOS(pitch) );

	*this = temp*(*this);

	temp.Row[0] = FVector( FCOS(roll) , 0.0f , FSIN(roll) );
	temp.Row[1] = FVector( 0.0f , 1.0f , 0.0f );
	temp.Row[2] = FVector( -FSIN(roll) , 0.0f , FCOS(roll) );

	*this = temp*(*this);
}

// (JCL 20/6) Shamelessly nicked off Ian
inline void	FMatrix::MakeGeneralAxisRotation(FVector u, SINT theta)
// rotates about an arbitrary unit vector axis u, (RH coords)
//	theta11 = angle of clockwise rotation [0..TRIG_DEGREES]
{
	float
			s	= FSIN(theta),
			c	= FCOS(theta),
			mc	= (1.0f) - c,
			uxx = u.X*u.X,
			uyy = u.Y*u.Y,
			uzz = u.Z*u.Z,
			uxs	= u.X*s,
			uys	= u.Y*s,		
			uzs	= u.Z*s,
			uxymc = (u.X*u.Y)*mc,
			uyzmc = (u.Y*u.X)*mc,
			uzxmc = (u.Z*u.Z)*mc,
			c_1muxx = c*((1.0f)-uxx),
			c_1muyy = c*((1.0f)-uyy),
			c_1muzz = c*((1.0f)-uzz);

	// done : 15 mul, 13 adds, 2 table lookups
	Row[0].X=uxx+c_1muxx;	Row[0].Y=uxymc-uzs;		Row[0].Z=uzxmc+uys;
	Row[1].X=uxymc+uzs;		Row[1].Y=uyy+c_1muyy;	Row[1].Z=uyzmc-uxs;
	Row[2].X=uzxmc-uys;		Row[2].Y=uyzmc+uxs;		Row[2].Z=uzz+c_1muzz;
}

inline void	FMatrix::MakeGeneralAxisRotationF(FVector u, float theta)
// rotates about an arbitrary unit vector axis u, (RH coords)
//	theta11 = angle of clockwise rotation [0..TRIG_DEGREES]
{
	float
			s	= sinf(theta),
			c	= cosf(theta),
			mc	= (1.0f) - c,
			uxx = u.X*u.X,
			uyy = u.Y*u.Y,
			uzz = u.Z*u.Z,
			uxs	= u.X*s,
			uys	= u.Y*s,		
			uzs	= u.Z*s,
			uxymc = (u.X*u.Y)*mc,
			uyzmc = (u.Y*u.X)*mc,
			uzxmc = (u.Z*u.Z)*mc,
			c_1muxx = c*((1.0f)-uxx),
			c_1muyy = c*((1.0f)-uyy),
			c_1muzz = c*((1.0f)-uzz);

	// done : 15 mul, 13 adds, 2 table lookups
	Row[0].X=uxx+c_1muxx;	Row[0].Y=uxymc-uzs;		Row[0].Z=uzxmc+uys;
	Row[1].X=uxymc+uzs;		Row[1].Y=uyy+c_1muyy;	Row[1].Z=uyzmc-uxs;
	Row[2].X=uzxmc-uys;		Row[2].Y=uyzmc+uxs;		Row[2].Z=uzz+c_1muzz;
}


// SRG	the above function does not seem to work correctly.
// If this happens to you try the new version below !!!!

// Note: axis must be a unit vector !!!!!
//       angle is in radians

inline void	FMatrix::NewMakeGeneralAxisRotationF(FVector axis, float angle)
{
    float cs = cosf(angle);
	float sn = sinf(angle);

	float x = axis.X;
	float y = axis.Y;
	float z = axis.Z;

	float omc = 1.0f-cs;
	float x2 = x*x, y2 = y*y, z2 = z*z;
	float xy = x*y, xz = x*z, yz = y*z;
	float snx = sn*x, sny = sn*y, snz = sn*z;

	Row[0].X = 1.0f-omc*(y2+z2);
	Row[0].Y = +snz+omc*xy;
	Row[0].Z = -sny+omc*xz;
	Row[1].X = -snz+omc*xy;
	Row[1].Y = 1.0f-omc*(x2+z2);
	Row[1].Z = +snx+omc*yz;
	Row[2].X = +sny+omc*xz;
	Row[2].Y = -snx+omc*yz;
	Row[2].Z = 1.0f-omc*(x2+y2);
}



inline void	FMatrix::MakeGeneralAxisRotationSC(FVector u, float s, float c)
// rotates about an arbitrary unit vector axis u, (RH coords)
//	theta11 = angle of clockwise rotation [0..TRIG_DEGREES]
{
	float
			mc	= (1.0f) - c,
			uxx = u.X*u.X,
			uyy = u.Y*u.Y,
			uzz = u.Z*u.Z,
			uxs	= u.X*s,
			uys	= u.Y*s,		
			uzs	= u.Z*s,
			uxymc = (u.X*u.Y)*mc,
			uyzmc = (u.Y*u.X)*mc,
			uzxmc = (u.Z*u.Z)*mc,
			c_1muxx = c*((1.0f)-uxx),
			c_1muyy = c*((1.0f)-uyy),
			c_1muzz = c*((1.0f)-uzz);

	// done : 15 mul, 13 adds, 2 table lookups
	Row[0].X=uxx+c_1muxx;	Row[0].Y=uxymc-uzs;		Row[0].Z=uzxmc+uys;
	Row[1].X=uxymc+uzs;		Row[1].Y=uyy+c_1muyy;	Row[1].Z=uyzmc-uxs;
	Row[2].X=uzxmc-uys;		Row[2].Y=uyzmc+uxs;		Row[2].Z=uzz+c_1muzz;
}

// when linearly interpolating matrixes, this is all you have to do to make the result orthonormal
inline void FMatrix::NormaliseVectorLengthsOnly()
{
	Row[0].Normalise();
	Row[1].Normalise();
	Row[2].Normalise();
}

// JCL 20/6 - fix up matrix errors by normalising each row.
// (This is, of course, complete bollocks.)
inline void	FMatrix::Normalise()
{
	// 0 most dominant
	Row[0].Normalise();
	Row[1].Normalise();
//		Row[2].Normalise();
	Row[2]=Row[0]^Row[1];
	Row[2].Normalise();
	Row[1] = Row[2] ^ Row[0];
}

inline void	FMatrix::Normalise2()
{	
	// 2 most dominant, then 0 then 1
	Row[0].Normalise();
	Row[2].Normalise();
	Row[1]=Row[2]^Row[0];
	Row[1].Normalise();
	Row[0]=Row[1]^Row[2];		
	Row[0].Normalise();
}

inline void	FMatrix::Normalise3()
{	
	// 2 most dominant, then 1 then 0
	Row[1].Normalise();
	Row[2].Normalise();
	Row[0]=Row[1]^Row[2];
	Row[0].Normalise();
	Row[1]=Row[2]^Row[0];		
	Row[1].Normalise();
}

// Some useful matrices
inline void	FMatrix::MakeNull() { Row[0]=Row[1]=Row[2]=FVector(0.0f,0.0f,0.0f); };
inline void	FMatrix::MakeID() { Row[0] = FVector(1.0f,0.0f,0.0f); Row[1] = FVector(0.0f,1.0f,0.0f); Row[2] = FVector(0.0f,0.0f,1.0f); };	

// Trace
inline void	FMatrix::Trace() const {};

// look matrix
//!! Optimise this
inline void	FMatrix::BuildLookMatrix(FVector v)
{
	v.Normalise();  // is this needed?

	SINT	axis;
	float	max;

	// Find the largest component of the surface normal
	max = fabsf(v.X);
	axis = 0;
	if (fabsf(v.Y) > max)
	{
		axis = 1;
		max = fabsf(v.Y);
	}
	if (fabsf(v.Z) > max)
		axis = 2;

	FVector	vec1,vec2;

	switch( axis)
	{
	case 0:
		// Its X, so cross with Y
		vec1 = FVector( 0, 0, 1) ^ v;
		vec1.Normalise();
		vec2 = v ^ vec1;
		vec2.Normalise();
		break;

	case 1:
		// Its Y, so ok to use X
		vec1 = FVector( 1, 0, 0) ^ v;
		vec1.Normalise();
		vec2 = v ^ vec1;
		vec2.Normalise();
		break;

	case 2:
		// Its Z, so ok to use X
		vec1 = FVector( 1, 0, 0) ^ v;
		vec1.Normalise();
		vec2 = v ^ vec1;
		vec2.Normalise();
		break;
	}

	// Build matrix from vectors
	FVector	newnormal = -v;
//		newnormal.Z = -newnormal.Z;

//		mOrientation = FMatrix( vec2, vec1, newnormal);
	Row[0] = vec2;
	Row[1] = vec1;
	Row[2] = newnormal;

	TransposeInPlace();
}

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

inline void	FMatrix::BuildLookMatrix(FVector lookat, FVector upv)  
{
	// Builds a lookat matrix from the given lookat and up vectors
	// This can cope with "arbitary" (ie non-orthagonal look/up vector pairs)

	FVector look=-lookat;
	FVector up=upv;

	FVector right = look ^ up; 
	FVector realup = look ^ right;

	right.Normalise();
	realup.Normalise();
	look.Normalise();

	Row[0].X=right.X;	Row[0].Y=realup.X;	Row[0].Z=look.X;	
	Row[1].X=right.Y;	Row[1].Y=realup.Y;	Row[1].Z=look.Y;
	Row[2].X=right.Z;	Row[2].Y=realup.Z;	Row[2].Z=look.Z;
}

inline void	FMatrix::ScaleByVector(FVector v) // scale all elements 
{
	Row[0].X*=v.X;Row[0].Y*=v.Y;Row[0].Z*=v.Z;
	Row[1].X*=v.X;Row[1].Y*=v.Y;Row[1].Z*=v.Z;
	Row[2].X*=v.X;Row[2].Y*=v.Y;Row[2].Z*=v.Z;
}

#endif
