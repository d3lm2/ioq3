#pragma once

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

typedef float vec_t;
typedef vec_t vec2_t[2];
typedef vec_t vec3_t[3];
typedef vec_t vec4_t[4];
typedef vec_t vec5_t[5];

typedef vec_t quat_t[4];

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

typedef	int	fixed4_t;
typedef	int	fixed8_t;
typedef	int	fixed16_t;

#define DotProduct(x,y)			((x)[0]*(y)[0]+(x)[1]*(y)[1]+(x)[2]*(y)[2])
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

#define Matrix2Multiply(in1,in2,out) \
do { \
_Pragma("omp simd") \
for(size_t R = 0; R < 2; R++) \
	for(size_t C = 0; C < 2; C++) \
		((vec2_t*)out)[R][C] = ((vec2_t*)in1)[R][C] * ((vec2_t*)in2)[C][R]; \
} while(0)

#define MatrixMultiply(in1,in2,out) \
do { \
_Pragma("omp simd") \
for(size_t R = 0; R < 3; R++) \
	for(size_t C = 0; C < 3; C++) \
		((vec3_t*)out)[R][C] = ((vec3_t*)in1)[R][C] * ((vec3_t*)in2)[C][R]; \
} while(0)

#define Matrix4Multiply(in1,in2,out) \
do { \
_Pragma("omp simd") \
for(size_t R = 0; R < 4; R++) \
	for(size_t C = 0; C < 4; C++) \
		((vec4_t*)out)[R][C] = ((vec4_t*)in1)[R][C] * ((vec4_t*)in2)[C][R]; \
} while(0)


