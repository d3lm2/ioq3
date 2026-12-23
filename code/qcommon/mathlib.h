#pragma once

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

/* floating-point types */
typedef float vec_t;
typedef vec_t vec2_t[2];
typedef vec_t vec3_t[3];
typedef vec_t vec4_t[4];
typedef vec_t vec5_t[5];
typedef vec_t quat_t[4];

typedef vec2_t mat2_t[2];
typedef vec3_t mat3_t[3];
typedef vec4_t mat4_t[4];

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


static ID_INLINE vec_t vec_dot(size_t n, const vec_t a[n], const vec_t b[n])
{
	vec_t dst = 0.0f;
	#pragma omp simd reduction(+:dst)
	for(size_t i = 0; i < n; i++)
		dst += a[i] * b[i];
	return dst;
}

#define DotProduct(x,y) vec_dot(3,x,y)
#define VectorSubtract(a,b,c)	((c)[0]=(a)[0]-(b)[0],(c)[1]=(a)[1]-(b)[1],(c)[2]=(a)[2]-(b)[2])
#define VectorAdd(a,b,c)		((c)[0]=(a)[0]+(b)[0],(c)[1]=(a)[1]+(b)[1],(c)[2]=(a)[2]+(b)[2])
#define	VectorScale(v, s, o)	((o)[0]=(v)[0]*(s),(o)[1]=(v)[1]*(s),(o)[2]=(v)[2]*(s))
#define	VectorMA(v, s, b, o)	((o)[0]=(v)[0]+(b)[0]*(s),(o)[1]=(v)[1]+(b)[1]*(s),(o)[2]=(v)[2]+(b)[2]*(s))
#define VectorClear(a)			((a)[0]=(a)[1]=(a)[2]=0)
#define VectorNegate(a,b)		((b)[0]=-(a)[0],(b)[1]=-(a)[1],(b)[2]=-(a)[2])
#define VectorSet(v, x, y, z)	((v)[0]=(x), (v)[1]=(y), (v)[2]=(z))

#define Vector2Copy(a,b)	(*(vec2struct_t *)(b)=*(vec2struct_t *)(a))
#define VectorCopy(a,b)		(*(vec3struct_t *)(b)=*(vec3struct_t *)(a))
#define Vector4Copy(a,b)	(*(vec4struct_t *)(b)=*(vec4struct_t *)(a))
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
