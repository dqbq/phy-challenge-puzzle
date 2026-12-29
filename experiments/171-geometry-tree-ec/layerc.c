/* Layer C exact type checks only. No candidate enumeration.
 * Verifies: Q on curve, R=(r, even y) on curve, s small,
 * T involution/orbits, exception pair sums. Prints counts only. */
#include <stdio.h>
#include <string.h>
#include <openssl/bn.h>
#include <openssl/ec.h>
#include <openssl/obj_mac.h>
static const char *Q_HEX="02425afdd1716149faf414b6fdb96d5e7afc8ce42496042f4df559c80a7c6650eb";
static const char *R_HEX="4775bc7c8b5905e441664185f426656bbc8e05c0e780e02f1f9b3c940d06b2f8";
static const char *S_HEX="5b890b292ba1abd9b1";
static int bitrev11(int i){int r=0;for(int b=0;b<11;b++){r=(r<<1)|((i>>b)&1);}return r;}
int main(void){
    EC_GROUP *g=EC_GROUP_new_by_curve_name(NID_secp256k1);
    BN_CTX *ctx=BN_CTX_new();
    if(!g||!ctx){printf("ERROR init\n");return 2;}
    unsigned char qb[33];
    for(int i=0;i<33;i++){unsigned v;sscanf(Q_HEX+2*i,"%2x",&v);qb[i]=(unsigned char)v;}
    EC_POINT *Q=EC_POINT_new(g);
    int q_ok=Q&&EC_POINT_oct2point(g,Q,qb,33,ctx)&&EC_POINT_is_on_curve(g,Q,ctx)==1;
    BIGNUM *r=NULL,*s=NULL;
    BN_hex2bn(&r,R_HEX); BN_hex2bn(&s,S_HEX);
    EC_POINT *R=EC_POINT_new(g);
    int r_ok=R&&r&&EC_POINT_set_compressed_coordinates(g,R,r,0,ctx)
             &&EC_POINT_is_on_curve(g,R,ctx)==1;
    int s_bits=s?BN_num_bits(s):0;
    int invol=1,fixed=0,pop_ok=1;
    for(int i=0;i<2048;i++){
        int t=2047-bitrev11(i);
        if(2047-bitrev11(t)!=i)invol=0;
        if(t==i)fixed++;
        if(__builtin_popcount((unsigned)i)+__builtin_popcount((unsigned)t)!=11)pop_ok=0;
    }
    int exc[8]={38,48,90,96,162,168,210,220};
    int sums_ok=(exc[0]+exc[7]==258)&&(exc[1]+exc[6]==258)
              &&(exc[2]+exc[5]==258)&&(exc[3]+exc[4]==258);
    int gaps[7]; for(int i=0;i<7;i++)gaps[i]=exc[i+1]-exc[i];
    int gap_pal=(gaps[0]==gaps[6]&&gaps[1]==gaps[5]&&gaps[2]==gaps[4]);
    printf("{\"track\":\"171-C\",\"Q_on_curve\":%d,\"R_even_y_on_curve\":%d,"
           "\"s_bits\":%d,\"T_involution\":%d,\"T_fixed\":%d,\"popcount11\":%d,"
           "\"exception_sums_258\":%d,\"gap_palindrome\":%d,\"candidates\":0}\n",
           q_ok,r_ok,s_bits,invol,fixed,pop_ok,sums_ok,gap_pal);
    int ok=q_ok&&r_ok&&s_bits==71&&invol&&fixed==0&&pop_ok&&sums_ok&&gap_pal;
    printf("LAYERC verdict=%s\n",ok?"TYPE_CHECKS_PASS_NO_NEW_OPERAND":"FAIL");
    return ok?0:1;
}
