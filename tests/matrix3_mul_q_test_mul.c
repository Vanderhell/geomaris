#include <geomaris/geomaris_matrix3_mul_q.h>
#include <geomaris/geomaris_matrix3_vector_q.h>
#include <limits.h>
#include <stddef.h>
#include <stdint.h>

#define CHECK(c) do { if (!(c)) return __LINE__; } while (0)
static uint32_t next(uint32_t *s) { *s=*s*UINT32_C(1664525)+UINT32_C(1013904223); return *s; }
static int16_t as_i16(uint32_t x) { int32_t v=(int32_t)(x&UINT32_C(0xffff)); if(v>=32768) v-=65536; return (int16_t)v; }
static int equal(const geomaris_matrix3_q15 *a,const geomaris_matrix3_q15 *b) { size_t i; for(i=0;i<9u;++i) if(a->element[i]!=b->element[i]) return 0; return 1; }

/* Oracle uses signed division/remainder and adjusts the truncated quotient. */
static int64_t oracle_round(int64_t sum)
{
    int64_t q=sum/INT64_C(32768), r=sum%INT64_C(32768);
    uint64_t mag=r<0?(uint64_t)(-r):(uint64_t)r;
    if(mag*UINT64_C(2)>UINT64_C(32768) ||
       (mag*UINT64_C(2)==UINT64_C(32768) && q%2!=0)) q+=sum<0?-1:1;
    return q;
}
static int oracle_mul(const geomaris_matrix3_q15 *a,const geomaris_matrix3_q15 *b,geomaris_matrix3_q15 *out)
{
    geomaris_matrix3_q15 tmp; size_t r,c,k;
    for(r=0;r<3u;++r) for(c=0;c<3u;++c) {
        int64_t sum=0,rounded;
        for(k=0;k<3u;++k) sum+=(int64_t)a->element[r*3u+k]*b->element[k*3u+c];
        rounded=oracle_round(sum);
        if(rounded<INT16_MIN||rounded>INT16_MAX) return 0;
        tmp.element[r*3u+c]=(int16_t)rounded;
    }
    *out=tmp; return 1;
}
static int via_columns(const geomaris_matrix3_q15 *a,const geomaris_matrix3_q15 *b,geomaris_matrix3_q15 *out)
{
    geomaris_matrix3_q15 tmp; size_t c,r; int32_t v[3]; int16_t col[3];
    for(c=0;c<3u;++c) {
        for(r=0;r<3u;++r) col[r]=b->element[r*3u+c];
        if(!geomaris_matrix3_vector_q(a,col,v)) return 0;
        for(r=0;r<3u;++r) { if(v[r]<INT16_MIN||v[r]>INT16_MAX) return 0; tmp.element[r*3u+c]=(int16_t)v[r]; }
    }
    *out=tmp; return 1;
}

int main(void)
{
    static const int16_t edge[]={INT16_MIN,-32767,-1,0,1,32766,INT16_MAX};
    static const int16_t ties[]={-7,-5,-3,-1,1,3,5,7};
    geomaris_matrix3_q15 a={{0}},b={{0}},expected={{11,22,33,44,55,66,77,88,99}},actual,saved;
    uint32_t state=UINT32_C(0x535A1),n; size_t slot,i,j,r,c;
    int valid;
    actual=expected;
    CHECK(!geomaris_matrix3_mul_q(NULL,&b,&actual)&&equal(&actual,&expected));
    CHECK(!geomaris_matrix3_mul_q(&a,NULL,&actual)&&equal(&actual,&expected));
    CHECK(!geomaris_matrix3_mul_q(&a,&b,NULL));

    /* Exhaust every int16 value in every left and right coefficient slot. */
    for(slot=0;slot<9u;++slot) for(i=0;i<65536u;++i) {
        int32_t x=(int32_t)i-32768; size_t row=slot/3u,k=slot%3u;
        a=(geomaris_matrix3_q15){{0}}; b=(geomaris_matrix3_q15){{0}};
        a.element[slot]=(int16_t)x; b.element[k*3u+row]=INT16_MAX;
        valid=oracle_mul(&a,&b,&expected); CHECK(geomaris_matrix3_mul_q(&a,&b,&actual)==(valid!=0));
        if(valid) CHECK(equal(&actual,&expected));
        a=(geomaris_matrix3_q15){{0}}; b=(geomaris_matrix3_q15){{0}};
        b.element[slot]=(int16_t)x; a.element[slot%3u*3u+slot/3u]=INT16_MAX;
        valid=oracle_mul(&a,&b,&expected); CHECK(geomaris_matrix3_mul_q(&a,&b,&actual)==(valid!=0));
        if(valid) CHECK(equal(&actual,&expected));
    }

    /* Explicit halfway cases, endpoint matrices, and output overflow atomicity. */
    for(i=0;i<sizeof edge/sizeof edge[0];++i) {
        a=(geomaris_matrix3_q15){{0}}; b=(geomaris_matrix3_q15){{0}};
        a.element[0]=edge[i]; b.element[0]=INT16_MAX;
        valid=oracle_mul(&a,&b,&expected); actual=(geomaris_matrix3_q15){{11,22,33,44,55,66,77,88,99}};
        CHECK(geomaris_matrix3_mul_q(&a,&b,&actual)==(valid!=0));
        if(valid) CHECK(equal(&actual,&expected));
    }
    for(i=0;i<sizeof ties/sizeof ties[0];++i) {
        a=(geomaris_matrix3_q15){{0}}; b=(geomaris_matrix3_q15){{0}};
        a.element[0]=ties[i]; b.element[0]=16384;
        CHECK(oracle_mul(&a,&b,&expected));
        CHECK(geomaris_matrix3_mul_q(&a,&b,&actual)&&equal(&actual,&expected));
    }
    a=(geomaris_matrix3_q15){{INT16_MIN,INT16_MIN,INT16_MIN,INT16_MIN,INT16_MIN,INT16_MIN,INT16_MIN,INT16_MIN,INT16_MIN}};
    b=a; actual=(geomaris_matrix3_q15){{11,22,33,44,55,66,77,88,99}}; saved=actual;
    CHECK(!geomaris_matrix3_mul_q(&a,&b,&actual)&&equal(&actual,&saved));

    /* 19,683 bounded three-term coefficient tuples against a mixed-sign vector. */
    for(i=0;i<27u;++i) for(j=0;j<27u;++j) for(n=0;n<27u;++n) {
        a=(geomaris_matrix3_q15){{0}}; b=(geomaris_matrix3_q15){{0}};
        a.element[0]=(int16_t)((int32_t)i-13); a.element[1]=(int16_t)((int32_t)j-13); a.element[2]=(int16_t)((int32_t)n-13);
        b.element[0]=7; b.element[3]=-9; b.element[6]=11;
        valid=oracle_mul(&a,&b,&expected); CHECK(geomaris_matrix3_mul_q(&a,&b,&actual)==(valid!=0));
        if(valid) CHECK(equal(&actual,&expected));
    }

    for(n=0;n<100000u;++n) {
        geomaris_matrix3_q15 via;
        for(i=0;i<9u;++i) { a.element[i]=as_i16(next(&state)); b.element[i]=as_i16(next(&state)); }
        saved=(geomaris_matrix3_q15){{11,22,33,44,55,66,77,88,99}}; actual=saved;
        valid=oracle_mul(&a,&b,&expected);
        CHECK(geomaris_matrix3_mul_q(&a,&b,&actual)==(valid!=0));
        CHECK(via_columns(&a,&b,&via)==(valid!=0));
        if(valid) { CHECK(equal(&actual,&expected)); CHECK(equal(&actual,&via)); }
        else CHECK(equal(&actual,&saved));
    }

    /* Transpose identity and exact in-place aliases. */
    for(n=0;n<10000u;++n) {
        geomaris_matrix3_q15 at,bt,product,product_t,right_product;
        for(i=0;i<9u;++i) { a.element[i]=as_i16(next(&state)); b.element[i]=as_i16(next(&state)); }
        for(r=0;r<3u;++r) for(c=0;c<3u;++c) { at.element[r*3u+c]=a.element[c*3u+r]; bt.element[r*3u+c]=b.element[c*3u+r]; }
        { int product_valid=geomaris_matrix3_mul_q(&a,&b,&product);
          int transpose_valid=geomaris_matrix3_mul_q(&bt,&at,&right_product);
          CHECK(product_valid==transpose_valid);
          if(!product_valid) continue; }
        for(r=0;r<3u;++r) for(c=0;c<3u;++c) product_t.element[r*3u+c]=product.element[c*3u+r];
        CHECK(equal(&product_t,&right_product));
    }
    a=(geomaris_matrix3_q15){{32767,0,0,0,32767,0,0,0,32767}};
    b=(geomaris_matrix3_q15){{1000,-2000,3000,4000,5000,-6000,7000,8000,9000}};
    CHECK(oracle_mul(&a,&b,&expected)); actual=a;
    CHECK(geomaris_matrix3_mul_q(&actual,&b,&actual)&&equal(&actual,&expected));
    actual=b; CHECK(geomaris_matrix3_mul_q(&a,&actual,&actual)&&equal(&actual,&expected));
    return 0;
}
