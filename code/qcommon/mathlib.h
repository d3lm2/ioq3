#pragma once

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#define OffsetByteToFloat(a)    ((float)(a) * 1.0f/127.5f - 1.0f)
#define FloatToOffsetByte(a)    (byte)((a) * 127.5f + 128.0f)
#define ByteToFloat(a)          ((float)(a) * 1.0f/255.0f)
#define FloatToByte(a)          (byte)((a) * 255.0f)
#ifndef SGN
#define SGN(x) (((x) >= 0) ? !!(x) : -1)
#endif

#ifndef MAX
#define MAX(a,b) ((a) > (b) ? (a) : (b))
#endif

#ifndef MIN
#define MIN(a,b) ((a) < (b) ? (a) : (b))
#endif

#ifndef CLAMP
#define CLAMP(a,b,c) MIN(MAX((a),(b)),(c))
#endif


/* floating-point types */
typedef float vec_t;
typedef vec_t vec2_t[2];
typedef vec_t vec3_t[3];
typedef vec_t vec4_t[4];
typedef vec_t vec5_t[5];
typedef vec_t quat_t[4];

typedef vec_t  mat2_t[4];
typedef vec_t  mat3_t[9];
typedef vec_t  mat4_t[16];

typedef struct {
	vec_t	v[2];
} vec2struct_t;
typedef struct {
	vec_t	v[3];
} vec3struct_t;
typedef struct {
	vec_t	v[4];
} vec4struct_t;
typedef struct {
	vec_t	v[5];
} vec5struct_t;

/* integer types */
typedef int ivec_t;
typedef ivec_t ivec2_t[2];
typedef ivec_t ivec3_t[3];
typedef ivec_t ivec4_t[4];

typedef	ivec_t	fixed4_t;
typedef	ivec_t	fixed8_t;
typedef	ivec_t	fixed16_t;

static ID_INLINE double vec_dot(size_t n, const vec_t a[n], const vec_t b[n])
{
	double dst = 0.0f;
	#pragma omp simd reduction(+:dst)
	for(size_t i = 0; i < n; i++)
		dst += a[i] * b[i];
	return dst;
}

static ID_INLINE int64_t ivec_dot(size_t n, const ivec_t a[n], const ivec_t b[n])
{
	int64_t dst = 0;
	#pragma omp simd reduction(+:dst)
	for(size_t i = 0; i < n; i++)
		dst += a[i] * b[i];
	return dst;
}

static ID_INLINE int VectorCompare(const vec3_t v1, const vec3_t v2)
{
	if(v1[0] != v2[0] || v1[1] != v2[1] || v1[2] != v2[2])
	{
		return 0;
	}
	return 1;
}
static ID_INLINE int VectorCompare4(const vec4_t v1, const vec4_t v2)
{
	if(v1[0] != v2[0] || v1[1] != v2[1] || v1[2] != v2[2] || v1[3] != v2[3])
	{
		return 0;
	}
	return 1;
}

static ID_INLINE int VectorCompare5(const vec5_t v1, const vec5_t v2)
{
	if(v1[0] != v2[0] || v1[1] != v2[1] || v1[2] != v2[2] || v1[3] != v2[3] || v1[4] != v2[4])
	{
		return 0;
	}
	return 1;
}

#define vec_bop(n,op,a,b,out) \
do { \
_Pragma("omp simd") \
for(size_t _i = 0; _i < (size_t)n; _i++) \
	(out)[_i] = (a)[_i] op (b)[_i]; \
} while(0)
#define vec_bops(n,op,a,s,out) \
do { \
_Pragma("omp simd") \
for(size_t _i = 0; _i < (size_t)n; _i++) \
	(out)[_i] = (a)[_i] op (s); \
} while(0)

#define vec_uop(n,op,a,out) \
do { \
_Pragma("omp simd") \
for(size_t _i = 0; _i < (size_t)n; _i++) \
	(out)[_i] = op (a)[_i]; \
} while(0)
#define vec_uops(n,op,s,out) \
do { \
_Pragma("omp simd") \
for(size_t _i = 0; _i < (size_t)n; _i++) \
	(out)[_i] = op (s); \
} while(0)

#define vec_set1(n,s,out) \
do { \
_Pragma("omp simd") \
for(size_t _i = 0; _i < n; _i++) \
	(out)[_i] = (s); \
} while(0)

/* unary operators */
#define vec_ne(n,out)         vec_set1(n,0,out)
#define vec_id(n,out)         vec_set1(n,1,out)
#define vec_neg(n,a,b)        vec_uop(n,-,a,b)
#define VectorClear(a)        vec_ne(3,a)
#define VectorClear4(a)       vec_ne(4,a)

#define Vector2Set(v,x,y)      ((v)[0] = x,(v)[1] = y)
#define VectorSet(v,x,y,z)     ((v)[0] = x,(v)[1] = y,(v)[2] = z)
#define Vector4Set(v,x,y,z,w)  ((v)[0] = x,(v)[1] = y,(v)[2] = z,(v)[3] = w)

/* binary arithmetic operators */
#define vec_add(n,a,b,c)      vec_bop(n,+,a,b,c)
#define vec_sub(n,a,b,c)      vec_bop(n,-,a,b,c)
#define vec_mul(n,a,b,c)      vec_bop(n,*,a,b,c)
#define vec_div(n,a,b,c)      vec_bop(n,/,a,b,c)
#define vec_scale(n,v,s,o)    vec_bops(n,*,v,s,o)

#define VectorAdd(a,b,c)      vec_add(3,a,b,c)
#define VectorSub(a,b,c)      vec_sub(3,a,b,c)
#define VectorMul(a,b,c)      vec_mul(3,a,b,c)
#define VectorDiv(a,b,c)      vec_div(3,a,b,c)
#define	Vector2Scale(v,s,o)   vec_scale(2,v,s,o)
#define	VectorScale(v,s,o)    vec_scale(3,v,s,o)
#define	Vector4Scale(v,s,o)   vec_scale(4,v,s,o)

#define DotProduct(x,y)       vec_dot(3,x,y)
#define DotProduct4(x,y)      vec_dot(4,x,y)

#define	VectorMA(v, s, b, o)	  ((o)[0]=(v)[0]+(b)[0]*(s),(o)[1]=(v)[1]+(b)[1]*(s),(o)[2]=(v)[2]+(b)[2]*(s))


#define Vector2Copy(a,b)	(*(vec2struct_t *)(b)=*(vec2struct_t *)(a))
#define VectorCopy(a,b)		(*(vec3struct_t *)(b)=*(vec3struct_t *)(a))
#define Vector4Copy(a,b)	(*(vec4struct_t *)(b)=*(vec4struct_t *)(a))
#define Vector5Copy(a,b)	(*(vec5struct_t *)(b)=*(vec5struct_t *)(a))
#define Byte4Copy(a,b)		Vector4Copy(a,b)
#define QuatCopy(a,b)		Vector4Copy(a,b)

#define	Snap2Vector(v) {v[0]=((int)(v[0]));v[1]=((int)(v[1]));}
#define	SnapVector(v) {v[0]=((int)(v[0]));v[1]=((int)(v[1]));v[2]=((int)(v[2]));}
#define	Snap4Vector(v) {v[0]=((int)(v[0]));v[1]=((int)(v[1]));v[2]=((int)(v[2]));v[3]=((int)(v[3]));}

#define mat_set1(n,s,out) \
do { \
_Pragma("omp simd") \
for(size_t R = 0; R < n; R++) \
	for(size_t C = 0; C < n; C++) \
		((vec##n##_t *)out)[R][C] = (vec_t)s; \
} while(0)

#define mat_ne(n,out) mat_set1(n,0,out)
#define mat_id(n,out) mat_set1(n,1,out)
#define mat_cp(n,in,out) \
do { \
_Pragma("omp simd") \
for(size_t R = 0; R < n; R++) \
	for(size_t C = 0; C < n; C++) \
		((vec##n##_t *)out)[R][C] = ((vec##n##_t *)in)[R][C]; \
} while(0)

#define mat_tp(n,in,out) \
do { \
_Pragma("omp simd") \
for(size_t R = 0; R < n; R++) \
	for(size_t C = 0; C < n; C++) \
		((vec##n##_t *)out)[R][C] = ((vec##n##_t *)in)[C][R]; \
} while(0)

#define mat_mul(n,in1,in2,out) \
do { \
_Pragma("omp simd") \
for(size_t R = 0; R < n; R++) \
	for(size_t C = 0; C < n; C++) \
		((vec##n##_t *)out)[R][C] = ((vec##n##_t *)in1)[R][C] * ((vec##n##_t *)in2)[C][R]; \
} while(0)

/*
void Mat4Transform( const mat4_t in1, const vec4_t in2, vec4_t out );
qboolean Mat4Compare(const mat4_t a, const mat4_t b);
void Mat4Dump( const mat4_t in );
void Mat4Translation( vec3_t vec, mat4_t out );
void Mat4Ortho( float left, float right, float bottom, float top, float znear, float zfar, mat4_t out );
void Mat4View(vec3_t axes[3], vec3_t origin, mat4_t out);
void Mat4SimpleInverse( const mat4_t in, mat4_t out);
*/
